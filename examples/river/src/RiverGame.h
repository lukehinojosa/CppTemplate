#pragma once

#include <engine/Game.h>

// Everything in it is in assets/river.scene, and does what its components say
class RiverGame : public engine::Game
{
public:
    explicit RiverGame(const engine::GameConfig& config) : engine::Game(config) {}

private:
    void onInit() override;
};
