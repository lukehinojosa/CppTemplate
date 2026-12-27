#pragma once

#include <string>
#include <vector>

#include "Sound.h"

namespace synth
{
    constexpr int SOUND_RATE = 24000; // Samples a second in a finished sound effect
    constexpr float PEAK_LIMIT = 0.7f; // Leaves room for sounds to overlap without clipping

    // The texture a sound ends up with, as if played by an old machine
    enum class Style
    {
        CLEAN,
        CHIP, // Coarse and simple, for menus, pickups and other blips
        SAMPLE, // Grainy, like an early sampled drum, for impacts
        SYNTH // Only a little rough, for bells, whooshes and jingles
    };

    // Gives a sound its style and brings it to a loudness, so every sound in a set sits well with the rest. Returns
    // samples at that rate. Around -16 is a heavy hit, -20 a normal sound, and -28 a light one.
    std::vector<float> finish(Sound sound, Style style, float loudness, int rate = SOUND_RATE);

    std::vector<float> resample(const std::vector<float>& samples, int from, int to);

    // Rounds off peaks over PEAK_LIMIT instead of clipping them
    void limit(std::vector<float>& samples);

    // How loud it sounds at its loudest moment, in LUFS, where 0 is as loud as can be
    float loudness(const std::vector<float>& samples, int rate);

    // The same averaged over the whole of it, from each speaker's samples
    float averageLoudness(const std::vector<std::vector<float>>& sides, int rate);

    struct Report
    {
        float seconds = 0.0f;
        float loudness = 0.0f;
        float peak = 0.0f;
        float harsh = 0.0f; // The share of what's heard that is high enough to tire the ear
        float sharp = 0.0f; // The share that's higher still
        std::string faults; // What's wrong with it, or empty
    };

    // Measures a finished sound against the loudness it was meant to have
    Report check(const std::vector<float>& samples, int rate, float wantedLoudness);
}
