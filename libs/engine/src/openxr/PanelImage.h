#pragma once

#include <openxr/openxr.h>
#include <raylib.h>

#include <core/FixedVector.h>

#include "OpenXrSession.h"
#include "Swapchain.h"

namespace engine::openxr
{
    // The menus' panel as a picture of its own. The headset then draws it as sharply as its screens can show, however
    // finely the world behind is drawn.
    class PanelImage
    {
    public:
        PanelImage() = default;
        ~PanelImage();
        PanelImage(const PanelImage&) = delete;
        PanelImage& operator=(const PanelImage&) = delete;

        [[nodiscard]] bool open(const OpenXrSession& session, int width, int height, PanelTarget& panel);
        [[nodiscard]] bool isOpen() const { return mIsOpen; }
        // In the player's own space. Without this it isn't shown.
        void place(const Pose& pose, Vector2 size);
        // Hands it over, and says whether there's one to show and where
        [[nodiscard]] bool release(XrCompositionLayerQuad& layer);

    private:
        [[nodiscard]] bool create(const OpenXrSession& session, int width, int height);
        void unload();

        Swapchain mSwapchain;
        core::FixedVector<unsigned int, MAX_IMAGES> mFramebuffers; // One around each of its textures
        int mWidth = 0;
        int mHeight = 0;
        Pose mPose;
        Vector2 mSize{};
        bool mIsOpen = false;
        bool mIsPlaced = false;
        bool mStartsAtTop = false; // How its pictures are stored
        bool mHasFailed = false; // Then it isn't tried again
    };
}
