#include <string>

#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "YardGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Yard";
    (void)engine::loadStartSettings("yard.yaml", settings);
    engine::runGame<YardGame>(settings);
    return 0;
}
