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
        constexpr double LATE = 1.05; // How many times longer than they should frames last
        constexpr double SAME_RATE = 0.05;
        constexpr double LATE_SECONDS_TO_DROP = 8.0; // Time enough to find out whether a less sharp picture helps
    }

    void FrameRatePicker::start(const Rates& rates)
    {
        CORE_ASSERT(std::is_sorted(rates.begin(), rates.end()));
        CORE_ASSERT(rates.empty() || rates[0] > 0.0f);
        *this = {};
        mRates = rates;
        mToIgnore = FRAMES_TO_IGNORE;
        mCurrent = rates.empty() ? 0 : rates.size() - 1;
    }

    float FrameRatePicker::getRate() const
    {
        CORE_ASSERT(mRates.empty() || mCurrent < mRates.size());
        return mRates.empty() ? 0.0f : mRates[mCurrent];
    }

    float FrameRatePicker::update(double frameSeconds, double budgetSeconds)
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
        return decide(seconds, lateness);
    }

    float FrameRatePicker::decide(double seconds, double lateness)
    {
        CORE_ASSERT(mCurrent < mRates.size());
        CORE_ASSERT(seconds >= 0.0 && lateness >= 0.0);
        mLateSeconds = lateness > LATE ? mLateSeconds + seconds : 0.0;
        if (mLateSeconds < LATE_SECONDS_TO_DROP || mCurrent == 0)
        {
            return 0.0f;
        }
        mCurrent--;
        mToIgnore = FRAMES_TO_IGNORE;
        mLateSeconds = 0.0;
        return mRates[mCurrent];
    }
}
