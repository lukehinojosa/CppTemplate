#include "engine/Headset.h"

#include <cmath>

#include <raymath.h>

#include <core/Assert.h>

#include "HeadsetDevice.h"
#include "engine/HeadsetPad.h"

namespace engine
{
    namespace
    {
        constexpr float PRESSED = 0.5f; // How far a trigger or grip is pulled to count as a button

        float yawOf(Vector3 forward, Vector3 up)
        {
            CORE_ASSERT(Vector3Length(forward) > 0.0f);
            // Straight up or down faces no way along the ground, so the top of the picture decides
            if (std::abs(forward.x) + std::abs(forward.z) < 0.001f * std::abs(forward.y))
            {
                forward = forward.y < 0.0f ? up : Vector3Negate(up);
            }
            const float yaw = std::atan2(-forward.x, -forward.z);
            CORE_ASSERT(std::isfinite(yaw));
            return yaw;
        }

        void addHand(HeadsetPad& pad, const HandController& hand, Hand side)
        {
            CORE_ASSERT(hand.trigger >= 0.0f && hand.trigger <= 1.0f);
            CORE_ASSERT(hand.squeeze >= 0.0f && hand.squeeze <= 1.0f);
            const bool isRight = side == Hand::RIGHT;
            pad.isConnected = pad.isConnected || hand.isTracked;
            pad.buttons[isRight ? GAMEPAD_BUTTON_RIGHT_FACE_DOWN : GAMEPAD_BUTTON_RIGHT_FACE_LEFT] = hand.lowerButton;
            pad.buttons[isRight ? GAMEPAD_BUTTON_RIGHT_FACE_RIGHT : GAMEPAD_BUTTON_RIGHT_FACE_UP] = hand.upperButton;
            pad.buttons[isRight ? GAMEPAD_BUTTON_RIGHT_THUMB : GAMEPAD_BUTTON_LEFT_THUMB] = hand.stickButton;
            pad.buttons[isRight ? GAMEPAD_BUTTON_RIGHT_TRIGGER_1 : GAMEPAD_BUTTON_LEFT_TRIGGER_1] = hand.squeeze > PRESSED;
            pad.buttons[isRight ? GAMEPAD_BUTTON_RIGHT_TRIGGER_2 : GAMEPAD_BUTTON_LEFT_TRIGGER_2] = hand.trigger > PRESSED;
            pad.buttons[GAMEPAD_BUTTON_MIDDLE_RIGHT] = pad.buttons[GAMEPAD_BUTTON_MIDDLE_RIGHT] || hand.menuButton;
            (isRight ? pad.rightStick : pad.leftStick) = hand.stick;
        }
    }

    PlayerSpace playerSpaceOf(const Camera3D& camera)
    {
        return { camera.position, yawOf(Vector3Subtract(camera.target, camera.position), camera.up) };
    }

    float getYaw(const Pose& pose)
    {
        return yawOf(Vector3RotateByQuaternion({ 0.0f, 0.0f, -1.0f }, pose.orientation),
                     Vector3RotateByQuaternion({ 0.0f, 1.0f, 0.0f }, pose.orientation));
    }

    Pose toWorld(const PlayerSpace& space, const Pose& pose)
    {
        const Quaternion turned = QuaternionFromAxisAngle({ 0.0f, 1.0f, 0.0f }, space.yaw);
        return { Vector3Add(space.position, Vector3RotateByQuaternion(pose.position, turned)),
                 QuaternionMultiply(turned, pose.orientation) };
    }

    Headset::Headset() : mpFrame(std::make_unique<HeadsetFrame>())
    {
    }

    Headset::~Headset() = default;

    bool Headset::start(HeadsetOrigin origin, float frameRate)
    {
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(frameRate >= 0.0f))
        {
            return false;
        }
        if (mIsStarted)
        {
            return true;
        }
        mpDevice = makeHeadsetDevice();
        if (mpDevice == nullptr)
        {
            TraceLog(LOG_INFO, "HEADSET: this build has no VR");
            return false;
        }
        mIsStarted = mpDevice->start(origin, frameRate);
        if (!mIsStarted)
        {
            mpDevice.reset();
        }
        CORE_ASSERT(mIsStarted == (mpDevice != nullptr));
        return mIsStarted;
    }

    void Headset::stop()
    {
        mIsStarted = false;
        mpDevice.reset();
        *mpFrame = {};
        mHands = {};
    }

    bool Headset::isStarted() const
    {
        return mIsStarted;
    }

    bool Headset::isShown() const
    {
        return mIsStarted && mpFrame->isShown;
    }

    bool Headset::wasRecentred() const
    {
        return isShown() && mpFrame->wasRecentred;
    }

    Pose Headset::getHead() const
    {
        return toWorld(mSpace, mpFrame->head);
    }

    Pose Headset::getHeadInSpace() const
    {
        return mpFrame->head;
    }

    const HandController& Headset::getHand(Hand hand) const
    {
        return mHands[(std::size_t)hand];
    }

    void Headset::rumble(Hand hand, float strength, float seconds)
    {
        if (!CORE_ASSERT(strength >= 0.0f && strength <= 1.0f) || !CORE_ASSERT(seconds >= 0.0f))
        {
            return;
        }
        if (isShown())
        {
            mpDevice->rumble(hand, strength, seconds);
        }
    }

    void Headset::turn(Camera3D& camera, float angle) const
    {
        CORE_ASSERT(std::isfinite(angle));
        const Vector3 up = { 0.0f, 1.0f, 0.0f };
        // Where the head would be in the camera's space now, which a move this frame may have changed
        const Vector3 head = toWorld(playerSpaceOf(camera), mpFrame->head).position;
        const Vector3 forward = Vector3RotateByAxisAngle(Vector3Subtract(camera.target, camera.position), up, angle);
        camera.position = Vector3Add(head, Vector3RotateByAxisAngle(Vector3Subtract(camera.position, head), up, angle));
        camera.target = Vector3Add(camera.position, forward);
        CORE_ASSERT(std::isfinite(camera.position.x) && std::isfinite(camera.position.z));
    }

    void Headset::placeHands()
    {
        for (std::size_t i = 0; i < NUM_HANDS; i++)
        {
            mHands[i] = mpFrame->hands[i];
            mHands[i].grip = toWorld(mSpace, mHands[i].grip);
            mHands[i].aim = toWorld(mSpace, mHands[i].aim);
        }
    }

    void Headset::beginFrame(const Camera3D& camera)
    {
        if (!mIsStarted)
        {
            return;
        }
        mpDevice->beginFrame(*mpFrame);
        CORE_ASSERT(mpFrame->seconds >= 0.0);
        if (!mpDevice->isAlive())
        {
            TraceLog(LOG_INFO, "HEADSET: the headset is gone, so the game carries on in the window");
            stop();
            return;
        }
        mSpace = playerSpaceOf(camera);
        placeHands();
        CORE_ASSERT(mIsStarted);
    }

    bool Headset::isPacing() const
    {
        return mIsStarted && mpDevice->isPacing();
    }

    double Headset::getFrameSeconds() const
    {
        return mpFrame->seconds;
    }

    double Headset::getBudgetSeconds() const
    {
        return mpFrame->shortest;
    }

    float Headset::findFrameRate(float atLeast) const
    {
        CORE_ASSERT(atLeast >= 0.0f);
        const float rate = mIsStarted ? mpDevice->findFrameRate(atLeast) : 0.0f;
        CORE_ASSERT(rate == 0.0f || rate >= atLeast);
        return rate;
    }

    void Headset::askForFrameRate(float rate)
    {
        if (CORE_ASSERT(rate > 0.0f) && mIsStarted)
        {
            mpDevice->askForFrameRate(rate);
        }
    }

    HeadsetPad Headset::makePad() const
    {
        HeadsetPad pad;
        if (isShown())
        {
            addHand(pad, getHand(Hand::LEFT), Hand::LEFT);
            addHand(pad, getHand(Hand::RIGHT), Hand::RIGHT);
        }
        return pad;
    }

    bool Headset::openEyes(const Camera3D& camera, ViewList& views, const EyeDetail& detail)
    {
        if (!CORE_ASSERT(isShown()) || !CORE_ASSERT(views.empty()))
        {
            return false;
        }
        if (!mpDevice->openEyes(*mpFrame, detail))
        {
            return false;
        }
        // The game may have moved the camera since the frame began
        mSpace = playerSpaceOf(camera);
        placeHands();
        for (const HeadsetEye& eye : mpFrame->eyes)
        {
            const Pose pose = toWorld(mSpace, eye.pose);
            (void)views.push(makeEyeView(pose.position, pose.orientation, eye.edges, eye.target, eye.area)); // Two always fit
        }
        return true;
    }

    EyePicture Headset::closeEyes()
    {
        return CORE_ASSERT(mIsStarted) ? mpDevice->closeEyes() : EyePicture{};
    }

    void Headset::endFrame()
    {
        if (mIsStarted)
        {
            mpDevice->endFrame();
        }
    }
}
