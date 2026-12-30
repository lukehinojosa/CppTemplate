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

    // With those below 0
    inline std::uint16_t toSignedHalf(float value)
    {
        return (std::uint16_t)(toHalf(value < 0.0f ? -value : value) | (value < 0.0f ? 0x8000u : 0u));
    }

    // The other way, with those below 0 as well
    inline float fromHalf(std::uint32_t half)
    {
        const std::uint32_t sign = (half & 0x8000u) << 16u;
        const std::uint32_t rest = half & 0x7fffu;
        const std::uint32_t bits = rest < 0x400u ? std::bit_cast<std::uint32_t>((float)rest * 5.9604645e-8f) : (rest << 13u) + (112u << 23u);
        return std::bit_cast<float>(bits | sign);
    }
}
