#pragma once

namespace engine
{
    // The graphics card's number for a picture, and its size. Copying one doesn't copy the picture, and none of these
    // free it. Plain so raylib can share them; see Math.h.
    struct TextureHandle
    {
        unsigned int id; // 0 is none
        int width;
        int height;
        int mipmaps;
        int format;
    };

    // Something to draw into that can be drawn afterwards
    struct TargetHandle
    {
        unsigned int id; // 0 is the window
        TextureHandle texture;
        TextureHandle depth;
    };
}
