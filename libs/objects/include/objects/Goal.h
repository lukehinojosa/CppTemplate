#pragma once

#include "Usable.h"

namespace objects
{
    // Where the level is won
    class Goal : public Usable
    {
    public:
        static constexpr const char* TYPE = "Goal";
        static constexpr const char* HELP = "The level is won here";

        std::string says = "You did it!";
        std::string goesTo; // A scene, or empty to only play this one again
        bool isShown = true; // With a menu of its own

        Goal();

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onFixedUpdate(float dt) override;

        void win();
        [[nodiscard]] bool isWon() const { return mIsWon; }

    protected:
        void begin() override;
        [[nodiscard]] bool canBeUsed() const override { return !mIsWon; }

    private:
        void showMenu();

        bool mIsWon = false;
    };
}
