#pragma once

#include <memory>

#include <cyclone/cyclone.h>
#include <engine/Math.h>

#include "Solid.h"

namespace objects
{
    // Someone who walks about: up steps and slopes, along walls, riding lifts and pushing loose things. Its object is at
    // their feet, and only its place is moved, so a script can turn it. What they want comes from a script beside it, which
    // calls these in onFixedUpdate().
    class Character : public Solid
    {
    public:
        static constexpr const char* TYPE = "Character";

        SeenFrom seenFrom = SeenFrom::ANYWHERE; // From above, only their radius counts, right at their feet
        float height = 1.8f;
        float radius = 0.35f;
        float stepHeight = 0.3f; // Climbed without jumping
        float steepest = 50.0f; // They slide down anything steeper
        float jumpHeight = 1.2f;
        float gravity = 20.0f; // More than the real one, which feels floaty in games
        float mass = 80.0f; // Presses down on what they stand on
        float strength = 400.0f; // In newtons, for pushing loose things along

        // Metres a second along the ground, until it's changed
        void walk(engine::Vector3 velocity) { mWanted = velocity; }
        void jump();
        // Down through the platform they stand on, such as one painted with tiles. False when that isn't one.
        [[nodiscard]] bool dropDown();
        // Such as from an explosion or a jump pad
        void launch(engine::Vector3 velocityChange);
        // That fast whatever they were doing, and for a moment they can't walk against it
        void push(engine::Vector3 velocity);
        // Straight there if nothing is in the way, such as for steps someone takes in their room in VR
        void shift(engine::Vector3 by) { mShift += by; }
        // For crouching, until they start again. False when there's no room to stand back up, and then nothing changes.
        [[nodiscard]] bool setHeight(float newHeight);
        float getHeight() const; // As they are now

        [[nodiscard]] bool isOnGround() const;
        // In the last step, and how fast they came down
        [[nodiscard]] bool hasLanded() const;
        float getFallSpeed() const { return mFallSpeed; }
        engine::Vector3 getVelocity() const;
        // Null before it starts. For leaving them out of what the physics is asked.
        const cyclone::RigidBody* getRigidBody() const;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override;

    private:
        void goBack() override { show(1.0f); }
        void beforeStep(float dt) override;
        void stepLast(float dt) override;
        void show(float alpha) override;

        void putIn();
        void takeOut();
        void makeShift();

        std::unique_ptr<cyclone::Character> mpCharacter;
        engine::Vector3 mWanted{};
        engine::Vector3 mShift{};
        engine::Vector3 mPush{};
        engine::Vector3 mLast{}; // Their feet, after each of the last two steps
        engine::Vector3 mNext{};
        engine::Vector3 mShown{}; // Where this last put or found the object
        float mFallSpeed = 0.0f;
        float mPushedFor = 0.0f; // Seconds to go
        bool mIsIn = false; // The physics
    };
}
