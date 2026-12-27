#pragma once

#include <cstdint>
#include <map>
#include <string>

#include <engine/Effects.h>
#include <objects/World.h>

#include "editor/Edits.h"

namespace editor
{
    // The effects of what's chosen, playing in the Scene window though the game isn't
    class SceneEffects
    {
    public:
        // Where the game's settings with effects of its own are, which is read again when the version is another
        void setSettings(const std::string& file, int version);
        // Once a frame, outside of any drawing. False when there's nothing to see of any.
        [[nodiscard]] bool update(const objects::World& world, const Edits& edits, const Edits::Ids& chosen, float dt);
        void clear();
        void unload();
        engine::Effects& get() { return mEffects; }

    private:
        struct Playing
        {
            engine::EffectHandle handle;
            std::string effect;
            float scale = 1.0f;
            float rested = 0.0f; // Seconds since it was over
            bool isWanted = true;
        };

        engine::Effects mEffects;
        std::map<std::uint64_t, Playing> mPlaying; // By the component
        std::string mFile;
        int mVersion = -1;
        bool mIsLoaded = false;
    };
}
