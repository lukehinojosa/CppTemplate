#pragma once

#include "engine/GroundMesh.h"

namespace engine
{
    // What a mesh of the ground has at one of its points
    struct GroundCorner
    {
        Vector3 normal{};
        PaintedGround::Shares shares{};
        Color color{};
    };

    GroundCorner findCorner(const PaintedGround& ground, GroundPoint point, const GroundLook& look);
}
