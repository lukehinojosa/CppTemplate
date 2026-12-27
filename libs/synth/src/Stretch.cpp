#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>

#include "core/Assert.h"
#include "synth/Change.h"

// Changing how long a sound is, and how high
namespace synth
{
    namespace
    {
        constexpr int REACH = 16; // More gives a cleaner result for more work
        constexpr int PLACES = 256; // Between two samples

        using Kernel = std::array<float, (std::size_t)REACH * PLACES + 2>;

        const Kernel& getKernel()
        {
            static const Kernel kernel = []()
            {
                Kernel made{};
                for (std::size_t i = 0; i < made.size(); i++)
                {
                    const double x = (double)i / PLACES;
                    const double wave = i == 0 ? 1.0 : std::sin(std::numbers::pi * x) / (std::numbers::pi * x);
                    made[i] = x < REACH ? (float)(wave * (0.5 + 0.5 * std::cos(std::numbers::pi * x / REACH))) : 0.0f;
                }
                return made;
            }();
            return kernel;
        }

        // How alike two stretches are, however loud they are
        float compare(const std::vector<float>& samples, std::size_t one, std::size_t other, std::size_t count, std::size_t step)
        {
            float both = 0.0f;
            float power = 1e-9f;
            CORE_ASSERT(one + count <= samples.size() && other + count <= samples.size());
            CORE_ASSERT(step > 0);
            for (std::size_t i = 0; i < count; i += step)
            {
                both += samples[one + i] * samples[other + i];
                power += samples[other + i] * samples[other + i];
            }
            return both / std::sqrt(power);
        }

        // Near a place, the one that carries on best from another
        std::size_t findAlike(const std::vector<float>& samples, std::size_t from, std::size_t wanted, std::size_t count, std::size_t reach)
        {
            constexpr std::size_t STEP = 4;
            const std::size_t last = samples.size() - count;
            if (from > last || !CORE_ASSERT(count <= samples.size()))
            {
                return std::min(wanted, last);
            }
            std::size_t best = std::min(wanted, last);
            float most = -1e9f;
            const std::size_t low = wanted > reach ? wanted - reach : 0;
            for (std::size_t at = low; at <= std::min(wanted + reach, last); at += STEP)
            {
                const float alike = compare(samples, from, at, count, STEP);
                best = alike > most ? at : best;
                most = std::max(most, alike);
            }
            const std::size_t near = best;
            most = -1e9f;
            for (std::size_t at = near > STEP ? near - STEP : 0; at <= std::min(near + STEP, last); at++)
            {
                const float alike = compare(samples, from, at, count, 1);
                best = alike > most ? at : best;
                most = std::max(most, alike);
            }
            CORE_ASSERT(best <= last);
            return best;
        }
    }

    std::vector<float> respeed(const std::vector<float>& samples, double times)
    {
        if (samples.empty() || !CORE_ASSERT(times > 0.0))
        {
            return samples;
        }
        const Kernel& kernel = getKernel();
        const double narrow = std::min(1.0, 1.0 / times) * (times > 1.0 ? 0.96 : 1.0); // Leaves out what would be too high to play
        std::vector<float> out((std::size_t)std::max(1.0, std::round((double)samples.size() / times)));
        for (std::size_t i = 0; i < out.size(); i++)
        {
            const double place = (double)i * times;
            const std::ptrdiff_t first = std::max<std::ptrdiff_t>((std::ptrdiff_t)std::ceil(place - REACH / narrow), 0);
            const std::ptrdiff_t last = std::min<std::ptrdiff_t>((std::ptrdiff_t)std::floor(place + REACH / narrow), (std::ptrdiff_t)samples.size() - 1);
            float sum = 0.0f;
            for (std::ptrdiff_t at = first; at <= last; at++)
            {
                const float x = (float)(std::abs((double)at - place) * narrow * PLACES);
                const std::size_t index = std::min((std::size_t)x, kernel.size() - 2);
                const float part = x - (float)index;
                sum += samples[(std::size_t)at] * (kernel[index] + (kernel[index + 1] - kernel[index]) * part);
            }
            out[i] = sum * (float)narrow;
        }
        CORE_ASSERT(std::isfinite(out.back()));
        return out;
    }

    Sides stretch(const Sides& sides, int rate, double times)
    {
        const std::size_t count = sides.empty() ? 0 : sides.front().size();
        const std::size_t half = std::min<std::size_t>((std::size_t)rate / 40, count / 4);
        const std::size_t total = (std::size_t)std::max(1.0, std::round((double)count * times));
        if (half < 16 || times == 1.0 || !CORE_ASSERT(times > 0.0))
        {
            Sides same = sides;
            std::for_each(same.begin(), same.end(), [total](std::vector<float>& side) { side.resize(total, 0.0f); });
            return same;
        }
        std::vector<float> all(count, 0.0f); // What both ears hear, so that both are cut in the same places
        for (const std::vector<float>& side : sides)
        {
            std::transform(all.begin(), all.end(), side.begin(), all.begin(), [](float sum, float sample) { return sum + sample; });
        }
        Sides out(sides.size(), std::vector<float>(total + half * 2, 0.0f));
        std::size_t place = 0;
        for (std::size_t each = 0; each * half < total; each++)
        {
            const std::size_t wanted = std::min((std::size_t)((double)(each * half) / times), count - half * 2);
            place = each == 0 ? 0 : findAlike(all, place + half, wanted, half * 2, half / 2);
            for (std::size_t i = 0; i < half * 2; i++)
            {
                const float level = each == 0 && i < half ? 1.0f : 0.5f - 0.5f * std::cos(std::numbers::pi_v<float> * (float)i / (float)half);
                for (std::size_t s = 0; s < sides.size(); s++)
                {
                    out[s][each * half + i] += sides[s][place + i] * level;
                }
            }
        }
        std::for_each(out.begin(), out.end(), [total](std::vector<float>& side) { side.resize(total); });
        CORE_ASSERT(out.front().size() == total);
        return out;
    }
}
