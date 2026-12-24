#include <cstdio>

#include <core/MemoryTracker.h>
#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "SandboxGame.h"

int main()
{
    SandboxSettings settings;
    const core::Config config = engine::loadStartSettings("sandbox.yaml", settings.game, "SANDBOX_CONFIG");
    settings.restitution = config.get("physics.restitution", settings.restitution);
    settings.relayUrl = config.get<std::string>("net.relay_url", settings.relayUrl);

    engine::runGame<SandboxGame>(settings);
    core::MemoryTracker::getInstance().reportAllocations(stdout);
    return 0;
}
