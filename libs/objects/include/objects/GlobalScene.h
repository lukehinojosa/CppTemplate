#pragma once

#include <memory>
#include <string>

#include <core/Config.h>
#include <engine/Scene.h>
#include <engine/SoundBank.h>

#include "World.h"

namespace engine
{
    class SceneManager;
}

namespace objects
{
    // What's there whichever scene is played, such as the music, the score and what the player carries. It's made from a scene
    // file too, and goes on while others load, start again or are paused. The first WorldScene brings it when the game's
    // settings name one, so there's nothing to call; see "The Global scene" in the README.
    class GlobalScene : public engine::Scene
    {
    public:
        explicit GlobalScene(std::string file, const core::Config& settings = {});

        // Unless there's one already, or it's called nothing. Only for having it from the start in a game whose first scene is
        // of another kind.
        static void bring(engine::SceneManager& scenes, const std::string& file, const core::Config& settings = {});

        World* getWorld() override { return &mWorld; }

    protected:
        void onPrepare(engine::Loader& loader) override;
        void onUnload() override;
        void onEnter() override;
        void onExit() override;
        void onFixedUpdate(double dt) override;
        void onUpdate(double frameDt, double alpha) override;
        void onDraw2D() override;

    private:
        std::string mFile;
        core::Config mSettings;
        std::unique_ptr<engine::SoundBank> mpSounds; // Null without any settings
        World mWorld;
    };
}
