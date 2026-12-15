#pragma once

#include <cstdint>

#include <openxr/openxr.h>

#include "OpenXrBinding.h"

namespace engine::openxr
{
    // A kind of picture that raylib's colours can go into as they are, or 0 when the headset takes none
    int64_t chooseFormat(XrSession session);
    // What most pictures for the headset have in common
    XrSwapchainCreateInfo describePictures(int64_t format, uint32_t width, uint32_t height);

    // Pictures the headset's software owns, and lends out one at a time to be drawn on
    class Swapchain
    {
    public:
        Swapchain() = default;
        ~Swapchain();
        Swapchain(const Swapchain&) = delete;
        Swapchain& operator=(const Swapchain&) = delete;

        [[nodiscard]] bool create(XrSession session, const XrSwapchainCreateInfo& info);
        void destroy();

        // False when there's none free in time, and then it's worth trying again next frame
        [[nodiscard]] bool take();
        // Hands it to the headset
        void release();

        XrSwapchain getHandle() const { return mHandle; }
        const TextureList& getTextures() const { return mTextures; }
        // Which texture is ours this frame
        std::size_t getCurrent() const { return mCurrent; }

    private:
        XrSwapchain mHandle = XR_NULL_HANDLE;
        TextureList mTextures;
        uint32_t mCurrent = 0;
        bool mIsTaken = false; // Ours until it's handed over, even if a frame had to give up waiting for it
        bool mIsReady = false; // To draw on
    };
}
