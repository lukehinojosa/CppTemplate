#pragma once

#include <vector>

#include <ai/NavMap.h>
#include <ai/PathFinder.h>
#include <ai/TriangleTree.h>

#include "Gizmos.h"
#include "Math.h"

namespace engine
{
    class Level;
    class Terrain;

    inline Vector3 toEngine(const ai::Vec3& v)
    {
        return { v.x, v.y, v.z };
    }

    inline ai::Vec3 toAi(const Vector3& v)
    {
        return { v.x, v.y, v.z };
    }

    // The ground and walls for an ai::SurfaceMap or ai::AirMap. From a level that's everything solid that never moves.
    std::vector<ai::Triangle> collectTriangles(const Level& level);
    std::vector<ai::Triangle> collectTriangles(const Terrain& terrain, float spacing = 1.0f);

    // Each place near a spot and the ways between them. What's blocked is red, and other kinds of ground have a colour each.
    void showMap(Gizmos& gizmos, const ai::NavMap& map, Vector3 around, float reach = 8.0f, GizmoStyle style = {});
    // A little above the ground, with jumps as arrows
    void showPath(Gizmos& gizmos, const ai::Path& path, Color color, GizmoStyle style = {});
}
