#pragma once

#include <cstddef>

namespace engine
{
    // How a WaterSurface goes, whoever works it out
    struct WaterNumbers
    {
        static constexpr float DRY_DRINKS = 2.0f; // Times as fast as damp ground
        static constexpr float CALMS = 6.0f; // How soon speed keeps water from soaking in
        static constexpr float RISES = 0.005f; // Metres a second into holes from beneath
        static constexpr std::size_t MOST_POURS = 16; // With the springs
    };
}
