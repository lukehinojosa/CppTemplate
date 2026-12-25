#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <memory>
#include <vector>

#include "Moment.h"

namespace objects
{
    class World;

    // The last while of a world that's being played, and of the Global scene beside it, for looking back at and playing on
    // from. The editor has one; a game can too, for turning back time as part of it. Sounds aren't kept.
    class Rewinder
    {
    public:
        static constexpr double MOST_SECONDS = 20.0;
        static constexpr std::size_t MOST_BYTES = (std::size_t)256 * 1024 * 1024;

        enum class Pace
        {
            LIGHT, // Leaves some moments out when keeping them all would slow the game down
            ALL
        };

        // After each update. There's a new moment once it has moved on by a fixed step. After looking back it goes on from
        // there, and what came later is forgotten. All of it is when another scene plays, or the same one starts again.
        void keep(World& world, Pace pace = Pace::LIGHT);
        // The world as it is right now, before looking back at an earlier moment
        void keepNow(World& world);
        void clear();

        // From the oldest moment to the newest
        std::size_t getCount() const { return mMoments.size(); }
        // The one that's shown, which is the newest unless it was asked to go to another
        std::size_t getShown() const { return mShown; }
        [[nodiscard]] bool isBack() const { return mShown + 1 < mMoments.size(); }
        // How long before the newest one was
        double getSecondsBack(std::size_t which) const;
        // Higher for each that's kept, whether or not others were forgotten meanwhile. The last one given is what tells
        // whether something was done before or after a moment.
        std::uint64_t getNumber(std::size_t which) const;
        std::uint64_t getLastNumber() const { return mLastNumber; }
        // The one nearest to so many seconds before the newest
        std::size_t find(double secondsBack) const;
        // To put back how things were then, in the world that was kept last. It has to be there still.
        void goTo(World& world, std::size_t which);
        [[nodiscard]] bool isOf(const World& world) const;

        std::size_t countBytes() const { return mBytes; }
        // How long keeping the last one took
        double getCost() const { return mCost; }

    private:
        struct Whole
        {
            Moment level;
            Moment global; // With nothing in it when there's no Global scene
            std::uint64_t number = 0;
            Moment::Shared pCamera{};
            Moment::Shared pEffects{};
        };

        void add(World& world);
        void dropNewest();
        void dropOldest();
        // What would go along with one, as others can still need parts of it
        static std::size_t countOwn(const Whole& whole);

        std::deque<Whole> mMoments;
        std::size_t mShown = 0;
        std::size_t mBytes = 0;
        std::uint64_t mLastNumber = 0;
        const World* mpWorld = nullptr; // Only to tell it apart
        const World* mpGlobal = nullptr;
        int mStarts = 0;
        int mGlobalStarts = 0;
        double mCost = 0.0; // Seconds
        double mNext = 0.0; // When there's time for another
    };
}
