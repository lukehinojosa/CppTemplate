#pragma once

#include <array>
#include <functional>
#include <span>
#include <vector>

#include "Color.h"
#include "Mesh.h"
#include "PaintedGround.h"
#include "Picking.h"

namespace engine
{
    // What it takes to make meshes of a PaintedGround
    struct GroundLook
    {
        float apart = 1.0f; // Metres between points
        std::array<Color, GROUND_SURFACES> colors{};
        // What a field of the grass that grows at a point is like from far off, as Grass::makeFarPicture() has it, or nothing
        // for bare ground everywhere
        std::function<Color(GroundPoint)> fieldAt{};
        // Squares that are left out, by their lowest corner, or nothing for none
        std::function<bool(GroundPoint)> isCovered{};
    };

    constexpr int GROUND_PART = 32; // Squares each way in one mesh, for skipping those that aren't seen

    // One part of it, ready for Surface::pPainted, in metres from its middle. Nothing at all when every square is covered.
    MeshData makeGroundMesh(const PaintedGround& ground, const GroundArea& area, const GroundLook& look);
    // The areas of all the parts, each with the points along its edges that the next one has too
    std::vector<GroundArea> splitGround(const PaintedGround& ground);
    // From its lowest to its highest
    Box findGroundBox(const PaintedGround& ground, const GroundArea& area, float apart);
    // Where a line in the ground's own space first comes down through it
    RayHit castGround(const PaintedGround& ground, const Ray& ray, float apart);
}
