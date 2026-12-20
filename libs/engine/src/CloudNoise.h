#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace engine
{
    // A block of lumpy noise that repeats every way, for the shapes of clouds. It's laid out as slices side by side in one
    // picture, as not every graphics library has solid ones. Red has large lumps and green small ones, and blue and alpha
    // have the same from the next slice up, so one look blends between the two.
    namespace cloudNoise
    {
        constexpr int SIZE = 64; // The same numbers as in clouds.hlsli
        constexpr int ACROSS = 8; // Slices in a row
        constexpr int ROOM = SIZE + 2; // Each has an edge of what's across from it, so that it blends
        constexpr int PICTURE = ACROSS * ROOM;

        std::vector<std::uint8_t> make();

        // Where a place is in the noise, which is cut through at a tilt so that its copies don't line up with the ground and
        // show. Along the wind, across it and up, in sizes of the noise.
        std::array<double, 3> tilt(double along, double across, double up);
    }
}
