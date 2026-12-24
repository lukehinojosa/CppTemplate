#pragma once

#include <span>

#include <raylib.h>

#include "engine/Math.h"

// Pictures that one shader draws and the next reads, for the engine's own files
namespace engine
{
    // With colours that can be brighter than white. Its id is 0 when the graphics card can't.
    RenderTexture2D makePictureTarget(int width, int height, bool isExact = false);
    void freePictureTarget(RenderTexture2D& target);

    // Keeps only how far off things are, in its depth picture. Its id is 0 when the graphics card can't.
    RenderTexture2D makeDepthTarget(int width, int height);
    void freeDepthTarget(RenderTexture2D& target);

    // Amounts of light that can be brighter than white, smoothed between and held at the edges. Its id is 0 when it can't.
    Texture2D makeLightPicture(std::span<const Vector3> pixels, int width, int height);

    // Fills the target in use, this large, with part of a picture counted from its bottom left. The shader is up to you.
    void fillWithPicture(const Texture2D& picture, Rectangle part, Vector2 size);
}
