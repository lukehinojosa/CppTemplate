#pragma once

#include <cstdint>
#include <span>
#include <string_view>

#include <synth/Change.h>

namespace editor
{
    // A ready-made sound to begin with and change
    struct StarterSound
    {
        std::string_view name; // As it's typed
        const char* pLabel;
        const char* pGroup; // What it goes with, such as "Fighting"
        const char* pHelp;
        float loudness; // As synth::loudness() measures it
        bool isLasting; // Goes round and round without a click
    };

    // How one is to differ from the usual
    struct SoundWay
    {
        float steps = 0.0f; // Higher or deeper, by so many keys of a piano
        float length = 1.0f; // Times
        float bright = 0.0f; // From -1 to 1
        float crunchy = 0.0f; // From 0 to 1
        std::uint32_t seed = 0; // Another for each one like it
    };

    std::span<const StarterSound> listStarterSounds();
    // Null when there's none by that name, or label
    const StarterSound* findStarterSound(std::string_view name);
    // At SoundMix::USUAL_RATE
    synth::Sides makeStarter(const StarterSound& starter, const SoundWay& way);
}
