#include "synth/Roar.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "synth/Sound.h"
#include "core/Assert.h"

namespace synth
{
    namespace
    {
        // How quickly the sound follows the throttle and the air, in seconds
        constexpr float LOUDNESS_EASE = 0.08f;
        constexpr float AIR_EASE = 0.4f;
        constexpr float CUT_FADE = 0.2f;

        // The least change in throttle between fills that counts as snapping it open or shut
        constexpr float SNAP = 0.2f;

        // Filter corners, in hertz
        constexpr float RUMBLE_CORNER = 180.0f;
        constexpr float ROAR_CORNER = 350.0f;
        constexpr float FLUTTER_CORNER = 6.0f;
        constexpr float CRACKLE_CORNER = 18.0f;
        constexpr float HISS_CORNER = 75.0f;
        constexpr float BREATH_TOP = 2500.0f;
        constexpr float BREATH_BOTTOM = 300.0f;
        constexpr float POP_CORNER = 120.0f;

        // The mix. Each number also makes up for how much its filter takes away.
        constexpr float RUMBLE_MIX = 0.48f;
        constexpr float ROAR_MIX = 0.693f;
        constexpr float FLUTTER_DEPTH = 34.4f;
        constexpr float CRACKLE_DEPTH = 14.7f;
        constexpr float HISS_MIX = 18.24f;
        constexpr float BREATH_MIX = 0.78f;
        constexpr float POP_MIX = 8.0f;

        // How the puff of gas unfolds, in seconds
        constexpr float PUFF_RISE = 0.03f;
        constexpr float PUFF_FADE = 0.35f;
        constexpr float POP_FADE = 0.02f;

        // Two filters in a row, for a steeper slope
        float smooth(float (&stages)[2], float in, float step)
        {
            stages[0] += (in - stages[0]) * step;
            stages[1] += (stages[0] - stages[1]) * step;
            return stages[1];
        }
    }

    Roar::Roar(int sampleRate) : mTick(1.0f / (float)sampleRate)
    {
        const auto corner = [this](float hertz) { return 1.0f - std::exp(-2.0f * std::numbers::pi_v<float> * hertz * mTick); };
        const auto ease = [this](float seconds) { return 1.0f - std::exp(-mTick / seconds); };
        mSteps = { ease(LOUDNESS_EASE), ease(AIR_EASE), corner(RUMBLE_CORNER), corner(ROAR_CORNER), corner(FLUTTER_CORNER),
                   corner(CRACKLE_CORNER), corner(HISS_CORNER), corner(BREATH_TOP), corner(BREATH_BOTTOM), corner(POP_CORNER) };
    }

    void Roar::set(float loudness, float throttle, float air)
    {
        mLoudnessGoal.store(std::clamp(loudness, 0.0f, 1.0f), std::memory_order_relaxed);
        mThrottleGoal.store(std::clamp(throttle, 0.0f, 1.0f), std::memory_order_relaxed);
        mAirGoal.store(std::clamp(air, 0.0f, 1.0f), std::memory_order_relaxed);
    }

    void Roar::followThrottle(float throttle)
    {
        const float jump = throttle - mLastThrottle;
        mLastThrottle = throttle;
        if (jump >= SNAP)
        {
            mPuffAge = 0.0f;
            mPuffStrength = jump * jump;
            mCutting = false;
        }
        else if (jump <= -SNAP)
        {
            mCutting = true;
            mCutFrom = mLoudness;
            mCutAge = 0.0f;
        }
        CORE_ASSERT(mPuffStrength >= 0.0f);
        CORE_ASSERT(std::abs(jump) <= 1.0f);
    }

    void Roar::followLoudness(float goal)
    {
        if (mCutting)
        {
            const float left = std::max(0.0f, 1.0f - mCutAge / CUT_FADE);
            mLoudness = goal + (mCutFrom - goal) * left;
            mCutAge += mTick;
            mCutting = left > 0.0f;
        }
        else
        {
            mLoudness += (goal - mLoudness) * mSteps.loudness;
        }
        CORE_ASSERT(goal >= 0.0f && goal <= 1.0f);
        CORE_ASSERT(mLoudness >= 0.0f && mLoudness <= 1.0f);
    }

    float Roar::nextRoar(float white)
    {
        // Deep rumble from noise that wanders, and a rougher roar above it
        mBrown = mBrown * 0.995f + white * 0.05f;
        const float low = RUMBLE_MIX * smooth(mRumble, mBrown, mSteps.rumble) + ROAR_MIX * smooth(mRoar, white, mSteps.roar);
        // Slow surges and quick shudders in its strength, like a flame tearing through the air
        mFlutter += (white - mFlutter) * mSteps.flutter;
        mCrackle += (nextNoise(mSeed) - mCrackle) * mSteps.crackle;
        CORE_ASSERT(std::abs(white) <= 1.0f);
        return low * std::max(0.0f, 1.0f + FLUTTER_DEPTH * mFlutter + CRACKLE_DEPTH * mCrackle);
    }

    float Roar::nextHiss(float white)
    {
        // An even, airy noise with neither much bass nor much treble
        mPink[0] = 0.99765f * mPink[0] + white * 0.0990460f;
        mPink[1] = 0.96300f * mPink[1] + white * 0.2965164f;
        mPink[2] = 0.57000f * mPink[2] + white * 1.0526913f;
        const float pink = mPink[0] + mPink[1] + mPink[2] + white * 0.1848f;
        const float thin = HISS_MIX * smooth(mHiss, pink - mLastPink, mSteps.hiss);
        mLastPink = pink;
        CORE_ASSERT(std::isfinite(pink));
        return thin;
    }

    float Roar::nextPuff(float white)
    {
        // A low burst for the start of the puff, and then the gas
        const float burst = std::exp(-mPuffAge / POP_FADE);
        const float gas = (1.0f - std::exp(-mPuffAge / PUFF_RISE)) * std::exp(-mPuffAge / PUFF_FADE);
        const float breath = smooth(mBreath, white, mSteps.breathTop);
        mBreathFloor += (breath - mBreathFloor) * mSteps.breathBottom;
        const float pop = smooth(mPop, white, mSteps.pop);
        const float puff = mPuffStrength * (1.0f - mAir) * (BREATH_MIX * (breath - mBreathFloor) * gas + POP_MIX * pop * burst);
        mPuffAge += mTick;
        CORE_ASSERT(mPuffAge > 0.0f);
        CORE_ASSERT(std::isfinite(puff));
        return puff;
    }

    void Roar::fill(float* pOut, unsigned int frames)
    {
        if (!CORE_ASSERT(pOut != nullptr) || !CORE_ASSERT(mTick > 0.0f))
        {
            return;
        }
        const float loudnessGoal = mLoudnessGoal.load(std::memory_order_relaxed);
        const float airGoal = mAirGoal.load(std::memory_order_relaxed);
        followThrottle(mThrottleGoal.load(std::memory_order_relaxed));

        for (unsigned int i = 0; i < frames; i++)
        {
            followLoudness(loudnessGoal);
            mAir += (airGoal - mAir) * mSteps.air;
            const float white = nextNoise(mSeed);
            const float thick = nextRoar(white);
            const float thin = nextHiss(white);
            const float puff = nextPuff(white);
            pOut[i] = std::tanh(mLoudness * (mAir * thick + (1.0f - mAir) * thin) + puff);
            CORE_ASSERT(std::isfinite(pOut[i]));
        }
    }
}
