#pragma once

#include <array>
#include <cstdint>

#include <openxr/openxr.h>
#include <raylib.h>

#include <core/FixedVector.h>

#include "OpenXrSession.h"
#include "engine/DrawTarget.h"

namespace engine::openxr
{
    // The pictures handed to the headset, and the only part that depends on which graphics library draws them.
    // EyeImagesOpenGl.cpp is the one there is now.
    class EyeImages
    {
    public:
        using Targets = std::array<RenderTexture2D, Headset::NUM_EYES>;

        EyeImages() = default;
        ~EyeImages();
        EyeImages(const EyeImages&) = delete;
        EyeImages& operator=(const EyeImages&) = delete;

        [[nodiscard]] bool start(const OpenXrSession& session);

        // Takes the next picture for each eye
        [[nodiscard]] bool open(Targets& targets, const EyeDetail& detail);
        // Smooths what was drawn into those pictures, and gives the left one to look at until they're released
        EyePicture finish();
        // Gives them to the headset. Does nothing when none are open.
        void release();
        [[nodiscard]] bool areOpen() const { return mAreOpen; }

        XrSwapchainSubImage describe(std::size_t eye) const;

    private:
        static constexpr std::size_t MAX_IMAGES = 8;

        struct Eye
        {
            XrSwapchain swapchain = XR_NULL_HANDLE;
            int width = 0;
            int height = 0;
            core::FixedVector<uint32_t, MAX_IMAGES> textures; // The headset's own
            core::FixedVector<unsigned int, MAX_IMAGES> framebuffers; // One around each of those
            DrawTarget draw; // Drawn into first, then copied to the headset's
            uint32_t current = 0; // Which texture is ours this frame
            // How much of the picture is in use. It's kept in the middle, as headsets differ on which way up they count.
            XrRect2Di part{};
        };

        [[nodiscard]] static bool createEye(XrSession session, int64_t format, const XrViewConfigurationView& size, Eye& eye);
        [[nodiscard]] static bool wrapTextures(Eye& eye);
        [[nodiscard]] static bool openEye(Eye& eye, const EyeDetail& detail);

        std::array<Eye, Headset::NUM_EYES> mEyes{};
        bool mAreOpen = false;
    };
}
