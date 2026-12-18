#pragma once

#include <array>
#include <cstddef>

#include <ai/Vec3.h>

namespace acoustics
{
    using ai::Vec3;

    // How much comes from each of a few ways all around, which are the corners of a box in the world
    constexpr std::size_t WAYS = 8;
    using Around = std::array<float, WAYS>;

    inline constexpr Around EVENLY = { 0.125f, 0.125f, 0.125f, 0.125f, 0.125f, 0.125f, 0.125f, 0.125f };

    Vec3 getWay(std::size_t number);
    // Shares something from this direction out between the ways nearest to it. They add up to 1.
    Around shareOut(Vec3 direction);
    // Scales them to add up to 1, or makes them even when there's nothing at all
    Around toShares(const Around& amounts);
}
