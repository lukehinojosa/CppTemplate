#include "engine/FrameFilling.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr double SAME = 0.1; // How far off a length can be and still count
        constexpr int FRAMES_TO_BE_SURE = 10;
        constexpr double LATE = 1.1; // How much longer than it should a frame lasts to count as late
        constexpr double SECONDS_TO_WAIT = 10.0; // Of late frames
    }

    void FillingWatch::update(double period)
    {
        if (period <= 0.0 || !CORE_ASSERT(std::isfinite(period)))
        {
            return;
        }
        if (mShortest <= 0.0)
        {
            mShortest = period;
        }
        const double times = period / mShortest;
        const int screens = std::abs(times - 2.0) < SAME * 2.0 ? 2 : 1;
        const bool isSameRate = screens == 2 || std::abs(times - 1.0) < SAME;
        mDifferent = isSameRate && screens == mScreens ? 0 : mDifferent + 1;
        if (mDifferent < FRAMES_TO_BE_SURE)
        {
            return;
        }
        mDifferent = 0;
        mScreens = screens;
        // Neither the same nor twice as long, so the player has chosen another rate
        mShortest = isSameRate ? mShortest : period;
        CORE_ASSERT(mScreens == 1 || mScreens == 2);
    }

    bool FillingWait::update(bool isWanted, bool isFilling, double frameSeconds, double budgetSeconds)
    {
        if (!isWanted || isFilling)
        {
            *this = {};
            return false;
        }
        if (mHasGivenUp || !CORE_ASSERT(budgetSeconds > 0.0) || !CORE_ASSERT(frameSeconds >= 0.0))
        {
            return false;
        }
        const double seconds = std::min(frameSeconds, budgetSeconds * 4.0); // One long pause isn't many late frames
        mLateSeconds = std::max(mLateSeconds + (frameSeconds > budgetSeconds * LATE ? seconds : -seconds), 0.0);
        mHasGivenUp = mLateSeconds >= SECONDS_TO_WAIT;
        return !mHasGivenUp;
    }
}
