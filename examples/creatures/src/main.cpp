#include <engine/RunGame.h>

#include "CreaturesGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Creatures";
    settings.clearColor = { 10, 12, 24, 255 };
    engine::runGame<CreaturesGame>(settings);
    return 0;
}
