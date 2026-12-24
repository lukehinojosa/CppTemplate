#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "Physics2DGame.h"

int main()
{
    // Window and timing settings come from config/physics2d.yaml; missing keys keep these defaults
    engine::GameConfig settings;
    settings.title = "CppTemplate 2D Physics";
    settings.fixedHz = 60.0;
    Physics2DSettings physics;
    const core::Config config = engine::loadStartSettings("physics2d.yaml", settings, "PHYSICS2D_CONFIG");
    physics.friction = config.get("physics.friction", physics.friction);
    physics.restitution = config.get("physics.restitution", physics.restitution);

    engine::runGame<Physics2DGame>(settings, physics);
    return 0;
}
