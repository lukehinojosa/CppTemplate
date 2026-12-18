#pragma once

#include <cstdint>
#include <vector>

#include <engine/Math.h>

#include "BodyField.h"

namespace creatures
{
    // One closed skin over a body, without seams
    struct Wrapped
    {
        std::vector<engine::Vector3> positions;
        std::vector<engine::Vector3> normals;
        std::vector<std::uint32_t> indices; // Three for each triangle, anticlockwise from outside
    };

    // Measured on a grid with cells this big, and each corner then put right on the surface
    Wrapped wrap(const BodyField& field, float cell);
}
