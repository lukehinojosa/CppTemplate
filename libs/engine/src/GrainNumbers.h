#pragma once

#include <cstddef>
#include <cstdint>

namespace engine
{
    // A number that looks nothing like the one before it
    inline std::uint32_t mixNumber(std::size_t number)
    {
        std::uint32_t mixed = (std::uint32_t)number * 2654435761u;
        mixed = (mixed ^ (mixed >> 15u)) * 2246822519u;
        return (mixed ^ (mixed >> 13u)) * 3266489917u;
    }

    // From 0 to 1, out of eight of its bits
    inline float takeShare(std::uint32_t mixed, unsigned int from)
    {
        return (float)((mixed >> from) & 255u) / 255.0f;
    }
}
