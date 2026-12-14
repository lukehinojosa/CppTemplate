#include <core/Config.h>
#include <engine/RunGame.h>

#include "Game.h"

int main()
{
    // Window and timing settings come from config/game.yaml; missing keys keep these defaults
    engine::GameConfig settings;
    settings.title = "Game";
    core::Config config;
    if (!config.load(core::Config::findFile("game.yaml", "GAME_CONFIG")))
    {
        TraceLog(LOG_WARNING, "No settings file, so everything is at its default");
    }
    settings.title = config.get<std::string>("window.title", settings.title);
    settings.width = config.get("window.width", settings.width);
    settings.height = config.get("window.height", settings.height);
    settings.fixedHz = config.get("physics.fixed_hz", settings.fixedHz);
    settings.frameLog = config.get("debug.frame_log", settings.frameLog);
    settings.masterVolume = config.get("audio.master_volume", settings.masterVolume);

    engine::runGame<Game>(settings);
    return 0;
}
