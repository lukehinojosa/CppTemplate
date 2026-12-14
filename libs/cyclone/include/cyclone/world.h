#pragma once

#include <cstdint>
#include <vector>

#include "broadPhase.h"
#include "collision.h"
#include "joints.h"
#include "rigidBody.h"
#include "rigidBodyForces.h"
#include "rigidContactResolver.h"
#include "simultaneousResolver.h"

namespace cyclone
{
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

    private:
        // Touching bodies only sleep together, or an awake one would keep waking its sleeping neighbour
        void updateSleep();
        unsigned generateContactsOnce();
        [[nodiscard]] bool wakeTouchedSleepers(unsigned count);
        void testPair(Collider& a, Collider& b, CollisionData& data);
        void solveJoints();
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
        std::vector<const Joint*> activeJoints;
        std::vector<BodyIndex> bodyIndices; // Sorted by body
        std::vector<int> islands;
        std::vector<char> restless;

        BoundingVolumeHierarchy hierarchy;
        MultiResolutionMap multiResolution{ (real)0.25, 10 };
        BspTree bspTree;
        std::vector<BspPlane> bspPlanes; // Always empty: the tree picks its own
    };
}
