#pragma once

#include <cstdint>
#include <span>
#include <utility>
#include <vector>

#include "broadPhase.h"
#include "collision.h"
#include "joints.h"
#include "meshCollider.h"
#include "rigidBody.h"
#include "rigidBodyForces.h"
#include "rigidContactResolver.h"
#include "simultaneousResolver.h"

namespace cyclone
{
    // What a question about the world should leave out
    struct QueryFilter
    {
        std::uint32_t layers = ALL_LAYERS; // Only colliders in one of these
        const RigidBody* pIgnore = nullptr; // Such as whoever is asking
        bool includesTriggers = false;
        real platformsBelow = REAL_MAX; // Platforms only count with their tops at most this high
    };

    // The first thing in the way
    struct WorldHit
    {
        Collider* pCollider = nullptr; // Null when nothing was
        Vector3 point;
        Vector3 normal;
        real distance = REAL_MAX;

        [[nodiscard]] bool isHit() const { return pCollider != nullptr; }
    };

    // Something with a body inside a trigger
    struct TriggerTouch
    {
        Collider* pTrigger = nullptr;
        Collider* pOther = nullptr;
    };

    // The rigid-body engine (chapters 11 and 17): forces, integration, contacts and resolution each frame. It doesn't
    // own what's added. Static scenery is simplest as a collider with no body.
    class World
    {
    public:
        // How pairs of colliders are found before the exact tests (chapter 12)
        enum class BroadPhase
        {
            ALL_PAIRS,
            BOUNDING_VOLUME_HIERARCHY,
            MULTI_RESOLUTION_MAP,
            BSP_TREE
        };

        // One contact at a time, worst first (chapters 14 to 16), or all together (chapter 20)
        enum class Resolver
        {
            SEQUENTIAL,
            SIMULTANEOUS
        };

        explicit World(unsigned maxContacts = 1024);

        std::vector<RigidBody*> bodies;
        std::vector<Collider*> colliders;
        std::vector<ContactGenerator*> contactGenerators;

        // Pins solved after the contacts each frame; bodies on the same joint don't collide with each other
        std::vector<Joint*> joints;
        unsigned jointVelocityIterations = 10;
        unsigned jointPositionIterations = 10;
        RigidBodyForceRegistry forces;
        RigidContactResolver resolver;
        SimultaneousContactResolver simultaneousResolver;

        BroadPhase broadPhase = BroadPhase::BOUNDING_VOLUME_HIERARCHY;
        Resolver resolverType = Resolver::SEQUENTIAL;

        // Remembers which axis separated each pair of boxes or convex shapes, and tries it first next frame
        bool useCoherence = true;

        // Given to every contact between colliders; generators such as joints set their own
        real friction = (real)0.6;
        real restitution = (real)0.2;

        void runPhysics(real duration);
        void integrate(real duration);
        unsigned generateContacts();

        unsigned getContactCount() const { return contactCount; }
        [[nodiscard]] const Contact* getContacts() const { return contacts.data(); }
        unsigned getAwakeCount() const;

        // Pairs that reached the exact tests last frame, and how many of those the cached axis settled at once
        unsigned getPairsTested() const { return pairsTested; }
        unsigned getCoherenceHits() const { return coherenceHits; }
        void clearCoherence();

        // What came into and went out of triggers in the last step, and everything inside one now. Only things with a
        // body count, even one of infinite mass, so a level's own walls never do.
        std::span<const TriggerTouch> getEntered() const { return entered; }
        std::span<const TriggerTouch> getLeft() const { return left; }
        std::span<const TriggerTouch> getInside() const { return inside; }
        // After putting things back where they were, so that the next step tells what has changed since then
        void setInside(std::span<const TriggerTouch> touches);

        // Takes a collider out, and out of every trigger without saying it left. Use it before deleting one.
        void removeCollider(const Collider& collider);

        // The first thing along a line. Like every question here, it looks at where things were after the last step.
        [[nodiscard]] WorldHit castRay(const Vector3& from, const Vector3& direction, real furthest, const QueryFilter& filter = {}) const;
        // The same for a ball, which needs more room than a line. The distance is how far its middle gets.
        [[nodiscard]] WorldHit castSphere(const Vector3& from, const Vector3& direction, real radius, real furthest,
                                          const QueryFilter& filter = {}) const;
        // Everything touching a ball, such as an explosion. Returns how many it put in `found`, stopping when it's full.
        int findInSphere(const Vector3& centre, real radius, std::span<Collider*> found, const QueryFilter& filter = {}) const;
        // Where a shape touches the world, for one that needn't be in it. Returns how many contacts it added.
        int findContacts(const Collider& shape, CollisionData& data, const QueryFilter& filter = {}) const;
        // Moves every collider to where its body is now, after moving bodies by hand
        void updateColliders();

    private:
        // Notes a pair when one is a trigger and the other is inside it. True when either is a trigger.
        [[nodiscard]] bool noteTrigger(Collider& a, Collider& b);
        // Whether one is a platform that the other isn't above, as they don't touch then
        [[nodiscard]] bool isThroughPlatform(const Collider& a, const Collider& b) const;
        void compareTriggers();
        void measureContacts();
        // Touching bodies only sleep together, or an awake one would keep waking its sleeping neighbour
        void updateSleep();
        unsigned generateContactsOnce();
        [[nodiscard]] bool wakeTouchedSleepers(unsigned count);
        void testPair(Collider& a, Collider& b, CollisionData& data);
        void prepareJoints(real duration);
        void solveJointVelocities();
        void solveJointPositions();
        // Contacts and joints by turns, as each undoes some of the other's work
        void solveTogether(real duration);
        // Lists which bodies a joint holds together, so joined() can look a pair up
        void findJoined();
        [[nodiscard]] bool joined(const RigidBody* a, const RigidBody* b) const;
        // Fills pairs with everything the exact tests should look at
        void findPairs();
        void addPlanePairs();
        // Makes room for everything in the world, so a step only allocates after something is added
        void reserveSpace();
        void reservePairs(std::size_t numObjects);

        // The steps of updateSleep(): which bodies move together, as a tree of indices into bodies
        void joinIslands();
        void joinBodies(const RigidBody* a, const RigidBody* b);
        int indexOf(const RigidBody* body) const;
        int islandOf(int index);

        // The remembered axis for a pair of colliders, taking over the oldest place when it's a new pair
        SatCache* findSatCache(const Collider& a, const Collider& b);

        std::vector<Contact> contacts;
        unsigned contactCount = 0;
        unsigned pairsTested = 0;
        unsigned coherenceHits = 0;
        real stepTime = 0; // How long the last step was

        struct SatEntry
        {
            std::uint64_t key = 0; // 0 while it's free
            SatCache cache;
        };
        std::vector<SatEntry> satCaches; // Found by key, and never resized

        struct BodyIndex
        {
            const RigidBody* body;
            int index;
        };

        // Filled again every frame, and kept so that doesn't allocate
        std::size_t reservedObjects = 0; // How many colliders there is room for, and in which broad phase
        BroadPhase reservedBroadPhase = BroadPhase::ALL_PAIRS;
        std::vector<PotentialContact> pairs;
        std::vector<BroadPhaseItem> items;
        std::vector<int> planes;
        std::vector<Joint*> activeJoints;
        std::vector<std::pair<const RigidBody*, const RigidBody*>> joinedBodies; // Sorted, and so is each pair
        std::vector<BodyIndex> bodyIndices; // Sorted by body
        std::vector<int> islands;
        std::vector<char> restless;

        std::vector<TriggerTouch> inside;
        std::vector<TriggerTouch> wasInside;
        std::vector<TriggerTouch> entered;
        std::vector<TriggerTouch> left;

        BoundingVolumeHierarchy hierarchy;
        MultiResolutionMap multiResolution{ (real)0.25, 10 };
        BspTree bspTree;
        std::vector<BspPlane> bspPlanes; // Always empty: the tree picks its own
    };
}
