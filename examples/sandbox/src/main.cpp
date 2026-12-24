#include <cstdio>

#include <core/MemoryTracker.h>
#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "SandboxGame.h"

int main()
{
    SandboxSettings settings;
    core::Config config;
    if (!config.load(core::Config::findFile("sandbox.yaml", "SANDBOX_CONFIG")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    settings.game.title = config.get<std::string>("window.title", settings.game.title);
    settings.game.width = config.get("window.width", settings.game.width);
    settings.game.height = config.get("window.height", settings.game.height);
    settings.game.fixedHz = config.get("physics.fixed_hz", settings.game.fixedHz);
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.game.quality.level));
    settings.game.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.game.quality.level));
    settings.game.quality.shadowPages = config.get("graphics.shadow_pages", settings.game.quality.shadowPages);
    const bool hasRays = config.get("graphics.rays", false);
    settings.game.quality.rays = { .hasShadows = hasRays, .hasReflections = hasRays, .hasBounces = hasRays };
    settings.game.quality.resolution = config.get("graphics.resolution", settings.game.quality.resolution);
    settings.game.quality.upscaler = engine::findUpscaler(config.get<std::string>("graphics.upscaler", ""), settings.game.quality.upscaler);
    settings.game.quality.rayReconstruction = config.get("graphics.ray_reconstruction", settings.game.quality.rayReconstruction);
    settings.game.quality.eyeRays = config.get("graphics.eye_rays", settings.game.quality.eyeRays);
    settings.game.quality.autoResolution = config.get("graphics.auto_resolution", settings.game.quality.autoResolution);
    settings.restitution = config.get("physics.restitution", settings.restitution);
    settings.game.masterVolume = config.get("audio.master_volume", settings.game.masterVolume);
    settings.relayUrl = config.get<std::string>("net.relay_url", settings.relayUrl);
    settings.game.vr = config.get("vr.enabled", settings.game.vr);
    settings.game.vrSharpPanel = config.get("vr.sharp_panel", settings.game.vrSharpPanel);
    settings.game.quality.foveation = engine::findFoveation(config.get<std::string>("vr.foveation", ""), settings.game.quality.foveation);
    settings.game.quality.sharpening = config.get("vr.sharpening", settings.game.quality.sharpening);
    settings.game.vrFillsFrames = config.get("vr.space_warp", settings.game.vrFillsFrames);
    settings.game.vrFrameRate = config.get("vr.frame_rate", settings.game.vrFrameRate);
    if (config.get("vr.standing", false))
    {
        settings.game.vrOrigin = engine::HeadsetOrigin::STANDING;
    }

    engine::runGame<SandboxGame>(settings);
    core::MemoryTracker::getInstance().reportAllocations(stdout);
    return 0;
}
