#include <string>

#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "EchoesGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Echoes";
    settings.clearColor = { 10, 12, 24, 255 };
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    core::Config config;
    if (!config.load(core::Config::findFile("echoes.yaml")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    settings.quality.shadowPages = config.get("graphics.shadow_pages", settings.quality.shadowPages);
    settings.vr = config.get("vr.enabled", settings.vr);
    engine::runGame<EchoesGame>(settings);
    return 0;
}
