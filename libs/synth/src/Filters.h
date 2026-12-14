#pragma once

#include <vector>

namespace synth::filters
{
    // Standard two-pole filter; the settings are fixed for its whole run
    struct Biquad
    {
        double b0 = 1.0;
        double b1 = 0.0;
        double b2 = 0.0;
        double a1 = 0.0;
        double a2 = 0.0;
        double z1 = 0.0;
        double z2 = 0.0;

        float next(float in)
        {
            const double out = b0 * in + z1;
            z1 = b1 * in - a1 * out + z2;
            z2 = b2 * in - a2 * out;
            return (float)out;
        }
    };

    constexpr double SMOOTH = 0.70710678;

    Biquad lowpass(double cutoff, double rate, double q = SMOOTH);
    Biquad highpass(double cutoff, double rate, double q = SMOOTH);
    Biquad band(double low, double high, double rate);

    void run(std::vector<float>& samples, Biquad filter);

    // Twice as steep as the plain ones
    void steepLowpass(std::vector<float>& samples, double cutoff, double rate);
    void steepHighpass(std::vector<float>& samples, double cutoff, double rate);
}
