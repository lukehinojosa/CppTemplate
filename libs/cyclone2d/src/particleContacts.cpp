#include "particleContacts.h"

#include "core/Assert.h"

using namespace cyclone2d;

namespace
{
    // A cable only pulls when it's too long; a rod pushes when it's too short as well
    enum class LinkKind
    {
        CABLE,
        ROD
    };

    // A contact that brings the particle back to length from the target
    unsigned linkContact(ParticleContact* contact, Particle* a, Particle* b, const Vector2& target, real length, LinkKind kind,
                         real restitution)
    {
        if (!CORE_ASSERT(contact != nullptr && a != nullptr) || !CORE_ASSERT(length >= 0))
        {
            return 0;
        }

        const Vector2 toTarget = target - a->getPosition();
        const real current = toTarget.magnitude();
        if (current == length || (kind == LinkKind::CABLE && current < length) || current <= 0)
        {
            return 0;
        }
        const Vector2 normal = toTarget * (1 / current);
        contact->particle[0] = a;
        contact->particle[1] = b;
        if (current > length)
        {
            contact->contactNormal = normal;
            contact->penetration = current - length;
        }
        else
        {
            contact->contactNormal = -normal;
            contact->penetration = length - current;
        }
        contact->restitution = restitution;
        return 1;
    }
}

void ParticleContact::resolve(real duration)
{
    resolveVelocity(duration);
    resolveInterpenetration();
}

real ParticleContact::calculateSeparatingVelocity() const
{
    if (!CORE_ASSERT(isFinite(contactNormal)))
    {
        return 0;
    }
    if (!CORE_ASSERT(particle[0] != nullptr))
    {
        return 0;
    }
    Vector2 relativeVelocity = particle[0]->getVelocity();
    if (particle[1] != nullptr)
    {
        relativeVelocity -= particle[1]->getVelocity();
    }
    return relativeVelocity.dot(contactNormal);
}

void ParticleContact::resolveVelocity(real duration)
{
    if (!CORE_ASSERT(particle[0] != nullptr) || !CORE_ASSERT(isUnit(contactNormal)))
    {
        return;
    }

    const real separatingVelocity = calculateSeparatingVelocity();
    if (separatingVelocity > 0)
    {
        return;
    }

    real newSepVelocity = -separatingVelocity * restitution;

    // Velocity built up by this frame's acceleration alone is a resting contact, not a bounce
    Vector2 accCausedVelocity = particle[0]->getAcceleration();
    if (particle[1] != nullptr)
    {
        accCausedVelocity -= particle[1]->getAcceleration();
    }
    const real accCausedSepVelocity = accCausedVelocity.dot(contactNormal) * duration;
    if (accCausedSepVelocity < 0)
    {
        newSepVelocity += restitution * accCausedSepVelocity;
        if (newSepVelocity < 0)
        {
            newSepVelocity = 0;
        }
    }

    real totalInverseMass = particle[0]->getInverseMass();
    if (particle[1] != nullptr)
    {
        totalInverseMass += particle[1]->getInverseMass();
    }
    if (totalInverseMass <= 0)
    {
        return;
    }

    const Vector2 impulsePerIMass = contactNormal * ((newSepVelocity - separatingVelocity) / totalInverseMass);
    particle[0]->setVelocity(particle[0]->getVelocity() + impulsePerIMass * particle[0]->getInverseMass());
    if (particle[1] != nullptr)
    {
        particle[1]->setVelocity(particle[1]->getVelocity() - impulsePerIMass * particle[1]->getInverseMass());
    }
}

void ParticleContact::resolveInterpenetration()
{
    if (!CORE_ASSERT(particle[0] != nullptr) || !CORE_ASSERT(isUnit(contactNormal)))
    {
        return;
    }

    particleMovement[0].clear();
    particleMovement[1].clear();
    if (penetration <= 0)
    {
        return;
    }

    real totalInverseMass = particle[0]->getInverseMass();
    if (particle[1] != nullptr)
    {
        totalInverseMass += particle[1]->getInverseMass();
    }
    if (totalInverseMass <= 0)
    {
        return;
    }

    // Each particle moves in proportion to its inverse mass
    const Vector2 movePerIMass = contactNormal * (penetration / totalInverseMass);
    particleMovement[0] = movePerIMass * particle[0]->getInverseMass();
    particle[0]->setPosition(particle[0]->getPosition() + particleMovement[0]);
    if (particle[1] != nullptr)
    {
        particleMovement[1] = movePerIMass * -particle[1]->getInverseMass();
        particle[1]->setPosition(particle[1]->getPosition() + particleMovement[1]);
    }
}

void ParticleContactResolver::resolveContacts(ParticleContact* contactArray, unsigned numContacts, real duration)
{
    if (!CORE_ASSERT(contactArray != nullptr || numContacts == 0) || !CORE_ASSERT(duration >= 0))
    {
        return;
    }
    const unsigned maxIterations = iterations > 0 ? iterations : numContacts * 2;
    for (iterationsUsed = 0; iterationsUsed < maxIterations; iterationsUsed++)
    {
        // The contact closing fastest, or penetrating, goes first
        real max = REAL_MAX;
        unsigned maxIndex = numContacts;
        for (unsigned i = 0; i < numContacts; i++)
        {
            const real sepVel = contactArray[i].calculateSeparatingVelocity();
            if (sepVel < max && (sepVel < 0 || contactArray[i].penetration > 0))
            {
                max = sepVel;
                maxIndex = i;
            }
        }
        if (maxIndex == numContacts)
        {
            break;
        }

        ParticleContact& resolved = contactArray[maxIndex];
        resolved.resolve(duration);
        for (unsigned i = 0; i < numContacts; i++)
        {
            updatePenetration(contactArray[i], resolved);
        }
    }
}

void ParticleContactResolver::updatePenetration(ParticleContact& other, const ParticleContact& resolved)
{
    CORE_ASSERT(isFinite(resolved.particleMovement[0]));
    CORE_ASSERT(isFinite(resolved.particleMovement[1]));
    for (int side = 0; side < 4; side++)
    {
        const int b = side / 2;
        const int m = side % 2;
        if (other.particle[b] == nullptr || other.particle[b] != resolved.particle[m])
        {
            continue;
        }
        const real sign = b == 0 ? (real)-1 : (real)1;
        other.penetration += sign * resolved.particleMovement[m].dot(other.contactNormal);
    }
}

unsigned ParticleCable::addContact(ParticleContact* contact, unsigned limit) const
{
    if (!CORE_ASSERT(particle[0] != nullptr && particle[1] != nullptr))
    {
        return 0;
    }
    if (limit == 0)
    {
        return 0;
    }
    return linkContact(contact, particle[0], particle[1], particle[1]->getPosition(), maxLength, LinkKind::CABLE, restitution);
}

unsigned ParticleRod::addContact(ParticleContact* contact, unsigned limit) const
{
    if (!CORE_ASSERT(particle[0] != nullptr && particle[1] != nullptr))
    {
        return 0;
    }
    if (limit == 0)
    {
        return 0;
    }
    return linkContact(contact, particle[0], particle[1], particle[1]->getPosition(), length, LinkKind::ROD, 0);
}

unsigned ParticleCableConstraint::addContact(ParticleContact* contact, unsigned limit) const
{
    if (!CORE_ASSERT(particle != nullptr))
    {
        return 0;
    }
    if (limit == 0)
    {
        return 0;
    }
    return linkContact(contact, particle, nullptr, anchor, maxLength, LinkKind::CABLE, restitution);
}

unsigned ParticleRodConstraint::addContact(ParticleContact* contact, unsigned limit) const
{
    if (!CORE_ASSERT(particle != nullptr))
    {
        return 0;
    }
    if (limit == 0)
    {
        return 0;
    }
    return linkContact(contact, particle, nullptr, anchor, length, LinkKind::ROD, 0);
}

unsigned ParticleLineContacts::addContact(ParticleContact* contact, unsigned limit) const
{
    if (!CORE_ASSERT(contact != nullptr) || !CORE_ASSERT(isUnit(normal)))
    {
        return 0;
    }
    if (pParticles == nullptr)
    {
        return 0;
    }
    unsigned count = 0;
    for (Particle* pParticle : *pParticles)
    {
        if (count >= limit)
        {
            break;
        }
        const real distance = pParticle->getPosition().dot(normal) - offset;
        if (distance < 0)
        {
            contact->contactNormal = normal;
            contact->particle[0] = pParticle;
            contact->particle[1] = nullptr;
            contact->penetration = -distance;
            contact->restitution = restitution;
            contact++;
            count++;
        }
    }
    return count;
}
