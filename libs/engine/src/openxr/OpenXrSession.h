#pragma once

#include <array>

#include <openxr/openxr.h>

#include "OpenXrBinding.h"
#include "engine/FrameFilling.h"
#include "engine/Headset.h"

namespace engine::openxr
{
    // The connection to the headset's software: whether the player is there, when frames are due, and where things are.
    // It knows nothing about how pictures are drawn.
    class OpenXrSession
    {
    public:
        using Eyes = std::array<XrView, Headset::NUM_EYES>;
        using Layers = std::array<XrCompositionLayerProjectionView, Headset::NUM_EYES>;

        OpenXrSession() = default;
        ~OpenXrSession();
        OpenXrSession(const OpenXrSession&) = delete;
        OpenXrSession& operator=(const OpenXrSession&) = delete;

        [[nodiscard]] bool start(HeadsetOrigin origin);

        // Follows what the headset's software says is happening, such as being put on or switched off
        void readEvents();
        [[nodiscard]] bool isRunning() const { return mIsRunning; }
        [[nodiscard]] bool isAlive() const { return mIsAlive; }

        // Waits until the headset is ready for a frame. False when there's no frame to make.
        [[nodiscard]] bool beginFrame();
        // Whether anyone would see what's drawn this frame
        [[nodiscard]] bool shouldDraw() const { return mIsFrameOpen && mShouldDraw; }
        double getFrameSeconds() const { return mFrameSeconds; }
        // From when the frame began until it's seen, give or take a steady amount as the clocks may differ
        double getLeadSeconds() const { return mLeadSeconds; }
        // Whether the player's space was moved since the last frame, as when they recentre the headset
        [[nodiscard]] bool wasRecentred() const { return mWasRecentred; }
        // From the headset's rate when it has said that. Otherwise it's the shortest it has asked for, as it may ask for
        // longer ones while it fills in frames itself.
        double getShortestFrame() const { return mRate > 0.0f ? 1.0 / (double)mRate : (mCanFillFrames ? mShortestFrame : mFilling.getShortest()); }
        // How many pictures the screens show for each frame, more than 1 while its own software makes some unasked
        [[nodiscard]] int getScreens() const { return mCanFillFrames ? 1 : mFilling.getScreens(); }
        // Shows the eyes, or nothing when there's nothing to show. A panel goes behind them, where they're see-through.
        // Sharpening is only for the eyes, where the headset can. Does nothing without a frame.
        void endFrame(const Layers* pLayers, XrCompositionLayerQuad* pPanel = nullptr, bool isSharpened = false);

        // Where things will be when this frame is seen
        [[nodiscard]] bool findEyes(Eyes& eyes) const;
        [[nodiscard]] bool findPose(XrSpace space, Pose& pose) const;
        [[nodiscard]] bool findHead(Pose& pose) const { return findPose(mHeadSpace, pose); }

        // Whether the headset turns the panel the right way up, or it has to be drawn that way
        [[nodiscard]] bool flipsPanel() const { return mCanFlipLayers && getPictureRules().startsAtTop; }

        // Whether the headset can make every other frame from how the game says things moved
        [[nodiscard]] bool canFillFrames() const { return mCanFillFrames; }

        XrInstance getInstance() const { return mInstance; }
        XrSystemId getSystem() const { return mSystem; }
        XrSession getSession() const { return mSession; }

    private:
        [[nodiscard]] bool createInstance();
        [[nodiscard]] bool findHeadset();
        [[nodiscard]] bool createSpaces(HeadsetOrigin origin);
        [[nodiscard]] bool createSpace(XrReferenceSpaceType type, XrSpace& space);
        void changeState(XrSessionState state);

        XrInstance mInstance = XR_NULL_HANDLE;
        bool mCanSmoothLayers = false; // Has the headset take more care over layers it shrinks
        bool mCanFlipLayers = false;
        bool mCanFillFrames = false;
        XrSystemId mSystem = XR_NULL_SYSTEM_ID;
        XrSession mSession = XR_NULL_HANDLE;
        XrSpace mPlayerSpace = XR_NULL_HANDLE;
        XrSpace mHeadSpace = XR_NULL_HANDLE;
        XrTime mDisplayTime = 0;
        XrTime mRecentreTime = 0; // When the player's space is about to move, or 0
        double mFrameSeconds = 0.0;
        double mLeadSeconds = 0.0;
        double mShortestFrame = 0.0;
        FillingWatch mFilling; // For software that fills in frames without being asked
        float mRate = 0.0f; // Once the headset has said it changed
        int mFramesToSkip = 0; // Before the shortest frame counts, as a Quest starts at its home's faster rate
        bool mIsRunning = false;
        bool mIsAlive = false;
        bool mIsFrameOpen = false;
        bool mShouldDraw = false;
        bool mWasRecentred = false;
    };
}
