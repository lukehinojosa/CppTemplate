#include "particleForces.h"

#include <algorithm>

#include "core/Assert.h"

using namespace cyclone2d;

namespace
{
    Vector2 springForce(const Vector2& position, const Vector2& velocity, const Vector2& otherPosition, const Vector2& otherVelocity,
                        real springConstant, real restLength, real damping, SpringKind kind)
    {
        if (!CORE_ASSERT(restLength >= 0) || !CORE_ASSERT(isFinite(position) && isFinite(otherPosition)))
        {
            return Vector2();
        }
        const Vector2 delta = position - otherPosition;
        const real length = delta.magnitude();
        if (length <= 0 || (kind == SpringKind::BUNGEE && length <= restLength))
        {
            return Vector2();
        }
        const Vector2 direction = delta * (1 / length);
        const real separatingSpeed = (velocity - otherVelocity).dot(direction);
        return direction * (-springConstant * (length - restLength) - damping * separatingSpeed);
    }
}

void ParticleForceRegistry::add(Particle* particle, ParticleForceGenerator* generator)
{
    if (!CORE_ASSERT(particle != nullptr) || !CORE_ASSERT(generator != nullptr))
    {
        return;
    }
    registrations.push_back(Registration{ particle, generator });
}

void ParticleForceRegistry::remove(Particle* particle, ParticleForceGenerator* generator)
{
    if (!CORE_ASSERT(particle != nullptr) || !CORE_ASSERT(generator != nullptr))
    {
        return;
    }
    const auto itFound = std::find_if(registrations.begin(), registrations.end(), [particle, generator](const Registration& r)
    { return r.particle == particle && r.generator == generator; });
    if (itFound != registrations.end())
    {
        registrations.erase(itFound);
    }
}

void ParticleForceRegistry::updateForces(real duration)
{
    if (!CORE_ASSERT(duration >= 0))
    {
        return;
    }
    for (const Registration& r : registrations)
    {
        if (!CORE_ASSERT(r.particle != nullptr) || !CORE_ASSERT(r.generator != nullptr))
        {
            return;
        }
        r.generator->updateForce(r.particle, duration);
    }
}

void ParticleGravity::updateForce(Particle* particle, real)
{
    if (!CORE_ASSERT(isFinite(gravity)))
    {
        return;
    }
    if (!CORE_ASSERT(particle != nullptr))
    {
        return;
    }
    if (!particle->hasFiniteMass())
    {
        return;
    }
    particle->addForce(gravity * particle->getMass());
}

void ParticleDrag::updateForce(Particle* particle, real)
{
    if (!CORE_ASSERT(particle != nullptr) || !CORE_ASSERT(k1 >= 0 && k2 >= 0))
    {
        return;
    }
    const Vector2 velocity = particle->getVelocity();
    const real speed = velocity.magnitude();
    if (speed <= 0)
    {
        return;
    }
    const real drag = k1 * speed + k2 * speed * speed;
    particle->addForce(velocity * (-drag / speed));
}

void ParticleSpring::updateForce(Particle* particle, real)
{
    if (!CORE_ASSERT(particle != nullptr) || !CORE_ASSERT(other != nullptr))
    {
        return;
    }
    particle->addForce(springForce(particle->getPosition(), particle->getVelocity(), other->getPosition(), other->getVelocity(),
                                   springConstant, restLength, damping, kind));
}

void ParticleAnchoredSpring::updateForce(Particle* particle, real)
{
    if (!CORE_ASSERT(particle != nullptr) || !CORE_ASSERT(anchor != nullptr))
    {
        return;
    }
    particle->addForce(
        springForce(particle->getPosition(), particle->getVelocity(), *anchor, Vector2(), springConstant, restLength, damping, kind));
}

void ParticleBuoyancy::updateForce(Particle* particle, real)
{
    if (!CORE_ASSERT(particle != nullptr) || !CORE_ASSERT(maxDepth > 0))
    {
        return;
    }
    const real depth = particle->getPosition().y;
    if (depth >= waterHeight + maxDepth)
    {
        return;
    }

    // Rises in a straight line from nothing at maxDepth above the surface to fully under at maxDepth below it
    real submerged = (waterHeight + maxDepth - depth) / (2 * maxDepth);
    submerged = std::min(submerged, (real)1);
    particle->addForce(Vector2(0, liquidDensity * volume * gravity * submerged));
}
