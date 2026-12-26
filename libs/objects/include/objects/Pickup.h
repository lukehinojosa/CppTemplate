#pragma once

#include "Component.h"
#include "People.h"

namespace objects
{
    // Whoever is played gets it by touching it: something that's counted, such as a coin or a key, or something that makes
    // them better
    class Pickup : public Component
    {
    public:
        static constexpr const char* TYPE = "Pickup";
        static constexpr const char* HELP = "Someone picks it up: a coin, a key, a heart";

        std::string counts = "coins"; // A name, or empty for nothing
        int worth = 1;
        float heals = 0.0f;
        float reach = 0.15f; // From its sides
        float bobs = 0.08f; // Up and down
        float comesBack = 0.0f; // Seconds after, or 0 for never
        bool isShown = true; // On the screen, how many there are

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;

        // By whoever is played, wherever they are
        void take();
        [[nodiscard]] bool isTaken() const { return mIsTaken; }

    private:
        void bob(float dt);
        // Once it's taken, until it's back or gone for good
        void wait(float dt);

        Reach mReach;
        PlayerFinder mPlayer;
        Hider mHider;
        engine::Vector3 mStart{};
        float mTime = 0.0f;
        bool mIsTaken = false;
    };
}
