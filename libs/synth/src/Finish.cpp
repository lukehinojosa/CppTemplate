#include "synth/Finish.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <numeric>

#include "Filters.h"
#include "core/Assert.h"

namespace synth
{
    namespace
    {
        struct StyleSettings
        {
            int divide; // How much lower its sample rate is than RATE
            float cutoff;
            float levels; // How finely loudness is stored; 0 leaves it alone
        };

        StyleSettings settingsFor(Style style)
        {
            switch (style)
            {
            case Style::CHIP:
                return { 4, 4200.0f, 127.0f };
            case Style::SAMPLE:
                return { 6, 3400.0f, 0.0f };
            case Style::SYNTH:
                return { 3, 5000.0f, 2047.0f };
            case Style::CLEAN:
                break;
            }
            return { 1, 11000.0f, 0.0f };
        }

        // Down to 4 bits a sample and back, which gives the grain of an old sample chip
        void crush(std::vector<float>& samples)
        {
            if (!CORE_ASSERT(!samples.empty()))
            {
                return;
            }

            constexpr std::array<int, 8> MOVES = { -1, -1, -1, -1, 2, 4, 6, 8 };
            constexpr float SCALE = 28000.0f;
            int guess = 0;
            int index = 0;
            for (float& sample : samples)
            {
                const int step = (int)std::min(32767.0, 7.0 * std::pow(1.1, index));
                CORE_ASSERT(step > 0);
                const int gap = (int)std::lround(sample * SCALE) - guess;
                const int size = std::min(7, std::abs(gap) * 4 / step);
                const int change = step * (2 * size + 1) / 8;
                guess = std::clamp(guess + (gap >= 0 ? change : -change), -32768, 32767);
                index = std::clamp(index + MOVES[(std::size_t)size], 0, 88);
                sample = (float)guess / SCALE;
            }
        }

        void fadeEnd(std::vector<float>& samples, std::size_t length)
        {
            length = std::min(length, samples.size());
            for (std::size_t i = 0; i < length; i++)
            {
                samples[samples.size() - 1 - i] *= (float)i / (float)length;
            }
        }

        // Filters a sound the way the ear hears loudness: less bass, more upper mids
        std::vector<float> weigh(const std::vector<float>& samples, int rate)
        {
            std::vector<float> out = resample(samples, rate, RATE);
            filters::run(out, { 1.53512486, -2.69169619, 1.19839281, -1.69065929, 0.73248077 });
            filters::run(out, { 1.0, -2.0, 1.0, -1.99004745, 0.99007225 });
            return out;
        }

        double power(const std::vector<float>& samples)
        {
            return std::accumulate(samples.begin(), samples.end(), 0.0, [](double sum, float sample) { return sum + (double)sample * sample; });
        }

        float toLoudness(double meanPower)
        {
            return (float)(-0.691 + 10.0 * std::log10(std::max(meanPower, 1e-12)));
        }

        float peakOf(const std::vector<float>& samples)
        {
            float peak = 0.0f;
            for (float sample : samples)
            {
                peak = std::max(peak, std::abs(sample));
            }
            return peak;
        }
    }

    std::vector<float> resample(const std::vector<float>& samples, int from, int to)
    {
        if (!CORE_ASSERT(from > 0) || !CORE_ASSERT(to > 0))
        {
            return {};
        }
        if (from == to)
        {
            return samples;
        }
        constexpr double REACH = 16.0; // More gives a cleaner result for more work
        const int common = std::gcd(from, to);
        const std::size_t up = (std::size_t)(to / common);
        const std::size_t down = (std::size_t)(from / common);
        const double scale = std::min(1.0, (double)to / from) * 0.94;
        const int reach = (int)std::ceil(REACH / scale);

        // Where an output falls between inputs repeats, so the weights for each place are worked out once
        std::vector<std::vector<float>> weights(up);
        for (std::size_t place = 0; place < up; place++)
        {
            const double offset = (double)(place * down % up) / (double)up;
            weights[place].reserve(2 * (std::size_t)reach + 2);
            for (int i = -reach; i <= reach + 1; i++)
            {
                const double x = ((double)i - offset) * scale;
                const double wave = std::abs(x) < 1e-9 ? 1.0 : std::sin(std::numbers::pi * x) / (std::numbers::pi * x);
                const double fade = std::abs(x) < REACH ? 0.5 + 0.5 * std::cos(std::numbers::pi * x / REACH) : 0.0;
                weights[place].push_back((float)(scale * wave * fade));
            }
        }

        std::vector<float> out((samples.size() * up + down / 2) / down);
        CORE_ASSERT(reach > 0);
        for (std::size_t i = 0; i < out.size(); i++)
        {
            const std::vector<float>& kernel = weights[i % up];
            const std::ptrdiff_t first = (std::ptrdiff_t)(i * down / up) - reach;
            float sum = 0.0f;
            for (std::size_t k = 0; k < kernel.size(); k++)
            {
                const std::ptrdiff_t at = first + (std::ptrdiff_t)k;
                if (at >= 0 && at < (std::ptrdiff_t)samples.size())
                {
                    sum += samples[(std::size_t)at] * kernel[k];
                }
            }
            out[i] = sum;
        }
        return out;
    }

    void limit(std::vector<float>& samples)
    {
        constexpr float KNEE = PEAK_LIMIT * 0.7f;
        constexpr float ROOM = PEAK_LIMIT - KNEE;
        for (float& sample : samples)
        {
            const float size = std::abs(sample);
            if (size > KNEE)
            {
                CORE_ASSERT(std::isfinite(size));
                sample = std::copysign(KNEE + ROOM * std::tanh((size - KNEE) / ROOM), sample);
            }
        }
    }

    float loudness(const std::vector<float>& samples, int rate)
    {
        if (!CORE_ASSERT(rate > 0))
        {
            return 0.0f;
        }

        const std::vector<float> weighed = weigh(samples, rate);
        const std::size_t window = RATE / 10;
        double sum = 0.0;
        double most = 0.0;
        for (std::size_t i = 0; i < weighed.size(); i++)
        {
            sum += (double)weighed[i] * weighed[i];
            if (i >= window)
            {
                sum -= (double)weighed[i - window] * weighed[i - window];
            }
            most = std::max(most, sum);
        }
        CORE_ASSERT(std::isfinite(most));
        return toLoudness(most / (double)window);
    }

    float averageLoudness(const std::vector<std::vector<float>>& sides, int rate)
    {
        if (!CORE_ASSERT(rate > 0) || !CORE_ASSERT(!sides.empty()))
        {
            return 0.0f;
        }
        double total = 0.0;
        for (const std::vector<float>& side : sides)
        {
            const std::vector<float> weighed = weigh(side, rate);
            total += power(weighed) / (double)std::max<std::size_t>(weighed.size(), 1);
        }
        return toLoudness(total);
    }

    std::vector<float> finish(Sound sound, Style style, float wantedLoudness, int rate)
    {
        if (!CORE_ASSERT(!sound.samples.empty()) || !CORE_ASSERT(std::isfinite(wantedLoudness)) || !CORE_ASSERT(rate > 0))
        {
            return {};
        }

        std::vector<float>& samples = sound.samples;
        sound.highpass(35.0f);
        sound.gain(0.9f / std::max(peakOf(samples), 1e-9f));
        const std::size_t tail = RATE * 15 / 1000;
        fadeEnd(samples, tail);

        const StyleSettings settings = settingsFor(style);
        if (settings.divide > 1)
        {
            std::vector<float> small = resample(samples, RATE, RATE / settings.divide);
            if (style == Style::SAMPLE)
            {
                crush(small);
            }
            else
            {
                for (float& sample : small)
                {
                    sample = std::round(sample * settings.levels) / settings.levels;
                }
            }
            // Each is held until the next, as those machines did, and the filter after it takes off the worst edges
            for (std::size_t i = 0; i < samples.size(); i++)
            {
                samples[i] = small[std::min(i / (std::size_t)settings.divide, small.size() - 1)];
            }
        }
        filters::steepLowpass(samples, settings.cutoff, RATE);
        fadeEnd(samples, tail);

        // Rounding off peaks makes it quieter, so it takes a few goes to settle
        std::vector<float> out = resample(samples, RATE, rate);
        for (int pass = 0; pass < 4; pass++)
        {
            const float gain = std::pow(10.0f, (wantedLoudness - loudness(out, rate)) / 20.0f);
            for (float& sample : out)
            {
                sample *= gain;
            }
            limit(out);
        }
        return out;
    }

    Report check(const std::vector<float>& samples, int rate, float wantedLoudness)
    {
        Report report;
        if (samples.empty())
        {
            report.faults = "empty";
            return report;
        }
        if (!CORE_ASSERT(rate > 0) || !CORE_ASSERT(std::isfinite(wantedLoudness)))
        {
            report.faults = "settings";
            return report;
        }
        report.seconds = (float)samples.size() / (float)rate;
        report.loudness = loudness(samples, rate);
        report.peak = peakOf(samples);

        std::vector<float> high = weigh(samples, rate);
        const double total = std::max(power(high), 1e-12);
        CORE_ASSERT(std::isfinite(total));
        std::vector<float> higher = high;
        filters::steepHighpass(high, 2500.0, RATE);
        filters::steepHighpass(higher, 6000.0, RATE);
        report.sharp = (float)(power(higher) / total);
        report.harsh = std::max((float)(power(high) / total) - report.sharp, 0.0f);

        const auto fault = [&report](bool isWrong, const char* name)
        {
            if (isWrong)
            {
                report.faults += (report.faults.empty() ? "" : " ") + std::string(name);
            }
        };
        fault(std::abs(report.loudness - wantedLoudness) > 1.0f, "loudness");
        fault(report.peak > PEAK_LIMIT + 0.02f, "peak");
        fault(report.harsh > 0.2f || report.sharp > 0.02f, "harsh");
        fault(std::max(std::abs(samples.front()), std::abs(samples.back())) > 0.02f, "click");
        return report;
    }
}
