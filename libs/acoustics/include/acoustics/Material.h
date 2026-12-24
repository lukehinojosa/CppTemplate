#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace acoustics
{
    // Low, middle and high sound, around 250, 1000 and 4000 Hz
    constexpr std::size_t BANDS = 3;
    constexpr std::array<float, BANDS> BAND_HERTZ = { 250.0f, 1000.0f, 4000.0f };
    using Bands = std::array<float, BANDS>;
    constexpr float SOUND_SPEED = 343.0f; // Metres a second

    // What something is made of, as far as sound goes
    enum class Material : std::uint8_t
    {
        STONE,
        PLASTER,
        WOOD,
        METAL,
        GLASS,
        CLOTH,
        EARTH, // And grass
        WATER,
        COUNT
    };

    struct Feel
    {
        Bands kept{}; // How much of a sound's energy comes back off it
        Bands passed{}; // And goes through a wall of it
        float roughness = 0.2f; // How much comes back every way rather than as from a mirror
    };

    const Feel& getFeel(Material material);
    // By its name in lower case, such as "wood"
    Material findMaterial(std::string_view name, Material fallback);
    // From a word in a longer name, such as "old_bricks" or "Wood floor"
    Material guessMaterial(std::string_view name, Material fallback);
    const char* getName(Material material);
    // What the air leaves of each over a distance, which takes the high ones first
    Bands crossAir(float metres);
    inline constexpr Bands AIR_TAKES = { 0.0002f, 0.0011f, 0.0067f }; // For each metre
}
