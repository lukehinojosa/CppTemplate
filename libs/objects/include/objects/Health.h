#pragma once

#include "Component.h"
#include "People.h"

namespace objects
{
    // How much someone or something can take, and what happens once there's none left
    class Health : public Component
    {
    public:
        static constexpr const char* TYPE = "Health";
        static constexpr const char* HELP = "Can be hurt, and what happens when there's none left";

        enum class End
        {
            USUAL, // The player goes back, and anything else goes away
            GOES_BACK, // To the last Checkpoint, or where they started
            GOES_AWAY,
            STARTS_AGAIN, // The whole scene
            NOTHING // Only what's done about Died
        };

        float most = 3.0f;
        float safeFor = 1.0f; // Seconds after it's hurt
        End atNone = End::USUAL;
        bool isHurtFromAbove = false; // By whoever lands on it
        bool isShown = true; // On the screen, when it's the player's

        void visit(Properties& values) override;
        void publish(NamedValues& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;

        // False when it can't be right now
        [[nodiscard]] bool hurt(float by, GameObject* pBy = nullptr);
        void heal(float by);
        float getLeft() const { return mLeft; }
        [[nodiscard]] bool isFull() const { return mLeft >= most; }
        // The room it takes up, in the world
        engine::Box findSpace() const;
        // For a moment after it was hurt, when it neither can be again nor hurts anyone
        [[nodiscard]] bool isSafe() const { return mSafe > 0.0f || mDown > 0.0f || mLeft <= 0.0f; }

    private:
        void blink();
        void feelLanding(float dt);
        // What happens at none, once whatever they do then has been seen for a moment
        void end();
        // One of their own moves for it, if there's one
        void perform(const char* pMove) const;

        Reach mReach;
        PlayerFinder mPlayer;
        Hider mBlinking;
        Hider mHider;
        float mLeft = 3.0f;
        float mSafe = 0.0f; // Seconds to go
        float mDown = 0.0f;
        float mGone = 0.0f; // Seconds since it went away
        bool mIsPlayer = false;
        bool mHasBegun = false;
        bool mWasListening = false;
        bool mIsGone = false;
    };

    // Hurts whoever touches it, or what's near it at the moment of a move
    class Harm : public Component
    {
    public:
        static constexpr const char* TYPE = "Harm";
        static constexpr const char* HELP = "Hurts whoever touches it: spikes, fire, an enemy";

        enum class Whom
        {
            PLAYER,
            OTHERS, // Anything else with Health
            ANYONE
        };

        float amount = 1.0f;
        Whom whom = Whom::PLAYER;
        float reach = 0.05f; // From its sides
        float pushes = 5.0f; // Metres a second, away from it
        std::string when; // A move or a mark in one, or empty for all the time
        bool isOnce = false; // It goes away as it does

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;

        // Whoever it reaches right now
        void strike();

    private:
        void look(float dt);
        [[nodiscard]] bool canHurt(const GameObject& other) const;
        void hurt(GameObject& other);

        Reach mReach;
        PlayerFinder mPlayer;
        std::vector<Id> mOthers; // The components
        float mWait = 0.0f; // Seconds until it looks for more of those
    };
}
