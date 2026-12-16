#pragma once

#include "meshCollider.h"

// Maths for one triangle, in its mesh's own space; only for cyclone's own files
namespace cyclone::triangles
{
    struct TrianglePoint
    {
        Vector3 point;
        // False on an edge that doesn't stick out, where pushing away from it would make things catch
        bool isFree = true;
    };

    [[nodiscard]] bool isOver(const MeshCollider::Triangle& triangle, const Vector3& point);
    TrianglePoint findNearest(const MeshCollider::Triangle& triangle, const Vector3& point);
    // Where a line meets it, from either side, or REAL_MAX
    real castRay(const MeshCollider::Triangle& triangle, const Vector3& from, const Vector3& direction);
}
