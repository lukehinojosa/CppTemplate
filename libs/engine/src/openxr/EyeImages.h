#pragma once

#include <array>
#include <cstdint>
#include <span>

#include <openxr/openxr.h>
#include <raylib.h>

#include <core/FixedVector.h>

#include "OpenXrBinding.h"
#include "OpenXrFoveation.h"
#include "OpenXrSession.h"
#include "Swapchain.h"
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
        // Which part of its target to draw an eye in, in pixels from the top left
        Rectangle getArea(std::size_t eye) const;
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
            Swapchain pictures;
            int width = 0; // With room for the sharpest
            int height = 0;
            core::FixedVector<unsigned int, MAX_IMAGES> framebuffers; // One around each of its textures
            DrawTarget draw; // Drawn into first, then copied to the headset's, unless both eyes are drawn at once
            unsigned int depth = 0; // For when they are
            int samples = 0; // What the framebuffers were made for then
            XrRect2Di part{}; // How much of the picture is in use
        };

        [[nodiscard]] bool createEye(XrSession session, int64_t format, const XrViewConfigurationView& size, Eye& eye);
        [[nodiscard]] static bool wrapTextures(Eye& eye);
        [[nodiscard]] static bool wrapTogether(Eye& eye, int samples);
        [[nodiscard]] bool openEye(Eye& eye, const EyeDetail& detail);

        std::span<Eye> getUsed() { return std::span(mEyes).first(mAreTogether ? 1 : mEyes.size()); }

        std::array<Eye, Headset::NUM_EYES> mEyes{}; // Only the first is used when they're together
        OpenXrFoveation mFoveation; // Only for when they are, as it works on what's drawn straight into the headset's pictures
        XrSession mSession = XR_NULL_HANDLE;
        bool mAreTogether = false;
        float mSharpest = 1.0f; // Times what the headset recommends
        bool mAreOpen = false;
    };
}
