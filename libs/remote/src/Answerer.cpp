#include "remote/Answerer.h"

#include <algorithm>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <objects/HandAct.h>
#include <objects/HandChange.h>

#include "remote/Messages.h"
#include "remote/Wire.h"

namespace remote
{
    using core::Data;
    using objects::World;

    namespace
    {
        constexpr const char* THIS_DEVICE = "127.0.0.1"; // Which a developer's cable leads on from
        constexpr double SECONDS_TO_CONNECT = 0.3;
        constexpr int MOST_TRIES = 3;
        constexpr std::chrono::milliseconds BETWEEN_LOOKS(1000);
        constexpr std::chrono::milliseconds BETWEEN_TELLS(50);
        constexpr std::chrono::milliseconds BETWEEN_STATUSES(250);
        constexpr double SECONDS_TO_TELL = 0.0005; // For each world, so that no frame is late for it
        constexpr std::size_t MOST_WAITING = 512 * 1024; // Bytes, when the editor or the cable is slow
        constexpr std::size_t MOST_LINES = 500;
        constexpr std::size_t LINES_AT_ONCE = 100;
        constexpr std::size_t MOST_WATCHED = 32;
        constexpr int MOST_STEPS = 10000;
        constexpr std::size_t MOST_STOPS = 100;
        constexpr std::size_t EVENTS_AT_ONCE = 200;
    }

    std::string getDoorName(const std::string& target)
    {
        CORE_ASSERT(!target.empty());
        return target + "_link.json";
    }

    Answering::Answering(const char* pTarget) : mAnswerer(pTarget)
    {
        engine::setGameWatcher(&mAnswerer);
        CORE_ASSERT(engine::getGameWatcher() == &mAnswerer);
    }

    Answering::~Answering()
    {
        CORE_ASSERT(engine::getGameWatcher() == &mAnswerer);
        engine::setGameWatcher(nullptr);
    }

    Answerer::Answerer(const std::string& target) : mName(getDoorName(target))
    {
    }

    Answerer::~Answerer()
    {
        CORE_ASSERT(mpConnection == nullptr);
    }

    void Answerer::onLine(engine::LogLevel level, const char* pText)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        if (mLines.size() < MOST_LINES && pText != nullptr)
        {
            mLines.push_back({ level, pText });
        }
    }

    void Answerer::onEnd()
    {
        if (mpConnection != nullptr)
        {
            leave();
        }
        CORE_ASSERT(mpConnection == nullptr);
    }

    void Answerer::leave()
    {
        CORE_ASSERT(mpConnection != nullptr);
        engine::setLogListener(nullptr);
        if (objects::getEventHistory() == &mHistory)
        {
            objects::setEventHistory(nullptr);
        }
        mHistory.setStops({});
        mHistory.clear();
        mpConnection.reset();
        mIsTrusted = false;
        mLevel.clear();
        mGlobal.clear();
        mWatched.clear();
        mFailed = Data();
        const std::lock_guard<std::mutex> lock(mMutex);
        mLines.clear();
    }

    void Answerer::onFrame(engine::RunningGame& game)
    {
        if (mpConnection == nullptr)
        {
            lookForEditor(game);
            return;
        }
        mSeconds += game.getFrameSeconds();
        mFrames++;
        // Bounded: by what has arrived
        while (const std::optional<Data> data = receiveData(*mpConnection))
        {
            if (!mIsTrusted && !isAnswer(*data))
            {
                mpConnection->disconnect();
                break;
            }
            mIsTrusted ? take(game, *data) : (void)(mIsTrusted = true);
        }
        if (!mpConnection->isConnected())
        {
            leave();
            game.setHeld(false); // Or whoever plays it would be stuck
            game.setMeasuring(false);
            engine::logInfo("REMOTE: the editor has gone");
            return;
        }
        if (const std::optional<objects::EventHistory::Entry> stop = mHistory.takeStop())
        {
            engine::logInfo("EVENT: held, as %s", describeEntry(*stop).c_str());
            game.setHeld(true);
            mNextStatus = Clock::now();
            mNextTell = mNextStatus;
        }
        if (mIsTrusted)
        {
            tell(game);
        }
        CORE_ASSERT(mpConnection != nullptr);
    }

    void Answerer::lookForEditor(engine::RunningGame& game)
    {
        const Clock::time_point now = Clock::now();
        if (now < mNextLook)
        {
            return;
        }
        mNextLook = now + BETWEEN_LOOKS;
        const core::Result<Door> door = readDoorFile(engine::getSharedFolder() + mName);
        if (!door.isOk() || door.getValue().key.empty())
        {
            return;
        }
        mTries = door.getValue().key == mKey ? mTries + 1 : 1;
        mKey = door.getValue().key;
        if (mTries > MOST_TRIES) // It's from an editor that has gone
        {
            return;
        }
        std::unique_ptr<net::TcpConnection> pConnection = std::make_unique<net::TcpConnection>();
        Data hello = Data::makeGroup();
        hello.set("version", VERSION);
        hello.set("key", mKey.substr(0, mKey.size() / 2)); // The editor has the other half
        hello.set("title", game.getTitle());
        if (!pConnection->connect({ THIS_DEVICE, door.getValue().port }, SECONDS_TO_CONNECT) || !sendData(*pConnection, hello))
        {
            return;
        }
        mTries = MOST_TRIES; // Not again once it has gone
        mpConnection = std::move(pConnection);
        mDone = 0;
        mCosts = 0;
        mNextTell = now;
        mNextStatus = now;
        engine::setLogListener(this);
        mToldEvents = 0;
        if (objects::getEventHistory() == nullptr)
        {
            objects::setEventHistory(&mHistory);
        }
        engine::logInfo("REMOTE: connected to the editor");
        CORE_ASSERT(!mIsTrusted);
    }

    bool Answerer::isAnswer(const Data& data) const
    {
        CORE_ASSERT(!mKey.empty());
        return data.get("key").getText() == mKey.substr(mKey.size() / 2);
    }

    void Answerer::take(engine::RunningGame& game, const Data& data)
    {
        CORE_ASSERT(mIsTrusted);
        mDone = data.get("number").getWhole(mDone);
        mNextStatus = Clock::now(); // So the editor hears at once
        mNextTell = mNextStatus;
        if (data.has("held"))
        {
            game.setHeld(data.get("held").getFlag());
        }
        const std::int64_t steps = data.get("steps").getWhole();
        if (steps > 0 && steps <= MOST_STEPS)
        {
            game.step((int)steps);
        }
        if (data.has("measuring"))
        {
            game.setMeasuring(data.get("measuring").getFlag());
        }
        if (data.has("watched"))
        {
            const Data& watched = data.get("watched");
            mWatched.clear();
            for (std::size_t i = 0; i < watched.getCount() && i < MOST_WATCHED; i++)
            {
                mWatched.push_back(objects::readId(watched.at(i).getText()));
            }
        }
        const Data& values = data.get("values");
        const World* pWorld = game.getWorld() != nullptr ? game.getWorld() : game.getGlobalWorld();
        for (std::size_t i = 0; i < values.getCount() && pWorld != nullptr; i++)
        {
            if (!pWorld->setValue(values.getName(i), values.at(i)))
            {
                engine::logWarning("REMOTE: %s couldn't be changed", values.getName(i).c_str());
            }
        }
        const Data& changes = data.get("changes");
        for (std::size_t i = 0; i < changes.getCount(); i++)
        {
            change(game, changes.at(i));
        }
        takeEvents(game, data);
        CORE_ASSERT(mWatched.size() <= MOST_WATCHED);
    }

    void Answerer::takeEvents(engine::RunningGame& game, const Data& data)
    {
        if (data.has("stops"))
        {
            const Data& stops = data.get("stops");
            std::vector<objects::EventHistory::Stop> all;
            for (std::size_t i = 0; i < stops.getCount() && i < MOST_STOPS; i++)
            {
                const objects::EventHistory::Stop stop = { objects::readId(stops.at(i).get("of").getText()), stops.at(i).get("event").getText() };
                if (!stop.of.isNone() || !stop.event.empty())
                {
                    all.push_back(stop);
                }
            }
            mHistory.setStops(all);
            CORE_ASSERT(all.size() <= MOST_STOPS);
        }
        const Data& acts = data.get("acts");
        World* pWorld = game.getWorld() != nullptr ? game.getWorld() : game.getGlobalWorld();
        for (std::size_t i = 0; i < acts.getCount() && pWorld != nullptr; i++)
        {
            const core::Result<bool> done = doByHand(*pWorld, objects::readAct(acts.at(i)));
            CORE_ASSERT(done.isOk() || !done.getError().empty());
            if (!done.isOk())
            {
                engine::logWarning("REMOTE: what was asked couldn't be done: %s", done.getError().c_str());
            }
        }
    }

    void Answerer::addEvents(Data& message)
    {
        const std::deque<objects::EventHistory::Entry>& all = mHistory.getEntries();
        const auto isNew = [this](const objects::EventHistory::Entry& entry) { return entry.number > mToldEvents; };
        std::size_t count = 0;
        for (auto it = std::find_if(all.begin(), all.end(), isNew); it != all.end() && count < EVENTS_AT_ONCE; ++it)
        {
            CORE_ASSERT(it->number > mToldEvents);
            message["events"].add(writeEntry(*it));
            mToldEvents = it->number;
            count++;
        }
        message.set("played", mHistory.getSeconds());
        CORE_ASSERT(count <= EVENTS_AT_ONCE);
    }

    void Answerer::change(engine::RunningGame& game, const Data& entry)
    {
        const bool isGlobal = entry.get("global").getFlag();
        World* pWorld = isGlobal ? game.getGlobalWorld() : game.getWorld();
        const objects::HandChange change = objects::readChange(entry);
        if (pWorld == nullptr || change.object.isNone())
        {
            engine::logWarning("REMOTE: a change from the editor made no sense here");
            return;
        }
        WorldTeller& teller = isGlobal ? mGlobal : mLevel;
        const std::string problem = findKeepProblem(*pWorld, change);
        if (problem.empty())
        {
            keepChange(*pWorld, change);
        }
        else
        {
            engine::logWarning("REMOTE: a change from the editor couldn't be made, as %s", problem.c_str());
            for (const objects::ObjectState& state : change.states)
            {
                mFailed[isGlobal ? "global" : "level"].add(writeId(state.id));
            }
        }
        teller.tellAgain(change.object); // As it's now, whatever became of that
        for (const objects::ObjectState& state : change.states)
        {
            teller.tellAgain(state.id);
        }
        CORE_ASSERT(pWorld->isPlaying());
    }

    void Answerer::addLog(Data& message)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        const std::size_t count = std::min(mLines.size(), LINES_AT_ONCE);
        for (std::size_t i = 0; i < count; i++)
        {
            Data line = Data::makeList();
            line.add((int)mLines[i].level);
            line.add(mLines[i].text);
            message["log"].add(std::move(line));
        }
        mLines.erase(mLines.begin(), mLines.begin() + (std::ptrdiff_t)count);
        CORE_ASSERT(message.get("log").getCount() == count);
    }

    void Answerer::addStatus(const engine::RunningGame& game, Data& message)
    {
        Status status = { .title = game.getTitle(), .scene = game.getSceneName(), .isHeld = game.isHeld(), .stepsDue = game.getStepsDue(), .isInHeadset = game.isInHeadset(), .eye = game.getEye() };
        status.frameSeconds = mFrames > 0 ? mSeconds / (double)mFrames : 0.0;
        mSeconds = 0.0;
        mFrames = 0;
        const World* pWorld = game.getWorld() != nullptr ? game.getWorld() : game.getGlobalWorld();
        for (const objects::NamedValue& value : pWorld != nullptr ? pWorld->listValues() : std::vector<objects::NamedValue>())
        {
            CORE_ASSERT(value.property.read != nullptr);
            status.values.set(value.property.name, value.property.read());
        }
        message.set("status", writeStatus(status));
        const int number = game.getCosts().getSummary().number;
        if (number > 0 && number != mCosts)
        {
            mCosts = number;
            message.set("costs", writeCosts(game.getCosts()));
        }
        CORE_ASSERT(message.has("status"));
    }

    void Answerer::tell(engine::RunningGame& game)
    {
        const Clock::time_point now = Clock::now();
        const bool isBehind = mLevel.isBehind() || mGlobal.isBehind();
        const bool hasStepped = mWasStepping && game.getStepsDue() == 0;
        if ((now < mNextTell && !isBehind && !hasStepped) || mpConnection->getPendingSendBytes() > MOST_WAITING)
        {
            return;
        }
        mWasStepping = game.getStepsDue() > 0;
        mNextTell = now + BETWEEN_TELLS;
        Data message = Data::makeGroup();
        message.set("done", mDone);
        message.set("global", Data::makeGroup());
        message.set("level", Data::makeGroup());
        mGlobal.tell(game.getGlobalWorld(), mWatched, SECONDS_TO_TELL, message["global"]);
        mLevel.tell(game.getWorld(), mWatched, SECONDS_TO_TELL, message["level"]);
        for (const char* pWhich : { "global", "level" })
        {
            const Data& failed = mFailed.get(pWhich);
            for (std::size_t i = 0; i < failed.getCount(); i++)
            {
                message[pWhich]["gone"].add(failed.at(i));
            }
        }
        mFailed = Data();
        message.set("whole", !mLevel.isBehind() && !mGlobal.isBehind());
        addLog(message);
        addEvents(message);
        if (now >= mNextStatus || hasStepped)
        {
            mNextStatus = now + BETWEEN_STATUSES;
            addStatus(game, message);
        }
        if (!sendData(*mpConnection, message) && mpConnection->isConnected())
        {
            engine::logWarning("REMOTE: there was too much to tell the editor at once, so some of it is missing there");
        }
        CORE_ASSERT(message.has("whole"));
    }
}
