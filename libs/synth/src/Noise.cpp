#include <algorithm>
#include <cmath>
#include <complex>
#include <cstddef>
#include <numbers>
#include <vector>

#include "core/Assert.h"
#include "synth/Change.h"

// Taking hiss and hum out of a recording, by how loud each pitch is while nothing else is heard
namespace synth
{
    namespace
    {
        constexpr std::size_t WIDE = 2048; // Samples that are looked at together
        constexpr std::size_t STEP = WIDE / 4;

        using Pitches = std::vector<std::complex<float>>;

        enum class Way
        {
            TO_PITCHES,
            BACK
        };

        void transform(Pitches& values, Way way)
        {
            const std::size_t count = values.size();
            CORE_ASSERT(count > 1 && (count & (count - 1)) == 0);
            for (std::size_t i = 1, j = 0; i < count; i++)
            {
                std::size_t bit = count >> 1;
                for (; (j & bit) != 0; bit >>= 1)
                {
                    j ^= bit;
                }
                j ^= bit;
                i < j ? std::swap(values[i], values[j]) : void();
            }
            for (std::size_t length = 2; length <= count; length <<= 1)
            {
                const float angle = 2.0f * std::numbers::pi_v<float> / (float)length * (way == Way::BACK ? 1.0f : -1.0f);
                for (std::size_t k = 0; k < length / 2; k++)
                {
                    const std::complex<float> turn = std::polar(1.0f, angle * (float)k);
                    for (std::size_t i = k; i < count; i += length)
                    {
                        const std::complex<float> odd = values[i + length / 2] * turn;
                        values[i + length / 2] = values[i] - odd;
                        values[i] += odd;
                    }
                }
            }
            const float times = way == Way::BACK ? 1.0f / (float)count : 1.0f;
            std::for_each(values.begin(), values.end(), [times](std::complex<float>& value) { value *= times; });
            CORE_ASSERT(std::isfinite(values.front().real()));
        }

        float getShape(std::size_t i)
        {
            return 0.5f - 0.5f * std::cos(2.0f * std::numbers::pi_v<float> * (float)i / (float)WIDE);
        }

        void look(const std::vector<float>& samples, std::size_t from, Pitches& values)
        {
            CORE_ASSERT(from + WIDE <= samples.size());
            CORE_ASSERT(values.size() == WIDE);
            for (std::size_t i = 0; i < WIDE; i++)
            {
                values[i] = samples[from + i] * getShape(i);
            }
            transform(values, Way::TO_PITCHES);
        }

        // How loud each pitch is in the quietest tenth
        std::vector<float> learn(const std::vector<float>& samples)
        {
            constexpr float SILENCE = 1e-9f; // Nothing at all, as where there's no recording
            constexpr std::size_t MOST = 200;
            std::vector<std::pair<float, std::size_t>> quiet;
            for (std::size_t from = 0; from + WIDE <= samples.size(); from += STEP)
            {
                float power = 0.0f;
                std::for_each(samples.begin() + (std::ptrdiff_t)from, samples.begin() + (std::ptrdiff_t)(from + WIDE), [&power](float sample) { power += sample * sample; });
                if (power / (float)WIDE > SILENCE)
                {
                    quiet.emplace_back(power, from);
                }
            }
            std::sort(quiet.begin(), quiet.end());
            quiet.resize(std::min(quiet.size(), std::clamp<std::size_t>(quiet.size() / 10, 1, MOST)));
            std::vector<float> loudness(WIDE, 0.0f);
            Pitches values(WIDE);
            for (const std::pair<float, std::size_t>& each : quiet)
            {
                look(samples, each.second, values);
                std::transform(loudness.begin(), loudness.end(), values.begin(), loudness.begin(), [&quiet](float sum, const std::complex<float>& value) { return sum + std::abs(value) / (float)quiet.size(); });
            }
            CORE_ASSERT(quiet.size() <= MOST);
            CORE_ASSERT(std::isfinite(loudness.front()));
            return loudness;
        }

        // How much of each pitch stays. It's let go of slowly, so that what's left doesn't twinkle.
        void weigh(const Pitches& values, const std::vector<float>& noise, float amount, std::vector<float>& kept)
        {
            constexpr float OVER = 2.6f; // Noise is louder than usual now and then
            CORE_ASSERT(values.size() == noise.size());
            CORE_ASSERT(values.size() == kept.size());
            const float least = 1.0f - 0.985f * amount;
            for (std::size_t i = 0; i < values.size(); i++)
            {
                const float loud = std::abs(values[i]);
                const float over = loud > 0.0f ? 1.0f - noise[i] * OVER * amount / loud : 0.0f;
                kept[i] = std::max({ std::min(over * 1.6f, 1.0f), least, kept[i] * 0.75f });
            }
        }

        std::vector<float> clean(const std::vector<float>& samples, float amount)
        {
            std::vector<float> padded(samples.size() + WIDE * 2, 0.0f);
            std::copy(samples.begin(), samples.end(), padded.begin() + (std::ptrdiff_t)WIDE);
            const std::vector<float> noise = learn(samples.size() >= WIDE ? samples : padded);
            std::vector<float> out(padded.size(), 0.0f);
            std::vector<float> kept(WIDE, 1.0f);
            Pitches values(WIDE);
            constexpr float SHARED = 1.0f / 1.5f; // As each sample is in four of them
            for (std::size_t from = 0; from + WIDE <= padded.size(); from += STEP)
            {
                look(padded, from, values);
                weigh(values, noise, amount, kept);
                std::transform(values.begin(), values.end(), kept.begin(), values.begin(), [](const std::complex<float>& value, float level) { return value * level; });
                transform(values, Way::BACK);
                for (std::size_t i = 0; i < WIDE; i++)
                {
                    out[from + i] += values[i].real() * getShape(i) * SHARED;
                }
            }
            CORE_ASSERT(out.size() > samples.size());
            return { out.begin() + (std::ptrdiff_t)WIDE, out.begin() + (std::ptrdiff_t)(WIDE + samples.size()) };
        }
    }

    Sides removeNoise(const Sides& sides, float amount)
    {
        Sides out;
        out.reserve(sides.size());
        CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
        std::for_each(sides.begin(), sides.end(), [&out, amount](const std::vector<float>& side) { out.push_back(side.empty() || amount <= 0.0f ? side : clean(side, amount)); });
        CORE_ASSERT(out.size() == sides.size());
        return out;
    }
}
