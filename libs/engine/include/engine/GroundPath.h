#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include "Math.h"
#include "PaintedGround.h"

namespace engine
{
    // A way over ground along a smooth curve, such as a footpath. It's laid over land that was shaped by hand without changing
    // that, so it can be moved, and the land is as it was where it's gone from.
    struct GroundPath
    {
        std::vector<Vector3> points{}; // That it goes through, in metres from the ground's middle, each so far above the land
        bool isLoop = false; // The last one goes on to the first
        float width = 2.0f; // Metres
        float banks = 1.5f; // Metres beside it until the land is as it was
        float depth = 0.05f; // Metres that it's sunk in
        float evens = 6.0f; // Metres along it that bumps are evened out over
        bool isShaping = true; // Off, it's only painted
        GroundSurface surface = GroundSurface::SOIL;
        float paint = 1.0f; // How much of the land under it is hidden, from 0 to 1
        float ragged = 0.3f; // Metres that its edges wander by
        bool clears = true; // Nothing grows on it

        friend bool operator==(const GroundPath& one, const GroundPath& other);
    };

    // Places on a smooth curve through all of the points, no further from one to the next than that. Points on top of each
    // other count once.
    std::vector<Vector3> walkCurve(std::span<const Vector3> points, bool isLoop, float apart);

    // Where a path goes over some land
    struct GroundWay
    {
        std::vector<Vector3> places{}; // In squares across and along, and metres up from the ground's middle
        GroundArea area = GroundArea::nothing(); // That it changes

        friend bool operator==(const GroundWay& one, const GroundWay& other);
    };
    // With points this many metres apart
    GroundWay findWay(const PaintedGround& land, const GroundPath& path, float apart);

    // Lays it over the ground, which others may have been laid over already. Only inside that area.
    // Points where nothing grows any more are 1 in the last one, which has as many as the ground, row by row.
    void layPath(PaintedGround& ground, const GroundPath& path, const GroundWay& way, float apart, const GroundArea& within, std::span<std::uint8_t> bare);
}
