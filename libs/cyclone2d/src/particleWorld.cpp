#include "particleWorld.h"

#include "core/Assert.h"

using namespace cyclone2d;

ParticleWorld::ParticleWorld(unsigned maxContacts, unsigned iterations)
    : resolver(iterations), contacts(maxContacts > 0 ? maxContacts : 1), autoIterations(iterations == 0)
{
}

unsigned ParticleWorld::generateContacts()
{
    if (!CORE_ASSERT(!contacts.empty()))
    {
        return 0;
    }

    unsigned limit = (unsigned)contacts.size();
    ParticleContact* next = contacts.data();
    for (ParticleContactGenerator* pGenerator : contactGenerators)
    {
        const unsigned used = pGenerator->addContact(next, limit);
        if (!CORE_ASSERT(used <= limit))
        {
            break;
        }
        limit -= used;
        next += used;
        if (limit == 0)
        {
            break;
        }
    }
    return (unsigned)contacts.size() - limit;
}

void ParticleWorld::integrate(real duration)
{
    if (!CORE_ASSERT(duration >= 0))
    {
        return;
    }
    for (Particle* pParticle : particles)
    {
        if (!CORE_ASSERT(pParticle != nullptr))
        {
            return;
        }
        pParticle->integrate(duration);
    }
}

void ParticleWorld::runPhysics(real duration)
{
    if (!CORE_ASSERT(duration >= 0) || !CORE_ASSERT(!contacts.empty()))
    {
        return;
    }

    forces.updateForces(duration);
    integrate(duration);
    contactCount = generateContacts();
    if (contactCount > 0)
    {
        if (autoIterations)
        {
            resolver.setIterations(contactCount * 2);
        }
        resolver.resolveContacts(contacts.data(), contactCount, duration);
    }
}
