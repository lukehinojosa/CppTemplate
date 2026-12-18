#include "acoustics/Reverb.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"

namespace acoustics
{
    namespace
    {
        // Milliseconds that don't line up with each other, or it would ring
        constexpr std::array<float, 16> LENGTHS = { 19.31f, 22.07f, 24.89f, 27.73f, 30.59f, 33.83f, 37.01f, 40.63f,
                                                    44.27f, 47.89f, 52.01f, 56.23f, 60.89f, 65.71f, 71.03f, 77.17f };
        constexpr std::array<float, 3> SPREADS = { 3.71f, 7.93f, 12.17f };
        constexpr float SPREADING = 0.6f;
        constexpr float LOW_HERTZ = 500.0f; // Where the bands meet
        constexpr float REST_HERTZ = 2000.0f;

        std::size_t toSamples(float milliseconds, int sampleRate)
        {
            CORE_ASSERT(milliseconds > 0.0f);
            return std::max((std::size_t)(milliseconds * 0.001f * (float)sampleRate), (std::size_t)1);
        }

        float getShare(float hertz, int sampleRate)
        {
            CORE_ASSERT(sampleRate > 0);
            return 1.0f - std::exp(-2.0f * std::numbers::pi_v<float> * hertz / (float)sampleRate);
        }

        // Every line feeds every other, and none of the energy is lost
        void mixAll(std::array<float, 16>& values)
        {
            for (std::size_t half = 1; half < values.size(); half *= 2)
            {
                for (std::size_t i = 0; i < values.size(); i++)
                {
                    if ((i & half) == 0)
                    {
                        const float a = values[i];
                        const float b = values[i + half];
                        values[i] = a + b;
                        values[i + half] = a - b;
                    }
                }
            }
            std::transform(values.begin(), values.end(), values.begin(), [](float value) { return value * 0.25f; });
        }
    }

    float Reverb::Tone::run(float value, const Bands& gains, float lowShare, float restShare)
    {
        rest += (value - rest) * restShare;
        low += (rest - low) * lowShare;
        return low * gains[0] + (rest - low) * gains[1] + (value - rest) * gains[2];
    }

    void Reverb::start(int sampleRate)
    {
        if (!CORE_ASSERT(sampleRate > 0))
        {
            return;
        }
        std::size_t used = 0;
        for (std::size_t i = 0; i < LINES; i++)
        {
            mLines[i] = {};
            mLines[i].loop = { used, toSamples(LENGTHS[i], sampleRate), 0 };
            used += mLines[i].loop.size;
        }
        for (std::size_t i = 0; i < SPREADERS; i++)
        {
            mSpreaders[i] = { used, toSamples(SPREADS[i], sampleRate), 0 };
            used += mSpreaders[i].size;
        }
        mRoom.assign(used, 0.0f);
        mEntry = {};
        mSides[0].fill(1.0f);
        mSides[1].fill(1.0f);
        mGains = { makeGains(0), makeGains(1) };
        mLowShare = getShare(LOW_HERTZ, sampleRate);
        mRestShare = getShare(REST_HERTZ, sampleRate);
        mSampleRate = sampleRate;
        setSeconds({ 0.3f, 0.3f, 0.3f });
        CORE_ASSERT(used > LINES);
    }

    void Reverb::setSeconds(const Bands& seconds)
    {
        if (!CORE_ASSERT(isStarted()))
        {
            return;
        }
        for (std::size_t band = 0; band < BANDS; band++)
        {
            CORE_ASSERT(seconds[band] > 0.0f);
            float kept = 0.0f;
            for (Line& line : mLines)
            {
                const float rounds = (float)mSampleRate * std::max(seconds[band], 0.05f) / (float)line.loop.size;
                line.gains[band] = std::min(std::pow(10.0f, -3.0f / rounds), 0.9995f);
                kept += line.gains[band] * line.gains[band] / (float)LINES;
            }
            mEntryGains[band] = std::sqrt((1.0f - kept) / std::max(kept, 1e-3f)); // So as much comes out as went in
        }
    }

    // Two lines come from each way, and the ears hear them set against each other or they'd sound like one spot
    Reverb::Gains Reverb::makeGains(std::size_t ear) const
    {
        static_assert(LINES == WAYS * 2);
        CORE_ASSERT(ear < mSides.size());
        Gains gains{};
        for (std::size_t i = 0; i < LINES; i++)
        {
            const bool isTurned = ((i & 1) != 0) != (ear == 1 && i >= WAYS);
            gains[i] = isTurned ? -mSides[ear][i % WAYS] : mSides[ear][i % WAYS];
            CORE_ASSERT(std::isfinite(gains[i]));
        }
        return gains;
    }

    float Reverb::spread(float value)
    {
        for (Loop& loop : mSpreaders)
        {
            float& kept = mRoom[loop.getPlace()];
            const float out = kept - SPREADING * value;
            kept = value + SPREADING * out;
            value = out;
            loop.step();
        }
        return value;
    }

    void Reverb::mix(const float* pIn, float* pOut, unsigned int frames)
    {
        if (!CORE_ASSERT(isStarted()) || !CORE_ASSERT(pIn != nullptr && pOut != nullptr))
        {
            return;
        }
        std::array<float, LINES> values{};
        const std::array<Gains, 2> wanted = { makeGains(0), makeGains(1) };
        std::array<Gains, 2> steps{};
        for (std::size_t i = 0; i < LINES && frames > 0; i++)
        {
            steps[0][i] = (wanted[0][i] - mGains[0][i]) / (float)frames;
            steps[1][i] = (wanted[1][i] - mGains[1][i]) / (float)frames;
        }
        for (unsigned int f = 0; f < frames; f++)
        {
            const float in = spread(mEntry.run(pIn[f], mEntryGains, mLowShare, mRestShare)) * 0.25f;
            float left = 0.0f;
            float right = 0.0f;
            for (std::size_t i = 0; i < LINES; i++)
            {
                values[i] = mRoom[mLines[i].loop.getPlace()];
                mGains[0][i] += steps[0][i];
                mGains[1][i] += steps[1][i];
                left += values[i] * mGains[0][i];
                right += values[i] * mGains[1][i];
            }
            mixAll(values);
            for (std::size_t i = 0; i < LINES; i++)
            {
                Line& line = mLines[i];
                // A tiny bit more than nothing, as numbers that fade to almost none are slow on some chips
                const float fed = values[i] + ((i & 4) != 0 ? -in : in);
                mRoom[line.loop.getPlace()] = line.tone.run(fed, line.gains, mLowShare, mRestShare) + 1e-18f;
                line.loop.step();
            }
            pOut[(std::size_t)f * 2] += left;
            pOut[(std::size_t)f * 2 + 1] += right;
        }
        mGains = wanted;
    }
}
