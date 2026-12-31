#pragma once

#include <cstdint>
#include <vector>

#include "PaintedGround.h"

namespace engine
{
    // How high water stands around a place before it runs off over the lowest edge, or as high as the ground is there when it
    // runs off right away
    float findBrim(const PaintedGround& land, GroundPoint from);

    // All that water covers from one place on when it stands so high, in points of the ground
    struct GroundHollow
    {
        GroundArea area = GroundArea::nothing();
        std::vector<std::uint8_t> covered{}; // 1 where it is, row by row in that area

        [[nodiscard]] bool has(GroundPoint point) const;
    };
    GroundHollow fillHollow(const PaintedGround& land, GroundPoint from, float level);
}
