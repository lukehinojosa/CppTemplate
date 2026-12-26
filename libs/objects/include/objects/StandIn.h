#pragma once

#include "Component.h"

namespace objects
{
    // Any scene with one of these is a stage, where the editor puts something to try it out: inside this object, in place of
    // what's inside it or on it to look at. Until then that stands in for it. See "Stages" in the README.
    class StandIn : public Component
    {
    public:
        static constexpr const char* TYPE = "StandIn";

        enum class Role
        {
            PLAYER, // Who the player walks about as
            THING, // Anything else
            HAND, // Something small enough to hold
            LOOKS // How its own object looks, until there's a drawing or a model of it. A stage has nothing to do with it.
        };

        Role role = Role::THING;

        void visit(Properties& values) override;
    };

    // Goes where one of the player's hands is, in a headset. Without one it stays where it was put, such as inside the camera.
    class InHand : public Component
    {
    public:
        static constexpr const char* TYPE = "InHand";

        enum class Side
        {
            LEFT,
            RIGHT
        };

        Side side = Side::RIGHT;

        void visit(Properties& values) override;
        void onStart() override;
        void onUpdate(float dt) override;

    private:
        engine::Vector3 mPosition{}; // Where it was put
        engine::Quaternion mTurn = engine::identity();
        bool mWasHeld = false;
    };

    // Beside a Camera: goes round something so that all of it is seen, by itself or as the player drags
    class LookRound : public Component
    {
    public:
        static constexpr const char* TYPE = "LookRound";

        Reference<GameObject> around;
        float speed = 15.0f; // Degrees a second, while nobody drags
        float room = 1.35f; // Around it, where 1 has it right up to the edges

        void visit(Properties& values) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onUpdate(float dt) override;

    private:
        void readControls(float dt);

        float mYaw = 0.5f; // Radians
        float mPitch = 0.25f;
        float mZoom = 1.0f;
        float mSinceUsed = 100.0f; // Seconds
    };
}
