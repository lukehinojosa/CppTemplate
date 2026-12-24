#pragma once

#include <raylib.h>

namespace engine
{
    // Between Rays and the Upscaling that cleans up after them: what surfaces look like where each ray set off
    struct RayGuides
    {
        bool isAsked = false; // Rays were followed since the last picture
        bool isReady = false; // Rays can be left as grainy as they are, and these filled in
        RenderTexture2D diffuse{}; // As in graphics::SurfacePictures
        RenderTexture2D mirror{};
        RenderTexture2D normals{};
        RenderTexture2D reflected{};
    };
}
