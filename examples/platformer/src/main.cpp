#include <engine/RunGame.h>

#include "PlatformerGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Platformer";
    settings.fixedHz = 120.0;
    settings.msaa = false; // Pixel art has no edges to smooth
    settings.clearColor = { 24, 20, 37, 255 };
    engine::runGame<PlatformerGame>(settings);
    return 0;
}
