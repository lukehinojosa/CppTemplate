#include <engine/RunGame.h>
#include <engine/StartSettings.h>
#include <engine/Tools.h>

#include "Game.h"

int main()
{
    engine::enterGameFolder();

    // Window and timing settings come from config/game.yaml; missing keys keep these defaults
    engine::GameConfig settings;
    settings.title = GAME_NAME;
    settings.maker = GAME_MAKER;
    settings.version = GAME_VERSION;
    (void)engine::loadStartSettings("game.yaml", settings, "GAME_CONFIG");

    engine::runGame<Game>(settings);
    return 0;
}
