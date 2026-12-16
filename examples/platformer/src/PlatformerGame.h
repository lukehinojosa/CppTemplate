#pragma once

#include <engine/Game.h>

#include "Session.h"

// Adds the scenes: the title, each level, and what goes over a level
class PlatformerGame : public engine::Game
{
public:
    explicit PlatformerGame(engine::GameConfig config);

private:
    void onInit() override;
    void onUpdate(double frameDt, double alpha) override;

    Session mSession;
};
