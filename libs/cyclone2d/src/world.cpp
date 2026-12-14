#include "world.h"

#include <algorithm>
#include <cmath>
#include <functional>

#include "core/Assert.h"

using namespace cyclone2d;

namespace
{
    // Nothing to do when neither side can move, or both are asleep
    bool worthTesting(const Collider& a, const Collider& b)
    {
        if (!CORE_ASSERT(&a != &b))
        {
            return false;
        }

        const RigidBody* bodyA = a.pBody;
        const RigidBody* bodyB = b.pBody;
        if (bodyA != nullptr && bodyA == bodyB)
        {
            return false;
        }
        const bool movesA = bodyA != nullptr && bodyA->hasFiniteMass();
        const bool movesB = bodyB != nullptr && bodyB->hasFiniteMass();
        if (!movesA && !movesB)
        {
            return false;
        }
        const bool awakeA = movesA && bodyA->isAwake();
        const bool awakeB = movesB && bodyB->isAwake();
        return awakeA || awakeB;
    }

    // Planes reach everywhere; other shapes are skipped when their bounding circles are apart
    bool mightTouch(const Collider& a, const Collider& b)
    {
        const real reachA = a.getBoundingRadius();
        const real reachB = b.getBoundingRadius();
        if (reachA < 0 || reachB < 0)
        {
            return true;
        }
        const real reach = reachA + reachB;
        return (a.getPosition() - b.getPosition()).squareMagnitude() <= reach * reach;
    }
}

World::World(unsigned maxContacts) : contacts(maxContacts > 0 ? maxContacts : 1)
{
}

void World::integrate(real duration)
{
    if (!CORE_ASSERT(std::isfinite(duration) && duration >= 0))
    {
        return;
    }
    for (RigidBody* pBody : bodies)
    {
        if (pBody->hasFiniteMass())
        {
            pBody->integrate(duration, FallingAsleep::PREVENTED);
        }
    }
}

unsigned World::generateContacts()
{
    if (!CORE_ASSERT(!contacts.empty()))
    {
        return 0;
    }

    for (Collider* pCollider : colliders)
    {
        CORE_ASSERT(pCollider != nullptr);
        pCollider->updateInternals();
    }

    // Pairs of sleeping bodies aren't tested, so a sleeper touched by an awake body is woken and the contacts found
    // again; otherwise it would be pushed into its sleeping neighbours with no contact to stop it
    unsigned count = 0;
    for (std::size_t pass = 0; pass <= bodies.size(); pass++)
    {
        count = generateContactsOnce();
        if (!wakeTouchedSleepers(count))
        {
            break;
        }
    }
    return count;
}

bool World::wakeTouchedSleepers(unsigned count)
{
    if (!CORE_ASSERT(count <= contacts.size()))
    {
        return false;
    }

    bool woke = false;
    for (unsigned c = 0; c < count; c++)
    {
        RigidBody* pA = contacts[c].body[0];
        RigidBody* pB = contacts[c].body[1];
        if (pA == nullptr || pB == nullptr || !pA->hasFiniteMass() || !pB->hasFiniteMass() || pA->isAwake() == pB->isAwake())
        {
            continue;
        }
        (pA->isAwake() ? pB : pA)->setAwake(true);
        woke = true;
    }
    return woke;
}

unsigned World::generateContactsOnce()
{
    if (!CORE_ASSERT(!contacts.empty()) || !CORE_ASSERT(friction >= 0 && restitution >= 0))
    {
        return 0;
    }

    CollisionData data;
    data.contactArray = contacts.data();
    data.friction = friction;
    data.restitution = restitution;
    data.reset((int)contacts.size());
    pairsTested = 0;

    for (std::size_t i = 0; i < colliders.size() && data.contactsLeft > 0; i++)
    {
        for (std::size_t j = i + 1; j < colliders.size() && data.contactsLeft > 0; j++)
        {
            const Collider& a = *colliders[i];
            const Collider& b = *colliders[j];
            if (!worthTesting(a, b) || !mightTouch(a, b) || joined(a.pBody, b.pBody))
            {
                continue;
            }
            pairsTested++;
            CollisionTests::Generate(a, b, &data);
        }
    }

    for (ContactGenerator* pGenerator : contactGenerators)
    {
        if (data.contactsLeft <= 0)
        {
            break;
        }
        const unsigned used = pGenerator->addContact(data.contacts, (unsigned)data.contactsLeft);
        if (!CORE_ASSERT(used <= (unsigned)data.contactsLeft))
        {
            break;
        }
        data.addContacts((int)used);
    }
    return (unsigned)data.contactCount;
}

void World::runPhysics(real duration)
{
    if (!CORE_ASSERT(std::isfinite(duration) && duration >= 0))
    {
        return;
    }
    // Room for the most there could be, so a step only allocates after something is added
    resolver.reserve(contacts.size());
    activeJoints.reserve(joints.size());
    forces.updateForces(duration);
    integrate(duration);
    contactCount = generateContacts();
    resolver.resolveContacts(contacts.data(), contactCount, duration);
    CORE_ASSERT(contactCount <= contacts.size());
    solveJoints();
    updateSleep();
}

void World::solveJoints()
{
    CORE_ASSERT(jointPositionIterations > 0 || jointVelocityIterations > 0);
    activeJoints.clear();
    for (const Joint* pJoint : joints)
    {
        if (pJoint->prepare())
        {
            activeJoints.push_back(pJoint);
        }
    }
    for (unsigned i = 0; i < jointVelocityIterations; i++)
    {
        for (const Joint* pJoint : activeJoints)
        {
            pJoint->solveVelocity();
        }
    }

    // Each pass works from where the bodies are now, so it converges even when they have turned a long way
    for (unsigned i = 0; i < jointPositionIterations; i++)
    {
        real worst = 0;
        for (const Joint* pJoint : activeJoints)
        {
            worst = std::max(worst, pJoint->solvePosition() - pJoint->error);
        }
        CORE_ASSERT(std::isfinite(worst));
        if (worst < (real)0.0005)
        {
            break;
        }
    }
}

bool World::joined(const RigidBody* a, const RigidBody* b) const
{
    if (a == nullptr || b == nullptr)
    {
        return false;
    }
    CORE_ASSERT(a != b);
    for (const Joint* pJoint : joints)
    {
        if ((pJoint->body[0] == a && pJoint->body[1] == b) || (pJoint->body[0] == b && pJoint->body[1] == a))
        {
            return true;
        }
    }
    return false;
}

int World::indexOf(const RigidBody* body) const
{
    const auto found = std::lower_bound(bodyIndices.begin(), bodyIndices.end(), body,
                                        [](const BodyIndex& entry, const RigidBody* wanted) { return std::less<>()(entry.body, wanted); });
    return found != bodyIndices.end() && found->body == body ? found->index : -1;
}

int World::islandOf(int index)
{
    if (!CORE_ASSERT(index >= 0 && index < (int)islands.size()))
    {
        return 0;
    }
    for (std::size_t steps = 0; steps < islands.size() && islands[index] != index; steps++)
    {
        islands[index] = islands[islands[index]]; // Shortens the way for next time
        index = islands[index];
    }
    CORE_ASSERT(islands[index] == index);
    return index;
}

void World::joinBodies(const RigidBody* a, const RigidBody* b)
{
    if (!CORE_ASSERT(a != b || a == nullptr))
    {
        return;
    }
    if (a == nullptr || b == nullptr || !a->hasFiniteMass() || !b->hasFiniteMass())
    {
        return;
    }
    const int indexA = indexOf(a);
    const int indexB = indexOf(b);
    if (indexA >= 0 && indexB >= 0)
    {
        islands[islandOf(indexA)] = islandOf(indexB);
    }
}

void World::joinIslands()
{
    bodyIndices.clear();
    islands.clear();
    for (int i = 0; i < (int)bodies.size(); i++)
    {
        bodyIndices.push_back(BodyIndex{ bodies[i], i });
        islands.push_back(i);
    }
    std::sort(bodyIndices.begin(), bodyIndices.end(), [](const BodyIndex& a, const BodyIndex& b) { return std::less<>()(a.body, b.body); });

    CORE_ASSERT(contactCount <= contacts.size());
    for (unsigned c = 0; c < contactCount; c++)
    {
        joinBodies(contacts[c].body[0], contacts[c].body[1]);
    }
    for (const Joint* pJoint : joints)
    {
        CORE_ASSERT(pJoint != nullptr);
        joinBodies(pJoint->body[0], pJoint->body[1]);
    }
}

void World::updateSleep()
{
    CORE_ASSERT(contactCount <= contacts.size());
    joinIslands();

    // An island sleeps only when every awake body in it wants to
    restless.assign(bodies.size(), 0);
    CORE_ASSERT(islands.size() == bodies.size());
    for (int i = 0; i < (int)bodies.size(); i++)
    {
        const RigidBody* pBody = bodies[i];
        if (pBody->hasFiniteMass() && pBody->isAwake() && !pBody->wantsToSleep())
        {
            restless[islandOf(i)] = 1;
        }
    }
    for (int i = 0; i < (int)bodies.size(); i++)
    {
        RigidBody* pBody = bodies[i];
        if (pBody->hasFiniteMass() && pBody->isAwake() && !restless[islandOf(i)])
        {
            pBody->setAwake(false);
        }
    }
}

unsigned World::getAwakeCount() const
{
    unsigned count = 0;
    for (const RigidBody* pBody : bodies)
    {
        if (pBody->hasFiniteMass() && pBody->isAwake())
        {
            count++;
        }
    }
    CORE_ASSERT(count <= bodies.size());
    return count;
}

Collider* World::findColliderAt(const Vector2& worldPoint) const
{
    if (!CORE_ASSERT(isFinite(worldPoint)))
    {
        return nullptr;
    }
    for (Collider* pCollider : colliders)
    {
        if (pCollider->type != ColliderType::Plane && pCollider->containsPoint(worldPoint))
        {
            return pCollider;
        }
    }
    return nullptr;
}
