#include "engine/Quality.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "Platform.h"
#include "core/Assert.h"
#include "core/Platform.h"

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
        constexpr int LATE_CHECKS_TO_DROP = 2; // So one hitch doesn't count

        // With noteGpuTime()
        constexpr float ROOMY = 0.9f; // The share of a frame to fill
        constexpr float FULL = 0.95f;
        constexpr float WORTH_PASSING = 0.15f; // Less past the highest can hardly be seen, for nearly the same cost
        constexpr int READINGS_TO_IGNORE = 2;
        constexpr int ROOMY_NEEDED = 2;
        constexpr int MOST_ROOMY_NEEDED = 64;
        constexpr int LATE_CHECKS_TO_GIVE_UP = 6; // Without waiting for a reading, when it was a change that was too much
        constexpr float EASIER = 0.02f; // How much the load has to fall to be worth trying again sooner
        constexpr int READINGS_TO_COMPARE = 4; // As one alone can be well off
        constexpr int MOST_CHECKS_BETWEEN = 60; // After which the readings have stopped

        // With noteLead(), in seconds
        constexpr double QUEUEING = 0.004;
        constexpr double QUEUED = 0.01; // As much as fits
        constexpr double STILL_GROWING = 0.001;
        constexpr int FRAMES_TO_BE_SURE = 4;
        constexpr double USUAL_RISES = 0.0001; // Each frame, as the headset may settle on another
        constexpr int LEADS_TO_IGNORE = 15; // While what queued up clears
        constexpr float SAFE = 0.9f; // The share of a frame to fill when going up, as the next view may need more
        constexpr float SHARE_BY_PIXELS = 0.6f; // About how much of the card's work goes up with the resolution
        constexpr float QUEUEING_STEP = STEP * 2.0f;

        constexpr std::array<QualityLevel, 3> LEVELS = { QualityLevel::LOW, QualityLevel::MEDIUM, QualityLevel::HIGH };

        constexpr std::array<const char*, 5> UPSCALERS = { "none", "automatic", "dlss", "xess", "fsr" };

        Quality makeForComputer(QualityLevel level)
        {
            switch (level)
            {
            case QualityLevel::LOW:
                return { QualityLevel::LOW, 0.7f, true, 2, Foveation::LOW, true, 1024, 2, 0, 0, 8, 256, false, false, true, 300.0f, CloudDetail::FLAT, MistDetail::NONE, WaterDetail::PLAIN };
            case QualityLevel::MEDIUM:
                return { QualityLevel::MEDIUM, 0.85f, true, 4, Foveation::LOW, true, 1024, 3, 1024, 2048, 16, 512, true, true, false, 1000.0f, CloudDetail::KEPT, MistDetail::FULL, WaterDetail::HALF };
            case QualityLevel::HIGH:
                break;
            }
            return {};
        }
    }

    Quality makeQuality(QualityLevel level)
    {
        Quality quality = makeForComputer(level);
        if (platform::isTouchPrimary())
        {
            quality.hasPlainLight = true;
            quality.shadowCascades = 1;
            quality.shadowPages = 0;
            quality.lightShadowMapSize = 0;
            quality.lightsAtOnce = 8;
            quality.reflectionSize = std::min(quality.reflectionSize, 256);
            quality.hasNooks = false;
            quality.clouds = CloudDetail::FLAT;
            quality.mist = MistDetail::NONE;
            quality.water = WaterDetail::PLAIN;
            quality.softShadows = false;
        }
        quality.softShadows = quality.softShadows && level == QualityLevel::HIGH;
        constexpr std::array<float, 3> GRASS = { 0.35f, 0.6f, 1.0f };
        quality.grass = GRASS[(std::size_t)level];
        quality.grassTufts = !platform::isTouchPrimary(); // Cutting them out costs headsets more than it saves
        quality.raiseSteps = platform::isTouchPrimary() ? 10 : (level == QualityLevel::LOW ? 16 : 48);
        quality.raiseReach = platform::isTouchPrimary() ? 10.0f : (level == QualityLevel::LOW ? 12.0f : 24.0f);
        quality.uprightReach = platform::isTouchPrimary() ? 0.0f : (level == QualityLevel::LOW ? 8.0f : 14.0f);
        quality.uprightCover = platform::isTouchPrimary() ? 0.0f : 4.0f;
        constexpr std::array<int, 3> PICTURES = { 2048, 4096, 8192 };
        // Pages have less memory to keep the largest in
        quality.raisePictures = std::min(PICTURES[(std::size_t)level], core::IS_WEB ? 4096 : 8192);
        quality.raiseSize = platform::isTouchPrimary() ? 2.0f : 1.0f;
        CORE_ASSERT(quality.level == level);
        CORE_ASSERT(quality.lightsAtOnce > 0);
        return quality;
    }

    RayParts Quality::getRays() const
    {
        RayParts chosen = rays;
        if (chosen.bounces == Bounces::AUTOMATIC && level != QualityLevel::HIGH)
        {
            chosen.bounces = Bounces::NONE;
        }
        return chosen;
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

    Foveation findFoveation(const std::string& name, Foveation fallback)
    {
        constexpr std::array<const char*, 4> NAMES = { "none", "low", "medium", "high" };
        for (std::size_t i = 0; i < NAMES.size(); i++)
        {
            if (name == NAMES[i])
            {
                return (Foveation)i;
            }
        }
        return fallback;
    }

    const char* getName(Upscaler upscaler)
    {
        CORE_ASSERT((std::size_t)upscaler < UPSCALERS.size());
        return UPSCALERS[(std::size_t)upscaler];
    }

    Upscaler findUpscaler(const std::string& name, Upscaler fallback)
    {
        const auto it = std::find_if(UPSCALERS.begin(), UPSCALERS.end(), [&name](const char* pName) { return name == pName; });
        return it != UPSCALERS.end() ? (Upscaler)(it - UPSCALERS.begin()) : fallback;
    }

    void ResolutionScaler::reset(float highest, int framesToSettle, float sharpest)
    {
        CORE_ASSERT(highest >= LOWEST_RESOLUTION);
        CORE_ASSERT(highest <= 1.0f);
        *this = {};
        mHighest = std::clamp(highest, LOWEST_RESOLUTION, 1.0f);
        mScale = mHighest;
        mSharpest = std::max(mHighest, sharpest);
        mReadingsToIgnore = READINGS_TO_IGNORE;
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
        CORE_ASSERT(mScale >= LOWEST_RESOLUTION && mScale <= mSharpest);
        mLateChecks = lateness > LATE_BY_CLOCK ? mLateChecks + 1 : 0;
        if (mChecksSinceReading >= 0 && mChecksSinceReading < MOST_CHECKS_BETWEEN)
        {
            mChecksSinceReading++;
            decideWithReadings();
            return;
        }
        if (mScale > mHighest)
        {
            if (mLateChecks >= LATE_CHECKS_TO_DROP)
            {
                setFromReading(mHighest);
            }
            return;
        }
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
        if (mLateChecks > 0)
        {
            if (mLateChecks >= LATE_CHECKS_TO_DROP)
            {
                tryLower(lateness);
            }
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

    void ResolutionScaler::decideWithReadings()
    {
        CORE_ASSERT(mLateChecks >= 0);
        CORE_ASSERT(mLoad >= 0.0f);
        mScaleBefore = 0.0f;
        // Frames that are late while the card has time left are late for another reason
        const bool isTooMuch = mHasJustRisen && mLateChecks >= LATE_CHECKS_TO_GIVE_UP;
        if (mScale <= LOWEST_RESOLUTION || (!isTooMuch && (mLateChecks < LATE_CHECKS_TO_DROP || mLoad <= FULL)))
        {
            return;
        }
        mRoomyNeeded = std::min(mRoomyNeeded * 2, MOST_ROOMY_NEEDED);
        if (mScale > mHighest)
        {
            setFromReading(mHighest);
            return;
        }
        const float fitting = mLoad > FULL ? mScale * std::sqrt(ROOMY / mLoad) : mScale;
        setFromReading(std::floor(std::min(fitting, mScale - STEP * 2.0f) / STEP + 0.01f) * STEP);
        mReadingsSinceLowered = 0;
    }

    void ResolutionScaler::noteGpuTime(double gpuSeconds, double budgetSeconds)
    {
        if (!CORE_ASSERT(gpuSeconds > 0.0) || !CORE_ASSERT(budgetSeconds > 0.0))
        {
            return;
        }
        mChecksSinceReading = 0;
        if (mReadingsToIgnore > 0)
        {
            mReadingsToIgnore--;
            return;
        }
        const float load = (float)(gpuSeconds / budgetSeconds);
        mLoad = load;
        mHasJustRisen = false;
        // At least this much fits, and often more, as some of the card's work stays the same at any resolution
        const float fitting = std::floor(mScale * std::sqrt(ROOMY / load) / STEP + 0.01f) * STEP;
        if (mScale < mHighest)
        {
            if (mHasLead && load > FULL)
            {
                lowerEarly(fitting);
                return;
            }
            if (mHasLead)
            {
                riseCarefully();
                return;
            }
            riseTowardsHighest(fitting);
            return;
        }
        const float wanted = fitting < mHighest + WORTH_PASSING ? mHighest : fitting;
        if (load > FULL)
        {
            mRoomyReadings = 0;
            if (mHasLead)
            {
                lowerEarly(fitting);
            }
            else if (mScale > mHighest)
            {
                setFromReading(wanted);
            }
            return;
        }
        const bool isRoomy = mScale < mSharpest && wanted > mScale + STEP * 0.5f;
        mRoomyReadings = isRoomy ? mRoomyReadings + 1 : 0;
        if (mRoomyReadings >= mRoomyNeeded)
        {
            setFromReading(wanted);
        }
    }

    void ResolutionScaler::startFrom(float scale)
    {
        CORE_ASSERT(scale > 0.0f);
        CORE_ASSERT(mHighest <= mSharpest);
        mScale = std::clamp(scale, LOWEST_RESOLUTION, mHighest);
    }

    void ResolutionScaler::noteLead(double seconds)
    {
        if (!CORE_ASSERT(std::isfinite(seconds)))
        {
            return;
        }
        if (!mHasLead || mToIgnore > 0)
        {
            mHasLead = true;
            mUsualLead = seconds;
            return;
        }
        mUsualLead = std::min(mUsualLead + USUAL_RISES, seconds);
        if (mLeadsToIgnore > 0)
        {
            mLeadsToIgnore--;
            return;
        }
        const double over = seconds - mUsualLead;
        if (over <= QUEUEING)
        {
            mOver = 0;
            return;
        }
        mLeadWhenOver = mOver == 0 ? seconds : mLeadWhenOver;
        mOver++;
        if (mOver < FRAMES_TO_BE_SURE)
        {
            return;
        }
        mOver = 0;
        if (over > QUEUED || seconds > mLeadWhenOver + STILL_GROWING)
        {
            lowerEarly(mScale - QUEUEING_STEP);
            mLeadsToIgnore = LEADS_TO_IGNORE;
        }
        CORE_ASSERT(mUsualLead <= seconds);
    }

    void ResolutionScaler::lowerEarly(float scale)
    {
        CORE_ASSERT(mHasLead);
        CORE_ASSERT(mScale <= mSharpest);
        mRoomyNeeded = std::min(mRoomyNeeded * 2, MOST_ROOMY_NEEDED);
        setFromReading(std::min(scale, mScale - STEP));
        mReadingsSinceLowered = 0;
    }

    void ResolutionScaler::riseTowardsHighest(float fitting)
    {
        CORE_ASSERT(fitting > 0.0f);
        CORE_ASSERT(mScale < mHighest);
        mRoomyReadings = mLoad < ROOMY ? mRoomyReadings + 1 : 0;
        if (mReadingsSinceLowered < READINGS_TO_COMPARE)
        {
            mLoadWhenLowered = mReadingsSinceLowered == 0 ? mLoad : std::min(mLoad, mLoadWhenLowered);
            mReadingsSinceLowered++;
        }
        else if (mLoad < mLoadWhenLowered - EASIER)
        {
            mRoomyNeeded = ROOMY_NEEDED; // There's less to draw than when it was too much
        }
        float wanted = mScale;
        if (mRoomyReadings >= mRoomyNeeded)
        {
            wanted = std::max(fitting, mScale + STEP * 2.0f);
        }
        else if (mRoomyReadings >= ROOMY_NEEDED)
        {
            wanted = fitting;
        }
        if (wanted > mScale + STEP * 0.5f)
        {
            setFromReading(std::min(wanted, mHighest));
            mHasJustRisen = true;
        }
    }

    void ResolutionScaler::riseCarefully()
    {
        CORE_ASSERT(mHasLead);
        CORE_ASSERT(mScale < mHighest);
        // Trying more than fits would miss frames each time, so it only goes as far as what's known says it can
        const float pixels = (SAFE / mLoad - 1.0f + SHARE_BY_PIXELS) / SHARE_BY_PIXELS;
        const float safe = pixels > 0.0f ? std::floor(mScale * std::sqrt(pixels) / STEP + 0.01f) * STEP : 0.0f;
        const bool isRoomy = safe > mScale + STEP * 0.5f;
        mRoomyReadings = isRoomy ? mRoomyReadings + 1 : 0;
        if (mRoomyReadings >= ROOMY_NEEDED)
        {
            setFromReading(std::min(safe, mHighest));
        }
    }

    void ResolutionScaler::setFromReading(float scale)
    {
        CORE_ASSERT(scale > 0.0f);
        CORE_ASSERT(mHighest <= mSharpest);
        mScale = std::clamp(scale, LOWEST_RESOLUTION, mSharpest);
        mScaleBefore = 0.0f;
        mLoad = 0.0f;
        mRoomyReadings = 0;
        mLateChecks = 0;
        mReadingsToIgnore = READINGS_TO_IGNORE;
        mHasJustRisen = false;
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
