#include <engine/RunGame.h>

#include "CavesGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Creature Caves";
    settings.clearColor = { 30, 28, 40, 255 };
    settings.fixedHz = 60.0;
    engine::runGame<CavesGame>(settings);
    return 0;
}
