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

    void ResolutionScaler::reset(float highest)
    {
        CORE_ASSERT(highest >= LOWEST_RESOLUTION);
        CORE_ASSERT(highest <= 1.0f);
        *this = {};
        mHighest = std::clamp(highest, LOWEST_RESOLUTION, 1.0f);
        mScale = mHighest;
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
}
