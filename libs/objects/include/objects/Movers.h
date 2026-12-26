#pragma once

#include "Component.h"

// What moves by itself, round and round or there and back
namespace objects
{
    // Turns its object, and so everything inside it
    class Spinner : public Component
    {
    public:
        static constexpr const char* TYPE = "Spinner";
        static constexpr const char* HELP = "Turns round and round";

        engine::Vector3 speed = { 0.0f, 40.0f, 0.0f }; // Degrees a second about x, y and z

        void visit(Properties& values) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;
    };

    // There, a wait, back again and another wait. A Sound beside it that goes on is only heard while it moves.
    class Mover : public Component
    {
    public:
        static constexpr const char* TYPE = "Mover";
        static constexpr const char* HELP = "Goes there and back, such as a lift";

        engine::Vector3 travel = { 0.0f, 3.0f, 0.0f };
        float seconds = 3.0f; // Each way
        float wait = 1.0f;
        bool isGoing = true;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;

    private:
        engine::Vector3 mStart{};
        float mTime = 0.0f;
    };
}
