#pragma once

#include <engine/Math.h>

#include "Creature.h"
#include "Solid.h"

namespace creatures
{
    struct MoverSettings
    {
        float turning = 1.0f; // Times as quick as suits its size
        float starting = 1.0f; // The same for speeding up and stopping
        bool stopsAtEdges = true; // Otherwise it walks off and falls
        bool leapsGaps = true; // Jumps across on its own when there's ground it can get to
        float longestLeap = 6.0f; // Times as high as its hips
    };

    // Takes a creature's body over the ground for it: up slopes and steps, round walls or up them, over edges and across
    // gaps. Games that already have something to walk with, such as cyclone::Character or ai::PathFollower, can do without.
    class Mover
    {
    public:
        Mover() = default;
        explicit Mover(const Design& design, const MoverSettings& settings = {}, float gravity = 9.81f);

        // Somewhere else at once
        void place(const Frame& place);
        // Which way and how fast to go over the ground, in the world, and which way is up where it is now. On a planet that's
        // away from its middle. Those that cling to walls only need it for falling.
        void update(engine::Vector3 wanted, engine::Vector3 up, const FindGround& findGround, float dt);

        // Crouches, leaps and lands there. The normal is for landing on a wall or ceiling. False while already jumping, or
        // when it's further than it leaps.
        [[nodiscard]] bool jump(engine::Vector3 to, engine::Vector3 normal = {});
        // The same, straight on and further the faster it's going. It keeps its speed, and lands running. False when there's
        // nowhere to land as well.
        [[nodiscard]] bool jumpAhead(const FindGround& findGround);

        // For Creature::update()
        const Motion& getMotion() const { return mMotion; }
        const Frame& getPlace() const { return mMotion.place; }
        engine::Vector3 getVelocity() const { return mVelocity; }
        [[nodiscard]] bool isJumping() const { return mState != State::WALKING; }
        [[nodiscard]] bool isBlocked() const { return mIsBlocked; }

        MoverSettings settings;

    private:
        enum class State
        {
            WALKING,
            CROUCHING,
            LEAPING, // Towards a place it picked
            FALLING
        };

        struct Leap
        {
            Frame from;
            Frame to;
            engine::Vector3 speed{}; // Along the ground
            engine::Vector3 up{};
            float before = 0.0f; // Speed as it made up its mind
            float gathered = 0.0f; // And when it starts to push off
            float crouching = 0.3f; // Seconds it gets ready for
            float pushing = 0.2f;
            bool isRunning = false;
            float rise = 0.0f; // Speed upwards at the start
            float seconds = 0.0f;
        };

        // A round part of the body, as it stands
        struct Ball
        {
            engine::Vector3 place{};
            float radius = 0.1f;
            Feeler feeler;
        };
        void addBalls(const Design& design);
        void noticeBlock(engine::Vector3 travel, float dt);
        // Out of whatever any part of it is in, by moving, turning and ducking
        void fit(const FindGround& findGround, float dt);
        [[nodiscard]] bool findDeepest(const FindGround& findGround, float duck, Touch& touch, engine::Vector3& lever);

        void turnTowards(engine::Vector3 way, float dt);
        void advance(engine::Vector3 wanted, const FindGround& findGround, float dt);
        void walk(engine::Vector3 wanted, const FindGround& findGround, float dt);
        void cling(engine::Vector3 travel, const FindGround& findGround, float dt);
        void stride(engine::Vector3 travel, const FindGround& findGround, float dt);
        // Along a wall instead of into it
        engine::Vector3 slide(engine::Vector3 travel, const FindGround& findGround) const;
        [[nodiscard]] bool feel(engine::Vector3 spot, const FindGround& findGround, engine::RayHit& hit) const;
        // Across what starts there, on the way it's going
        [[nodiscard]] bool leapGap(engine::Vector3 start, engine::Vector3 way, const FindGround& findGround);
        // The same while there's still room to run up to it
        [[nodiscard]] bool foreseeGap(engine::Vector3 way, const FindGround& findGround);
        [[nodiscard]] bool isRunning() const;
        void crouch(const FindGround& findGround, float dt);
        // From where it will be after running on that far
        void aimLeap(float runUp);
        // Nearer to it while it gathers itself
        void creep(const FindGround& findGround, float dt);
        void leap(const FindGround& findGround, float dt);
        // Drops down from a wall in the way, or holds on to it
        [[nodiscard]] bool hitWall(const FindGround& findGround);
        void fall(const FindGround& findGround, float dt);
        void land(const Frame& place);

        Motion mMotion;
        Frame mBefore; // Where it was last frame
        Leap mLeap;
        State mState = State::WALKING;
        engine::Vector3 mVelocity{};
        engine::Vector3 mUp = { 0.0f, 1.0f, 0.0f };
        float mGravity = 9.81f;
        float mHeight = 1.0f;
        float mBeat = 0.3f;
        float mSpeed = 0.0f;
        float mSeconds = 0.0f; // In this state
        float mFront = 0.5f; // How far the body sticks out ahead
        float mBack = 0.5f;
        float mNimbleness = 1.0f; // Long bodies take longer to turn
        float mSteepest = 50.0f;
        std::vector<Ball> mBalls;
        engine::Vector3 mCore{}; // The middle of the body
        Whiskers mWhiskers;
        float mReach = 1.0f; // From there to the end of it
        float mDuck = 0.0f;
        float mProgress = 1.0f; // How much of the way it wants to go it's getting
        bool mIsClinging = false;
        bool mIsSideways = false;
        bool mIsLong = false;
        bool mIsBlocked = false;
    };
}
