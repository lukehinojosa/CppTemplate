#include <cstdio>

#include <core/MemoryTracker.h>
#include <core/Config.h>
#include <engine/RunGame.h>

#include "SandboxGame.h"

int main()
{
    SandboxSettings settings;
    core::Config config;
    if (!config.load(core::Config::findFile("sandbox.yaml", "SANDBOX_CONFIG")))
    {
        TraceLog(LOG_WARNING, "No settings file, so everything is at its default");
    }
    settings.game.title = config.get<std::string>("window.title", settings.game.title);
    settings.game.width = config.get("window.width", settings.game.width);
    settings.game.height = config.get("window.height", settings.game.height);
    settings.game.fixedHz = config.get("physics.fixed_hz", settings.game.fixedHz);
    settings.restitution = config.get("physics.restitution", settings.restitution);
    settings.game.masterVolume = config.get("audio.master_volume", settings.game.masterVolume);
    settings.relayUrl = config.get<std::string>("net.relay_url", settings.relayUrl);

    engine::runGame<SandboxGame>(settings);
    core::MemoryTracker::getInstance().reportAllocations(stdout);
    return 0;
}
