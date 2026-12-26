#pragma once

#include "Usable.h"

namespace objects
{
    // Slides or swings open when someone comes near, uses it, or has what it needs
    class Door : public Usable
    {
    public:
        static constexpr const char* TYPE = "Door";
        static constexpr const char* HELP = "Opens when someone comes near, uses it or has the key";

        enum class Way
        {
            SLIDES,
            SWINGS // About its left side
        };

        Way way = Way::SLIDES;
        engine::Vector3 travel = { 0.0f, 2.2f, 0.0f };
        float angle = 100.0f; // Degrees
        float seconds = 0.6f;
        bool closes = true;

        Door() { word = "Open"; }

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;

        // Whatever it needs
        void open();
        void close();
        // Or on its way there
        [[nodiscard]] bool isOpen() const { return mIsWanted; }

    protected:
        void begin() override;
        std::string getWord() const override { return mIsWanted ? std::string() : word; }
        engine::Matrix findPlace() const override; // Shut, wherever it is

    private:
        void place() const;

        engine::Vector3 mShut{};
        engine::Quaternion mTurn = engine::identity();
        engine::Vector3 mHinge{}; // From its middle, in its own space
        engine::Vector3 mAxis = { 0.0f, 1.0f, 0.0f };
        float mOpen = 0.0f; // From 0 to 1
        bool mIsWanted = false;
    };
}
