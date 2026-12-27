#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace music
{
    // How an instrument makes its notes
    struct Patch
    {
        enum class Kind : std::uint8_t
        {
            WAVES, // Turning circles, as in a synthesizer
            STRING, // Plucked
            BARS, // Struck, such as a bell or a piano
            RECORDING
        };

        Kind kind = Kind::WAVES;
        float gain = 1.0f;
        int moved = 0; // Keys up, or down below 0

        // Waves, each this loud
        float saw = 0.0f;
        float square = 0.0f;
        float triangle = 0.0f;
        float sine = 0.0f;
        float under = 0.0f; // A sine an octave below
        float breath = 0.0f; // Noise
        float duty = 0.5f;
        int players = 1; // Playing the same, a little out of tune
        float detune = 0.0f; // By up to so many hundredths of a key
        float bend = 0.0f; // How much a second circle bends the first, which is what bells and electric pianos do
        float bendRatio = 1.0f;
        float bendFall = 0.4f; // Seconds until that's mostly over

        // What's let through
        float cutoff = 20000.0f; // Hertz, for the middle of the piano
        float follow = 0.5f; // How far that goes along with the key
        float ringing = 0.0f; // At the edge, from 0 to 1
        float open = 0.0f; // Octaves further at the start
        float openFall = 0.2f;

        // How loud it is as time goes by, in seconds
        float attack = 0.004f;
        float decay = 0.2f;
        float sustain = 1.0f; // From 0 to 1
        float release = 0.08f;

        float vibrato = 0.0f; // Hundredths of a key
        float vibratoRate = 5.2f;
        float vibratoAfter = 0.25f;
        float trembling = 0.0f; // How much of the loudness, from 0 to 1

        // Strings and bars
        float ring = 2.0f; // Seconds that the middle of the piano rings
        float dull = 0.4f; // How much sooner high tones die, from 0 to 1
        float hammer = 0.0f; // The knock at the start
        int partials = 0; // How many tones a bar has
        std::array<float, 8> ratios{}; // Of those, or stretched whole ones when these are 0
        std::array<float, 8> levels{};
    };

    // Null for one that isn't built in
    const Patch* findPatch(const std::string& name);
}
