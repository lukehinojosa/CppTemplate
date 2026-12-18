#pragma once

#include <cstddef>

#include "creatures/Design.h"

namespace creatures
{
    // The bone a detail moves with, numbered as Creature numbers them. The other side is the mirrored copy's.
    std::size_t findDetailBone(const Design& design, const Detail& detail, bool isOtherSide);
    // A ball big enough for its limb to be part of the smooth skin rather than drawn on its own, such as a head or a hand
    [[nodiscard]] bool isMeltedIn(const Design& design, const Detail& detail);
    // Whether it moves with a neck's jaw, which opens away from the head
    [[nodiscard]] bool isOnJaw(const Design& design, const Detail& detail);
}
