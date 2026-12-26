#include "objects/EventHistory.h"

#include <algorithm>

#include <core/Assert.h>

#include "objects/Event.h"
#include "objects/Link.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    using core::Data;
    using Entry = EventHistory::Entry;
    using Way = Entry::Kind;

    namespace
    {
        constexpr std::size_t MOST_MOMENTS = 10000;
        constexpr const char* DONE = " done"; // No event starts with a space
        constexpr const char* HELD = " held";

        EventHistory*& getCurrent()
        {
            static EventHistory* pHistory = nullptr;
            return pHistory;
        }
    }

    void setEventHistory(EventHistory* pHistory)
    {
        CORE_ASSERT(pHistory == nullptr || getCurrent() == nullptr);
        getCurrent() = pHistory;
    }

    EventHistory* getEventHistory()
    {
        return getCurrent();
    }

    void EventHistory::clear()
    {
        const std::vector<Stop> stops = mStops;
        const std::uint64_t version = mVersion;
        *this = EventHistory();
        mStops = stops;
        mVersion = version + 1;
        CORE_ASSERT(mEntries.empty());
    }

    EventHistory::Key EventHistory::makeKey(Id of, std::string_view what)
    {
        CORE_ASSERT(!what.empty());
        return { of.value, std::string(what) };
    }

    EventHistory::Count EventHistory::find(const Key& key) const
    {
        const auto it = mCounts.find(key);
        CORE_ASSERT(it == mCounts.end() || it->second.times >= 0);
        return it != mCounts.end() ? it->second : Count();
    }

    EventHistory::Count EventHistory::countTold(std::string_view event, Id object) const
    {
        return find(makeKey(object, event));
    }

    EventHistory::Count EventHistory::countHeard(std::string_view event, Id object, std::string_view type) const
    {
        CORE_ASSERT(!object.isNone());
        CORE_ASSERT(!type.empty());
        return find(makeKey(object, std::string(event) + " " + std::string(type)));
    }

    EventHistory::Count EventHistory::countDone(Id link) const
    {
        CORE_ASSERT(!link.isNone());
        return find(makeKey(link, DONE));
    }

    EventHistory::Count EventHistory::countHeld(Id link) const
    {
        CORE_ASSERT(!link.isNone());
        return find(makeKey(link, HELD));
    }

    void EventHistory::count(const Entry& entry)
    {
        const auto add = [this, &entry](const Key& key)
        {
            Count& known = mCounts[key];
            known.times++;
            known.last = entry.seconds;
        };
        if (entry.kind != Way::TOLD)
        {
            CORE_ASSERT(!entry.component.isNone());
            add(makeKey(entry.component, entry.kind == Way::DID ? DONE : HELD));
            return;
        }
        add(makeKey({}, entry.event));
        if (!entry.object.isNone())
        {
            add(makeKey(entry.object, entry.event));
        }
        for (const Entry::Heard& heard : entry.heard)
        {
            CORE_ASSERT(!heard.type.empty());
            add(makeKey(heard.object, entry.event + " " + heard.type));
        }
    }

    void EventHistory::countAgain()
    {
        mCounts = mOldCounts;
        CORE_ASSERT(mShown <= mEntries.size());
        for (std::size_t i = 0; i < mShown; i++)
        {
            count(mEntries[i]);
        }
        mVersion++;
    }

    bool EventHistory::isStop(const Entry& entry) const
    {
        const auto isIt = [&entry](const Stop& stop)
        {
            CORE_ASSERT(!stop.of.isNone() || !stop.event.empty());
            if (entry.kind != Way::TOLD)
            {
                return entry.kind == Way::DID && stop.event.empty() && stop.of == entry.component;
            }
            return stop.event == entry.event && (stop.of.isNone() || stop.of == entry.object);
        };
        return std::any_of(mStops.begin(), mStops.end(), isIt);
    }

    std::uint64_t EventHistory::put(Entry entry)
    {
        // Bounded: each time leaves one less
        while (mEntries.size() >= MOST)
        {
            if (mShown > 0)
            {
                std::swap(mCounts, mOldCounts);
                count(mEntries.front());
                std::swap(mCounts, mOldCounts);
                mShown--;
            }
            mEntries.pop_front();
        }
        entry.number = ++mLastNumber;
        entry.seconds = mSeconds;
        entry.moment = mBack.value_or(mMoment);
        entry.isAside = mBack.has_value();
        if (!mStopped.has_value() && isStop(entry))
        {
            mStopped = entry;
        }
        count(entry);
        mEntries.insert(mEntries.begin() + (std::ptrdiff_t)mShown, std::move(entry));
        mShown++;
        mVersion++;
        CORE_ASSERT(mShown <= mEntries.size());
        return mLastNumber;
    }

    Entry* EventHistory::findEntry(std::uint64_t number)
    {
        CORE_ASSERT(number <= mLastNumber);
        CORE_ASSERT(mShown <= mEntries.size());
        for (std::size_t i = mShown; i > 0; i--) // As it's one of the last
        {
            if (mEntries[i - 1].number == number)
            {
                return &mEntries[i - 1];
            }
        }
        return nullptr;
    }

    void EventHistory::begin(const Told& told)
    {
        CORE_ASSERT(!mTold.has_value());
        CORE_ASSERT(told.pWorld != nullptr);
        const Object* pFrom = !told.object.isNone() ? told.pWorld->find(told.object) : nullptr;
        mTold = { .kind = Way::TOLD, .event = std::string(told.name), .object = told.object, .component = told.component, .who = pFrom != nullptr ? pFrom->getName() : std::string() };
        if (told.save != nullptr)
        {
            mTold->carried = told.save(told.pEvent);
        }
        if (!isUsualEvent(told.name) || isStop(*mTold))
        {
            putTold(); // Before what it leads to
        }
    }

    void EventHistory::putTold()
    {
        Entry* pTold = mTold.has_value() ? &*mTold : nullptr;
        if (pTold != nullptr && pTold->number == 0)
        {
            pTold->number = put(*pTold);
            CORE_ASSERT(pTold->number > 0);
        }
    }

    void EventHistory::noteHeard(const Component& component)
    {
        const Entry* pTold = mTold.has_value() ? &*mTold : nullptr;
        if (!CORE_ASSERT(pTold != nullptr))
        {
            return;
        }
        putTold();
        const Entry::Heard heard = { component.getObject().getId(), component.getType() };
        Entry* pEntry = findEntry(pTold->number);
        Count& known = mCounts[makeKey(heard.object, pTold->event + " " + heard.type)];
        CORE_ASSERT(!heard.object.isNone());
        known.times++;
        known.last = mSeconds;
        mVersion++;
        if (pEntry != nullptr)
        {
            pEntry->heard.push_back(heard);
        }
    }

    void EventHistory::end()
    {
        CORE_ASSERT(mTold.has_value());
        mTold.reset();
    }

    std::uint64_t EventHistory::noteLink(const Link& link, Entry::Kind kind, const std::string& what)
    {
        CORE_ASSERT(kind != Way::TOLD);
        CORE_ASSERT(link.hasObject());
        putTold();
        return put({ .kind = kind, .event = link.event, .object = link.getObject().getId(), .component = link.getId(), .who = link.getObject().getName(), .what = what });
    }

    void EventHistory::noteFailed(std::uint64_t number, const std::string& problem)
    {
        CORE_ASSERT(!problem.empty());
        Entry* pEntry = findEntry(number);
        if (pEntry == nullptr)
        {
            return;
        }
        CORE_ASSERT(pEntry->kind == Way::DID);
        pEntry->kind = Way::HELD;
        pEntry->what = problem;
        if (mStopped.has_value() && mStopped->number == number)
        {
            mStopped.reset();
        }
        const Id link = pEntry->component;
        const auto isIt = [link](const Entry& entry) { return entry.kind == Way::DID && entry.component == link; };
        const auto last = std::find_if(mEntries.rbegin() + (std::ptrdiff_t)(mEntries.size() - mShown), mEntries.rend(), isIt);
        const auto old = mOldCounts.find(makeKey(link, DONE));
        Count& done = mCounts[makeKey(link, DONE)];
        done.times--;
        done.last = last != mEntries.rend() ? last->seconds : old != mOldCounts.end() ? old->second.last : 0.0;
        Count& held = mCounts[makeKey(link, HELD)];
        held.times++;
        held.last = pEntry->seconds;
        mVersion++;
    }

    void EventHistory::step(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        mSeconds += (double)dt;
    }

    void EventHistory::noteMoment(std::uint64_t moment)
    {
        CORE_ASSERT(moment >= mMoment || mBack.has_value());
        if (mBack.has_value() || (!mMoments.empty() && mMoments.back().first == moment))
        {
            return;
        }
        mMoment = moment;
        mMoments.emplace_back(moment, mSeconds);
        if (mMoments.size() > MOST_MOMENTS)
        {
            mMoments.pop_front();
        }
    }

    void EventHistory::goTo(std::uint64_t moment)
    {
        const auto isBefore = [](const std::pair<std::uint64_t, double>& each, std::uint64_t wanted) { return each.first < wanted; };
        const auto it = std::lower_bound(mMoments.begin(), mMoments.end(), moment, isBefore);
        if (it == mMoments.end())
        {
            return;
        }
        std::erase_if(mEntries, [](const Entry& entry) { return entry.isAside; }); // As that moment never had them
        const auto isLater = [moment](const Entry& entry) { return entry.moment >= moment; };
        mShown = (std::size_t)(std::find_if(mEntries.begin(), mEntries.end(), isLater) - mEntries.begin());
        mSeconds = it->second;
        const bool isNewest = moment == mMoments.back().first;
        mBack = isNewest ? std::nullopt : std::optional<std::uint64_t>(moment);
        mShown = isNewest ? mEntries.size() : mShown;
        countAgain();
        CORE_ASSERT(mShown <= mEntries.size());
    }

    void EventHistory::playOn()
    {
        if (!mBack.has_value())
        {
            return;
        }
        mEntries.erase(mEntries.begin() + (std::ptrdiff_t)mShown, mEntries.end());
        for (Entry& entry : mEntries)
        {
            entry.isAside = false;
        }
        mMoment = *mBack;
        std::erase_if(mMoments, [this](const std::pair<std::uint64_t, double>& each) { return each.first > mMoment; });
        mBack.reset();
        mStopped.reset();
        mVersion++;
        CORE_ASSERT(mShown == mEntries.size());
    }

    void EventHistory::add(Entry entry)
    {
        CORE_ASSERT(!entry.event.empty() || entry.kind != Way::TOLD);
        CORE_ASSERT(!mBack.has_value());
        mSeconds = entry.seconds;
        put(std::move(entry));
    }

    void EventHistory::setSeconds(double seconds)
    {
        CORE_ASSERT(seconds >= 0.0);
        mSeconds = seconds;
    }

    std::string describeEntry(const Entry& entry)
    {
        CORE_ASSERT(!entry.event.empty() || entry.kind != Way::TOLD);
        const std::string who = entry.who.empty() ? "Nobody in particular" : entry.who;
        if (entry.kind == Way::TOLD)
        {
            return who + " tells of " + entry.event;
        }
        CORE_ASSERT(!entry.what.empty());
        return "A link of " + who + (entry.kind == Way::DID ? ": " : " holds back: ") + entry.what;
    }

    Data writeEntry(const Entry& entry)
    {
        CORE_ASSERT(!entry.event.empty() || entry.kind != Way::TOLD);
        Data data = Data::makeGroup();
        data.set("kind", (int)entry.kind);
        data.set("seconds", entry.seconds);
        data.set("event", entry.event);
        data.set("object", writeId(entry.object));
        data.set("component", writeId(entry.component));
        data.set("who", entry.who);
        data.set("carried", entry.carried);
        data.set("what", entry.what);
        Data heard = Data::makeList();
        for (const Entry::Heard& each : entry.heard)
        {
            Data one = Data::makeList();
            one.add(writeId(each.object));
            one.add(each.type);
            heard.add(std::move(one));
        }
        data.set("heard", std::move(heard));
        return data;
    }

    Entry readEntry(const Data& data)
    {
        Entry entry;
        const std::int64_t kind = data.get("kind").getWhole();
        entry.kind = kind == (std::int64_t)Way::DID ? Way::DID : kind == (std::int64_t)Way::HELD ? Way::HELD : Way::TOLD;
        entry.seconds = data.get("seconds").getNumber();
        entry.event = data.get("event").getText();
        entry.object = readId(data.get("object").getText());
        entry.component = readId(data.get("component").getText());
        entry.who = data.get("who").getText();
        entry.carried = data.get("carried");
        entry.what = data.get("what").getText();
        const Data& heard = data.get("heard");
        for (std::size_t i = 0; i < heard.getCount(); i++)
        {
            const Entry::Heard one = heard.at(i).getCount() == 2 ? Entry::Heard{ readId(heard.at(i).at(0).getText()), heard.at(i).at(1).getText() } : Entry::Heard();
            if (!one.object.isNone() && !one.type.empty())
            {
                entry.heard.push_back(one);
            }
        }
        CORE_ASSERT(entry.heard.size() <= heard.getCount());
        return entry;
    }

    std::string describeCarried(const Data& carried, const std::function<std::string(Id)>& nameObject)
    {
        std::string text;
        CORE_ASSERT(nameObject != nullptr);
        for (std::size_t i = 0; i < carried.getCount() && carried.isGroup(); i++)
        {
            const Data& value = carried.at(i);
            const Id id = value.getKind() == Data::Kind::TEXT ? readId(value.getText()) : Id();
            const std::string shown = id.isNone() ? showValue(value) : nameObject(id);
            text += (text.empty() ? "" : ", ") + carried.getName(i) + " " + (!shown.empty() ? shown : id.isNone() ? "none" : "something that has gone");
        }
        return text;
    }
}
