#pragma once

#include <engine/Game.h>

// Everything in it is in assets/beach.scene, and does what its components say
class BeachGame : public engine::Game
{
public:
    explicit BeachGame(const engine::GameConfig& config) : engine::Game(config) {}

private:
    void onInit() override;
};
