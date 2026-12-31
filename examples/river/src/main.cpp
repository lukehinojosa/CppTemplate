#include <string>

#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "RiverGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate River";
    (void)engine::loadStartSettings("river.yaml", settings);
    engine::runGame<RiverGame>(settings);
    return 0;
}
