#include <string>

#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "WindGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Wind";
    settings.clearColor = { 10, 12, 24, 255 };
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    core::Config config;
    if (!config.load(core::Config::findFile("wind.yaml")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    settings.quality.shadowPages = config.get("graphics.shadow_pages", settings.quality.shadowPages);
    settings.vr = config.get("vr.enabled", settings.vr);
    Start start;
    start.spot = config.get("start.spot", start.spot);
    start.wind = config.get("start.wind", start.wind);
    start.height = config.get("start.height", start.height);
    start.hasHood = config.get("start.hood", start.hasHood);
    start.showsPanel = config.get("start.shows_panel", start.showsPanel);
    engine::runGame<WindGame>(settings, start);
    return 0;
}
