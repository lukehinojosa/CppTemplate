#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "PlaygroundGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Playground";
    settings.vrOrigin = engine::HeadsetOrigin::STANDING; // The player stands on the level's floor
    const core::Config config = engine::loadStartSettings("playground.yaml", settings);
    engine::runGame<PlaygroundGame>(settings, config);
    return 0;
}
