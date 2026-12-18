#pragma once

#include <vector>

#include "creatures/Design.h"
#include "creatures/Skin.h"

namespace creatures
{
    // One seamless skin over the spine, limbs and feet, without the details. Rounder is from 0 to 1.
    std::vector<Skin::Part> makeSmoothParts(const Design& design, float rounder);
    // How big the grid's cells are for that
    float findCell(const Design& design, float rounder);
}
