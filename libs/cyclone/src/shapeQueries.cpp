#include "shapeQueries.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "hull.h"
#include "meshCollider.h"
#include "triangle.h"

using namespace cyclone;

namespace
{
    constexpr real TINY = (real)1e-6;
    constexpr int MOST_CAST_STEPS = 64;

    real part(const Vector3& v, unsigned axis)
    {
        return axis == 0 ? v.x : (axis == 1 ? v.y : v.z);
    }

    SurfacePoint nearestOnSphere(const Vector3& centre, real radius, const Vector3& point)
    {
        CORE_ASSERT(radius >= 0);
        SurfacePoint nearest;
        const Vector3 away = point - centre;
        const real length = away.magnitude();
        nearest.normal = length > TINY ? away * (1 / length) : Vector3(0, 1, 0);
        nearest.distance = length - radius;
        nearest.point = centre + nearest.normal * radius;
        CORE_ASSERT(isUnit(nearest.normal));
        return nearest;
    }

    SurfacePoint nearestOnBox(const BoxCollider& box, const Vector3& point)
    {
        CORE_ASSERT(isFinite(box.halfSize));
        const Vector3& half = box.halfSize;
        const Vector3 p = box.transform.transformInverse(point);
        const Vector3 clamped(std::clamp(p.x, -half.x, half.x), std::clamp(p.y, -half.y, half.y), std::clamp(p.z, -half.z, half.z));
        const Vector3 away = p - clamped;
        const real length = away.magnitude();
        SurfacePoint nearest;
        if (length > TINY)
        {
            nearest.distance = length;
            nearest.point = box.transform.transform(clamped);
            nearest.normal = box.transform.transformDirection(away * (1 / length));
            return nearest;
        }

        // Inside, so out through the nearest side
        unsigned side = 0;
        real depth = REAL_MAX;
        for (unsigned axis = 0; axis < 3; axis++)
        {
            const real toSide = part(half, axis) - real_abs(part(p, axis));
            if (toSide < depth)
            {
                depth = toSide;
                side = axis;
            }
        }
        nearest.distance = -depth;
        nearest.normal = box.getAxis((int)side) * (part(p, side) < 0 ? (real)-1 : (real)1);
        nearest.point = point + nearest.normal * depth;
        CORE_ASSERT(isUnit(nearest.normal));
        return nearest;
    }

    SurfacePoint nearestOnConvex(const ConvexCollider& convex, const Vector3& point)
    {
        SurfacePoint nearest;
        if (!CORE_ASSERT(!convex.getFaces().empty()))
        {
            return nearest;
        }
        const hull::HullDistance found = hull::measure(convex, convex.transform.transformInverse(point));
        if (found.isOutside && found.distance > TINY)
        {
            nearest.distance = found.distance;
            nearest.point = convex.transform.transform(found.closest);
            nearest.normal = (point - nearest.point) * (1 / found.distance);
            return nearest;
        }
        nearest.distance = std::min(found.faceDistance, (real)0);
        nearest.normal = convex.transform.transformDirection(convex.getFaces()[(std::size_t)found.nearestFace].normal);
        nearest.point = point - nearest.normal * nearest.distance;
        CORE_ASSERT(isUnit(nearest.normal));
        return nearest;
    }

    SurfacePoint nearestOnMesh(const MeshCollider& mesh, const Vector3& point, real furthest)
    {
        CORE_ASSERT(furthest >= 0);
        CORE_ASSERT(isFinite(point));
        const Vector3 p = mesh.transform.transformInverse(point);
        real best = furthest;
        Vector3 bestPoint;
        Vector3 bestNormal;
        bool isFound = false;
        const auto isNear = [&p, &best](const Bounds& bounds)
        {
            const Vector3 reach(best, best, best);
            return best == REAL_MAX || bounds.overlaps(Bounds{ p - reach, p + reach });
        };
        const auto visit = [&p, &best, &bestPoint, &bestNormal, &isFound](const MeshCollider::Triangle& triangle)
        {
            const Vector3 closest = triangles::findNearest(triangle, p).point;
            const real distance = (closest - p).magnitude();
            if (distance <= best)
            {
                best = distance;
                bestPoint = closest;
                bestNormal = triangle.normal;
                isFound = true;
            }
        };
        mesh.walk(isNear, visit);
        SurfacePoint nearest;
        if (!isFound)
        {
            return nearest;
        }
        nearest.distance = best;
        nearest.point = mesh.transform.transform(bestPoint);
        nearest.normal = best > TINY ? (point - nearest.point).unit() : mesh.transform.transformDirection(bestNormal);
        return nearest;
    }

    // Where a line goes into a ball, or REAL_MAX
    real enterSphere(const Vector3& centre, real radius, const Vector3& from, const Vector3& direction)
    {
        CORE_ASSERT(radius > 0);
        CORE_ASSERT(isUnit(direction));
        const Vector3 toCentre = centre - from;
        const real along = toCentre * direction;
        const real halfSquared = radius * radius - (toCentre.squareMagnitude() - along * along);
        if (halfSquared < 0)
        {
            return REAL_MAX;
        }
        const real distance = along - real_sqrt(halfSquared);
        return distance >= 0 ? distance : REAL_MAX;
    }

    ShapeHit castAtBox(const BoxCollider& box, const Vector3& from, const Vector3& direction)
    {
        const Vector3 start = box.transform.transformInverse(from);
        const Vector3 way = box.transform.transformInverseDirection(direction);
        CORE_ASSERT(isFinite(start));
        real in = -REAL_MAX;
        real out = REAL_MAX;
        unsigned side = 0;
        for (unsigned axis = 0; axis < 3; axis++)
        {
            const real half = part(box.halfSize, axis);
            const real s = part(start, axis);
            const real w = part(way, axis);
            if (real_abs(w) < TINY)
            {
                if (real_abs(s) > half)
                {
                    return {};
                }
                continue;
            }
            const real first = ((w > 0 ? -half : half) - s) / w;
            const real second = ((w > 0 ? half : -half) - s) / w;
            if (first > in)
            {
                in = first;
                side = axis;
            }
            out = std::min(out, second);
        }
        if (in < 0 || in > out)
        {
            return {};
        }
        const Vector3 normal = box.getAxis((int)side) * (part(way, side) > 0 ? (real)-1 : (real)1);
        CORE_ASSERT(isUnit(normal));
        return { true, in, normal };
    }

    ShapeHit castAtConvex(const ConvexCollider& convex, const Vector3& from, const Vector3& direction)
    {
        CORE_ASSERT(!convex.getFaces().empty());
        const Vector3 start = convex.transform.transformInverse(from);
        const Vector3 way = convex.transform.transformInverseDirection(direction);
        real in = -REAL_MAX;
        real out = REAL_MAX;
        Vector3 normal;
        for (const ConvexCollider::Face& face : convex.getFaces())
        {
            const real above = face.normal * start - face.offset;
            const real approach = face.normal * way;
            if (real_abs(approach) < TINY)
            {
                if (above > 0)
                {
                    return {};
                }
                continue;
            }
            const real t = -above / approach;
            if (approach > 0)
            {
                out = std::min(out, t);
            }
            else if (t > in)
            {
                in = t;
                normal = face.normal;
            }
        }
        if (in < 0 || in > out)
        {
            return {};
        }
        CORE_ASSERT(isUnit(normal));
        return { true, in, convex.transform.transformDirection(normal) };
    }

    ShapeHit castAtCapsule(const CapsuleCollider& capsule, const Vector3& from, const Vector3& direction)
    {
        const Vector3 axis = capsule.getAxis(1);
        const Vector3 toStart = from - capsule.getAxis(3);
        CORE_ASSERT(isUnit(axis));
        CORE_ASSERT(isUnit(direction));
        if (ShapeQueries::findNearest(capsule, from).distance < 0)
        {
            return {};
        }
        // The straight part, as if it went on forever, seen along its axis
        const Vector3 flatWay = direction - axis * (direction * axis);
        const Vector3 flatStart = toStart - axis * (toStart * axis);
        const real a = flatWay.squareMagnitude();
        const real b = flatWay * flatStart;
        const real c = flatStart.squareMagnitude() - capsule.radius * capsule.radius;
        real best = REAL_MAX;
        if (a > TINY && b * b >= a * c)
        {
            const real t = (-b - real_sqrt(b * b - a * c)) / a;
            const real height = (toStart + direction * t) * axis;
            if (t >= 0 && real_abs(height) <= capsule.halfHeight)
            {
                best = t;
            }
        }
        best = std::min(best, enterSphere(capsule.getTop(), capsule.radius, from, direction));
        best = std::min(best, enterSphere(capsule.getBottom(), capsule.radius, from, direction));
        if (best == REAL_MAX)
        {
            return {};
        }
        return { true, best, ShapeQueries::findNearest(capsule, from + direction * best).normal };
    }

    // Whether a line passes through a box before `furthest`
    bool crosses(const Bounds& bounds, const Vector3& start, const Vector3& way, real furthest)
    {
        CORE_ASSERT(furthest >= 0);
        CORE_ASSERT(isUnit(way));
        real in = 0;
        real out = furthest;
        for (unsigned axis = 0; axis < 3; axis++)
        {
            const real low = part(bounds.low, axis) - part(start, axis);
            const real high = part(bounds.high, axis) - part(start, axis);
            const real w = part(way, axis);
            if (real_abs(w) < TINY)
            {
                if (low > 0 || high < 0)
                {
                    return false;
                }
                continue;
            }
            in = std::max(in, std::min(low / w, high / w));
            out = std::min(out, std::max(low / w, high / w));
        }
        return in <= out + TINY;
    }

    ShapeHit castAtMesh(const MeshCollider& mesh, const Vector3& from, const Vector3& direction, real furthest)
    {
        const Vector3 start = mesh.transform.transformInverse(from);
        const Vector3 way = mesh.transform.transformInverseDirection(direction);
        CORE_ASSERT(isFinite(start));
        CORE_ASSERT(furthest >= 0);
        ShapeHit hit;
        real best = furthest;
        const auto visit = [&start, &way, &best, &hit](const MeshCollider::Triangle& triangle)
        {
            const real distance = triangles::castRay(triangle, start, way);
            if (distance <= best && distance < REAL_MAX)
            {
                best = distance;
                hit = ShapeHit{ true, distance, triangle.normal * (triangle.normal * way > 0 ? (real)-1 : (real)1) };
            }
        };
        mesh.walk([&start, &way, &best](const Bounds& bounds) { return crosses(bounds, start, way, best); }, visit);
        if (hit.isHit)
        {
            hit.normal = mesh.transform.transformDirection(hit.normal);
        }
        return hit;
    }

    ShapeHit castAtPlane(const PlaneCollider& plane, const Vector3& from, const Vector3& direction)
    {
        CORE_ASSERT(isUnit(plane.normal));
        CORE_ASSERT(isUnit(direction));
        const real above = plane.normal * from - plane.offset;
        const real approach = -(plane.normal * direction);
        if (above < 0 || approach <= TINY)
        {
            return {};
        }
        return { true, above / approach, plane.normal };
    }
}

real ShapeQueries::getReach(const Collider& collider)
{
    switch (collider.type)
    {
    case ColliderType::Sphere:
        return static_cast<const SphereCollider&>(collider).radius;
    case ColliderType::Box:
        return static_cast<const BoxCollider&>(collider).halfSize.magnitude();
    case ColliderType::Convex:
        return static_cast<const ConvexCollider&>(collider).getBoundingRadius();
    case ColliderType::Capsule:
        return static_cast<const CapsuleCollider&>(collider).halfHeight + static_cast<const CapsuleCollider&>(collider).radius;
    case ColliderType::Mesh:
        return static_cast<const MeshCollider&>(collider).getBoundingRadius();
    case ColliderType::Plane:
        return -1;
    }
    return -1;
}

namespace
{
    // How far it goes from its middle that way, which is one unit long
    real findAlong(const Collider& collider, const Vector3& way)
    {
        CORE_ASSERT(isUnit(way));
        if (collider.type == ColliderType::Box)
        {
            const Vector3& half = static_cast<const BoxCollider&>(collider).halfSize;
            return real_abs(collider.getAxis(0) * way) * half.x + real_abs(collider.getAxis(1) * way) * half.y + real_abs(collider.getAxis(2) * way) * half.z;
        }
        if (collider.type == ColliderType::Capsule)
        {
            const CapsuleCollider& capsule = static_cast<const CapsuleCollider&>(collider);
            return real_abs((capsule.getTop() - capsule.getBottom()) * way) / 2 + capsule.radius;
        }
        if (collider.type == ColliderType::Convex)
        {
            real furthest = -REAL_MAX;
            for (const Vector3& corner : static_cast<const ConvexCollider&>(collider).getVertices())
            {
                furthest = std::max(furthest, (collider.transform.transform(corner) - collider.getAxis(3)) * way);
            }
            CORE_ASSERT(furthest > -REAL_MAX);
            return furthest;
        }
        return std::max(ShapeQueries::getReach(collider), (real)0);
    }
}

real ShapeQueries::findTop(const Collider& collider)
{
    return collider.getAxis(3).y + findAlong(collider, Vector3(0, 1, 0));
}

real ShapeQueries::findBottom(const Collider& collider)
{
    return collider.getAxis(3).y - findAlong(collider, Vector3(0, -1, 0));
}

Vector3 ShapeQueries::findSpread(const Collider& collider)
{
    const auto spread = [&collider](const Vector3& way) { return std::max(findAlong(collider, way), findAlong(collider, way * -1)); };
    const Vector3 all(spread(Vector3(1, 0, 0)), spread(Vector3(0, 1, 0)), spread(Vector3(0, 0, 1)));
    CORE_ASSERT(isFinite(all));
    return all;
}

SurfacePoint ShapeQueries::findNearest(const Collider& collider, const Vector3& point, real furthest)
{
    if (!CORE_ASSERT(isFinite(point)) || !CORE_ASSERT(furthest >= 0))
    {
        return {};
    }
    switch (collider.type)
    {
    case ColliderType::Sphere:
        return nearestOnSphere(collider.getAxis(3), static_cast<const SphereCollider&>(collider).radius, point);
    case ColliderType::Box:
        return nearestOnBox(static_cast<const BoxCollider&>(collider), point);
    case ColliderType::Convex:
        return nearestOnConvex(static_cast<const ConvexCollider&>(collider), point);
    case ColliderType::Capsule:
    {
        const CapsuleCollider& capsule = static_cast<const CapsuleCollider&>(collider);
        return nearestOnSphere(hull::closestOnSegment(capsule.getBottom(), capsule.getTop(), point), capsule.radius, point);
    }
    case ColliderType::Mesh:
        return nearestOnMesh(static_cast<const MeshCollider&>(collider), point, furthest);
    case ColliderType::Plane:
    {
        const PlaneCollider& plane = static_cast<const PlaneCollider&>(collider);
        const real distance = plane.normal * point - plane.offset;
        return { point - plane.normal * distance, plane.normal, distance };
    }
    }
    return {};
}

ShapeHit ShapeQueries::castRay(const Collider& collider, const Vector3& from, const Vector3& direction, real furthest)
{
    if (!CORE_ASSERT(isFinite(from) && isUnit(direction)) || !CORE_ASSERT(furthest >= 0))
    {
        return {};
    }
    ShapeHit hit;
    switch (collider.type)
    {
    case ColliderType::Sphere:
    {
        const real distance = enterSphere(collider.getAxis(3), static_cast<const SphereCollider&>(collider).radius, from, direction);
        if (distance < REAL_MAX)
        {
            hit = ShapeHit{ true, distance, (from + direction * distance - collider.getAxis(3)).unit() };
        }
        break;
    }
    case ColliderType::Box:
        hit = castAtBox(static_cast<const BoxCollider&>(collider), from, direction);
        break;
    case ColliderType::Convex:
        hit = castAtConvex(static_cast<const ConvexCollider&>(collider), from, direction);
        break;
    case ColliderType::Capsule:
        hit = castAtCapsule(static_cast<const CapsuleCollider&>(collider), from, direction);
        break;
    case ColliderType::Mesh:
        hit = castAtMesh(static_cast<const MeshCollider&>(collider), from, direction, furthest);
        break;
    case ColliderType::Plane:
        hit = castAtPlane(static_cast<const PlaneCollider&>(collider), from, direction);
        break;
    }
    return hit.isHit && hit.distance <= furthest ? hit : ShapeHit();
}

ShapeHit ShapeQueries::castSphere(const Collider& collider, const Vector3& from, const Vector3& direction, real radius, real furthest)
{
    if (!CORE_ASSERT(isFinite(from) && isUnit(direction)) || !CORE_ASSERT(radius >= 0 && furthest >= 0))
    {
        return {};
    }
    // Moves on by the gap that's left until there is none, as nothing can be nearer than that
    constexpr real TOUCHING = (real)0.001;
    real travelled = 0;
    for (int step = 0; step < MOST_CAST_STEPS && travelled <= furthest; step++)
    {
        const real reach = furthest - travelled + radius + 1;
        const SurfacePoint nearest = findNearest(collider, from + direction * travelled, reach);
        if (nearest.distance == REAL_MAX)
        {
            return {};
        }
        const real gap = nearest.distance - radius;
        if (gap <= TOUCHING && direction * nearest.normal < 0)
        {
            return { true, travelled, nearest.normal };
        }
        travelled += std::max(gap, TOUCHING);
    }
    return {};
}
