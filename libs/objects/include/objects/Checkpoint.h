#pragma once

#include "Component.h"
#include "People.h"

namespace objects
{
    // Where the player goes back to from when they come by it until they come by another
    class Checkpoint : public Component
    {
    public:
        static constexpr const char* TYPE = "Checkpoint";
        static constexpr const char* HELP = "Where someone goes back to from then on";

        float reach = 0.3f; // From its sides
        engine::Color lit = { 90, 200, 255, 255 }; // What its shapes glow with while it's the one

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;

        // The one they'd go back to, or null
        static const Checkpoint* findLast(const World& world);
        [[nodiscard]] bool isLast() const { return mIsLast; }
        // Where their feet go
        engine::Vector3 findPlace(const GameObject& person) const;

    private:
        void set(bool isLast);

        Reach mReach;
        PlayerFinder mPlayer;
        bool mIsLast = false;
    };
}
