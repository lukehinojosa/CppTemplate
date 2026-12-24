#include <string>

#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "MistGame.h"

namespace
{
    Start readStart(const core::Config& config)
    {
        Start start;
        start.view = config.get("start.view", start.view);
        start.detail = config.get("start.detail", start.detail);
        start.time = config.get("start.time", start.time);
        start.fog = config.get("start.fog", start.fog);
        start.fogHeight = config.get("start.fog_height", start.fogHeight);
        start.patches = config.get("start.patches", start.patches);
        start.patchSize = config.get("start.patch_size", start.patchSize);
        start.wind = config.get("start.wind", start.wind);
        start.hasBanks = config.get("start.banks", start.hasBanks);
        start.lamps = config.get("start.lamps", start.lamps);
        start.showsPanel = config.get("start.shows_panel", start.showsPanel);
        return start;
    }
}

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Mist";
    settings.clearColor = { 10, 12, 24, 255 };
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    core::Config config;
    if (!config.load(core::Config::findFile("mist.yaml")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    settings.quality.shadowPages = config.get("graphics.shadow_pages", settings.quality.shadowPages);
    settings.vr = config.get("vr.enabled", settings.vr);
    engine::runGame<MistGame>(settings, readStart(config));
    return 0;
}
