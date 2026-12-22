#pragma once

#include <array>

#include <openxr/openxr.h>

#include "../BothEyes.h"
#include "EyeImages.h"
#include "OpenXrSession.h"
#include "Swapchain.h"

namespace engine::openxr
{
    // What goes along with the player rather than staying still in the world. In the player's space.
    struct Carried
    {
        std::array<HandController, Headset::NUM_HANDS> hands{};
        PanelDrawn panel;
        bool hasPanel = false;
    };

    // How far everything has moved in each eye's picture since the last one, and how far away it is, from which the headset
    // makes every other frame by itself. It's worked out from the eyes' depth, so it knows how the player moved past
    // things, and how hands and menus did, but not that anything else moved.
    class MotionImages
    {
    public:
        using Infos = std::array<XrCompositionLayerSpaceWarpInfoFB, Headset::NUM_EYES>;

        // Makes the pictures the first time. False where the headset or the graphics can't do it.
        [[nodiscard]] bool prepare(const OpenXrSession& session);
        // Once both eyes are drawn
        void draw(const EyeImages& eyes, const OpenXrSession::Eyes& places, const PlayerSpace& space, const Carried& carried);
        // Hands them over and has the eyes' layers refer to them, when they were drawn
        void addTo(OpenXrSession::Layers& layers);
        // After a pause, so the next frame isn't compared with one from long ago
        void forget() { mHasLast = false; }

    private:
        [[nodiscard]] bool create(const OpenXrSession& session);
        void placeCarried(bothEyes::Motion& motion, const OpenXrSession::Eyes& places, const Carried& carried) const;
        // The same part as is in use of the eyes' pictures. A Quest 2 reads the wrong places when the two differ.
        [[nodiscard]] XrRect2Di findPart(const Rectangle& part) const;
        // Whether the player was put somewhere else, rather than moving there
        [[nodiscard]] bool isJump(const Pose& moved) const;

        Swapchain mMoves;
        Swapchain mDepth;
        int mWidth = 0;
        int mHeight = 0;
        XrRect2Di mPart{};
        bool mIsTried = false;
        bool mIsReady = false;
        bool mIsDrawn = false;
        bool mHasLast = false;
        OpenXrSession::Eyes mLastEyes{}; // As in the last frame
        Carried mLastCarried;
        PlayerSpace mLastSpace;
        XrExtent2Di mLastSize{};
        Pose mMoved; // How far the player's space moved up to this frame
        Pose mLastMoved;
        Infos mInfos{};
    };
}
