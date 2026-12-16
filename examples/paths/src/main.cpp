#include <engine/RunGame.h>

#include "PathsGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Paths";
    settings.clearColor = { 10, 12, 24, 255 };
    engine::runGame<PathsGame>(settings);
    return 0;
}
