#include "world.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <functional>

#include "core/Assert.h"
#include "shapeQueries.h"

using namespace cyclone;

namespace
{
    // Pairs of shapes to remember an axis for, as a power of two, and how many places each one may go
    constexpr std::size_t SAT_CACHES = 8192;
    constexpr std::size_t SAT_PLACES = 8;

    // A body of infinite mass that the game is moving, such as a lift, which wakes what it touches
    bool isCarried(const RigidBody* body)
    {
        return body != nullptr && !body->hasFiniteMass() &&
               (body->getLinearVelocity().squareMagnitude() > 0 || body->getAngularVelocity().squareMagnitude() > 0);
    }

    std::pair<const RigidBody*, const RigidBody*> sortPair(const RigidBody* a, const RigidBody* b)
    {
        CORE_ASSERT(a != nullptr && b != nullptr);
        return std::less<>()(b, a) ? std::pair(b, a) : std::pair(a, b);
    }

    // Nothing to do when neither side can move, or both are asleep
    bool worthTesting(const Collider& a, const Collider& b)
    {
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
        CORE_ASSERT(bodyA != bodyB);
        const bool awakeA = movesA && bodyA->isAwake();
        const bool awakeB = movesB && bodyB->isAwake();
        return awakeA || awakeB || isCarried(bodyA) || isCarried(bodyB);
    }

    bool usesSat(const Collider& collider)
    {
        return collider.type == ColliderType::Box || collider.type == ColliderType::Convex;
    }
}

World::World(unsigned maxContacts) : contacts(maxContacts > 0 ? maxContacts : 1), satCaches(SAT_CACHES)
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

void World::testPair(Collider& a, Collider& b, CollisionData& data)
{
    if (!CORE_ASSERT(&a != &b) || !CORE_ASSERT(data.contactsLeft >= 0))
    {
        return;
    }
    if (!canTouch(a, b) || noteTrigger(a, b) || !worthTesting(a, b) || joined(a.pBody, b.pBody) || isThroughPlatform(a, b))
    {
        return;
    }
    pairsTested++;
    SatCache* cache = useCoherence && usesSat(a) && usesSat(b) ? findSatCache(a, b) : nullptr;
    CollisionTests::Generate(a, b, &data, cache);
    if (cache != nullptr && cache->lastTestHit)
    {
        coherenceHits++;
    }
}

void World::clearCoherence()
{
    satCaches.assign(SAT_CACHES, SatEntry());
}

SatCache* World::findSatCache(const Collider& a, const Collider& b)
{
    const std::uint64_t ka = (std::uint64_t)(std::uintptr_t)&a;
    const std::uint64_t kb = (std::uint64_t)(std::uintptr_t)&b;
    const std::uint64_t key = (ka * 0x9E3779B97F4A7C15ull) ^ kb;
    const std::size_t first = (std::size_t)((key * 0x9E3779B97F4A7C15ull) >> 40);
    if (!CORE_ASSERT(satCaches.size() == SAT_CACHES) || !CORE_ASSERT(&a != &b))
    {
        return nullptr;
    }

    for (std::size_t i = 0; i < SAT_PLACES; i++)
    {
        SatEntry& entry = satCaches[(first + i) % SAT_CACHES];
        if (entry.key == key)
        {
            return &entry.cache;
        }
        if (entry.key == 0)
        {
            entry.key = key;
            return &entry.cache;
        }
    }
    // Every place is taken, most likely by pairs that moved apart long ago
    SatEntry& entry = satCaches[(first + (std::size_t)(key % SAT_PLACES)) % SAT_CACHES];
    entry = SatEntry{ key, SatCache() };
    return &entry.cache;
}

void World::reserveSpace()
{
    resolver.reserve(resolverType == Resolver::SEQUENTIAL ? contacts.size() : 0);
    simultaneousResolver.reserve(resolverType == Resolver::SIMULTANEOUS ? contacts.size() : 0);
    activeJoints.reserve(joints.size());
    joinedBodies.reserve(joints.size());
    if (colliders.size() <= reservedObjects && broadPhase == reservedBroadPhase)
    {
        return;
    }

    // Rounded up, so adding objects one at a time doesn't do this every time
    constexpr std::size_t SMALLEST = 64;
    const std::size_t room = std::bit_ceil(std::max(colliders.size(), SMALLEST));
    items.reserve(room);
    for (std::vector<TriggerTouch>* pList : { &inside, &wasInside, &entered, &left })
    {
        pList->reserve(room);
    }
    planes.reserve(room);
    switch (broadPhase)
    {
    case BroadPhase::ALL_PAIRS:
        break;
    case BroadPhase::BOUNDING_VOLUME_HIERARCHY:
        hierarchy.reserve((int)room);
        break;
    case BroadPhase::MULTI_RESOLUTION_MAP:
        multiResolution.reserve((int)room);
        break;
    case BroadPhase::BSP_TREE:
        bspTree.reserve((int)room);
        break;
    }
    reservePairs(room);
    reservedObjects = room;
    reservedBroadPhase = broadPhase;
    CORE_ASSERT(colliders.size() <= reservedObjects);
}

void World::reservePairs(std::size_t numObjects)
{
    CORE_ASSERT(numObjects > 0);
    // Every pair there could be, or far more neighbours each than fit around an object in a large world
    constexpr std::size_t NEIGHBOURS = 32;
    const std::size_t everyPair = numObjects * (numObjects - 1) / 2;
    pairs.reserve(broadPhase == BroadPhase::ALL_PAIRS ? everyPair : std::min(everyPair, numObjects * NEIGHBOURS));
    CORE_ASSERT(pairs.capacity() > 0);
}

void World::findPairs()
{
    CORE_ASSERT(pairs.empty() || !colliders.empty());
    // Planes have no bounding sphere, so they're tested against everything; the rest go through the broad phase
    pairs.clear();
    items.clear();
    planes.clear();
    for (int i = 0; i < (int)colliders.size(); i++)
    {
        const real reach = ShapeQueries::getReach(*colliders[i]);
        if (reach < 0)
        {
            planes.push_back(i);
        }
        else
        {
            items.push_back(BroadPhaseItem{ i, colliders[i]->getAxis(3), reach });
        }
    }
    CORE_ASSERT(items.size() + planes.size() == colliders.size());

    switch (broadPhase)
    {
    case BroadPhase::ALL_PAIRS:
        for (std::size_t i = 0; i < items.size(); i++)
        {
            for (std::size_t j = i + 1; j < items.size(); j++)
            {
                pairs.push_back(PotentialContact{ items[i].id, items[j].id });
            }
        }
        break;
    case BroadPhase::BOUNDING_VOLUME_HIERARCHY:
        hierarchy.clear();
        for (const BroadPhaseItem& item : items)
        {
            hierarchy.insert(item.id, BoundingSphere(item.center, item.radius));
        }
        hierarchy.getPotentialContacts(pairs);
        break;
    case BroadPhase::MULTI_RESOLUTION_MAP:
        multiResolution.clear();
        for (const BroadPhaseItem& item : items)
        {
            multiResolution.insert(item);
        }
        multiResolution.getPotentialContacts(pairs);
        break;
    case BroadPhase::BSP_TREE:
        bspTree.build(items, bspPlanes);
        bspTree.getPotentialContacts(pairs);
        break;
    }
    addPlanePairs();
}

void World::addPlanePairs()
{
    CORE_ASSERT(planes.size() <= colliders.size());
    for (int plane : planes)
    {
        CORE_ASSERT(plane >= 0 && plane < (int)colliders.size());
        for (int i = 0; i < (int)colliders.size(); i++)
        {
            if (i != plane)
            {
                pairs.push_back(PotentialContact{ std::min(plane, i), std::max(plane, i) });
            }
        }
    }
}

unsigned World::generateContacts()
{
    if (!CORE_ASSERT(!contacts.empty()))
    {
        return 0;
    }

    updateColliders();
    findJoined();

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
        const bool isLifted = (isCarried(pA) && pB != nullptr && !pB->isAwake()) || (isCarried(pB) && pA != nullptr && !pA->isAwake());
        if (isLifted)
        {
            (isCarried(pA) ? pB : pA)->setAwake(true);
            woke = true;
            continue;
        }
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
    coherenceHits = 0;
    inside.clear();

    findPairs();
    for (const PotentialContact& pair : pairs)
    {
        if (data.contactsLeft <= 0)
        {
            break;
        }
        // Lower index first, so contacts come out the same whichever broad phase found the pair
        testPair(*colliders[pair.a], *colliders[pair.b], data);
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

    stepTime = duration;
    reserveSpace();
    forces.updateForces(duration);
    integrate(duration);
    contactCount = generateContacts();
    measureContacts();
    if (resolverType == Resolver::SIMULTANEOUS)
    {
        solveTogether(duration);
    }
    else
    {
        resolver.resolveContacts(contacts.data(), contactCount, duration);
        prepareJoints(duration);
        for (unsigned i = 0; i < jointVelocityIterations; i++)
        {
            solveJointVelocities();
        }
    }
    CORE_ASSERT(contactCount <= contacts.size());
    solveJointPositions();
    updateSleep();
    updateColliders(); // Solving moved some, and anyone asking about the world wants them where they are now
    compareTriggers();
}

void World::measureContacts()
{
    CORE_ASSERT(contactCount <= contacts.size());
    CORE_ASSERT(contacts.empty() || contactCount == 0 || isUnit(contacts.front().normal));
    for (Contact& contact : std::span(contacts.data(), contactCount))
    {
        real apart = 0;
        for (int i = 0; i < 2; i++)
        {
            const RigidBody* pBody = contact.body[i];
            if (pBody != nullptr)
            {
                const Vector3 velocity = pBody->getLinearVelocity() + (pBody->getAngularVelocity() % (contact.point - pBody->getPosition()));
                apart += (velocity * contact.normal) * (real)(i == 0 ? 1 : -1);
            }
        }
        contact.speed = std::max(-apart, (real)0);
        CORE_ASSERT(contact.speed >= 0);
    }
}

void World::solveTogether(real duration)
{
    CORE_ASSERT(contactCount <= contacts.size());
    CORE_ASSERT(duration >= 0);
    prepareJoints(duration);
    simultaneousResolver.prepare(contacts.data(), contactCount, duration);
    // Contacts go last, so nothing is left sinking into the ground
    const unsigned passes = std::max(simultaneousResolver.iterations, jointVelocityIterations);
    for (unsigned toGo = passes; toGo > 0; toGo--)
    {
        if (toGo <= jointVelocityIterations)
        {
            solveJointVelocities();
        }
        if (toGo <= simultaneousResolver.iterations)
        {
            simultaneousResolver.solve();
        }
    }
    simultaneousResolver.finish();
}

void World::prepareJoints(real duration)
{
    CORE_ASSERT(jointPositionIterations > 0 || jointVelocityIterations > 0);
    activeJoints.clear();
    for (Joint* pJoint : joints)
    {
        if (pJoint->prepare())
        {
            pJoint->prepareHolding();
            pJoint->prepareTurning(duration);
            activeJoints.push_back(pJoint);
        }
    }
}

void World::solveJointVelocities()
{
    CORE_ASSERT(activeJoints.size() <= joints.size());
    for (Joint* pJoint : activeJoints)
    {
        pJoint->solveTurning();
        pJoint->solveVelocity();
    }
}

void World::solveJointPositions()
{
    CORE_ASSERT(activeJoints.size() <= joints.size());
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

void World::findJoined()
{
    joinedBodies.clear();
    for (const Joint* pJoint : joints)
    {
        CORE_ASSERT(pJoint != nullptr);
        if (pJoint->body[0] != nullptr && pJoint->body[1] != nullptr)
        {
            joinedBodies.push_back(sortPair(pJoint->body[0], pJoint->body[1]));
        }
    }
    std::sort(joinedBodies.begin(), joinedBodies.end());
    CORE_ASSERT(joinedBodies.size() <= joints.size());
}

bool World::joined(const RigidBody* a, const RigidBody* b) const
{
    if (a == nullptr || b == nullptr)
    {
        return false;
    }
    CORE_ASSERT(a != b);
    return std::binary_search(joinedBodies.begin(), joinedBodies.end(), sortPair(a, b));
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
