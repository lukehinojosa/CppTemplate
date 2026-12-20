#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace engine
{
    // Great towers of cloud, made once. Each place in one holds how easily it turns to cloud, not whether it's cloud, so the
    // same tower can be small where the air is dry and swell up as it gets damper.
    namespace cloudShapes
    {
        constexpr int SIZE = 64; // Places each way. The same numbers as in clouds.hlsli.
        constexpr int SHAPES = 4;
        constexpr int ACROSS = 16; // Slices in a row of the picture
        constexpr int DOWN = 8;
        constexpr int ROOM = SIZE + 2; // With edges, so that they blend

        // One of them, from 0 to 1, a slice at a time from the bottom
        std::vector<float> make(int shape);
        // All of them as slices side by side. Red is one shape and green the same from the next slice up, then blue and alpha
        // are the next shape.
        std::vector<std::uint8_t> draw();
    }
}
