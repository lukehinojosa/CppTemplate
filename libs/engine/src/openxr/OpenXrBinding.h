#pragma once

#include <cstdint>

#include <openxr/openxr.h>

#include <core/FixedVector.h>

// How OpenXR shares pictures with the window's graphics, and the only part of VR that depends on which graphics library
// that is. Each system and library has its own way, in its own file.
namespace engine::openxr
{
    // What making an instance needs here, besides what every system needs
    struct InstanceNeeds
    {
        core::FixedVector<const char*, 4> extensions;
        core::FixedVector<const char*, 16> wishes; // Extensions it can do without
        const void* pNext = nullptr; // Chained to the instance's creation details
    };

    // Gets OpenXR's loader ready where it must be, and says what an instance needs. False when OpenXR can't be used.
    [[nodiscard]] bool prepareInstance(InstanceNeeds& needs);

    // Makes a session that draws with the window's graphics, which must be current
    [[nodiscard]] XrResult createSession(XrInstance instance, XrSystemId system, XrSession& session);

    constexpr std::size_t MAX_IMAGES = 8;
    using TextureList = core::FixedVector<unsigned int, MAX_IMAGES>;

    // The library's own number for pictures whose colours are ready for the screen, as raylib's are
    int64_t getSrgbFormat();

    // Gets the textures the headset made as it was asked to, for the graphics library to draw into
    [[nodiscard]] XrResult listTextures(XrSwapchain swapchain, const XrSwapchainCreateInfo& made, TextureList& textures);
    // Before the headset takes them away
    void forgetTextures(const TextureList& textures);
    // Whether the headset wants their edges drawn less finely
    void useFoveation(const TextureList& textures, bool isUsed);
    // Has what's drawn into a framebuffer of ours stored with its rows in the headset's order, so it only has to be copied
    void matchRows(unsigned int framebuffer);
    // Has the card get on with what was drawn into one, which is about to be handed over
    void finishDrawing(unsigned int texture);

    // Where the libraries differ in how they and the headset treat pictures. These are OpenGL's.
    struct PictureRules
    {
        XrSwapchainUsageFlags extraUsage = 0;
        XrSwapchainCreateFoveationFlagsFB foveation = XR_SWAPCHAIN_CREATE_FOVEATION_SCALED_BIN_BIT_FB;
        bool startsAtTop = false; // The row that headsets count from
    };
    PictureRules getPictureRules();
}
