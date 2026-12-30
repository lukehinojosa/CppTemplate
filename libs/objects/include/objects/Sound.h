#pragma once

#include <string>

#include <engine/SoundBank.h>
#include <engine/SoundField.h>

#include "Component.h"

namespace objects
{
    // A sound that comes from where its object is
    class Sound : public Component
    {
    public:
        static constexpr const char* TYPE = "Sound";

        std::string file; // Such as "assets/sounds/bell.wav", or the name of one in the game's settings, which go for it then
        float volume = 1.0f; // Can be changed while it plays
        float pitch = 1.0f;
        std::string when; // A move or a mark it goes off with, such as "jump" or "footstep", rather than at the start; see Cue.h
        bool playsAtStart = true;
        bool loops = false;
        float fullWithin = 1.5f; // Metres where it's as loud as it gets
        float silentPast = 40.0f;

        void play();
        void stop();
        // Whether it can be heard, or could be from nearer
        [[nodiscard]] bool isPlaying() const;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onPrepare(engine::Loader& loader) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override { stop(); }
        void onUpdate(float dt) override;

    private:
        // The game's own setting for it, or null when it's a file
        const engine::SoundBank::SoundSetting* findSetting() const;

        void waitFor(engine::SoundBank& sounds);

        engine::SoundHandle mPlaying;
        bool mIsWaiting = false; // Until it's been read
        float mUsualVolume = 1.0f; // From the game's settings
    };
}
