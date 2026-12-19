#pragma once

#include <algorithm>
#include <bit>
#include <cstdint>

namespace engine
{
    // The short kind of number that graphics cards keep bright colours in. Nothing below 0.
    inline std::uint16_t toHalf(float value)
    {
        constexpr float MOST = 65000.0f;
        constexpr float LEAST = 0.0000611f;
        const float kept = std::min(value, MOST);
        if (!(kept >= LEAST))
        {
            return 0;
        }
        const std::uint32_t bits = std::bit_cast<std::uint32_t>(kept);
        return (std::uint16_t)((bits >> 13) - (112u << 10));
    }
}
