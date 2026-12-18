#include <engine/RunGame.h>

#include "StudioGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Creature Studio";
    settings.clearColor = { 24, 26, 34, 255 };
    engine::runGame<StudioGame>(settings);
    return 0;
}
