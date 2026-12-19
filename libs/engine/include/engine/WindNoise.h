#pragma once

#include <atomic>
#include <cstdint>

#include "LiveSound.h"
#include "Math.h"

namespace engine
{
    // The sound of wind in the ears, made up as it plays: a low rumble that turns into a rush as it picks up. Give it the
    // wind each frame where the listener is, such as Wind::getAt().
    class WindNoise
    {
    public:
        // False when there's no sound, and then the rest does nothing
        [[nodiscard]] bool start();
        // Before the audio device closes, such as in onShutdown()
        void stop();

        // The way the listener's right ear points decides which side hears more of it
        void update(Vector3 wind, Vector3 right, float volume);

        // Fills in stereo samples, as start() has it done. Public for tests.
        void fill(float* pOut, unsigned int frames);

    private:
        // One ear's
        struct Ear
        {
            float rumble = 0.0f;
            float smoother = 0.0f;
            float rush = 0.0f;
            float slower = 0.0f;
            float loudness = 0.0f;
        };

        float makeNoise();

        LiveSound mSound;
        std::atomic<float> mSpeed{ 0.0f };
        std::atomic<float> mSide{ 0.0f }; // From -1 for the left to 1
        std::atomic<float> mVolume{ 0.0f };
        Ear mLeft; // These are the audio thread's
        Ear mRight;
        float mSmoothSpeed = 0.0f;
        std::uint32_t mRandom = 12345;
    };
}
