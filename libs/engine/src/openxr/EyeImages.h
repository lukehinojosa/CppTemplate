#pragma once

#include <array>
#include <cstdint>
#include <span>

#include <openxr/openxr.h>
#include <raylib.h>

#include <core/FixedVector.h>

#include "OpenXrBinding.h"
#include "OpenXrSession.h"
#include "engine/DrawTarget.h"

namespace engine::openxr
{
    // The pictures handed to the headset
    class EyeImages
    {
    public:
        using Targets = std::array<RenderTexture2D, Headset::NUM_EYES>;

        EyeImages() = default;
        ~EyeImages();
        EyeImages(const EyeImages&) = delete;
        EyeImages& operator=(const EyeImages&) = delete;

        // The sharpest is how many times as wide and high as the headset recommends it may ever be drawn
        [[nodiscard]] bool start(const OpenXrSession& session, float sharpest);

        // Takes the next picture for each eye
        [[nodiscard]] bool open(Targets& targets, const EyeDetail& detail);
        // Smooths what was drawn into those pictures, and gives the left one to look at until they're released
        EyePicture finish();
        // Gives them to the headset. Does nothing when none are open.
        void release();
        [[nodiscard]] bool areOpen() const { return mAreOpen; }
        // Whether both eyes have the same target, to be drawn at once
        [[nodiscard]] bool areTogether() const { return mAreTogether; }

        XrSwapchainSubImage describe(std::size_t eye) const;

    private:
        // One eye's, or both eyes' in layers when they're drawn at once
        struct Eye
        {
            XrSwapchain swapchain = XR_NULL_HANDLE;
            int width = 0; // With room for the sharpest
            int height = 0;
            TextureList textures; // The headset's own
            core::FixedVector<unsigned int, MAX_IMAGES> framebuffers; // One around each of those
            DrawTarget draw; // Drawn into first, then copied to the headset's, unless both eyes are drawn at once
            unsigned int depth = 0; // For when they are
            int samples = 0; // What the framebuffers were made for then
            uint32_t current = 0; // Which texture is ours this frame
            bool isTaken = false; // Ours until it's handed over, even if a frame had to give up waiting for it
            bool isReady = false; // To draw on
            XrRect2Di part{}; // How much of the picture is in use
        };

        [[nodiscard]] bool createEye(XrSession session, int64_t format, const XrViewConfigurationView& size, Eye& eye) const;
        [[nodiscard]] static bool wrapTextures(Eye& eye);
        [[nodiscard]] static bool wrapTogether(Eye& eye, int samples);
        [[nodiscard]] bool openEye(Eye& eye, const EyeDetail& detail) const;
        [[nodiscard]] static bool takePicture(Eye& eye);

        std::span<Eye> getUsed() { return std::span(mEyes).first(mAreTogether ? 1 : mEyes.size()); }

        std::array<Eye, Headset::NUM_EYES> mEyes{}; // Only the first is used when they're together
        bool mAreTogether = false;
        float mSharpest = 1.0f; // Times what the headset recommends
        bool mAreOpen = false;
    };
}
