#include <string>

#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "EchoesGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Echoes";
    settings.clearColor = { 10, 12, 24, 255 };
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    (void)engine::loadStartSettings("echoes.yaml", settings);
    engine::runGame<EchoesGame>(settings);
    return 0;
}
