#pragma once

#include <cstddef>
#include <cstdint>

// Makes a full-size picture out of a smaller one and those before it, with whichever maker's way of doing that suits the
// graphics card. Only our own Vulkan renderer on Windows has them, and elsewhere none is ever ready.
namespace renderer
{
    enum class UpscalerKind : std::uint8_t
    {
        DLSS, // NVIDIA's, for its RTX cards
        XESS, // Intel's, for most newer cards
        FSR // AMD's, for nearly any card. Its newest ones only run on AMD's.
    };
    inline constexpr std::size_t UPSCALER_KINDS = 3;

    enum class UpscalerState : std::uint8_t
    {
        NONE, // It can't be had
        STARTING,
        READY
    };

    // Starts it in the background the first time, as some take seconds. Cheap after that, so ask every frame.
    [[nodiscard]] UpscalerState startUpscaler(UpscalerKind kind);
    // Its name and version, once it's ready
    [[nodiscard]] const char* getName(UpscalerKind kind);

    // Whether the graphics card is of a sort it's for, without starting it
    [[nodiscard]] bool maySuit(UpscalerKind kind);
    // The one from whoever made the graphics card, which may still not work on it, or AMD's for anyone else's
    [[nodiscard]] UpscalerKind findOwnUpscaler();

    struct UpscalerShape
    {
        int width = 0; // Of the picture it makes. Those it's given can be anything from half that each way to all of it.
        int height = 0;
        bool isUnbounded = false; // Colours are amounts of light, rather than ready for a screen
    };
    // For one view, as it remembers what that looked like. Gives 0 when it can't.
    [[nodiscard]] unsigned int makeUpscaler(UpscalerKind kind, const UpscalerShape& shape);
    // Waits for the card
    void freeUpscaler(unsigned int upscaler);
    // Those are made in the background too
    [[nodiscard]] UpscalerState getState(unsigned int upscaler);

    // Pictures start in the bottom left of their textures, and places in them count from there
    struct UpscalerInput
    {
        unsigned int color = 0;
        unsigned int depth = 0;
        unsigned int motion = 0; // From where each pixel is now to where it was, as a share of the picture
        unsigned int output = 0; // A texture that was made with isWritten
        int width = 0;
        int height = 0;
        float shiftX = 0.0f; // How far everything was moved within a pixel when it was drawn
        float shiftY = 0.0f;
        float seconds = 0.0f; // Since the last one
        float nearest = 0.0f; // What the camera sees between, and how much of it from bottom to top, in radians
        float farthest = 0.0f;
        float angle = 0.0f;
        bool isNew = false; // It looks nothing like the last one
    };
    [[nodiscard]] bool upscale(unsigned int upscaler, const UpscalerInput& input);
}
