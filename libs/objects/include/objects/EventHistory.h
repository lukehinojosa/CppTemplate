#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <core/Data.h>

#include "Id.h"

namespace objects
{
    class Component;
    class Link;
    struct Told;

    // What happened in a world that's being played and in the Global scene beside it: the events that were told of, who heard
    // them, and what links did about it. Nothing is noted unless there's one; see setEventHistory(). It can go back along with
    // a Rewinder, whose numbers for moments it goes by.
    class EventHistory
    {
    public:
        static constexpr std::size_t MOST = 10000; // Older ones are only counted

        struct Entry
        {
            enum class Kind
            {
                TOLD, // An event
                DID, // A link did what it's for
                HELD // Or it didn't, or not yet
            };

            // Something that heard it in code
            struct Heard
            {
                Id object;
                std::string type; // Of the component
            };

            Kind kind = Kind::TOLD;
            std::uint64_t number = 0; // Higher for each
            double seconds = 0.0; // Since it was started
            std::string event{};
            Id object{}; // That told of it, or has the link
            Id component{};
            std::string who{}; // That object's name, as it may have gone since
            core::Data carried{}; // By the event
            std::string what{}; // The link did, or why it didn't
            std::vector<Heard> heard{};
            std::uint64_t moment = 0; // After which it was
            bool isAside = false; // It was done by hand while looking back
        };

        struct Count
        {
            int times = 0;
            double last = 0.0; // When the last one was
        };

        // Something to stop the game at: an event from anyone, the same from one object, or what a link does, which has no event
        struct Stop
        {
            Id of{};
            std::string event{};
            friend bool operator==(const Stop&, const Stop&) = default;
        };

        void clear();
        const std::deque<Entry>& getEntries() const { return mEntries; }
        // How many of those had happened by the moment that's shown, which is all of them unless it went back
        std::size_t getShown() const { return mShown; }
        // Of that moment
        double getSeconds() const { return mSeconds; }
        // Of the newest there is
        double getEnd() const { return mBack.has_value() && !mMoments.empty() ? mMoments.back().second : mSeconds; }
        // Something else after each change
        std::uint64_t getVersion() const { return mVersion; }

        // How often an event was told of, by an object or by anyone
        Count countTold(std::string_view event, Id object = {}) const;
        // How often a type of component of an object has heard one
        Count countHeard(std::string_view event, Id object, std::string_view type) const;
        Count countDone(Id link) const;
        Count countHeld(Id link) const;

        void setStops(const std::vector<Stop>& stops) { mStops = stops; }
        const std::vector<Stop>& getStops() const { return mStops; }
        // What it should stop at, which is only said once
        std::optional<Entry> takeStop() { return std::exchange(mStopped, std::nullopt); }

        // After each one that a Rewinder has kept
        void noteMoment(std::uint64_t moment);
        // Shows how it was at one of those
        void goTo(std::uint64_t moment);
        // Goes on from what's shown, forgetting what came after
        void playOn();

        // For World and Link, as it happens. An event is told of between the first and the third. One of the engine's own is left
        // out when nobody hears it, or everything that falls would be there.
        void begin(const Told& told);
        void noteHeard(const Component& component);
        void end();
        // Gives its number, for noteFailed() if it couldn't be done after all
        std::uint64_t noteLink(const Link& link, Entry::Kind kind, const std::string& what);
        void noteFailed(std::uint64_t number, const std::string& problem);
        void step(float dt);

        // For one that's kept somewhere else as well
        void add(Entry entry);
        void setSeconds(double seconds);

    private:
        using Key = std::pair<std::uint64_t, std::string>;

        static Key makeKey(Id of, std::string_view what);
        Count find(const Key& key) const;
        void count(const Entry& entry);
        void countAgain();
        std::uint64_t put(Entry entry);
        // Puts what's being told of there, unless it is already
        void putTold();
        Entry* findEntry(std::uint64_t number);
        [[nodiscard]] bool isStop(const Entry& entry) const;

        std::deque<Entry> mEntries;
        std::size_t mShown = 0;
        std::map<Key, Count> mCounts; // Of what's shown
        std::map<Key, Count> mOldCounts; // Of those that are no longer there
        std::deque<std::pair<std::uint64_t, double>> mMoments; // With when each was
        std::optional<std::uint64_t> mBack; // The moment that's shown when it isn't the newest
        std::uint64_t mMoment = 0;
        std::uint64_t mLastNumber = 0;
        std::uint64_t mVersion = 0;
        double mSeconds = 0.0;
        std::optional<Entry> mTold; // While it's being told of. It has a number once it's among the others.
        std::vector<Stop> mStops;
        std::optional<Entry> mStopped;
    };

    // Such as "Button tells of Pressed", for one line of text
    std::string describeEntry(const EventHistory::Entry& entry);
    // For sending one to another program
    core::Data writeEntry(const EventHistory::Entry& entry);
    EventHistory::Entry readEntry(const core::Data& data);
    // Such as "worth 1, by Player", with what gives an object's name, or nothing when it isn't there
    std::string describeCarried(const core::Data& carried, const std::function<std::string(Id)>& nameObject);

    // The one that everything that's played is noted in, or null for none. It has to be there until it's another.
    void setEventHistory(EventHistory* pHistory);
    EventHistory* getEventHistory();
}
