#include <algorithm>

#include "collision.h"
#include "core/Assert.h"
#include "hull.h"
#include "shapeQueries.h"

using namespace cyclone;

namespace
{
    constexpr int SEARCH_STEPS = 14; // Each narrows down where to about 60% of what it was

    // One contact from a ball somewhere along the capsule, unless there's already one there
    int touchAt(const CapsuleCollider& capsule, const Collider& solid, const Vector3& middle, Contact* first, int already, CollisionData* data)
    {
        CORE_ASSERT(data != nullptr);
        CORE_ASSERT(already >= 0);
        const SurfacePoint nearest = ShapeQueries::findNearest(solid, middle);
        const real depth = capsule.radius - nearest.distance;
        if (depth <= 0 || data->contactsLeft <= 0 || hull::nearExisting(first, already, nearest.point))
        {
            return 0;
        }
        return data->addContact(capsule.pBody, solid.pBody, nearest.point, nearest.normal, depth) != nullptr ? 1 : 0;
    }

    // How far along the straight part, from 0 to 1, is deepest in or nearest to a convex shape
    real findDeepest(const Vector3& bottom, const Vector3& top, const Collider& solid)
    {
        CORE_ASSERT(isFinite(bottom) && isFinite(top));
        constexpr real GOLDEN = (real)0.618034;
        const auto distanceAt = [&bottom, &top, &solid](real t) { return ShapeQueries::findNearest(solid, bottom + (top - bottom) * t).distance; };
        real low = 0;
        real high = 1;
        real one = high - GOLDEN;
        real two = low + GOLDEN;
        real atOne = distanceAt(one);
        real atTwo = distanceAt(two);
        for (int i = 0; i < SEARCH_STEPS; i++)
        {
            if (atOne < atTwo)
            {
                high = two;
                two = one;
                atTwo = atOne;
                one = high - GOLDEN * (high - low);
                atOne = distanceAt(one);
            }
            else
            {
                low = one;
                one = two;
                atOne = atTwo;
                two = low + GOLDEN * (high - low);
                atTwo = distanceAt(two);
            }
        }
        CORE_ASSERT(low <= high);
        return (low + high) / 2;
    }
}

Matrix3 CapsuleCollider::computeInertiaTensor(real mass) const
{
    if (!CORE_ASSERT(mass > 0) || !CORE_ASSERT(radius > 0 && halfHeight >= 0))
    {
        return Matrix3();
    }
    // A cylinder, and two half balls moved out to its ends
    const real r = radius;
    const real h = 2 * halfHeight;
    const real cylinder = mass * h / (h + r * (real)4 / 3);
    const real ball = mass - cylinder;
    const real along = cylinder * r * r / 2 + ball * r * r * (real)0.4;
    const real across = cylinder * (h * h / 12 + r * r / 4) + ball * (r * r * (real)0.4 + h * h / 4 + h * r * (real)0.375);
    return Matrix3(across, 0, 0, 0, along, 0, 0, 0, across);
}

int CollisionTests::CapsuleHalfspace(const CapsuleCollider& capsule, const PlaneCollider& plane, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(isUnit(plane.normal)) || data->contactsLeft <= 0)
    {
        return 0;
    }
    const int atTop = SphereHalfspace(capsule.getTop(), capsule.radius, capsule.pBody, plane, data);
    if (data->contactsLeft <= 0)
    {
        return atTop;
    }
    return atTop + SphereHalfspace(capsule.getBottom(), capsule.radius, capsule.pBody, plane, data);
}

int CollisionTests::CapsuleCapsule(const CapsuleCollider& a, const CapsuleCollider& b, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(&a != &b) || data->contactsLeft <= 0)
    {
        return 0;
    }
    const hull::SegmentPair pair = hull::closestBetween(a.getBottom(), a.getTop(), b.getBottom(), b.getTop());
    if ((pair.first - pair.second).magnitude() >= a.radius + b.radius)
    {
        return 0;
    }
    Contact* first = data->contacts;
    int count = touchAt(a, b, pair.first, first, 0, data);
    // Side by side they touch all the way along, so both ends are needed to keep one lying still on the other
    if (real_abs(a.getAxis(1) * b.getAxis(1)) > (real)0.99)
    {
        count += touchAt(a, b, a.getBottom(), first, count, data);
        count += touchAt(a, b, a.getTop(), first, count, data);
    }
    return count;
}

int CollisionTests::CapsuleSolid(const CapsuleCollider& capsule, const Collider& solid, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(solid.type != ColliderType::Mesh) || data->contactsLeft <= 0)
    {
        return 0;
    }
    const real reach = ShapeQueries::getReach(solid) + ShapeQueries::getReach(capsule);
    if ((solid.getAxis(3) - capsule.getAxis(3)).magnitude() > reach)
    {
        return 0;
    }
    const Vector3 bottom = capsule.getBottom();
    const Vector3 top = capsule.getTop();
    Contact* first = data->contacts;
    int count = touchAt(capsule, solid, bottom, first, 0, data);
    count += touchAt(capsule, solid, top, first, count, data);
    const real deepest = findDeepest(bottom, top, solid);
    constexpr real AT_END = (real)0.02;
    if (deepest > AT_END && deepest < 1 - AT_END)
    {
        count += touchAt(capsule, solid, bottom + (top - bottom) * deepest, first, count, data);
    }
    return count;
}
