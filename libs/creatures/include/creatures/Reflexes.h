#pragma once

#include <memory>
#include <span>
#include <vector>

#include "Crowd.h"
#include "Ragdoll.h"

namespace creatures
{
    enum class Footing
    {
        STEADY, // Nothing is wrong, and physics has nothing to do with it
        STUMBLING, // Catching itself after a knock
        DOWN,
        RISING
    };

    struct ReflexSettings
    {
        float balance = 1.0f; // Times as hard a knock as usual to floor it
        float rest = 0.5f; // Seconds it lies still before getting up
        bool getsUp = true; // On its own. Otherwise it stays down until it's told to.
    };

    // What a creature does when something hits it: it flinches and steps to catch itself, or falls over and gets up again.
    // Set a Member's pReflexes to this, and after updateCrowd() call updateReflexes().
    class Reflexes
    {
    public:
        explicit Reflexes(const Design& design, const ReflexSettings& settings = {}, float gravity = 9.81f);

        // A knock somewhere in the world, in kilograms times metres a second
        void knock(cyclone::World& world, const Member& member, engine::Vector3 place, engine::Vector3 knock);
        // Goes limp and drops where it is
        void drop(cyclone::World& world, const Member& member);
        // Once it has come to rest
        void getUp() { mIsWanted = true; }

        Footing getFooting() const { return mFooting; }
        [[nodiscard]] bool isSteady() const { return mFooting == Footing::STEADY; }
        // While this is true physics moves it, and its mover waits
        [[nodiscard]] bool isDown() const { return mFooting == Footing::DOWN; }
        float getMass() const { return mpRagdoll->getMass(); }

        // What updateReflexes() does, for games that step the world themselves: begin() once a frame, hold() before each of the
        // world's steps with how far through the frame it ends, and then finish()
        void begin(Member& member, const FindGround& findGround, float dt);
        void hold(engine::Vector3 up, float through, float dt);
        void finish(Member& member, const FindGround& findGround, float dt);

        ReflexSettings settings;

    private:
        void enter(cyclone::World& world, const Member& member);
        void collapse();
        // Once it has lain still for long enough, and there's ground to stand on
        [[nodiscard]] bool startRising(Member& member, const FindGround& findGround, float dt);
        // Where it will stand, right over where it's lying
        Frame findStand(engine::Vector3 up, engine::Vector3 ground) const;
        void settle(Member& member);
        Hold findHold() const;
        // How far through getting up it is, from 0 to 1
        float findRising() const;
        // How fast a knock it can take, next to how fast its size is
        float findBalance(const Member& member) const;

        std::unique_ptr<Ragdoll> mpRagdoll;
        std::vector<engine::BonePlace> mLeft; // Its last pose from physics, to go smoothly from
        Footing mFooting = Footing::STEADY;
        engine::Vector3 mCentre{}; // Of its body, at rest
        float mHeight = 1.0f;
        float mBeat = 0.3f;
        float mLowest = 0.0f; // How far down it has to duck to lie on its belly
        float mSeconds = 0.0f; // Since it got into this state
        float mStill = 0.0f; // Seconds it has been lying still
        float mLeaving = 0.0f; // How much of that last pose is left, from 1 down to 0
        float mBrace = 0.0f; // How hard it tries to hold itself together as it falls
        int mLegs = 0;
        bool mIsWanted = false;
        bool mIsUpright = false; // Standing on its hind legs, as a person does
    };

    // Sets a world up to have many of them fallen at once: less exact than it starts out, and several times quicker
    void quicken(cyclone::World& world);
    // Steps the world for this frame, with all of those that are in it. Knock things about before this, or between frames.
    void updateReflexes(std::span<Member> members, cyclone::World& world, const FindGround& findGround, float dt);
}
