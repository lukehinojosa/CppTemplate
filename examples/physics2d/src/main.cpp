#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "Physics2DGame.h"

int main()
{
    // Window and timing settings come from config/physics2d.yaml; missing keys keep these defaults
    engine::GameConfig settings;
    settings.title = "CppTemplate 2D Physics";
    settings.fixedHz = 60.0;
    Physics2DSettings physics;
    core::Config config;
    if (!config.load(core::Config::findFile("physics2d.yaml", "PHYSICS2D_CONFIG")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    settings.title = config.get<std::string>("window.title", settings.title);
    settings.width = config.get("window.width", settings.width);
    settings.height = config.get("window.height", settings.height);
    settings.fixedHz = config.get("physics.fixed_hz", settings.fixedHz);
    physics.friction = config.get("physics.friction", physics.friction);
    physics.restitution = config.get("physics.restitution", physics.restitution);

    engine::runGame<Physics2DGame>(settings, physics);
    return 0;
}
