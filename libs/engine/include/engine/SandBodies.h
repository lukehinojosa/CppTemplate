#pragma once

#include <array>
#include <vector>

#include <cyclone/cyclone.h>
#include <cyclone/shapeColumns.h>

#include "LooseSand.h"
#include "Math.h"

namespace engine
{
    // Colliders in this group are sand, which moving bodies sink into rather than bump against. Leave it out of those bodies'
    // touches and SandBodies sees to them; everything else, such as characters and lines, meets it as solid ground.
    constexpr std::uint32_t SAND_LAYER = 1u << 31u;

    // What moves through LooseSand: it pushes the sand aside, and the sand holds it up more the deeper it is in it
    class SandBodies
    {
    public:
        // Right before World::runPhysics(), with where the ground's middle is in the world and how firm its sand is, 1 for a
        // beach. Only for bodies whose touches lack SAND_LAYER.
        void step(LooseSand& sand, const cyclone::World& physics, Vector3 middle, float firmness, float dt);
        void clear();

        // What fell into the sand in the last step
        struct Landing
        {
            const cyclone::Collider* pCollider = nullptr;
            Vector3 place{}; // In the world
            float speed = 0.0f; // Metres a second
        };
        const std::vector<Landing>& getLandings() const { return mLandings; }

        // How many are in the sand now
        int count() const;

    private:
        struct Spot
        {
            GroundPoint point{};
            float underside = 0.0f; // From the ground's middle
            bool isIn = false; // The sand reaches higher there
            bool isFirm = false; // The sand under it can't go anywhere
        };
        // A ninth of what a body stands on, so that it can tip over
        struct Patch
        {
            Vector3 at{}; // In the world, the middle of where it touches
            float touching = 0.0f; // Square metres
            float depth = 0.0f; // The sum for each of them
            float level = 0.0f; // Of the sand around it
            int around = 0;
            float strength = 0.0f; // The most it can hold, in newtons
            float stuck = 0.0f; // How far it's in what can't give way
        };
        using Patches = std::array<Patch, 9>;
        // A body as it will be once the sand has pushed back
        struct Moving
        {
            cyclone::Vector3 velocity;
            cyclone::Vector3 spin;
            cyclone::Matrix3 inertia; // Turned upside down, as is its weight
            cyclone::real lightness = 0;

            cyclone::Vector3 findVelocity(const cyclone::Vector3& arm) const { return velocity + spin % arm; }
            cyclone::real findLightness(const cyclone::Vector3& way, const cyclone::Vector3& arm) const;
            void give(const cyclone::Vector3& push, const cyclone::Vector3& arm);
        };
        struct Lying
        {
            const cyclone::Collider* pCollider = nullptr;
            std::vector<Spot> spots;
            int touching = 0; // Of the spots, when it was last awake
            GroundArea area{}; // Tiles that those are in
            std::uint32_t looks = 0; // Those tiles, when it was last looked at whether they still hold it
            bool isSeen = false;
            bool isInside = false; // The sand, after the last step
            bool isLooking = false; // It's awake or new, so where it is has to be found
            bool isHeld = false; // By the sand, in this step
            float landed = 0.0f; // Metres a second, when it fell in just now
            Vector3 landedAt{};
            Patches patches{};
            std::array<cyclone::Vector3, 9> pushes; // For each of those, in newtons
            cyclone::ShapeColumns columns; // Its own, as they're all worked out at once
        };

        [[nodiscard]] static bool isIn(const cyclone::Collider& collider);
        // Whether all of them are asleep, and none has come or gone
        [[nodiscard]] bool areAsleep(const cyclone::World& physics) const;
        // How the sand around one looks, as another number when any of it changed
        static std::uint32_t findLooks(const Lying& lying, const LooseSand& sand);
        void wakeChanged(const LooseSand& sand);
        Lying& findLying(const cyclone::Collider& collider);
        // Where it's over the sand, if it's low enough
        static void findSpots(Lying& lying, const LooseSand& sand, Vector3 middle);
        // Which are there now, and which of them have to be looked at
        void findAll(const LooseSand& sand, const cyclone::World& physics);
        void pushAside(Lying& lying, LooseSand& sand, Vector3 middle);
        // How the sand pushes back. That only reads the body, as it may have other shapes that are worked out meanwhile.
        static void hold(Lying& lying, const LooseSand& sand, Vector3 middle, float firmness, float dt);
        static void measure(Lying& lying, const LooseSand& sand, Vector3 middle, Patches& patches);
        // How high the sand is beside it
        static void measureAround(const cyclone::ShapeColumns& columns, const GroundArea& area, const LooseSand& sand, Vector3 middle, Patches& patches);
        static std::size_t findPatch(const GroundArea& area, GroundPoint point);
        static void findStrength(Patches& patches, const cyclone::RigidBody& body, float firmness);
        static void resist(Lying& lying, float dt);
        static void push(const Lying& lying);
        static void resistAt(const Patch& patch, const cyclone::Vector3& arm, Moving& moving, cyclone::Vector3& push, float dt);
        // Awake once what held it has gone
        static void wake(const Lying& lying, const LooseSand& sand);

        static void noteLanding(Lying& lying, const Patches& patches);

        std::vector<Lying> mBodies;
        std::vector<Landing> mLandings;
        int mPushes = 0; // In this step
        std::size_t mTileCount = 0; // The sand's, after the last step
    };
}
