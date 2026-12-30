#pragma once

#include <cstddef>

namespace engine
{
    // How a WaterSurface goes, whoever works it out
    struct WaterNumbers
    {
        static constexpr float ROUGHNESS = 0.02f; // Of sand
        static constexpr float DRINKS = 0.002f; // Metres a second into dry sand
        static constexpr float RISES = 0.005f; // Metres a second into holes from beneath
        static constexpr std::size_t MOST_POURS = 8;
    };
}
