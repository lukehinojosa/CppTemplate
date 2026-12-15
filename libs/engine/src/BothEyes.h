#pragma once

#include <array>
#include <string>

#include "engine/Graphics.h"
#include "engine/Math.h"

// Drawing both of a headset's eyes at once: each thing is drawn one time and lands in two pictures. It takes graphics
// made for headsets, so BothEyesEs.cpp does it and BothEyesNone.cpp never can. Only one of them is built.
namespace engine::bothEyes
{
    // Comes before any shader is loaded, as each then needs a version for this too
    void allow();
    // Whether it was allowed and the graphics can do it. Needs the window.
    [[nodiscard]] bool isPossible();

    // A vertex shader as it has to be for this, with what goes at its top
    std::string makeVertex(const char* pVertex);
    // raylib's plain shader, which it keeps to itself
    const char* getPlainVertex();
    const char* getPlainFragment();

    // Depth for two pictures. Gives 0 when it can't be made.
    [[nodiscard]] unsigned int makeDepth(graphics::Part size);
    void freeDepth(unsigned int depth);
    // A framebuffer around a texture with a picture for each eye, whose samples are blended before they leave the
    // graphics chip. Gives 0 when it can't be drawn into.
    [[nodiscard]] unsigned int wrapPictures(unsigned int texture, unsigned int depth, int samples);

    // Where each eye sees what was drawn for the view between them
    void placeEyes(const std::array<Matrix, 2>& moves);
    // Saves writing out the depth of what's being drawn into, which nothing reads
    void forgetDepth();
}
