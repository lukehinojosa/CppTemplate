#pragma once

#include <raylib.h>

// Pictures that one shader draws and the next reads, for the engine's own files
namespace engine
{
    // With colours that can be brighter than white. Its id is 0 when the graphics card can't.
    RenderTexture2D makePictureTarget(int width, int height, bool isExact = false);
    void freePictureTarget(RenderTexture2D& target);

    // Fills the target in use, this large, with part of a picture counted from its bottom left. The shader is up to you.
    void fillWithPicture(const Texture2D& picture, Rectangle part, Vector2 size);
}
