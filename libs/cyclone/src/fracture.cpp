#include "fracture.h"

#include <algorithm>

#include "core/Assert.h"

using namespace cyclone;

namespace
{
    // The pieces along one axis: [-h, cut] and [cut, h], or the whole span if a piece would be too thin
    int splitAxis(real half, real cut, real minHalfSize, real low[2], real high[2])
    {
        if (!CORE_ASSERT(half > 0) || !CORE_ASSERT(cut >= -half && cut <= half))
        {
            return 0;
        }

        const real minimum = minHalfSize * 2;
        if (cut - -half < minimum || half - cut < minimum)
        {
            low[0] = -half;
            high[0] = half;
            return 1;
        }
        low[0] = -half;
        high[0] = cut;
        low[1] = cut;
        high[1] = half;
        return 2;
    }

    // One piece, moving as that part of the whole box did, so a spinning box flies apart the right way
    BoxFragment makeFragment(const RigidBody& body, const Vector3& half, const Vector3& localCentre, real mass)
    {
        CORE_ASSERT(half.x > 0 && half.y > 0 && half.z > 0);
        CORE_ASSERT(mass >= 0);
        BoxFragment fragment;
        fragment.halfSize = half;
        fragment.position = body.getPointInWorldSpace(localCentre);
        fragment.orientation = body.getOrientation();
        fragment.mass = mass;
        fragment.inertiaTensor.setBlockInertiaTensor(half, mass);
        fragment.angularVelocity = body.getAngularVelocity();
        fragment.linearVelocity = body.getLinearVelocity() + body.getAngularVelocity() % (fragment.position - body.getPosition());
        return fragment;
    }
}

BoxFragments cyclone::fractureBox(const RigidBody& body, const Vector3& halfSize, const Vector3& localImpactPoint, real minHalfSize,
                                  real burstSpeed)
{
    BoxFragments fragments;
    if (!CORE_ASSERT(halfSize.x > 0 && halfSize.y > 0 && halfSize.z > 0) || !CORE_ASSERT(minHalfSize >= 0))
    {
        return fragments;
    }

    const Vector3 cut(std::clamp(localImpactPoint.x, -halfSize.x, halfSize.x), std::clamp(localImpactPoint.y, -halfSize.y, halfSize.y),
                      std::clamp(localImpactPoint.z, -halfSize.z, halfSize.z));
    real xLow[2] = { 0, 0 };
    real xHigh[2] = { 0, 0 };
    real yLow[2] = { 0, 0 };
    real yHigh[2] = { 0, 0 };
    real zLow[2] = { 0, 0 };
    real zHigh[2] = { 0, 0 };
    const int nx = splitAxis(halfSize.x, cut.x, minHalfSize, xLow, xHigh);
    const int ny = splitAxis(halfSize.y, cut.y, minHalfSize, yLow, yHigh);
    const int nz = splitAxis(halfSize.z, cut.z, minHalfSize, zLow, zHigh);
    const real totalVolume = 8 * halfSize.x * halfSize.y * halfSize.z;
    const real totalMass = body.hasFiniteMass() ? body.getMass() : 0;
    const Vector3 impactWorld = body.getPointInWorldSpace(cut);

    for (int piece = 0; piece < nx * ny * nz; piece++)
    {
        const int ix = piece / (ny * nz);
        const int iy = piece / nz % ny;
        const int iz = piece % nz;
        const Vector3 half((xHigh[ix] - xLow[ix]) * (real)0.5, (yHigh[iy] - yLow[iy]) * (real)0.5, (zHigh[iz] - zLow[iz]) * (real)0.5);
        const Vector3 localCentre((xHigh[ix] + xLow[ix]) * (real)0.5, (yHigh[iy] + yLow[iy]) * (real)0.5,
                                  (zHigh[iz] + zLow[iz]) * (real)0.5);
        const real mass = totalMass * (8 * half.x * half.y * half.z) / totalVolume;
        BoxFragment fragment = makeFragment(body, half, localCentre, mass);
        const Vector3 away = fragment.position - impactWorld;
        if (burstSpeed > 0 && away.squareMagnitude() > 0)
        {
            fragment.linearVelocity += away.unit() * burstSpeed;
        }
        if (!fragments.push(fragment))
        {
            break;
        }
    }
    return fragments;
}
