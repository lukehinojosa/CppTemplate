#include "engine/FrameRatePicker.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int FRAMES_PER_CHECK = 40;
        constexpr int FRAMES_TO_IGNORE = 60;
        constexpr int MOST_REFUSALS = 5;
        constexpr int LATE_CHECKS_TO_DROP = 2; // So one hitch doesn't count
        constexpr double LATE = 1.05; // How many times longer than they should frames last
        constexpr double SAME_RATE = 0.05;
        constexpr double SECONDS_TO_PROVE = 5.0; // A new rate that fails sooner was a bad guess
        constexpr double FIRST_SECONDS_NEEDED = 8.0;
        constexpr double MOST_SECONDS_NEEDED = 300.0;
    }

    void FrameRatePicker::start(const Rates& rates)
    {
        CORE_ASSERT(std::is_sorted(rates.begin(), rates.end()));
        CORE_ASSERT(rates.empty() || rates[0] > 0.0f);
        *this = {};
        mRates = rates;
        mToIgnore = FRAMES_TO_IGNORE;
        mSecondsNeeded = FIRST_SECONDS_NEEDED;
    }

    float FrameRatePicker::update(double frameSeconds, double budgetSeconds, bool isSharpest)
    {
        if (mRates.empty() || !CORE_ASSERT(budgetSeconds > 0.0) || !CORE_ASSERT(frameSeconds >= 0.0))
        {
            return 0.0f;
        }
        if (mToIgnore > 0)
        {
            mToIgnore--;
            return 0.0f;
        }
        mFrameSum += std::min(frameSeconds, budgetSeconds * 2.0);
        mBudgetSum += budgetSeconds;
        mCount++;
        if (mCount < FRAMES_PER_CHECK)
        {
            return 0.0f;
        }
        const double seconds = mFrameSum;
        const double lateness = mFrameSum / mBudgetSum;
        mFrameSum = 0.0;
        mBudgetSum = 0.0;
        mCount = 0;
        if (std::abs(budgetSeconds * (double)mRates[mCurrent] - 1.0) > SAME_RATE)
        {
            mRefusals++;
            if (mRefusals >= MOST_REFUSALS)
            {
                start({}); // The headset runs at a rate of its own
            }
            return 0.0f;
        }
        mRefusals = 0;
        return decide(seconds, lateness, isSharpest);
    }

    float FrameRatePicker::decide(double seconds, double lateness, bool isSharpest)
    {
        CORE_ASSERT(mCurrent < mRates.size());
        CORE_ASSERT(seconds >= 0.0 && lateness >= 0.0);
        if (lateness > LATE)
        {
            const bool isNew = mOnTimeSeconds < SECONDS_TO_PROVE;
            mLateChecks++;
            if (!isRaised())
            {
                mOnTimeSeconds = 0.0;
                return 0.0f;
            }
            if (!isNew && mLateChecks < LATE_CHECKS_TO_DROP)
            {
                return 0.0f;
            }
            if (isNew)
            {
                mSecondsNeeded = std::min(mSecondsNeeded * 2.0, MOST_SECONDS_NEEDED);
            }
            return changeTo(mCurrent - 1);
        }
        mLateChecks = 0;
        mOnTimeSeconds = isSharpest ? mOnTimeSeconds + seconds : 0.0;
        if (mOnTimeSeconds >= mSecondsNeeded && mCurrent + 1 < mRates.size())
        {
            return changeTo(mCurrent + 1);
        }
        return 0.0f;
    }

    float FrameRatePicker::changeTo(std::size_t index)
    {
        CORE_ASSERT(index < mRates.size());
        CORE_ASSERT(index != mCurrent);
        mCurrent = index;
        mToIgnore = FRAMES_TO_IGNORE;
        mLateChecks = 0;
        mOnTimeSeconds = 0.0;
        return mRates[index];
    }
}
