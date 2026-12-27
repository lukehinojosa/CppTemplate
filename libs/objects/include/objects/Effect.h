#pragma once

#include <string>

#include <engine/Effects.h>

#include "Component.h"

namespace objects
{
    // Sparks, smoke, fire and the like, where its object is and the way that's up for it
    class Effect : public Component
    {
    public:
        static constexpr const char* TYPE = "Effect";

        std::string effect = "smoke"; // A file from the Effect Editor, one of the game's settings or of the engine's own; see engine::Effects
        float scale = 1.0f;
        std::string when; // A move or a mark it goes off with, once each time, as with a Sound
        bool playsAtStart = true;

        // Goes on until it's stopped
        void start();
        void stop();
        // Once
        void play();
        [[nodiscard]] bool isGoing() const { return mGoing.id != 0; }

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override { stop(); }
        void onUpdate(float dt) override;

    private:
        engine::EffectHandle mGoing;
        engine::EffectHandle mPlayed; // Until it's over, as it can go along with its object
    };
}
