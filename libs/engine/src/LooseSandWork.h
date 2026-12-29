#pragma once

#include "engine/LooseSand.h"

namespace engine
{
    // Everything's a tile with one point more on every side, unless it says otherwise
    struct LooseSand::Work
    {
        using Points = std::array<std::int32_t, (std::size_t)REACH * REACH>;

        Points heights{};
        Points covers{};
        std::bitset<(std::size_t)REACH * REACH> firm;
        Points arriving{};
        std::array<std::int64_t, (std::size_t)REACH * REACH> dampArriving{}; // How damp that is, times how much
        std::array<Load, (std::size_t)TILE * TILE> leaving{}; // Of the tile's own points
        std::bitset<(std::size_t)TILE * TILE> slips;
        const Spots* pSoaked = nullptr; // Null for none
        unsigned reached = 0; // A bit for each of the nine tiles around it, itself in the middle
        unsigned wakes = 0; // The same for those that may slide into it
    };
}
