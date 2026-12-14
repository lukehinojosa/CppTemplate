#include "Filters.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"

namespace synth::filters
{
    namespace
    {
        double warp(double frequency, double rate)
        {
            return std::tan(std::numbers::pi * std::clamp(frequency, 1.0, rate * 0.49) / rate);
        }
    }

    Biquad lowpass(double cutoff, double rate, double q)
    {
        if (!CORE_ASSERT(rate > 0.0) || !CORE_ASSERT(q > 0.0))
        {
            return {};
        }
        const double w = warp(cutoff, rate);
        const double scale = 1.0 / (1.0 + w / q + w * w);
        Biquad filter;
        filter.b0 = w * w * scale;
        filter.b1 = 2.0 * filter.b0;
        filter.b2 = filter.b0;
        filter.a1 = 2.0 * (w * w - 1.0) * scale;
        filter.a2 = (1.0 - w / q + w * w) * scale;
        CORE_ASSERT(std::abs(filter.a2) < 1.0); // Or it would ring forever
        return filter;
    }

    Biquad highpass(double cutoff, double rate, double q)
    {
        if (!CORE_ASSERT(rate > 0.0) || !CORE_ASSERT(q > 0.0))
        {
            return {};
        }
        const double w = warp(cutoff, rate);
        const double scale = 1.0 / (1.0 + w / q + w * w);
        Biquad filter;
        filter.b0 = scale;
        filter.b1 = -2.0 * scale;
        filter.b2 = scale;
        filter.a1 = 2.0 * (w * w - 1.0) * scale;
        filter.a2 = (1.0 - w / q + w * w) * scale;
        CORE_ASSERT(std::abs(filter.a2) < 1.0); // Or it would ring forever
        return filter;
    }

    Biquad band(double low, double high, double rate)
    {
        if (!CORE_ASSERT(rate > 0.0) || !CORE_ASSERT(low < high))
        {
            return {};
        }

        const double bottom = warp(low, rate);
        const double top = warp(high, rate);
        const double width = top - bottom;
        const double centre = top * bottom;
        const double scale = 1.0 / (1.0 + width + centre);
        Biquad filter;
        filter.b0 = width * scale;
        filter.b1 = 0.0;
        filter.b2 = -filter.b0;
        filter.a1 = 2.0 * (centre - 1.0) * scale;
        filter.a2 = (1.0 - width + centre) * scale;
        CORE_ASSERT(std::abs(filter.a2) < 1.0); // Or it would ring forever
        return filter;
    }

    void run(std::vector<float>& samples, Biquad filter)
    {
        for (float& sample : samples)
        {
            sample = filter.next(sample);
        }
    }

    void steepLowpass(std::vector<float>& samples, double cutoff, double rate)
    {
        run(samples, lowpass(cutoff, rate, 0.5412));
        run(samples, lowpass(cutoff, rate, 1.3066));
    }

    void steepHighpass(std::vector<float>& samples, double cutoff, double rate)
    {
        run(samples, highpass(cutoff, rate, 0.5412));
        run(samples, highpass(cutoff, rate, 1.3066));
    }
}
