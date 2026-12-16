#pragma once

#include <array>

// Draws a headset's two pictures in one go. Only the Vulkan renderer can.
namespace renderer
{
    // Put before a vertex shader's text to have it draw for both eyes
    inline constexpr const char* BOTH_EYES_MARK = "both-eyes\n";

    using Matrix = std::array<float, 16>; // Column after column, as OpenGL has them

    [[nodiscard]] bool canDrawBothEyes();
    // Moves what shaders draw to where each eye sees it, from now on
    void placeEyes(const std::array<Matrix, 2>& moves);

    // Depth for both eyes' pictures, which is gone again once they're drawn. 0 when it can't be made.
    [[nodiscard]] unsigned int makeEyeDepth(int width, int height);
    // A target around a texture with a picture for each eye, the right way up. They're drawn with this many samples for
    // each pixel, and only what those blend to ever leaves the card's chip. Everything that shares a depth has to have as
    // many samples. 0 when it can't be drawn into.
    [[nodiscard]] unsigned int wrapEyes(unsigned int texture, unsigned int depth, int samples);
}
