#pragma once

#include <atomic>
#include <cstdint>

namespace synth
{
    // The roar of a rocket or jet, made up as it plays: it shakes and rumbles in air, and only hisses in space.
    // Give fill() to engine::LiveSound; set() can be called from the game at the same time.
    class Roar
    {
    public:
        explicit Roar(int sampleRate = 44100);

        // All from 0 to 1. Air is how thick it is around the engine, where 0 is space.
        void set(float loudness, float throttle, float air = 1.0f);

        void fill(float* pOut, unsigned int frames);

    private:
        // How far each filter moves towards its input every sample, worked out once from the sample rate
        struct Steps
        {
            float loudness;
            float air;
            float rumble;
            float roar;
            float flutter;
            float crackle;
            float hiss;
            float breathTop;
            float breathBottom;
            float pop;
        };

        // The steps of fill(): the throttle once each time, and the rest once a sample, the same white noise feeding each
        void followThrottle(float throttle);
        void followLoudness(float goal);
        float nextRoar(float white);
        float nextHiss(float white);
        float nextPuff(float white);

        float mTick; // Seconds a sample lasts
        Steps mSteps{};

        std::atomic<float> mLoudnessGoal{ 0.0f };
        std::atomic<float> mThrottleGoal{ 0.0f };
        std::atomic<float> mAirGoal{ 1.0f };

        // Everything from here on belongs to the audio thread
        float mLoudness = 0.0f;
        float mAir = 1.0f;
        float mLastThrottle = 0.0f;
        std::uint32_t mSeed = 22222;

        float mBrown = 0.0f;
        float mRumble[2] = {};
        float mRoar[2] = {};
        float mFlutter = 0.0f;
        float mCrackle = 0.0f;
        float mPink[3] = {};
        float mLastPink = 0.0f;
        float mHiss[2] = {};

        // After the throttle snaps shut, the sound fades evenly instead of easing
        bool mCutting = false;
        float mCutFrom = 0.0f;
        float mCutAge = 0.0f;

        float mPuffAge = 1000.0f;
        float mPuffStrength = 0.0f;
        float mBreath[2] = {};
        float mBreathFloor = 0.0f;
        float mPop[2] = {};
    };
}
