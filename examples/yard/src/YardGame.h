#pragma once

#include <engine/Game.h>

// Everything in it is in assets/yard.scene, and does what its components say
class YardGame : public engine::Game
{
public:
    explicit YardGame(const engine::GameConfig& config) : engine::Game(config) {}

private:
    void onInit() override;
};
