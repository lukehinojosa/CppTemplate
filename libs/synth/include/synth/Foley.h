#pragma once

#include <cstdint>

#include "Sound.h"

namespace synth
{
    // Between 0 and 1, and always the same for the same seed and place
    float chance(std::uint32_t seed, int place);

    // Drifts smoothly and never repeats, this many times a second, so nothing sounds switched on
    Curve wander(std::uint32_t seed, float perSecond, float low, float high);

    // Noise as in nature, with as much weight in its lows as its highs
    Sound pink(float seconds, std::uint32_t seed);

    enum class Material
    {
        WOOD,
        CLAY,
        STONE,
        METAL,
        GLASS,
        PIPE
    };

    // Makes the loudest point 1, so what's mixed with it knows how loud it is. The four below come that way.
    Sound& toFull(Sound& sound);

    // Lets a sound ring through an object, so a scrape becomes a scrape along a pipe
    Sound ringThrough(const Sound& touch, float pitch, Material material, float ring = 1.0f);

    // Something struck. Hard is from 0 for a felt mallet to 1 for another hard thing.
    Sound strike(float seconds, float pitch, Material material, float hard, std::uint32_t seed, float ring = 1.0f);

    // Hundreds of tiny sounds, which together make gravel, crunching, rustling, drops or bubbles
    struct Scatter
    {
        Curve often = 200.0f; // How many a second
        float low = 1500.0f; // The pitch of each is somewhere between these
        float high = 8000.0f;
        float ring = 0.003f; // Seconds each rings for
        float rise = 0.0f; // How far each slides up, as bubbles do
    };
    Sound scatter(float seconds, const Scatter& settings, std::uint32_t seed);

    // A throat: something living making a noise
    struct Throat
    {
        Curve pitch = 200.0f;
        Curve level = 1.0f;
        Curve open = 0.5f; // The mouth, from 0 to 1
        float size = 1.0f; // Larger animals sound deeper at the same pitch
        float rough = 0.2f; // How unsteady it is
        float breath = 0.2f;
        float growl = 0.0f;
    };
    Sound call(float seconds, const Throat& throat, std::uint32_t seed);
}
