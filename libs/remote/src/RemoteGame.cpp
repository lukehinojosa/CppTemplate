#include "remote/RemoteGame.h"

#include <algorithm>
#include <utility>

#include <core/Assert.h>

namespace remote
{
    using core::Data;
    using objects::Id;
    using objects::World;

    RemoteGame::RemoteGame() = default;

    RemoteGame::~RemoteGame()
    {
        CORE_ASSERT(mState == State::CLOSED);
    }

    bool RemoteGame::open()
    {
        CORE_ASSERT(mState == State::CLOSED);
        close();
        mTrouble.clear();
        if (!mListener.open(0, net::Reach::THIS_COMPUTER))
        {
            return false;
        }
        mDoor = { mListener.getLocalPort(), makeKey() };
        mState = State::WAITING;
        CORE_ASSERT(mDoor.port != 0);
        return true;
    }

    void RemoteGame::close()
    {
        mListener.close();
        mpConnection.reset();
        if (World* pLevel = mLevel.getWorld())
        {
            pLevel->setGlobal(nullptr);
        }
        mLevel.clear();
        mGlobal.clear();
        mStatus = {};
        mHistory = {};
        mCosts.forget();
        mWatched.clear();
        mChanged.clear();
        mSent = 0;
        mDone = 0;
        mIsWhole = false;
        mIsMeasuring = false;
        mState = State::CLOSED;
        CORE_ASSERT(getWorld() == nullptr && getGlobalWorld() == nullptr);
    }

    void RemoteGame::fail(const std::string& trouble)
    {
        CORE_ASSERT(!trouble.empty());
        close();
        mTrouble = trouble;
    }

    void RemoteGame::update()
    {
        if (mState == State::WAITING)
        {
            greet();
        }
        if (mState != State::CONNECTED)
        {
            return;
        }
        const bool isConnected = mpConnection->isConnected(); // Asked first, so the last it said is still read
        // Bounded: by what has arrived
        while (const std::optional<Data> message = receiveData(*mpConnection))
        {
            read(*message);
        }
        if (!isConnected)
        {
            fail("the game closed, or the connection to it was lost");
        }
        CORE_ASSERT(mState != State::WAITING);
    }

    void RemoteGame::greet()
    {
        CORE_ASSERT(mState == State::WAITING);
        if (mpConnection == nullptr || !mpConnection->isConnected())
        {
            mpConnection = mListener.accept();
        }
        const std::optional<Data> hello = mpConnection != nullptr ? receiveData(*mpConnection) : std::nullopt;
        if (!hello.has_value())
        {
            return;
        }
        const std::size_t half = mDoor.key.size() / 2;
        if (hello->get("key").getText() != mDoor.key.substr(0, half))
        {
            mpConnection.reset(); // Someone else
            return;
        }
        if (hello->get("version").getWhole() != VERSION)
        {
            fail("the game was built from another version of the engine, so build and install it again");
            return;
        }
        Data answer = Data::makeGroup();
        answer.set("key", mDoor.key.substr(half));
        mStatus.title = hello->get("title").getText();
        mListener.close();
        mState = State::CONNECTED;
        if (!sendData(*mpConnection, answer))
        {
            fail("the connection to the game was lost");
        }
        CORE_ASSERT(mState != State::WAITING);
    }

    void RemoteGame::read(const Data& message)
    {
        mDone = std::max(mDone, message.get("done").getWhole());
        CORE_ASSERT(mDone <= mSent);
        std::erase_if(mChanged, [this](const std::pair<const std::uint64_t, std::int64_t>& changed) { return changed.second <= mDone; });
        const auto isChanged = [this](Id id) { return mChanged.contains(id.value); };
        World* pBefore = mLevel.getWorld();
        if (pBefore != nullptr && message.get("global").has("there"))
        {
            pBefore->setGlobal(nullptr); // As that one goes
        }
        mGlobal.read(message.get("global"), isChanged);
        mLevel.read(message.get("level"), isChanged);
        World* pLevel = mLevel.getWorld();
        if (pLevel != nullptr && pLevel->getGlobal() != mGlobal.getWorld())
        {
            pLevel->setGlobal(mGlobal.getWorld());
        }
        const Data& log = message.get("log");
        for (std::size_t i = 0; i < log.getCount(); i++)
        {
            const std::int64_t level = log.at(i).getCount() == 2 ? log.at(i).at(0).getWhole() : -1;
            if (level >= (std::int64_t)engine::LogLevel::DETAIL && level <= (std::int64_t)engine::LogLevel::FAILURE)
            {
                mLines.push_back({ (engine::LogLevel)level, log.at(i).at(1).getText() });
            }
        }
        readEvents(message);
        mIsWhole = mIsWhole || message.get("whole").getFlag();
        if (message.has("status"))
        {
            mStatus = readStatus(message.get("status"));
            readValues();
        }
        if (message.has("costs"))
        {
            readCosts(message.get("costs"), mCosts);
        }
        CORE_ASSERT(mState == State::CONNECTED);
    }

    void RemoteGame::readEvents(const Data& message)
    {
        using Entry = objects::EventHistory::Entry;
        const Data& events = message.get("events");
        for (std::size_t i = 0; i < events.getCount(); i++)
        {
            Entry entry = objects::readEntry(events.at(i));
            const bool isWhole = entry.kind == Entry::Kind::TOLD ? !entry.event.empty() : !entry.component.isNone() && !entry.what.empty();
            if (isWhole && entry.seconds >= 0.0)
            {
                mHistory.add(std::move(entry));
            }
        }
        const double played = message.get("played").getNumber();
        if (played >= mHistory.getSeconds())
        {
            mHistory.setSeconds(played);
        }
        CORE_ASSERT(mState == State::CONNECTED);
        CORE_ASSERT(mHistory.getEntries().size() <= objects::EventHistory::MOST);
    }

    void RemoteGame::setStops(const std::vector<objects::EventHistory::Stop>& stops)
    {
        if (stops == mHistory.getStops() || mState != State::CONNECTED)
        {
            return;
        }
        Data list = Data::makeList();
        for (const objects::EventHistory::Stop& stop : stops)
        {
            Data one = Data::makeGroup();
            one.set("of", writeId(stop.of));
            one.set("event", stop.event);
            list.add(std::move(one));
        }
        mHistory.setStops(stops);
        Data message = Data::makeGroup();
        message.set("stops", std::move(list));
        send(std::move(message));
        CORE_ASSERT(mHistory.getStops().size() == stops.size());
    }

    void RemoteGame::act(const objects::HandAct& act)
    {
        CORE_ASSERT(!act.name.empty() || act.kind == objects::HandAct::Kind::TRY);
        Data message = Data::makeGroup();
        message["acts"].add(writeAct(act));
        CORE_ASSERT(message.get("acts").getCount() == 1);
        send(std::move(message));
    }

    void RemoteGame::readValues()
    {
        const World* pWorld = getWorld() != nullptr ? getWorld() : getGlobalWorld();
        CORE_ASSERT(mStatus.values.isGroup());
        for (const objects::NamedValue& value : pWorld != nullptr ? pWorld->listValues() : std::vector<objects::NamedValue>())
        {
            const Data& now = mStatus.values.get(value.property.name);
            if (!now.isNothing() && value.property.findProblem(now).empty() && !mChanged.contains(value.pOwner->getObject().getId().value))
            {
                CORE_ASSERT(value.property.write != nullptr);
                value.property.write(now);
            }
        }
    }

    std::vector<RemoteGame::Line> RemoteGame::takeLines()
    {
        return std::exchange(mLines, {});
    }

    void RemoteGame::send(Data message)
    {
        CORE_ASSERT(message.isGroup());
        if (mState != State::CONNECTED)
        {
            return;
        }
        mSent++;
        message.set("number", mSent);
        if (!sendData(*mpConnection, message) && mpConnection->isConnected())
        {
            mLines.push_back({ engine::LogLevel::WARNING, "REMOTE: that was too much to tell the game at once" });
        }
        CORE_ASSERT(mSent > mDone);
    }

    void RemoteGame::setHeld(bool isHeld)
    {
        Data message = Data::makeGroup();
        message.set("held", isHeld);
        send(std::move(message));
        mStatus.isHeld = isHeld;
    }

    void RemoteGame::step(int count)
    {
        CORE_ASSERT(count > 0);
        Data message = Data::makeGroup();
        message.set("steps", count);
        send(std::move(message));
        mStatus.isHeld = true;
    }

    void RemoteGame::setMeasuring(bool isMeasuring)
    {
        if (isMeasuring == mIsMeasuring || mState != State::CONNECTED)
        {
            return;
        }
        mIsMeasuring = isMeasuring;
        mCosts.forget();
        Data message = Data::makeGroup();
        message.set("measuring", isMeasuring);
        send(std::move(message));
    }

    void RemoteGame::setValue(const std::string& name, const Data& value)
    {
        CORE_ASSERT(!name.empty());
        Data message = Data::makeGroup();
        message["values"].set(name, value);
        send(std::move(message));
    }

    void RemoteGame::watch(const std::vector<Id>& ids)
    {
        if (ids == mWatched || mState != State::CONNECTED)
        {
            return;
        }
        mWatched = ids;
        Data message = Data::makeGroup();
        Data list = Data::makeList();
        for (const Id id : ids)
        {
            list.add(writeId(id));
        }
        message.set("watched", std::move(list));
        send(std::move(message));
        CORE_ASSERT(mWatched.size() == ids.size());
    }

    void RemoteGame::change(bool isGlobal, const std::vector<objects::HandChange>& changes)
    {
        if (changes.empty() || mState != State::CONNECTED)
        {
            return;
        }
        Data message = Data::makeGroup();
        for (const objects::HandChange& change : changes)
        {
            Data entry = writeChange(change);
            entry.set("global", isGlobal);
            message["changes"].add(std::move(entry));
            mChanged[change.object.value] = mSent + 1;
            for (const objects::ObjectState& state : change.states)
            {
                mChanged[state.id.value] = mSent + 1;
            }
        }
        send(std::move(message));
        CORE_ASSERT(mChanged.size() >= 1);
    }
}
