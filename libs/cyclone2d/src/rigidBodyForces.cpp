#include "rigidBodyForces.h"

#include <algorithm>

#include "core/Assert.h"

using namespace cyclone2d;

void RigidBodyForceRegistry::add(RigidBody* body, RigidBodyForceGenerator* generator)
{
    if (!CORE_ASSERT(body != nullptr) || !CORE_ASSERT(generator != nullptr))
    {
        return;
    }
    registrations.push_back(Registration{ body, generator });
}

void RigidBodyForceRegistry::remove(RigidBody* body, RigidBodyForceGenerator* generator)
{
    if (!CORE_ASSERT(body != nullptr) || !CORE_ASSERT(generator != nullptr))
    {
        return;
    }
    const auto itFound = std::find_if(registrations.begin(), registrations.end(),
                                      [body, generator](const Registration& r) { return r.body == body && r.generator == generator; });
    if (itFound != registrations.end())
    {
        registrations.erase(itFound);
    }
}

void RigidBodyForceRegistry::updateForces(real duration)
{
    if (!CORE_ASSERT(duration >= 0))
    {
        return;
    }
    for (const Registration& r : registrations)
    {
        if (!CORE_ASSERT(r.body != nullptr) || !CORE_ASSERT(r.generator != nullptr))
        {
            return;
        }
        r.generator->updateForce(r.body, duration);
    }
}

void RigidBodyGravity::updateForce(RigidBody* body, real)
{
    if (!CORE_ASSERT(body != nullptr) || !CORE_ASSERT(isFinite(gravity)))
    {
        return;
    }
    if (!body->hasFiniteMass())
    {
        return;
    }
    body->addForce(gravity * body->getMass());
}

void RigidBodySpring::updateForce(RigidBody* body, real)
{
    if (!CORE_ASSERT(body != nullptr) || !CORE_ASSERT(restLength >= 0))
    {
        return;
    }

    const Vector2 lws = body->getPointInWorldSpace(connectionPoint);
    const Vector2 ows = other != nullptr ? other->getPointInWorldSpace(otherConnectionPoint) : otherConnectionPoint;
    const Vector2 delta = lws - ows;
    const real length = delta.magnitude();
    if (length <= 0)
    {
        return;
    }
    const Vector2 direction = delta * (1 / length);

    Vector2 relativeVelocity = body->getVelocityAtPoint(lws);
    if (other != nullptr)
    {
        relativeVelocity -= other->getVelocityAtPoint(ows);
    }
    const real magnitude = -springConstant * (length - restLength) - damping * relativeVelocity.dot(direction);
    body->addForceAtPoint(direction * magnitude, lws);
}

void RigidBodyBuoyancy::updateForce(RigidBody* body, real)
{
    if (!CORE_ASSERT(body != nullptr) || !CORE_ASSERT(maxDepth > 0))
    {
        return;
    }
    const real depth = body->getPointInWorldSpace(centreOfBuoyancy).y;
    if (depth >= waterHeight + maxDepth)
    {
        return;
    }
    real submerged = (waterHeight + maxDepth - depth) / (2 * maxDepth);
    submerged = std::min(submerged, (real)1);
    body->addForceAtBodyPoint(Vector2(0, liquidDensity * volume * gravity * submerged), centreOfBuoyancy);
}
