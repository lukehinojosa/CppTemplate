#pragma once

#include <array>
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

    // Whether it can also turn the grain of rays into smooth light, once it's ready. Only NVIDIA's has that, as Ray
    // Reconstruction.
    [[nodiscard]] bool canCleanRays(UpscalerKind kind);

    struct UpscalerShape
    {
        int width = 0; // Of the picture it makes. Those it's given can be anything from half that each way to all of it.
        int height = 0;
        bool isUnbounded = false; // Colours are amounts of light, rather than ready for a screen
        // For cleaning up rays, which needs those too, and pictures of just this size to work from
        bool cleansRays = false;
        int drawnWidth = 0;
        int drawnHeight = 0;
    };
    // For one view, as it remembers what that looked like. Gives 0 when it can't.
    [[nodiscard]] unsigned int makeUpscaler(UpscalerKind kind, const UpscalerShape& shape);
    // Waits for the card
    void freeUpscaler(unsigned int upscaler);
    // Those are made in the background too
    [[nodiscard]] UpscalerState getState(unsigned int upscaler);

    // What it has to know of surfaces to tell their looks from the grain of the light on them
    struct RayPictures
    {
        unsigned int diffuse = 0; // How much of each colour they scatter
        unsigned int mirror = 0; // And reflect, as seen from here
        unsigned int normals = 0; // In the world, with the roughness last
        unsigned int reflected = 0; // How many metres away what's in the mirror is, or 0 where it's not one
        std::array<float, 16> toEye{}; // From the world, column by column
        std::array<float, 16> toPicture{}; // And from the eye, with depths from 0 to 1
    };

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
        RayPictures rays; // For those made with cleansRays, whose colours have to be amounts of light
    };
    [[nodiscard]] bool upscale(unsigned int upscaler, const UpscalerInput& input);
}
