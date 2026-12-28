#include "shapeColumns.h"

#include <algorithm>

#include "core/Assert.h"

using namespace cyclone;

namespace
{
    constexpr real TINY = (real)1e-6;

    void join(ShapeColumns::Column& column, real lowest, real highest)
    {
        CORE_ASSERT(lowest <= highest);
        column.lowest = column.isHit ? std::min(column.lowest, lowest) : lowest;
        column.highest = column.isHit ? std::max(column.highest, highest) : highest;
        column.isHit = true;
    }

    void joinBall(ShapeColumns::Column& column, const Vector3& middle, real radius, real x, real z)
    {
        const real aside = (x - middle.x) * (x - middle.x) + (z - middle.z) * (z - middle.z);
        CORE_ASSERT(aside >= 0);
        if (aside < radius * radius)
        {
            const real half = real_sqrt(radius * radius - aside);
            join(column, middle.y - half, middle.y + half);
        }
    }
}

void ShapeColumns::addSide(const Vector3& normal, const Vector3& on)
{
    CORE_ASSERT(isFinite(on));
    sides.push_back({ normal, normal * on });
}

void ShapeColumns::set(const Collider& collider)
{
    sides.clear();
    radius = 0;
    const Vector3 middle = collider.getAxis(3);
    CORE_ASSERT(isFinite(middle));
    if (collider.type == ColliderType::Sphere)
    {
        radius = static_cast<const SphereCollider&>(collider).radius;
        bottom = middle;
        top = middle;
    }
    else if (collider.type == ColliderType::Capsule)
    {
        const CapsuleCollider& capsule = static_cast<const CapsuleCollider&>(collider);
        radius = capsule.radius;
        bottom = capsule.getBottom();
        top = capsule.getTop();
    }
    else if (collider.type == ColliderType::Box)
    {
        const Vector3& half = static_cast<const BoxCollider&>(collider).halfSize;
        for (int i = 0; i < 6; i++)
        {
            const Vector3 way = collider.getAxis(i / 2) * (i % 2 == 0 ? (real)1 : (real)-1);
            addSide(way, middle + way * (i / 2 == 0 ? half.x : (i / 2 == 1 ? half.y : half.z)));
        }
    }
    else if (collider.type == ColliderType::Convex)
    {
        for (const ConvexCollider::Face& face : static_cast<const ConvexCollider&>(collider).getFaces())
        {
            const Vector3 way = collider.transform.transformDirection(face.normal);
            addSide(way, middle + way * face.offset);
        }
    }
    CORE_ASSERT(radius >= 0);
}

ShapeColumns::Column ShapeColumns::find(real x, real z) const
{
    if (!sides.empty())
    {
        return findBetweenSides(x, z);
    }
    CORE_ASSERT(radius >= 0);
    return radius > 0 ? findInCapsule(x, z) : Column();
}

ShapeColumns::Column ShapeColumns::findBetweenSides(real x, real z) const
{
    real lowest = -REAL_MAX;
    real highest = REAL_MAX;
    CORE_ASSERT(!sides.empty());
    for (const Side& side : sides)
    {
        const real left = side.offset - side.normal.x * x - side.normal.z * z;
        if (side.normal.y > TINY)
        {
            highest = std::min(highest, left / side.normal.y);
        }
        else if (side.normal.y < -TINY)
        {
            lowest = std::max(lowest, left / side.normal.y);
        }
        else if (left < 0)
        {
            return {};
        }
    }
    if (lowest >= highest)
    {
        return {};
    }
    CORE_ASSERT(lowest > -REAL_MAX && highest < REAL_MAX);
    return { true, lowest, highest };
}

ShapeColumns::Column ShapeColumns::findInCapsule(real x, real z) const
{
    Column column;
    joinBall(column, bottom, radius, x, z);
    joinBall(column, top, radius, x, z);
    const Vector3 along = top - bottom;
    const real length = along.magnitude();
    CORE_ASSERT(radius > 0);
    if (length < TINY)
    {
        return column;
    }
    // The straight part between the two, as if it went on forever
    const Vector3 axis = along * (1 / length);
    const Vector3 start = Vector3(x, 0, z) - bottom;
    const Vector3 flatStart = start - axis * (start * axis);
    const Vector3 flatWay = Vector3(0, 1, 0) - axis * axis.y;
    const real a = flatWay.squareMagnitude();
    const real b = flatStart * flatWay;
    const real inside = b * b - a * (flatStart.squareMagnitude() - radius * radius);
    if (a < TINY || inside < 0)
    {
        return column; // Upright, so its ends are over all of it
    }
    for (const real side : { (real)-1, (real)1 })
    {
        const real y = (-b + side * real_sqrt(inside)) / a;
        const real reached = (start + Vector3(0, y, 0)) * axis;
        if (reached >= 0 && reached <= length)
        {
            join(column, y, y);
        }
    }
    CORE_ASSERT(!column.isHit || column.lowest <= column.highest);
    return column;
}
