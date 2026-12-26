#pragma once

#include "Component.h"
#include "People.h"

namespace objects
{
    class Character;

    // Walks a way there and back, turning at walls and edges, and can go after the player once they're seen. Someone with a
    // Character walks it, and anything else flies.
    class Patrol : public Component
    {
    public:
        static constexpr const char* TYPE = "Patrol";
        static constexpr const char* HELP = "Walks a way there and back, and can go after someone";

        engine::Vector3 travel = { 4.0f, 0.0f, 0.0f };
        std::vector<Reference<GameObject>> places; // In place of that
        float speed = 1.5f; // Without a Walker, which has its own
        float wait = 0.8f; // Seconds at each end
        float sees = 0.0f; // How far off, or 0 for never going after anyone
        bool staysOnEdges = true;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;

        [[nodiscard]] bool isChasing() const { return mIsChasing; }

    private:
        engine::Vector3 findGoal() const;
        void goOn();
        void lookOut(const GameObject* pPlayer);
        [[nodiscard]] bool canSee(const GameObject& person, float within) const;
        // Without what they can't walk along
        engine::Vector3 flatten(engine::Vector3 way) const;
        [[nodiscard]] bool isAtEdge(const Character& character, engine::Vector3 way) const;
        void go(engine::Vector3 way, float dt);
        void face(engine::Vector3 way) const;
        // Whether something has been in the way for a while
        [[nodiscard]] bool isStuck(bool isGoing, float dt);

        PlayerFinder mPlayer;
        engine::Vector3 mStart{};
        engine::Vector3 mLast{};
        int mNext = 1; // Of the places, where 0 is where it started
        int mStep = 1; // Which way through them
        float mWaited = 0.0f;
        float mStuck = 0.0f; // Seconds
        bool mIsChasing = false;
        bool mIsWaiting = false;
    };
}
