#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "PlaygroundGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Playground";
    settings.vrOrigin = engine::HeadsetOrigin::STANDING; // The player stands on the level's floor
    core::Config config;
    if (!config.load(core::Config::findFile("playground.yaml")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    settings.quality.shadowPages = config.get("graphics.shadow_pages", settings.quality.shadowPages);
    const bool hasRays = config.get("graphics.rays", false);
    settings.quality.resolution = config.get("graphics.resolution", settings.quality.resolution);
    settings.quality.upscaler = engine::findUpscaler(config.get<std::string>("graphics.upscaler", ""), settings.quality.upscaler);
    settings.quality.rayReconstruction = config.get("graphics.ray_reconstruction", settings.quality.rayReconstruction);
    settings.quality.eyeRays = config.get("graphics.eye_rays", settings.quality.eyeRays);
    settings.quality.rays = { .hasShadows = hasRays, .hasReflections = hasRays, .hasBounces = hasRays };
    settings.vr = config.get("vr.enabled", settings.vr);
    engine::runGame<PlaygroundGame>(settings, config);
    return 0;
}
