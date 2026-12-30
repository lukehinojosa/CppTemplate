#pragma once

#include <array>

#include <cyclone/cyclone.h>
#include <engine/Math.h>

#include "Component.h"
#include "Reference.h"

namespace objects
{
    class Ground;

    // Lets whoever is played pick up anything loose that they look at, or point at in a headset, and carry it in front of them.
    // It's thrown by letting go while it moves. The same goes for a handful of a Ground's loose sand.
    class Lifter : public Component
    {
    public:
        static constexpr const char* TYPE = "Lifter";
        static constexpr const char* HELP = "The player picks up loose things and sand, carries them and throws them";

        float reach = 3.0f;
        float holdsAt = 2.2f; // In front of their eyes
        float strongest = 2000.0f;
        float throws = 1.0f; // How much of the speed it had it keeps, or gets on top
        float sand = 2.0f; // Litres of it that they take, or 0 for none

        // What they look at now, if there's anything, until letGo()
        void lift();
        void letGo();
        // Null while they have none
        GameObject* getLifted() const;
        // Where the sand they hold is in the world, or false for none
        [[nodiscard]] bool findSand(engine::Vector3& place) const;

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
        void takeSand(const Eye& eye);
        // Closer than things, as it's in their hands
        engine::Vector3 findHands(const Eye& eye) const;
        void carrySand(float dt);
        void letSandGo();

        Reference<GameObject> mLifted;
        Reference<GameObject> mSandFrom; // The Ground
        int mHandful = 0; // Of its grains
        engine::Vector3 mSandPlace{};
        engine::Vector3 mSandSpeed{};
        float mAway = 0.0f; // Metres in front of the eyes
        int mHand = -1; // In a headset, which one
        bool mWasAsked = false;
        bool mIsMouse = false;
        bool mWasLocked = false;
    };
}
