#include <engine/RunGame.h>

#include "MenusGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Menus";
    engine::runGame<MenusGame>(settings);
    return 0;
}
