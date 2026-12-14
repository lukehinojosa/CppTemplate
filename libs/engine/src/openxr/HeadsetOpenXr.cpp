#include <cmath>

#include <core/Assert.h>

#include "../HeadsetDevice.h"
#include "EyeImages.h"
#include "OpenXrInput.h"
#include "OpenXrSession.h"
#include "OpenXrTools.h"

namespace engine
{
    namespace
    {
        // A headset on this computer, or streaming from it, through whichever VR software is in use
        class OpenXrHeadset : public HeadsetDevice
        {
        public:
            [[nodiscard]] bool start(HeadsetOrigin origin, float) override
            {
                return mSession.start(origin) && mInput.start(mSession) && mImages.start(mSession);
            }

            [[nodiscard]] bool isAlive() const override { return mSession.isAlive(); }
            [[nodiscard]] bool isPacing() const override { return mSession.isRunning(); }

            void beginFrame(HeadsetFrame& frame) override
            {
                frame.isShown = false;
                frame.hands = {};
                endFrame(); // Only if the last one was cut short
                mSession.readEvents();
                if (!mSession.beginFrame())
                {
                    return;
                }
                frame.seconds = mSession.getFrameSeconds();
                frame.wasRecentred = mSession.wasRecentred();
                frame.shortest = mSession.getShortestFrame();
                frame.isShown = mSession.shouldDraw() && mSession.findHead(frame.head);
                if (frame.isShown)
                {
                    mInput.read(mSession, frame.hands);
                }
                CORE_ASSERT(std::isfinite(frame.head.position.y));
                CORE_ASSERT(!mImages.areOpen());
            }

            [[nodiscard]] bool openEyes(HeadsetFrame& frame, const EyeDetail& detail) override
            {
                CORE_ASSERT(frame.isShown);
                openxr::EyeImages::Targets targets;
                if (!mSession.shouldDraw() || !mSession.findEyes(mEyes) || !mImages.open(targets, detail))
                {
                    return false;
                }
                (void)mSession.findHead(frame.head); // Otherwise it stays where it was when the frame began
                for (std::size_t i = 0; i < mEyes.size(); i++)
                {
                    const XrFovf& angles = mEyes[i].fov;
                    frame.eyes[i].target = targets[i];
                    frame.eyes[i].area = { 0.0f, 0.0f, (float)targets[i].texture.width, (float)targets[i].texture.height };
                    frame.eyes[i].pose = openxr::toPose(mEyes[i].pose);
                    frame.eyes[i].edges = { std::tan(angles.angleLeft), std::tan(angles.angleRight), std::tan(angles.angleDown),
                                            std::tan(angles.angleUp) };
                    CORE_ASSERT(angles.angleLeft < angles.angleRight);
                }
                return true;
            }

            EyePicture closeEyes() override { return mImages.finish(); }

            void endFrame() override
            {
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
                CORE_ASSERT(!mImages.areOpen());
                mSession.endFrame(&layers);
            }

            void rumble(Hand hand, float strength, float seconds) override { mInput.rumble(mSession, hand, strength, seconds); }

        private:
            // First, so it's let go of after the rest, which belong to it
            openxr::OpenXrSession mSession;
            openxr::OpenXrInput mInput;
            openxr::EyeImages mImages;
            openxr::OpenXrSession::Eyes mEyes{};
        };
    }

    std::unique_ptr<HeadsetDevice> makeHeadsetDevice()
    {
        return std::make_unique<OpenXrHeadset>();
    }

    void prepareForHeadset()
    {
    }
}
