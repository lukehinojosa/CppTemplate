#pragma once

#include "engine/Texture.h"

namespace engine
{
    // How a layer goes over those below it, as Aseprite numbers the ways to
    struct Mixing
    {
        int x = 0; // Where its top left goes
        int y = 0;
        int way = 0;
        int strength = 255;
    };
    void mixOver(Image& below, const Image& above, const Mixing& mixing);
}
