#pragma once

#include <span>
#include <vector>

#include "engine/Math.h"

// Reads .hdr pictures, whose colours can be any brightness
namespace engine
{
    struct HdrPicture
    {
        int width = 0;
        int height = 0;
        std::vector<Vector3> pixels; // Row by row from the top left
    };

    // False when it isn't one, or it's cut short
    [[nodiscard]] bool readHdr(std::span<const unsigned char> bytes, HdrPicture& picture);
}
