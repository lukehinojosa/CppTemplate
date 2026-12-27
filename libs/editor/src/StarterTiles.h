#pragma once

#include <engine/FileChoices.h>
#include <engine/Texture.h>

namespace editor
{
    // Simple tiles to paint a level with before there's any art, and to draw over later. Each is 16 pixels wide, and a metre.
    struct StarterTiles
    {
        engine::Image picture;
        engine::FileChoices choices;
    };

    StarterTiles makeStarterTiles(bool isFromAbove);
}
