#include "engine/WindNoise.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float SAMPLE_RATE = 44100.0f;
        constexpr float GALE = 20.0f; // Metres a second, where it's at its loudest
        constexpr float SETTLE = 1.0f / (0.25f * SAMPLE_RATE); // Changes take about a quarter of a second

        // How much a filter follows each sample, for a note that's as high as this
        float follow(float hertz)
        {
            CORE_ASSERT(hertz > 0.0f);
            return 1.0f - std::exp(-6.2831853f * hertz / SAMPLE_RATE);
        }
    }

    bool WindNoise::start()
    {
        CORE_ASSERT(!mSound.isPlaying());
        constexpr int FRAMES = 2048;
        constexpr int BOTH_EARS = 2;
        return mSound.start([this](float* pOut, unsigned int frames) { fill(pOut, frames); }, (int)SAMPLE_RATE, FRAMES, BOTH_EARS);
    }

    void WindNoise::stop()
    {
        mSound.stop();
        CORE_ASSERT(!mSound.isPlaying());
    }

    void WindNoise::update(Vector3 wind, Vector3 right, float volume)
    {
        CORE_ASSERT(volume >= 0.0f);
        const float speed = length(wind);
        CORE_ASSERT(std::isfinite(speed));
        mSpeed = speed;
        // Loudest in the ear it blows into
        mSide = speed > 0.01f && length(right) > 0.0f ? -dot(wind, normalize(right)) / speed : 0.0f;
        mVolume = volume;
    }

    float WindNoise::makeNoise()
    {
        mRandom = mRandom * 1664525u + 1013904223u;
        return (float)(mRandom >> 8u) / 8388608.0f - 1.0f;
    }

    void WindNoise::fill(float* pOut, unsigned int frames)
    {
        if (!CORE_ASSERT(pOut != nullptr) || !CORE_ASSERT(frames < 1000000u))
        {
            return;
        }
        const float wanted = std::min(mSpeed.load(), GALE * 1.5f);
        const float side = mSide.load();
        const float volume = mVolume.load();
        const float strength = std::clamp(mSmoothSpeed / GALE, 0.0f, 1.5f);
        const float low = follow(70.0f + 160.0f * strength);
        const float high = follow(250.0f + 1500.0f * strength);
        const float floor = follow(120.0f + 350.0f * strength);
        for (unsigned int i = 0; i < frames; i++)
        {
            mSmoothSpeed += (wanted - mSmoothSpeed) * SETTLE;
            for (Ear* pEar : { &mLeft, &mRight })
            {
                const float ear = pEar == &mRight ? side : -side;
                pEar->loudness += (volume * std::pow(strength, 1.6f) * (1.0f + 0.45f * ear) - pEar->loudness) * SETTLE * 4.0f;
                pEar->rumble += (makeNoise() - pEar->rumble) * low;
                pEar->smoother += (pEar->rumble - pEar->smoother) * low;
                pEar->rush += (makeNoise() - pEar->rush) * high;
                pEar->slower += (pEar->rush - pEar->slower) * floor;
                const float sample = (pEar->smoother * 5.0f + (pEar->rush - pEar->slower) * 0.9f) * pEar->loudness;
                pOut[i * 2 + (pEar == &mRight ? 1 : 0)] = std::clamp(sample, -1.0f, 1.0f);
            }
        }
    }
}
