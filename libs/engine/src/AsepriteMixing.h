#pragma once

#include "engine/Color.h"

namespace engine
{
    // One colour over another, in one of the ways to as Aseprite numbers them, and that strong out of 255
    Color mixOver(Color below, Color above, int way, int strength);
}
