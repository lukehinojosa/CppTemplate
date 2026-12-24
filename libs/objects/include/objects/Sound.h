#pragma once

#include <string>

#include <engine/SoundField.h>

#include "Component.h"

namespace objects
{
    // A sound that comes from where its object is
    class Sound : public Component
    {
    public:
        static constexpr const char* TYPE = "Sound";

        std::string file; // Such as "assets/sounds/bell.wav"
        float volume = 1.0f;
        float pitch = 1.0f;
        bool playsAtStart = true;
        bool loops = false;
        float fullWithin = 1.5f; // Metres where it's as loud as it gets
        float silentPast = 40.0f;

        void play();
        void stop();

        void visit(Properties& values) override;
        void onPrepare(engine::Loader& loader) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override { stop(); }
        void onUpdate(float dt) override;

    private:
        engine::SoundHandle mPlaying;
    };
}
