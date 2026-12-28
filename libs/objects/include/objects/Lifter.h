#pragma once

#include <array>

#include <cyclone/cyclone.h>
#include <engine/Math.h>

#include "Component.h"
#include "Reference.h"

namespace objects
{
    // Lets whoever is played pick up anything loose that they look at, or point at in a headset, and carry it in front of them.
    // It's thrown by letting go while it moves.
    class Lifter : public Component
    {
    public:
        static constexpr const char* TYPE = "Lifter";
        static constexpr const char* HELP = "The player picks up loose things, carries them and throws them";

        float reach = 3.0f;
        float holdsAt = 2.2f; // In front of their eyes
        float strongest = 2000.0f;
        float throws = 1.0f; // How much of the speed it had it keeps, or gets on top

        // What they look at now, if there's anything, until letGo()
        void lift();
        void letGo();
        // Null while they have none
        GameObject* getLifted() const;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onStop() override;
        void onFixedUpdate(float dt) override;
        void onUpdate(float dt) override;

    private:
        // Where they lift from, and which way that faces
        struct Eye
        {
            engine::Vector3 position{};
            engine::Vector3 ahead = { 0.0f, 0.0f, -1.0f };
            float behind = 0.0f; // How far it is from them
        };

        [[nodiscard]] bool findEye(Eye& eye) const;
        [[nodiscard]] bool isStoodOn(const cyclone::RigidBody& body) const;
        [[nodiscard]] bool isWanted();

        Reference<GameObject> mLifted;
        float mAway = 0.0f; // Metres in front of the eyes
        int mHand = -1; // In a headset, which one
        bool mWasAsked = false;
        bool mIsMouse = false;
        bool mWasLocked = false;
    };
}
