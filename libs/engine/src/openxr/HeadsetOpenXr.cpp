#include <cmath>

#include <core/Assert.h>
#include <core/Platform.h>

#include "../BothEyes.h"
#include "../HeadsetDevice.h"
#include "EyeImages.h"
#include "MotionImages.h"
#include "OpenXrGpuTime.h"
#include "OpenXrInput.h"
#include "OpenXrRates.h"
#include "OpenXrSession.h"
#include "OpenXrTools.h"
#include "PanelImage.h"

namespace engine
{
    namespace
    {
        // About as many pixels as a Quest's screens have, as what it recommends is fewer
        constexpr float SHARPEST = 1.3f;

        // A headset on this computer, or streaming from it, through whichever VR software is in use
        class OpenXrHeadset : public HeadsetDevice
        {
        public:
            [[nodiscard]] bool start(HeadsetOrigin origin, float frameRate) override
            {
                CORE_ASSERT(frameRate >= 0.0f);
                if (!mSession.start(origin) || !mInput.start(mSession))
                {
                    return false;
                }
                mGpuTime.start(mSession.getInstance(), mSession.getSession());
                if (!mImages.start(mSession, getSharpest()))
                {
                    return false;
                }
                mRates.start(mSession.getInstance(), mSession.getSession());
                mFixedRate = frameRate > 0.0f ? mRates.findNearest(frameRate) : 0.0f;
                return true;
            }

            [[nodiscard]] bool isAlive() const override { return mSession.isAlive(); }
            [[nodiscard]] bool isPacing() const override { return mSession.isRunning(); }

            [[nodiscard]] float findFrameRate(float atLeast) const override { return mRates.findFrom(atLeast); }
            void askForFrameRate(float rate) override { mRates.ask(mSession.getSession(), rate); }

            // Only where there's a way to tell whether there's time for it
            [[nodiscard]] float getSharpest() const override { return mGpuTime.isAvailable() ? SHARPEST : 1.0f; }

            void beginFrame(HeadsetFrame& frame) override
            {
                frame.isShown = false;
                frame.gpuSeconds = 0.0;
                frame.hands = {};
                endFrame(); // Only if the last one was cut short
                const bool wasRunning = mSession.isRunning();
                mSession.readEvents();
                if (mSession.isRunning() && !wasRunning && mFixedRate > 0.0f)
                {
                    askForFrameRate(mFixedRate);
                }
                if (!mSession.beginFrame())
                {
                    return;
                }
                frame.seconds = mSession.getFrameSeconds();
                frame.lead = mSession.getLeadSeconds();
                frame.wasRecentred = mSession.wasRecentred();
                frame.shortest = mSession.getShortestFrame();
                frame.screens = mIsFilling ? 2 : mSession.getScreens();
                frame.isShown = mSession.shouldDraw() && mSession.findHead(frame.head);
                mCarried.hasPanel = false;
                mAreEyesFound = false;
                if (!frame.isShown || frame.wasRecentred)
                {
                    mMotion.forget();
                }
                if (frame.isShown)
                {
                    mInput.read(mSession, frame.hands);
                    mCarried.hands = frame.hands;
                    frame.ownSeconds = mGpuTime.readOwn(mSession.getSession());
                    (void)mGpuTime.read(mSession.getSession(), frame.gpuSeconds); // Stays at 0 when there's nothing new
                }
                CORE_ASSERT(std::isfinite(frame.head.position.y));
                CORE_ASSERT(!mImages.areOpen());
            }

            [[nodiscard]] bool findEyes(HeadsetFrame& frame) override
            {
                CORE_ASSERT(frame.isShown);
                CORE_ASSERT(!mImages.areOpen());
                if (mImages.areTogether() || !locateEyes(frame))
                {
                    return false;
                }
                for (std::size_t i = 0; i < mEyes.size(); i++)
                {
                    const Vector2 size = mImages.getUsualSize(i);
                    frame.eyes[i].area = { 0.0f, 0.0f, size.x, size.y };
                }
                mAreEyesFound = true;
                return true;
            }

            [[nodiscard]] bool openEyes(HeadsetFrame& frame, const EyeDetail& detail) override
            {
                CORE_ASSERT(frame.isShown);
                openxr::EyeImages::Targets targets;
                if (!mAreEyesFound && !locateEyes(frame))
                {
                    return false;
                }
                const bool wasFilling = mIsFilling;
                mIsFilling = mWantsFilled && mImages.areTogether() && mMotion.prepare(mSession);
                if (mIsFilling && !wasFilling)
                {
                    mMotion.forget();
                }
                bothEyes::keepNearness(mIsFilling);
                if (!mImages.open(targets, detail, mIsFilling))
                {
                    return false;
                }
                mIsSharpened = detail.isSharpened;
                frame.areEyesTogether = mImages.areTogether();
                (void)mSession.findHead(frame.head); // Otherwise it stays where it was when the frame began
                for (std::size_t i = 0; i < mEyes.size(); i++)
                {
                    frame.eyes[i].target = targets[i];
                    frame.eyes[i].area = mImages.getArea(i);
                    frame.eyes[i].rowsFromTop = openxr::getPictureRules().startsAtTop ? mImages.getRows(i) : 0;
                }
                return true;
            }

            void setFillsFrames(bool isFilling) override { mWantsFilled = isFilling; }
            [[nodiscard]] bool canFillFrames() const override { return mSession.canFillFrames(); }

            EyePictures closeEyes(const PlayerSpace& space) override
            {
                const EyePictures pictures = mImages.finish();
                if (mIsFilling)
                {
                    mMotion.draw(mImages, mEyes, space, mCarried);
                }
                return pictures;
            }

            [[nodiscard]] bool openPanel(int width, int height, PanelTarget& panel) override
            {
                CORE_ASSERT(width > 0 && height > 0);
                return mSession.shouldDraw() && mPanel.open(mSession, width, height, panel);
            }

            void placePanel(const PanelDrawn& panel) override
            {
                CORE_ASSERT(panel.size.x > 0.0f && panel.size.y > 0.0f);
                mCarried.panel = panel;
                mCarried.hasPanel = true;
                if (mPanel.isOpen())
                {
                    mPanel.place(panel.pose, panel.size);
                }
            }

            void endFrame() override
            {
                XrCompositionLayerQuad panel{};
                const bool hasPanel = mPanel.release(panel);
                if (!mImages.areOpen())
                {
                    mSession.endFrame(nullptr);
                    return;
                }
                CORE_ASSERT(mSession.shouldDraw());
                mImages.release();
                openxr::OpenXrSession::Layers layers{};
                for (std::size_t i = 0; i < layers.size(); i++)
                {
                    layers[i].type = XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW;
                    layers[i].pose = mEyes[i].pose;
                    layers[i].fov = mEyes[i].fov;
                    layers[i].subImage = mImages.describe(i);
                }
                mMotion.addTo(layers);
                CORE_ASSERT(!mImages.areOpen());
                mSession.endFrame(&layers, hasPanel ? &panel : nullptr, mIsSharpened);
            }

            void rumble(Hand hand, float strength, float seconds) override { mInput.rumble(mSession, hand, strength, seconds); }

        private:
            [[nodiscard]] bool locateEyes(HeadsetFrame& frame)
            {
                CORE_ASSERT(frame.isShown);
                if (!mSession.shouldDraw() || !mSession.findEyes(mEyes))
                {
                    return false;
                }
                for (std::size_t i = 0; i < mEyes.size(); i++)
                {
                    const XrFovf& angles = mEyes[i].fov;
                    CORE_ASSERT(angles.angleLeft < angles.angleRight);
                    frame.eyes[i].pose = openxr::toPose(mEyes[i].pose);
                    frame.eyes[i].edges = { std::tan(angles.angleLeft), std::tan(angles.angleRight), std::tan(angles.angleDown),
                                            std::tan(angles.angleUp) };
                }
                return true;
            }

            // First, so it's let go of after the rest, which belong to it
            openxr::OpenXrSession mSession;
            openxr::OpenXrInput mInput;
            openxr::EyeImages mImages;
            openxr::MotionImages mMotion;
            openxr::Carried mCarried;
            openxr::PanelImage mPanel;
            openxr::OpenXrRates mRates;
            openxr::OpenXrGpuTime mGpuTime;
            float mFixedRate = 0.0f; // 0 when the game hasn't asked for one
            bool mIsSharpened = false;
            bool mWantsFilled = false;
            bool mIsFilling = false; // The headset makes every other frame
            openxr::OpenXrSession::Eyes mEyes{};
            bool mAreEyesFound = false; // For this frame already
        };
    }

    bool hasHeadsetDevice()
    {
        return true;
    }

    std::unique_ptr<HeadsetDevice> makeHeadsetDevice()
    {
        return std::make_unique<OpenXrHeadset>();
    }

    void prepareForHeadset()
    {
        bothEyes::allow();
    }
}
