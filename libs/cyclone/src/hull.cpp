#include "hull.h"

#include <algorithm>

#include "core/Assert.h"

namespace cyclone::hull
{
    // Fills a hull with the shape where it is in the world, reusing the hull's memory
    void toWorld(const ConvexCollider& convex, WorldHull& hull)
    {
        const Matrix4& t = convex.transform;
        hull.centre = convex.getAxis(3);
        // Plenty at once, or meeting a bigger shape than any before would allocate in the middle of a game
        constexpr std::size_t ROOM = 256;
        hull.vertices.reserve(ROOM);
        hull.faceNormals.reserve(ROOM);
        hull.faceOffsets.reserve(ROOM);
        hull.edgeDirections.reserve(ROOM);
        hull.vertices.clear();
        hull.faceNormals.clear();
        hull.faceOffsets.clear();
        hull.edgeDirections.clear();
        for (const Vector3& v : convex.getVertices())
        {
            hull.vertices.push_back(t.transform(v));
        }
        for (const ConvexCollider::Face& face : convex.getFaces())
        {
            const Vector3 normal = t.transformDirection(face.normal);
            hull.faceNormals.push_back(normal);
            hull.faceOffsets.push_back(normal * hull.vertices[face.indices[0]]);
        }
        for (const Vector3& direction : convex.getEdgeDirections())
        {
            hull.edgeDirections.push_back(t.transformDirection(direction));
        }
        CORE_ASSERT(!hull.vertices.empty());
        CORE_ASSERT(hull.faceNormals.size() == convex.getFaces().size());
    }

    void project(const std::vector<Vector3>& vertices, const Vector3& axis, real& low, real& high)
    {
        CORE_ASSERT(!vertices.empty());
        CORE_ASSERT(isUnit(axis));
        low = REAL_MAX;
        high = -REAL_MAX;
        for (const Vector3& v : vertices)
        {
            const real d = v * axis;
            low = std::min(low, d);
            high = std::max(high, d);
        }
    }

    // Is the point within the face's outline, seen along its normal (with a little slack)?
    bool insideFace(const std::vector<Vector3>& vertices, const ConvexCollider::Face& face, const Vector3& normal, const Vector3& point,
                    real slack)
    {
        if (!CORE_ASSERT(face.indices.size() >= 3) || !CORE_ASSERT(isUnit(normal)))
        {
            return false;
        }

        const std::size_t count = face.indices.size();
        for (std::size_t i = 0; i < count; i++)
        {
            const Vector3& a = vertices[face.indices[i]];
            const Vector3& b = vertices[face.indices[(i + 1) % count]];
            const Vector3 outward = (b - a) % normal;
            const real length = outward.magnitude();
            if (length > 0 && (point - a) * outward > slack * length)
            {
                return false;
            }
        }
        return true;
    }

    Vector3 closestOnSegment(const Vector3& a, const Vector3& b, const Vector3& p)
    {
        if (!CORE_ASSERT(isFinite(a) && isFinite(b)) || !CORE_ASSERT(isFinite(p)))
        {
            return a;
        }
        const Vector3 ab = b - a;
        const real lengthSquared = ab.squareMagnitude();
        if (lengthSquared <= 0)
        {
            return a;
        }
        real t = ((p - a) * ab) / lengthSquared;
        t = t < 0 ? 0 : (t > 1 ? 1 : t);
        return a + ab * t;
    }

    SegmentPair closestBetween(const Vector3& p1, const Vector3& q1, const Vector3& p2, const Vector3& q2)
    {
        if (!CORE_ASSERT(isFinite(p1) && isFinite(q1)) || !CORE_ASSERT(isFinite(p2) && isFinite(q2)))
        {
            return { p1, p2 };
        }

        const Vector3 d1 = q1 - p1;
        const Vector3 d2 = q2 - p2;
        const Vector3 r = p1 - p2;
        const real a = d1 * d1;
        const real e = d2 * d2;
        const real f = d2 * r;
        real s = 0;
        real t = 0;
        if (a > 0 && e > 0)
        {
            const real c = d1 * r;
            const real b = d1 * d2;
            const real denom = a * e - b * b;
            s = denom > (real)1e-12 ? std::clamp((b * f - c * e) / denom, (real)0, (real)1) : 0;
            t = (b * s + f) / e;
            if (t < 0)
            {
                t = 0;
                s = std::clamp(-c / a, (real)0, (real)1);
            }
            else if (t > 1)
            {
                t = 1;
                s = std::clamp((b - c) / a, (real)0, (real)1);
            }
        }
        else if (a > 0)
        {
            s = std::clamp(-(d1 * r) / a, (real)0, (real)1);
        }
        else if (e > 0)
        {
            t = std::clamp(f / e, (real)0, (real)1);
        }
        return { p1 + d1 * s, p2 + d2 * t };
    }

    Vector3 segmentContact(const Vector3& p1, const Vector3& q1, const Vector3& p2, const Vector3& q2)
    {
        const SegmentPair pair = closestBetween(p1, q1, p2, q2);
        return (pair.first + pair.second) * (real)0.5;
    }

    bool nearExisting(const Contact* first, int count, const Vector3& point)
    {
        if (!CORE_ASSERT(count >= 0) || !CORE_ASSERT(first != nullptr))
        {
            return false;
        }
        for (int i = 0; i < count; i++)
        {
            if ((first[i].point - point).squareMagnitude() < (real)1e-6)
            {
                return true;
            }
        }
        return false;
    }

    // The face of a hull whose outward normal points most along direction
    int faceFacing(const ConvexCollider& shape, const WorldHull& hull, const Vector3& direction)
    {
        if (!CORE_ASSERT(!shape.getFaces().empty()) || !CORE_ASSERT(hull.faceNormals.size() == shape.getFaces().size()))
        {
            return 0;
        }

        int best = 0;
        real bestDot = -REAL_MAX;
        for (int f = 0; f < (int)shape.getFaces().size(); f++)
        {
            const real d = hull.faceNormals[f] * direction;
            if (d > bestDot)
            {
                bestDot = d;
                best = f;
            }
        }
        return best;
    }

    Vector3 closestOnOutline(const std::vector<Vector3>& vertices, const ConvexCollider::Face& face, const Vector3& point)
    {
        CORE_ASSERT(face.indices.size() >= 3);
        CORE_ASSERT(isFinite(point));
        Vector3 closest = point;
        real nearest = REAL_MAX;
        for (std::size_t i = 0; i < face.indices.size(); i++)
        {
            const Vector3 p = closestOnSegment(vertices[face.indices[i]], vertices[face.indices[(i + 1) % face.indices.size()]], point);
            const real d = (p - point).squareMagnitude();
            if (d < nearest)
            {
                nearest = d;
                closest = p;
            }
        }
        return closest;
    }

    HullDistance measure(const ConvexCollider& convex, const Vector3& c)
    {
        CORE_ASSERT(isFinite(c));
        CORE_ASSERT(!convex.getFaces().empty());
        const std::vector<Vector3>& vertices = convex.getVertices();
        HullDistance result;
        for (int f = 0; f < (int)convex.getFaces().size(); f++)
        {
            const ConvexCollider::Face& face = convex.getFaces()[f];
            const real distance = face.normal * c - face.offset;
            if (distance > result.faceDistance)
            {
                result.faceDistance = distance;
                result.nearestFace = f;
            }
            if (distance <= 0)
            {
                continue;
            }
            result.isOutside = true;

            // Closest point on this face: straight down onto it, or else on its edges
            const Vector3 onPlane = c - face.normal * distance;
            const Vector3 candidate = insideFace(vertices, face, face.normal, onPlane, 0) ? onPlane : closestOnOutline(vertices, face, c);
            const real d = (candidate - c).magnitude();
            if (d < result.distance)
            {
                result.distance = d;
                result.closest = candidate;
            }
        }
        return result;
    }
}
