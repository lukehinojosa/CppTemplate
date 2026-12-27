#pragma once

#include <string>

#include "Texture.h"

namespace engine
{
    // What every colour turns into, for ScreenLook::colorTable. It's kept as squares side by side, each with red going right
    // and green going down, and blue from one to the next: 256 by 16 pixels, or 1024 by 32.
    // From a picture like that, or a .cube file, which Photoshop, Resolve and others make. Empty when it isn't one.
    Image readColorTable(const std::string& path);
    // Leaves all colours alone, to change in a painting program
    Image makeColorTable(int size = 32);

    constexpr const char* COLOR_TABLE_ENDINGS = ".cube .png";
}
