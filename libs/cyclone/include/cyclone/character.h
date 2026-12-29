#pragma once

#include <array>

#include "collision.h"
#include "rigidBody.h"
#include "world.h"

namespace cyclone
{
    // Those in a flat game only move across and up, and stay at the depth they're put at
    enum class CharacterView
    {
        AROUND, // Not flat
        SIDE, // They walk left and right, and fall
        ABOVE // They walk both ways, nothing falls, and there's no ground to look for
    };

    // What they stand or swim in
    struct CharacterWater
    {
        real surface = -REAL_MAX; // How high that is
        Vector3 flow;
    };

    // How someone moves, in metres and seconds
    struct CharacterSettings
    {
        real height = (real)1.8;
        real radius = (real)0.35;
        real stepHeight = (real)0.3; // Climbed without jumping. Always less than the radius.
        real steepest = (real)50; // Degrees; on anything steeper they slide down
        real gravity = 20; // More than the real one, which feels floaty in games
        real jumpHeight = (real)1.2;
        real groundGrip = 60; // How fast they speed up, stop and turn on the ground
        real airGrip = 15;
        real fastestFall = 40;
        real mass = 80; // Presses down on what they stand on
        real strength = 400; // In newtons, for pushing loose things along
        bool swims = true; // Where it's too deep to stand, rather than walking on along the bottom
        real jumpGrace = (real)0.1; // Seconds a jump still works after walking off an edge, or asked for before landing
        CharacterView view = CharacterView::AROUND; // From above they're as round as their radius, right at their feet
    };

    // A person walking about a World: along the ground, up and down steps and slopes, sliding along walls, jumping,
    // riding lifts and pushing loose things. It moves itself rather than being pushed by forces, so it never tips over,
    // and everything else meets it as a capsule. Call move() once a step, before World::runPhysics().
    class Character
    {
    public:
        explicit Character(const CharacterSettings& settings = {});
        Character(const Character&) = delete; // The world keeps its address
        Character& operator=(const Character&) = delete;

        void addTo(World& world);
        void removeFrom(World& world);

        // All that changes as they go about, but for what they stand on, to be put back later
        struct State
        {
            RigidBody body;
            Vector3 feet;
            Vector3 velocity;
            Vector3 groundNormal;
            real height = 0;
            real jumpWanted = 0;
            real sinceGround = 0;
            bool onGround = false;
            bool landed = false;
            real droppedFrom = REAL_MAX;
            CharacterWater water;
            real swimUp = 0;
            bool diving = false;
        };
        State getState() const { return { body, feet, velocity, groundNormal, settings.height, jumpWanted, sinceGround, onGround, landed, droppedFrom, water, swimUp, diving }; }
        // With what they stood on then, or null
        void setState(const State& state, Collider* pStoodOn);

        // Straight there, standing still
        void setFeet(const Vector3& feet);
        Vector3 getFeet() const { return feet; }
        Vector3 getMiddle() const { return feet + Vector3(0, settings.radius + collider.halfHeight, 0); }

        // Walks at this velocity as far as the ground and walls allow. Only its sideways part counts.
        void move(World& world, const Vector3& wanted, real duration);
        // They push off with their legs while they swim, too
        void jump() { jumpWanted = settings.jumpGrace; }
        // Down through the platform they're standing on. False when that isn't one.
        [[nodiscard]] bool dropDown();
        // Such as from an explosion or a jump pad
        void launch(const Vector3& velocityChange);

        // Around them from the next move() on, which slows them, takes them along and has them float
        void setWater(const CharacterWater& around) { water = around; }
        // How fast they want to go up while they swim, or down with less than nought, until it's changed. Going down has them
        // dive, and then they stay about as deep as they are until they're back at the top.
        void swim(real up) { swimUp = up; }
        [[nodiscard]] bool isDiving() const { return diving; }
        // How deep it is over their feet, up to somewhat more than all of them
        real findUnder() const;

        // For crouching. False when there's no room to stand back up, and then nothing changes.
        [[nodiscard]] bool setHeight(const World& world, real height);

        [[nodiscard]] bool isOnGround() const { return onGround; }
        [[nodiscard]] bool hasLanded() const { return landed; } // In the last move()
        Vector3 getGroundNormal() const { return groundNormal; }
        // What they're standing on, or null
        const Collider* getGround() const { return pGround; }
        // Before that one is freed, or it was
        void forgetGround() { pGround = nullptr; }
        // Their own, without that of a lift they're on
        Vector3 getVelocity() const { return velocity; }

        const CharacterSettings& getSettings() const { return settings; }
        RigidBody& getBody() { return body; }
        CapsuleCollider& getCollider() { return collider; }

    private:
        static constexpr int MOST_CONTACTS = 64;

        // Where each contact says to go, and whether it's something to stand on
        struct Push
        {
            Vector3 shift;
            Vector3 normal;
        };

        [[nodiscard]] bool isFromAbove() const { return settings.view == CharacterView::ABOVE; }
        // Only the ways they can walk
        Vector3 level(const Vector3& v) const;
        // Without what would take them out of a flat game
        Vector3 keepFlat(const Vector3& v) const;
        void placeBody();
        // What they can bump into, with only those platforms that they're above
        QueryFilter makeFilter() const;
        void steer(const Vector3& wanted, real duration);
        // Slowed and taken along by water
        Vector3 wade(const Vector3& wanted) const;
        void jumpUp();
        void rise(real duration);
        // Whether they go up and down under water as they want to, rather than floating
        [[nodiscard]] bool dive(real duration);
        // Next to how deep they have to be to float
        real findAfloat() const;
        Vector3 getGroundVelocity() const;
        // Along the ground rather than into it
        Vector3 followSlope(const Vector3& travel) const;
        void moveOut(const World& world, real duration);
        [[nodiscard]] Push findPush(const World& world, const Contact& contact) const;
        void pushLoose(const Contact& contact, const Vector3& normal, real duration) const;
        void findGround(const World& world);
        void pressGround() const;
        // Whether a spot low down can be stood on: flat enough, or the edge of something that is
        [[nodiscard]] bool isFooting(const World& world, const Vector3& point, const Vector3& normal, Vector3& top) const;

        CharacterSettings settings;
        RigidBody body; // Of infinite mass, so nothing in the world moves it
        CapsuleCollider collider;
        Vector3 feet;
        Vector3 velocity;
        CharacterWater water;
        real swimUp = 0;
        bool diving = false;
        Vector3 groundNormal = Vector3(0, 1, 0);
        Collider* pGround = nullptr;
        bool onGround = false;
        bool landed = false;
        real jumpWanted = 0; // Seconds left in which a jump still counts
        real sinceGround = 0;
        real droppedFrom = REAL_MAX; // How high the platform is that they're on their way down through
        real lastFeet = 0; // How high they were when this move began
        real lowestFooting = 1; // How upright a surface's normal has to be
        std::array<Contact, MOST_CONTACTS> contacts;
    };
}
