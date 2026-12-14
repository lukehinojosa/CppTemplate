#include "engine/Quality.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int FRAMES_PER_CHECK = 20;
        constexpr int FRAMES_TO_IGNORE = 6;
        constexpr int CALM_CHECKS_TO_RISE = 5;
        constexpr float STEP = 0.05f;
        constexpr float LATE = 1.1f; // How much longer than it should a frame lasts to count as late

        // Shares of a frame that the card is busy for
        constexpr float TOO_BUSY = 0.85f;
        constexpr float COMFORTABLE = 0.75f;
        constexpr float IDLE = 0.6f;

        // Without a timer, in frames lasting this many times what they should
        constexpr float LATE_BY_CLOCK = 1.05f;
        constexpr float WORTH_IT = 0.97f; // Frames have to get at least this much shorter
        constexpr int MOST_CALM_NEEDED = 480;
        constexpr int CHECKS_AFTER_NO_HELP = 120;

        constexpr std::array<QualityLevel, 3> LEVELS = { QualityLevel::LOW, QualityLevel::MEDIUM, QualityLevel::HIGH };
    }

    Quality makeQuality(QualityLevel level)
    {
        switch (level)
        {
        case QualityLevel::LOW:
            return { QualityLevel::LOW, 0.7f, true, 2, 1024, 300.0f };
        case QualityLevel::MEDIUM:
            return { QualityLevel::MEDIUM, 0.85f, true, 4, 1024, 1000.0f };
        case QualityLevel::HIGH:
            break;
        }
        return {};
    }

    const char* getName(QualityLevel level)
    {
        switch (level)
        {
        case QualityLevel::LOW:
            return "low";
        case QualityLevel::MEDIUM:
            return "medium";
        case QualityLevel::HIGH:
            break;
        }
        return "high";
    }

    QualityLevel findQualityLevel(const std::string& name, QualityLevel fallback)
    {
        for (QualityLevel level : LEVELS)
        {
            if (name == getName(level))
            {
                return level;
            }
        }
        return fallback;
    }

    void ResolutionScaler::reset(float highest, int framesToSettle)
    {
        CORE_ASSERT(highest >= LOWEST_RESOLUTION);
        CORE_ASSERT(highest <= 1.0f);
        *this = {};
        mHighest = std::clamp(highest, LOWEST_RESOLUTION, 1.0f);
        mScale = mHighest;
        CORE_ASSERT(framesToSettle >= 0);
        mToIgnore = framesToSettle;
    }

    void ResolutionScaler::update(double gpuSeconds, double frameSeconds, double budgetSeconds)
    {
        if (!CORE_ASSERT(budgetSeconds > 0.0) || !CORE_ASSERT(gpuSeconds >= 0.0 && frameSeconds >= 0.0))
        {
            return;
        }
        if (mToIgnore > 0)
        {
            mToIgnore--;
            return;
        }
        // One long pause, such as loading a scene, shouldn't look like many late frames
        mGpuSum += std::min(gpuSeconds, budgetSeconds * 4.0);
        mFrameSum += std::min(frameSeconds, budgetSeconds * 4.0);
        mBudgetSum += budgetSeconds;
        mCount++;
        if (mCount < FRAMES_PER_CHECK)
        {
            return;
        }
        const float load = (float)(mGpuSum / mBudgetSum);
        const bool isLate = mFrameSum > mBudgetSum * (double)LATE;
        mGpuSum = 0.0;
        mFrameSum = 0.0;
        mBudgetSum = 0.0;
        mCount = 0;
        decide(load, isLate);
    }

    void ResolutionScaler::decide(float load, bool isLate)
    {
        CORE_ASSERT(load >= 0.0f);
        CORE_ASSERT(mScale >= LOWEST_RESOLUTION && mScale <= mHighest);
        const float before = mScale;
        const float higher = std::min(mScale + STEP, mHighest);
        // The card's work goes up with the number of pixels
        const float loadIfHigher = load * (higher * higher) / (mScale * mScale);
        if (isLate && load > TOO_BUSY)
        {
            const float wanted = mScale * std::sqrt(COMFORTABLE / load);
            mScale = std::max(std::floor(wanted / STEP) * STEP, LOWEST_RESOLUTION);
            mCalmChecks = 0;
        }
        else if (loadIfHigher < (isLate ? IDLE : TOO_BUSY))
        {
            mCalmChecks++;
            if (mCalmChecks >= CALM_CHECKS_TO_RISE)
            {
                mScale = higher;
                mCalmChecks = 0;
            }
        }
        else
        {
            mCalmChecks = 0;
        }
        mToIgnore = mScale != before ? FRAMES_TO_IGNORE : 0;
    }

    void ResolutionScaler::updateWithoutTimer(double frameSeconds, double budgetSeconds)
    {
        if (!CORE_ASSERT(budgetSeconds > 0.0) || !CORE_ASSERT(frameSeconds >= 0.0))
        {
            return;
        }
        if (mToIgnore > 0)
        {
            mToIgnore--;
            return;
        }
        mFrameSum += std::min(frameSeconds, budgetSeconds * 2.0);
        mBudgetSum += budgetSeconds;
        mCount++;
        if (mCount < FRAMES_PER_CHECK)
        {
            return;
        }
        const float lateness = (float)(mFrameSum / mBudgetSum);
        mFrameSum = 0.0;
        mBudgetSum = 0.0;
        mCount = 0;
        const float before = mScale;
        decideWithoutTimer(lateness);
        mToIgnore = mScale != before ? FRAMES_TO_IGNORE : 0;
    }

    void ResolutionScaler::decideWithoutTimer(float lateness)
    {
        CORE_ASSERT(lateness >= 0.0f);
        CORE_ASSERT(mScale >= LOWEST_RESOLUTION && mScale <= mHighest);
        if (mScaleBefore > 0.0f && lateness > LATE_BY_CLOCK && lateness > mLatenessBefore * WORTH_IT)
        {
            // Something else is slow, so being less sharp would be for nothing
            mScale = mScaleBefore;
            mChecksToWait = CHECKS_AFTER_NO_HELP;
        }
        mScaleBefore = 0.0f;
        if (mChecksToWait > 0)
        {
            mChecksToWait--;
            return;
        }
        if (lateness > LATE_BY_CLOCK)
        {
            tryLower(lateness);
            return;
        }
        mHasJustRisen = false;
        mCalmChecks++;
        if (mCalmChecks >= mCalmNeeded && mScale < mHighest)
        {
            mScale = std::min(mScale + STEP, mHighest);
            mCalmChecks = 0;
            mHasJustRisen = true;
        }
    }

    void ResolutionScaler::tryLower(float lateness)
    {
        CORE_ASSERT(lateness > 1.0f);
        CORE_ASSERT(mCalmNeeded > 0);
        mCalmChecks = 0;
        if (mHasJustRisen)
        {
            mCalmNeeded = std::min(mCalmNeeded * 2, MOST_CALM_NEEDED);
            mHasJustRisen = false;
            mScale = std::max(mScale - STEP, LOWEST_RESOLUTION); // Back to what worked
            return;
        }
        if (mScale <= LOWEST_RESOLUTION)
        {
            return;
        }
        mScaleBefore = mScale;
        mLatenessBefore = lateness;
        const float wanted = std::min(mScale / std::sqrt(lateness), mScale - STEP * 2.0f);
        mScale = std::max(std::floor(wanted / STEP + 0.01f) * STEP, LOWEST_RESOLUTION);
    }
}
