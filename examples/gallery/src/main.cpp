#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "GalleryGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Gallery";
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    settings.vrFrameRate = 72.0f; // There's little that moves here, so being sharp matters more
    core::Config config;
    if (!config.load(core::Config::findFile("gallery.yaml")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    const bool hasRays = config.get("graphics.rays", false);
    settings.quality.rays = { .hasShadows = hasRays, .hasReflections = hasRays, .hasBounces = hasRays };
    settings.quality.resolution = config.get("graphics.resolution", settings.quality.resolution);
    settings.quality.upscaler = engine::findUpscaler(config.get<std::string>("graphics.upscaler", ""), settings.quality.upscaler);
    settings.quality.rayReconstruction = config.get("graphics.ray_reconstruction", settings.quality.rayReconstruction);
    settings.quality.shadowPages = config.get("graphics.shadow_pages", settings.quality.shadowPages);
    settings.quality.eyeRays = config.get("graphics.eye_rays", settings.quality.eyeRays);
    settings.vr = config.get("vr.enabled", settings.vr);
    engine::runGame<GalleryGame>(settings, config);
    return 0;
}
