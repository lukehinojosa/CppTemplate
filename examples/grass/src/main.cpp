#include <string>

#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "GrassGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Grass";
    settings.clearColor = { 10, 12, 24, 255 };
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    core::Config config;
    if (!config.load(core::Config::findFile("grass.yaml")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    settings.quality.shadowPages = config.get("graphics.shadow_pages", settings.quality.shadowPages);
    settings.vr = config.get("vr.enabled", settings.vr);
    settings.vrFillsFrames = config.get("vr.space_warp", settings.vrFillsFrames);
    settings.vrFrameRate = config.get("vr.frame_rate", settings.vrFrameRate);
    settings.quality.resolution = config.get("graphics.resolution", settings.quality.resolution);
    settings.quality.upscaler = engine::findUpscaler(config.get<std::string>("graphics.upscaler", ""), settings.quality.upscaler);
    settings.quality.autoResolution = config.get("graphics.auto_resolution", settings.quality.autoResolution);
    Start start;
    start.height = config.get("start.height", start.height);
    start.density = config.get("start.density", start.density);
    start.bladeReach = config.get("start.blade_reach", start.bladeReach);
    start.bladeWidth = config.get("start.blade_width", start.bladeWidth);
    start.mostBlades = config.get("start.most_blades", start.mostBlades);
    start.light.hasShine = config.get("start.shine", start.light.hasShine);
    start.light.hasSoftShadows = config.get("start.soft_shadows", start.light.hasSoftShadows);
    start.light.hasNooks = config.get("start.nooks", start.light.hasNooks);
    start.wind = config.get("start.wind", start.wind);
    start.time = config.get("start.time", start.time);
    start.x = config.get("start.x", start.x);
    start.z = config.get("start.z", start.z);
    start.eye = config.get("start.eye", start.eye);
    start.yaw = config.get("start.yaw", start.yaw);
    start.pitch = config.get("start.pitch", start.pitch);
    start.showsPanel = config.get("start.shows_panel", start.showsPanel);
    start.tufts = config.get("start.tufts", start.tufts);
    start.cards = config.get("start.cards", start.cards);
    start.flat = config.get("start.flat", start.flat);
    start.grass = config.get("start.grass", start.grass);
    start.upright = config.get("start.upright", start.upright);
    start.reach = config.get("start.reach", start.reach);
    start.pictures = config.get("start.pictures", start.pictures);
    engine::runGame<GrassGame>(settings, start);
    return 0;
}
