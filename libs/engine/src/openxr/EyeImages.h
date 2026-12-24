#pragma once

#include <algorithm>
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
        // Changing which pictures are in use costs a headset that fills in frames one of them, so then only the largest are
        [[nodiscard]] bool open(Targets& targets, const EyeDetail& detail, bool isFilling);
        // How large the headset asks for an eye to be drawn
        Vector2 getUsualSize(std::size_t eye) const;
        // How many rows an eye's whole target has, of which only some may be in use
        int getRows(std::size_t eye) const;
        // Which part of its target to draw an eye in, in pixels from the top left
        Rectangle getArea(std::size_t eye) const;
        // Smooths what was drawn into those pictures, and gives the left one to look at until they're released
        EyePicture finish();
        // Gives them to the headset. Does nothing when none are open.
        void release();
        [[nodiscard]] bool areOpen() const { return mAreOpen; }
        // Whether both eyes have the same target, to be drawn at once
        [[nodiscard]] bool areTogether() const { return mAreTogether; }

        // What both eyes are being drawn into when they're together, and how much of it is in use, as shares of its size
        unsigned int getTexture() const { return getEye(0).pictures.getTextures()[getEye(0).pictures.getCurrent()]; }
        Rectangle getPart() const;

        XrSwapchainSubImage describe(std::size_t eye) const;

    private:
        // Both eyes drawn at once share pictures, made in several sizes. The chip goes over a whole picture however little
        // of it is in use, and making new ones takes long enough to see.
        static constexpr std::size_t MOST_SIZES = 3;

        // One eye's, or one size of both eyes' in layers when they're drawn at once
        struct Eye
        {
            Swapchain pictures;
            float highest = 1.0f; // The largest scale there's room for, of what the headset recommends
            int width = 0;
            int height = 0;
            core::FixedVector<unsigned int, MAX_IMAGES> framebuffers; // One around each of its textures
            DrawTarget draw; // Drawn into first, then copied to the headset's, unless both eyes are drawn at once
            unsigned int depth = 0; // For when they are
            int rows = 0; // Of what's drawn into, whether that's these or the headset's
            int samples = 0; // What the framebuffers were made for then
            Foveation foveation = Foveation::NONE;
            XrRect2Di part{}; // How much of the picture is in use
        };

        [[nodiscard]] bool createEye(XrSession session, int64_t format, const XrViewConfigurationView& size, Eye& eye);
        [[nodiscard]] static bool wrapTextures(Eye& eye);
        [[nodiscard]] static bool wrapTogether(Eye& eye, int samples);
        [[nodiscard]] bool openEye(Eye& eye, const EyeDetail& detail);

        // The smallest with room for it, or the largest
        std::size_t findSize(float scale) const;
        std::span<Eye> getUsed() { return mAreTogether ? std::span(mEyes).subspan(mSize, 1) : std::span(mEyes).first(Headset::NUM_EYES); }
        const Eye& getEye(std::size_t eye) const { return mEyes[mAreTogether ? mSize : eye]; }

        std::array<Eye, std::max(MOST_SIZES, Headset::NUM_EYES)> mEyes{}; // The left and right, or every size of both
        std::size_t mSizeCount = 0; // When they're together
        std::size_t mSize = 0; // The one in use
        OpenXrFoveation mFoveation; // Only for when they are, as it works on what's drawn straight into the headset's pictures
        XrSession mSession = XR_NULL_HANDLE;
        bool mAreTogether = false;
        bool mAreOpen = false;
    };
}
