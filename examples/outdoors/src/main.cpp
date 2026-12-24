#include <algorithm>
#include <string>

#include <core/Config.h>
#include <core/Platform.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "OutdoorsGame.h"

namespace
{
    Start readStart(const core::Config& config)
    {
        Start start;
        start.sky = config.get("start.sky", start.sky);
        start.time = config.get("start.time", start.time);
        start.wind = config.get("start.wind", start.wind);
        start.heading = config.get("start.heading", start.heading);
        start.gusts = config.get("start.gusts", start.gusts);
        start.fog = config.get("start.fog", start.fog);
        start.fogHeight = config.get("start.fog_height", start.fogHeight);
        start.haze = config.get("start.haze", start.haze);
        start.weather = config.get("start.clouds", start.weather);
        start.cover = config.get("start.cover", start.cover);
        start.high = config.get("start.high", start.high);
        start.wisps = config.get("start.wisps", start.wisps);
        start.hasPaths = config.get("start.paths", start.hasPaths);
        start.showsPanel = config.get("start.shows_panel", start.showsPanel);
        start.eye = { config.get("start.x", start.eye.x), config.get("start.y", start.eye.y), config.get("start.z", start.eye.z) };
        start.yaw = config.get("start.yaw", start.yaw);
        start.pitch = config.get("start.pitch", start.pitch);
        start.flight = config.get("start.flight", start.flight);
        start.blur = config.get("start.blur", start.blur);
        return start;
    }
}

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Outdoors";
    settings.clearColor = { 10, 12, 24, 255 };
    settings.originReach = 1000.0f; // As they can fly thousands of kilometres
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    core::Config config;
    if (!config.load(core::Config::findFile("outdoors.yaml")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    settings.quality.resolution = config.get("graphics.resolution", settings.quality.resolution);
    settings.quality.upscaler = engine::findUpscaler(config.get<std::string>("graphics.upscaler", ""), settings.quality.upscaler);
    settings.quality.shadowPages = config.get("graphics.shadow_pages", settings.quality.shadowPages);
    settings.quality.softShadows = config.get("graphics.soft_shadows", settings.quality.softShadows);
    settings.vr = config.get("vr.enabled", settings.vr);
    const bool isAlone = settings.vr && core::IS_ANDROID; // With no computer
    if (isAlone && config.get("vr.solid_clouds", true))
    {
        settings.quality.clouds = engine::CloudDetail::LIGHT;
        settings.quality.resolution = std::min(settings.quality.resolution, 0.67f); // Makes the time they take
    }
    engine::runGame<OutdoorsGame>(settings, readStart(config));
    return 0;
}
