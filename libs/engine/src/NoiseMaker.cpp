#include "engine/NoiseMaker.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float OCTAVE_WIDTH = 0.7071f;
        constexpr float SETTLE = 0.05f; // Seconds that changes are spread over

        // How much louder a filter has to be made for its noise to come out as loud as asked
        float findGain(float hertz, float width, float sampleRate)
        {
            constexpr float NOISE = 1.0f / 3.0f; // The average square of even noise
            CORE_ASSERT(hertz > 0.0f && width > 0.0f);
            const float share = std::min(std::numbers::pi_v<float> * hertz * width / sampleRate, 1.0f);
            return 1.0f / std::sqrt(NOISE * share);
        }
    }

    void NoiseMaker::Filter::tune(float hertz, float width, float sampleRate)
    {
        CORE_ASSERT(sampleRate > 0.0f);
        tuning = std::tan(std::numbers::pi_v<float> * std::clamp(hertz, 5.0f, sampleRate * 0.45f) / sampleRate);
        damping = width;
        CORE_ASSERT(std::isfinite(tuning) && damping > 0.0f);
    }

    float NoiseMaker::Filter::pass(float in)
    {
        const float middle = (first + tuning * (in - second)) / (1.0f + tuning * (tuning + damping));
        const float low = second + tuning * middle;
        first = 2.0f * middle - first;
        second = 2.0f * low - second;
        return middle * damping;
    }

    void NoiseMaker::Filter::settle()
    {
        constexpr float TINY = 1e-15f; // Numbers that fade to almost none are slow on some chips
        first = std::abs(first) < TINY ? 0.0f : first;
        second = std::abs(second) < TINY ? 0.0f : second;
        CORE_ASSERT(std::isfinite(first) && std::isfinite(second));
    }

    void NoiseMaker::set(const NoiseShape& shape)
    {
        CORE_ASSERT(shape.unevenness >= 0.0f && shape.unevenness <= 1.0f);
        for (std::size_t i = 0; i < OCTAVES; i++)
        {
            mOctaves[i].loudness.store(std::sqrt(std::max(shape.octaves[i], 0.0f)), std::memory_order_relaxed);
        }
        for (std::size_t i = 0; i < mTones.size(); i++)
        {
            mTones[i].hertz.store(shape.tones[i].hertz, std::memory_order_relaxed);
            mTones[i].loudness.store(shape.tones[i].pascals, std::memory_order_relaxed);
            mTones[i].width.store(shape.tones[i].width, std::memory_order_relaxed);
        }
        mUnevenness.store(shape.unevenness, std::memory_order_relaxed);
    }

    float NoiseMaker::makeNoise()
    {
        mRandom = mRandom * 1664525u + 1013904223u;
        return (float)(mRandom >> 8u) / 8388608.0f - 1.0f;
    }

    void NoiseMaker::start(int sampleRate)
    {
        CORE_ASSERT(sampleRate > 0);
        mSampleRate = sampleRate;
        for (std::size_t i = 0; i < OCTAVES; i++)
        {
            mOctaves[i].filter.tune(getOctaveHertz(i), OCTAVE_WIDTH, (float)sampleRate);
        }
        CORE_ASSERT(mOctaves.front().filter.tuning > 0.0f);
    }

    void NoiseMaker::tuneTone(Tone& tone) const
    {
        const float follow = 1.0f - std::exp(-(float)PIECE / ((float)mSampleRate * SETTLE));
        const float wanted = tone.hertz.load(std::memory_order_relaxed);
        CORE_ASSERT(wanted >= 0.0f);
        // A silent one starts where it should be rather than sliding there
        tone.hertzNow = tone.loudnessNow < 1e-7f || tone.hertzNow <= 0.0f ? wanted : tone.hertzNow + (wanted - tone.hertzNow) * follow;
        if (tone.hertzNow > 0.0f)
        {
            tone.filter.tune(tone.hertzNow, std::max(tone.width.load(std::memory_order_relaxed), 0.005f), (float)mSampleRate);
        }
        CORE_ASSERT(std::isfinite(tone.hertzNow));
    }

    void NoiseMaker::fillPiece(float* pOut, unsigned int frames, std::size_t stride)
    {
        const float rate = (float)mSampleRate;
        const float follow = 1.0f - std::exp(-(float)frames / (rate * SETTLE));
        const float unevenness = mUnevenness.load(std::memory_order_relaxed);
        std::array<float, PIECE> noise{};
        std::generate_n(noise.begin(), frames, [this]() { return makeNoise(); });
        CORE_ASSERT(frames > 0 && frames <= PIECE);
        const auto add = [pOut, frames, stride, &noise](Filter& filter, float from, float to)
        {
            const float step = (to - from) / (float)frames;
            for (unsigned int i = 0; i < frames; i++)
            {
                pOut[(std::size_t)i * stride] += filter.pass(noise[i]) * (from + step * (float)(i + 1));
            }
            filter.settle();
        };
        for (std::size_t i = 0; i < OCTAVES; i++)
        {
            Octave& octave = mOctaves[i];
            // Higher ones swell and fade faster, as smaller swirls come and go sooner
            const float often = (1.2f + 0.8f * (float)i) * (float)frames / rate;
            octave.swellTo = std::abs(makeNoise()) < often ? std::max(1.0f + makeNoise() * unevenness * 1.4f, 0.0f) : octave.swellTo;
            octave.swell += (octave.swellTo - octave.swell) * std::min(often * 4.0f, 1.0f);
            const float gain = findGain(getOctaveHertz(i), OCTAVE_WIDTH, rate);
            const float wanted = octave.loudness.load(std::memory_order_relaxed) * octave.swell * gain;
            const float next = octave.loudnessNow + (wanted - octave.loudnessNow) * follow;
            if (next > 1e-9f || octave.loudnessNow > 1e-9f)
            {
                add(octave.filter, octave.loudnessNow, next);
            }
            octave.loudnessNow = next;
        }
        for (Tone& tone : mTones)
        {
            tuneTone(tone);
            const float gain = tone.hertzNow > 0.0f ? findGain(tone.hertzNow, tone.filter.damping, rate) : 0.0f;
            const float next = tone.loudnessNow + (tone.loudness.load(std::memory_order_relaxed) * gain - tone.loudnessNow) * follow;
            if (next > 1e-9f || tone.loudnessNow > 1e-9f)
            {
                add(tone.filter, tone.loudnessNow, next);
            }
            tone.loudnessNow = next;
        }
    }

    void NoiseMaker::fill(float* pOut, unsigned int frames, int sampleRate, std::size_t stride)
    {
        if (!CORE_ASSERT(pOut != nullptr && stride > 0) || !CORE_ASSERT(sampleRate > 0 && frames < 10000000u))
        {
            return;
        }
        if (mSampleRate != sampleRate)
        {
            start(sampleRate);
        }
        for (unsigned int done = 0; done < frames; done += PIECE)
        {
            const unsigned int count = std::min(PIECE, frames - done);
            float* pPiece = pOut + (std::size_t)done * stride;
            for (unsigned int i = 0; i < count; i++)
            {
                pPiece[(std::size_t)i * stride] = 0.0f;
            }
            fillPiece(pPiece, count, stride);
        }
    }
}
