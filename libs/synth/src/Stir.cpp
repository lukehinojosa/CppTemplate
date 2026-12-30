#include "synth/Stir.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>

#include "core/Assert.h"

namespace synth
{
    namespace
    {
        constexpr std::size_t STEP = RATE / 100; // Samples between looks at how loud a band is
        constexpr float LOWEST = 60.0f;
        constexpr float HIGHEST = 14000.0f;
        constexpr float FLOOR = 1e-4f; // Under this share of its usual power a band is as good as silent
        constexpr std::array<std::size_t, STIR_PACES + 1> PACES = { 3, 7, 21, 71, 251 }; // Looks averaged over

        using Line = std::vector<float>;

        float edgeOf(std::size_t band)
        {
            CORE_ASSERT(band <= STIR_BANDS);
            return LOWEST * std::pow(HIGHEST / LOWEST, (float)band / (float)STIR_BANDS);
        }

        Line smooth(const Line& line, std::size_t over)
        {
            CORE_ASSERT(over % 2 == 1);
            CORE_ASSERT(!line.empty());
            const std::ptrdiff_t half = (std::ptrdiff_t)over / 2;
            const std::ptrdiff_t last = (std::ptrdiff_t)line.size() - 1;
            const auto at = [&line, last](std::ptrdiff_t i) { return (double)line[(std::size_t)std::clamp<std::ptrdiff_t>(i, 0, last)]; };
            double sum = 0.0;
            for (std::ptrdiff_t i = -half; i <= half; i++)
            {
                sum += at(i);
            }
            Line made(line.size());
            for (std::ptrdiff_t i = 0; i <= last; i++)
            {
                made[(std::size_t)i] = (float)(sum / (double)over);
                sum += at(i + half + 1) - at(i - half);
            }
            return made;
        }

        // How loud it is at each look, in decibels
        Line levelOf(const Sound& left, const Sound& right)
        {
            CORE_ASSERT(left.samples.size() == right.samples.size());
            Line power(left.samples.size() / STEP + 1, 0.0f);
            for (std::size_t i = 0; i < left.samples.size(); i++)
            {
                power[i / STEP] += left.samples[i] * left.samples[i] + right.samples[i] * right.samples[i];
            }
            const float usual = std::accumulate(power.begin(), power.end(), 0.0f) / (float)power.size();
            CORE_ASSERT(std::isfinite(usual));
            for (float& value : power)
            {
                value = 10.0f * std::log10(value + usual * FLOOR + 1e-14f);
            }
            return power;
        }

        // What moves at each pace, and nothing slower or quicker
        std::array<Line, STIR_PACES> splitPaces(const Line& level)
        {
            CORE_ASSERT(!level.empty());
            std::array<Line, STIR_PACES> paces;
            Line near = smooth(level, PACES[0]);
            for (std::size_t pace = 0; pace < STIR_PACES; pace++)
            {
                const Line far = smooth(level, PACES[pace + 1]);
                paces[pace].resize(level.size());
                for (std::size_t i = 0; i < level.size(); i++)
                {
                    paces[pace][i] = near[i] - far[i];
                }
                near = far;
            }
            return paces;
        }

        float spreadOf(const Line& line)
        {
            CORE_ASSERT(!line.empty());
            const float middle = std::accumulate(line.begin(), line.end(), 0.0f) / (float)line.size();
            const float sum = std::accumulate(line.begin(), line.end(), 0.0f, [middle](float so, float value) { return so + (value - middle) * (value - middle); });
            CORE_ASSERT(std::isfinite(sum));
            return std::sqrt(sum / (float)line.size());
        }

        struct Slice
        {
            Stereo sound;
            std::array<Line, STIR_PACES> paces;
        };

        Slice sliceOf(const Stereo& sound, std::size_t band)
        {
            CORE_ASSERT(sound.left.samples.size() == sound.right.samples.size());
            Slice slice;
            slice.sound = sound;
            // Twice, so a loud neighbour isn't heard in it
            slice.sound.left.band(edgeOf(band), edgeOf(band + 1)).band(edgeOf(band), edgeOf(band + 1));
            slice.sound.right.band(edgeOf(band), edgeOf(band + 1)).band(edgeOf(band), edgeOf(band + 1));
            slice.paces = splitPaces(levelOf(slice.sound.left, slice.sound.right));
            return slice;
        }
    }

    Stir stirOf(const Stereo& sound)
    {
        Stir stir = {};
        if (!CORE_ASSERT(sound.left.samples.size() == sound.right.samples.size()) || !CORE_ASSERT(!sound.left.samples.empty()))
        {
            return stir;
        }
        for (std::size_t band = 0; band < STIR_BANDS; band++)
        {
            const Slice slice = sliceOf(sound, band);
            for (std::size_t pace = 0; pace < STIR_PACES; pace++)
            {
                stir[pace][band] = spreadOf(slice.paces[pace]);
            }
        }
        return stir;
    }

    Stereo& stirLike(Stereo& sound, const Stir& wanted, float most)
    {
        if (!CORE_ASSERT(sound.left.samples.size() == sound.right.samples.size()) || !CORE_ASSERT(most >= 1.0f))
        {
            return sound;
        }
        Stereo made = sound;
        for (std::size_t band = 0; band < STIR_BANDS; band++)
        {
            const Slice slice = sliceOf(sound, band);
            Line change(slice.paces[0].size(), 0.0f);
            for (std::size_t pace = 0; pace < STIR_PACES; pace++)
            {
                const float times = std::clamp(wanted[pace][band] / std::max(spreadOf(slice.paces[pace]), 0.05f), 1.0f / most, most) - 1.0f;
                for (std::size_t i = 0; i < change.size(); i++)
                {
                    change[i] += times * slice.paces[pace][i];
                }
            }
            std::transform(change.begin(), change.end(), change.begin(), [](float decibels) { return std::pow(10.0f, std::clamp(decibels, -40.0f, 12.0f) / 20.0f); });
            for (std::size_t i = 0; i < made.left.samples.size(); i++)
            {
                const float place = std::max((float)i / (float)STEP - 0.5f, 0.0f);
                const std::size_t before = std::min((std::size_t)place, change.size() - 1);
                const std::size_t after = std::min(before + 1, change.size() - 1);
                // The band as it was is already in there
                const float level = std::lerp(change[before], change[after], place - (float)before) - 1.0f;
                made.left.samples[i] += slice.sound.left.samples[i] * level;
                made.right.samples[i] += slice.sound.right.samples[i] * level;
            }
        }
        sound = made;
        return sound;
    }
}
