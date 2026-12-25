#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

#include <core/Data.h>
#include <objects/World.h>

namespace remote
{
    // In a running game: says what's in a world, and from then on only what has changed. It never takes long, so the game
    // stays smooth. Where things are goes out each time, and everything else is looked through bit by bit.
    class WorldTeller
    {
    public:
        using Ids = std::vector<objects::Id>;

        // Adds what's new to a message for a WorldMirror. Null for no world. Those that are watched are looked at each time.
        void tell(objects::World* pWorld, const Ids& watched, double mostSeconds, core::Data& message);
        // Has one be told in full again, as someone else has changed it
        void tellAgain(objects::Id id);
        // For another listener, who knows nothing yet
        void clear();
        // Whether there are more objects to tell of than there was time for
        [[nodiscard]] bool isBehind() const { return mIsBehind; }

    private:
        using Clock = std::chrono::steady_clock;
        using Objects = std::vector<objects::GameObject*>;

        // What the other side knows of an object
        struct Known
        {
            std::uint64_t parent = 0;
            engine::Vector3 position{};
            engine::Quaternion turn{};
            engine::Vector3 scale{};
            bool isActive = true;
            std::size_t rest = 0; // Stands for everything else about it
            std::uint64_t seen = 0; // The last time it was in the world
        };

        void tellGone(const Objects& objects, core::Data& message);
        void forget(std::uint64_t id);
        void tellNew(const Objects& objects, Clock::time_point end, core::Data& message);
        void tellPlaces(const Objects& objects, core::Data& message);
        void tellRest(const objects::World& world, const Objects& objects, const Ids& watched, Clock::time_point end, core::Data& message);
        // Only if it isn't as it was
        void tellChanged(objects::GameObject& object, core::Data& message);
        void addObject(const objects::GameObject& object, core::Data description, std::size_t place, core::Data& message);
        [[nodiscard]] static bool isThere(const Known& known, const objects::GameObject& object);
        static void notePlace(Known& known, const objects::GameObject& object);
        static std::size_t findRest(const core::Data& description);

        const objects::World* mpWorld = nullptr;
        std::string mFile;
        std::unordered_map<std::uint64_t, Known> mKnown;
        std::unordered_map<std::uint64_t, std::vector<std::uint64_t>> mOrder; // What's inside each, or outside all, there
        Ids mAgain;
        std::size_t mNextPlace = 0;
        std::size_t mNextRest = 0;
        std::uint64_t mTimes = 0;
        bool mIsBehind = false;
        bool mIsStarted = false;
    };
}
