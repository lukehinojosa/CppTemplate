#include <string>

#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "BeachGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Beach";
    (void)engine::loadStartSettings("beach.yaml", settings);
    engine::runGame<BeachGame>(settings);
    return 0;
}
