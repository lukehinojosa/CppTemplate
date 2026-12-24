#pragma once

#include <core/Config.h>
#include <engine/Game.h>

// A walk round a level made in Blender, with everything a 3D game tends to need: a character, a camera that follows
// them, effects, sounds that come from somewhere, and a look at what the physics sees. It works in VR and by touch too.
// What's in it is in assets/playground.scene, and does what its components say.
class PlaygroundGame : public engine::Game
{
public:
    PlaygroundGame(const engine::GameConfig& config, const core::Config& settings) : engine::Game(config), mSettings(settings) {}

private:
    void onInit() override;

    core::Config mSettings;
};
