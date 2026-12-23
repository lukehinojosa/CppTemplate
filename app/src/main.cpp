#include <core/Config.h>
#include <engine/RunGame.h>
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
    core::Config config;
    if (!config.load(core::Config::findFile("game.yaml", "GAME_CONFIG")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    settings.title = config.get<std::string>("window.title", settings.title);
    settings.width = config.get("window.width", settings.width);
    settings.height = config.get("window.height", settings.height);
    settings.fixedHz = config.get("physics.fixed_hz", settings.fixedHz);
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    settings.quality.resolution = config.get("graphics.resolution", settings.quality.resolution);
    settings.quality.upscaler = engine::findUpscaler(config.get<std::string>("graphics.upscaler", ""), settings.quality.upscaler);
    settings.quality.autoResolution = config.get("graphics.auto_resolution", settings.quality.autoResolution);
    settings.frameLog = config.get("debug.frame_log", settings.frameLog);
    settings.masterVolume = config.get("audio.master_volume", settings.masterVolume);
    settings.vr = config.get("vr.enabled", settings.vr);
    settings.vrSharpPanel = config.get("vr.sharp_panel", settings.vrSharpPanel);
    settings.quality.foveation = engine::findFoveation(config.get<std::string>("vr.foveation", ""), settings.quality.foveation);
    settings.quality.sharpening = config.get("vr.sharpening", settings.quality.sharpening);
    settings.vrFillsFrames = config.get("vr.space_warp", settings.vrFillsFrames);
    settings.vrFrameRate = config.get("vr.frame_rate", settings.vrFrameRate);
    if (config.get("vr.standing", false))
    {
        settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    }

    engine::runGame<Game>(settings);
    return 0;
}
