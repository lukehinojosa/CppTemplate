#pragma once

#include <utility>
#include <vector>

#include "collision.h"

// What the tests for convex shapes, capsules and meshes share; only for cyclone's own files
namespace cyclone::hull
{
    constexpr real FACE_SLACK = (real)0.01;

    // A convex shape where it is in the world
    struct WorldHull
    {
        std::vector<Vector3> vertices;
        std::vector<Vector3> faceNormals;
        std::vector<real> faceOffsets;
        std::vector<Vector3> edgeDirections;
        Vector3 centre;
    };

    void toWorld(const ConvexCollider& convex, WorldHull& hull);
    // How far the points reach along an axis
    void project(const std::vector<Vector3>& vertices, const Vector3& axis, real& low, real& high);
    [[nodiscard]] bool insideFace(const std::vector<Vector3>& vertices, const ConvexCollider::Face& face, const Vector3& normal,
                                  const Vector3& point, real slack);
    int faceFacing(const ConvexCollider& shape, const WorldHull& hull, const Vector3& direction);

    struct SegmentPair
    {
        Vector3 first;
        Vector3 second;
    };

    Vector3 closestOnSegment(const Vector3& a, const Vector3& b, const Vector3& p);
    // Where two segments come nearest each other
    SegmentPair closestBetween(const Vector3& p1, const Vector3& q1, const Vector3& p2, const Vector3& q2);
    // The same, averaged into one contact point
    Vector3 segmentContact(const Vector3& p1, const Vector3& q1, const Vector3& p2, const Vector3& q2);

    [[nodiscard]] bool nearExisting(const Contact* first, int count, const Vector3& point);

    // Where a point is compared with a convex shape, in the shape's own space
    struct HullDistance
    {
        bool isOutside = false;
        real distance = REAL_MAX; // From the closest point on the hull; only set outside
        Vector3 closest;
        int nearestFace = 0;
        real faceDistance = -REAL_MAX; // From the nearest face; negative inside
    };

    HullDistance measure(const ConvexCollider& convex, const Vector3& point);
}
