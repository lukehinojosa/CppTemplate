#include "engine/Headset.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <raymath.h>

#include <core/Assert.h>

#include "BothEyes.h"
#include "HeadsetDevice.h"
#include "engine/HeadsetPad.h"

namespace engine
{
    namespace
    {
        constexpr double SECONDS_TO_COUNT = 0.5; // For the frame rates it gives
        constexpr float PRESSED = 0.5f; // How far a trigger or grip is pulled to count as a button
        constexpr float PARALLEL = 0.999999f; // How alike the eyes' directions are when they count as the same
        constexpr float CLOSEST = 0.25f; // Metres away that something can be and still count as seen by either eye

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

        float dot(Quaternion a, Quaternion b)
        {
            return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
        }

        void widen(ViewEdges& edges, Vector3 point)
        {
            CORE_ASSERT(point.z < 0.0f); // In front
            const float x = point.x / -point.z;
            const float y = point.y / -point.z;
            edges.left = std::min(edges.left, x);
            edges.right = std::max(edges.right, x);
            edges.down = std::min(edges.down, y);
            edges.up = std::max(edges.up, y);
        }

        // Widens the edges seen from one place until they take in what an eye beside it sees, near and far
        void reachAround(ViewEdges& edges, const Pose& from, const Pose& eye, const ViewEdges& seen)
        {
            CORE_ASSERT(seen.left < seen.right);
            CORE_ASSERT(seen.down < seen.up);
            const Quaternion back = QuaternionInvert(from.orientation);
            const Vector3 aside = Vector3RotateByQuaternion(Vector3Subtract(eye.position, from.position), back);
            const Quaternion turned = QuaternionMultiply(back, eye.orientation);
            const std::array<Vector2, 4> corners = {
                { { seen.left, seen.down }, { seen.left, seen.up }, { seen.right, seen.down }, { seen.right, seen.up } }
            };
            for (const Vector2& corner : corners)
            {
                const Vector3 direction = Vector3RotateByQuaternion({ corner.x, corner.y, -1.0f }, turned);
                widen(edges, direction);
                widen(edges, Vector3Add(Vector3Scale(direction, CLOSEST), aside));
            }
        }

        // Eyes facing the same way see everything at the same depth, which rounding would otherwise nudge
        void keepDepth(Matrix& move)
        {
            CORE_ASSERT(std::abs(move.m10 - 1.0f) < 0.01f);
            CORE_ASSERT(std::abs(move.m15 - 1.0f) < 0.01f);
            move.m2 = move.m6 = move.m14 = 0.0f;
            move.m3 = move.m7 = move.m11 = 0.0f;
            move.m10 = move.m15 = 1.0f;
        }

        void addHand(HeadsetPad& pad, const HandController& hand, Hand side)
        {
            CORE_ASSERT(hand.trigger >= 0.0f && hand.trigger <= 1.0f);
            CORE_ASSERT(hand.squeeze >= 0.0f && hand.squeeze <= 1.0f);
            const bool isRight = side == Hand::RIGHT;
            pad.isConnected = pad.isConnected || hand.isTracked;
            pad.set(isRight ? PadButton::FACE_DOWN : PadButton::FACE_LEFT, hand.lowerButton);
            pad.set(isRight ? PadButton::FACE_RIGHT : PadButton::FACE_UP, hand.upperButton);
            pad.set(isRight ? PadButton::RIGHT_STICK : PadButton::LEFT_STICK, hand.stickButton);
            pad.set(isRight ? PadButton::RIGHT_BUMPER : PadButton::LEFT_BUMPER, hand.squeeze > PRESSED);
            pad.set(isRight ? PadButton::RIGHT_TRIGGER : PadButton::LEFT_TRIGGER, hand.trigger > PRESSED);
            pad.set(PadButton::START, pad.isDown(PadButton::START) || hand.menuButton);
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

    Pose findMove(const PlayerSpace& before, const PlayerSpace& now)
    {
        CORE_ASSERT(std::isfinite(before.yaw) && std::isfinite(now.yaw));
        const Vector3 up = { 0.0f, 1.0f, 0.0f };
        const Vector3 position = Vector3RotateByAxisAngle(Vector3Subtract(now.position, before.position), up, -before.yaw);
        CORE_ASSERT(std::isfinite(position.x));
        return { position, QuaternionFromAxisAngle(up, now.yaw - before.yaw) };
    }

    Matrix toMatrix(const Pose& pose)
    {
        CORE_ASSERT(std::isfinite(pose.position.x));
        CORE_ASSERT(std::isfinite(pose.orientation.w));
        return MatrixMultiply(QuaternionToMatrix(pose.orientation), MatrixTranslate(pose.position.x, pose.position.y, pose.position.z));
    }

    Matrix findWayBack(const Pose& eye, const Pose& oldEye, const Matrix& moved)
    {
        const Matrix back = MatrixMultiply(MatrixMultiply(toMatrix(eye), moved), MatrixInvert(toMatrix(oldEye)));
        CORE_ASSERT(std::isfinite(back.m0));
        CORE_ASSERT(std::isfinite(back.m12));
        return back;
    }

    Matrix findCarried(const Pose& now, const Pose& before)
    {
        const Matrix carried = MatrixMultiply(MatrixInvert(toMatrix(now)), toMatrix(before));
        CORE_ASSERT(std::isfinite(carried.m0));
        CORE_ASSERT(std::isfinite(carried.m12));
        return carried;
    }

    JoinedEyes joinEyes(const std::array<Pose, 2>& poses, const std::array<ViewEdges, 2>& edges)
    {
        JoinedEyes both;
        both.pose.position = Vector3Lerp(poses[0].position, poses[1].position, 0.5f);
        both.pose.orientation = QuaternionNlerp(poses[0].orientation, poses[1].orientation, 0.5f);
        both.edges = { 0.0f, 0.0f, 0.0f, 0.0f };
        for (std::size_t eye = 0; eye < poses.size(); eye++)
        {
            reachAround(both.edges, both.pose, poses[eye], edges[eye]);
        }
        CORE_ASSERT(both.edges.left < both.edges.right && both.edges.down < both.edges.up);

        const Rectangle anywhere = { 0.0f, 0.0f, 1.0f, 1.0f };
        const View middle = makeEyeView(both.pose.position, both.pose.orientation, both.edges, {}, anywhere);
        const Matrix toSpace = MatrixMultiply(MatrixInvert(middle.projection), MatrixInvert(middle.view));
        const bool areParallel = std::abs(dot(poses[0].orientation, poses[1].orientation)) > PARALLEL;
        for (std::size_t eye = 0; eye < poses.size(); eye++)
        {
            const View view = makeEyeView(poses[eye].position, poses[eye].orientation, edges[eye], {}, anywhere);
            both.moves[eye] = MatrixMultiply(MatrixMultiply(toSpace, view.view), view.projection);
            if (areParallel)
            {
                keepDepth(both.moves[eye]);
            }
        }
        CORE_ASSERT(std::isfinite(both.moves[0].m0) && std::isfinite(both.moves[1].m0));
        return both;
    }

    Headset::Headset() : mpFrame(std::make_unique<HeadsetFrame>())
    {
    }

    Headset::~Headset() = default;

    bool Headset::isBuiltIn()
    {
        return hasHeadsetDevice();
    }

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
        if (!mIsAllowed)
        {
            TraceLog(LOG_INFO, "HEADSET: VR is off in the editor; the headset button beside Play turns it on");
            return false;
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
        countFrame();
        mSpace = playerSpaceOf(camera);
        placeHands();
        CORE_ASSERT(mIsStarted);
    }

    void Headset::countFrame()
    {
        CORE_ASSERT(mCountedFrames >= 0);
        CORE_ASSERT(mCountedSeconds >= 0.0);
        mCountedSeconds += mpFrame->seconds;
        mCountedFrames++;
        if (mCountedSeconds >= SECONDS_TO_COUNT)
        {
            mDrawnRate = (float)((double)mCountedFrames / mCountedSeconds);
            mCountedSeconds = 0.0;
            mCountedFrames = 0;
        }
    }

    bool Headset::isPacing() const
    {
        return mIsStarted && mpDevice->isPacing();
    }

    double Headset::getFrameSeconds() const
    {
        return mpFrame->seconds;
    }

    double Headset::getLeadSeconds() const
    {
        CORE_ASSERT(std::isfinite(mpFrame->lead));
        return mpFrame->lead;
    }

    double Headset::getBudgetSeconds() const
    {
        return mpFrame->shortest * (double)getScreensPerFrame();
    }

    bool Headset::canChooseFilling() const
    {
        CORE_ASSERT(!mIsStarted || mpDevice != nullptr);
        return mIsStarted && mpDevice->canFillFrames();
    }

    int Headset::getScreensPerFrame() const
    {
        CORE_ASSERT(mpFrame->screens >= 1);
        return isShown() ? mpFrame->screens : 1;
    }

    double Headset::getGpuSeconds() const
    {
        CORE_ASSERT(mpFrame->gpuSeconds >= 0.0);
        return isShown() ? mpFrame->gpuSeconds : 0.0;
    }

    double Headset::getShareLeft() const
    {
        CORE_ASSERT(mpFrame->ownSeconds >= 0.0);
        if (!isShown() || mpFrame->ownSeconds <= 0.0 || mpFrame->shortest <= 0.0)
        {
            return 0.0;
        }
        return std::max(1.0 - mpFrame->ownSeconds / mpFrame->shortest, 0.0);
    }

    float Headset::getSharpest() const
    {
        const float sharpest = mIsStarted ? mpDevice->getSharpest() : 1.0f;
        CORE_ASSERT(sharpest >= 1.0f);
        return sharpest;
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

    bool Headset::openPanel(int width, int height, PanelTarget& panel)
    {
        CORE_ASSERT(width > 0 && height > 0);
        return mIsPanelSharp && isShown() && mpDevice->openPanel(width, height, panel);
    }

    void Headset::placePanel(const PanelDrawn& panel)
    {
        CORE_ASSERT(panel.size.x > 0.0f && panel.size.y > 0.0f);
        if (isShown())
        {
            mpDevice->placePanel(panel);
        }
    }

    bool Headset::openEyes(const Camera3D& camera, ViewList& views, const EyeDetail& detail)
    {
        if (!CORE_ASSERT(isShown()) || !CORE_ASSERT(views.empty()))
        {
            return false;
        }
        mpDevice->setFillsFrames(mWantsFilled);
        if (!mpDevice->openEyes(*mpFrame, detail))
        {
            return false;
        }
        // The game may have moved the camera since the frame began
        mSpace = playerSpaceOf(camera);
        placeHands();
        if (mpFrame->areEyesTogether)
        {
            const std::array<HeadsetEye, NUM_EYES>& eyes = mpFrame->eyes;
            const JoinedEyes both = joinEyes({ eyes[0].pose, eyes[1].pose }, { eyes[0].edges, eyes[1].edges });
            const Pose pose = toWorld(mSpace, both.pose);
            bothEyes::placeEyes(both.moves);
            View view = makeEyeView(pose.position, pose.orientation, both.edges, eyes[0].target, eyes[0].area);
            view.isBothEyes = true;
            view.rowsFromTop = eyes[0].rowsFromTop;
            view.eyeApart = Vector3Scale(Vector3Subtract(toWorld(mSpace, eyes[1].pose).position, toWorld(mSpace, eyes[0].pose).position), 0.5f);
            return views.push(view);
        }
        addEyes(views);
        return true;
    }

    void Headset::addEyes(ViewList& views) const
    {
        CORE_ASSERT(isShown());
        CORE_ASSERT(views.empty());
        const Vector3 middle = Vector3Lerp(toWorld(mSpace, mpFrame->eyes[0].pose).position, toWorld(mSpace, mpFrame->eyes[1].pose).position, 0.5f);
        for (const HeadsetEye& eye : mpFrame->eyes)
        {
            const Pose pose = toWorld(mSpace, eye.pose);
            View view = makeEyeView(pose.position, pose.orientation, eye.edges, eye.target, eye.area);
            view.head = middle;
            view.rowsFromTop = eye.rowsFromTop;
            (void)views.push(view); // Two always fit
        }
    }

    bool Headset::findEyes(const Camera3D& camera, ViewList& views)
    {
        if (!CORE_ASSERT(isShown()) || !CORE_ASSERT(views.empty()) || !mpDevice->findEyes(*mpFrame))
        {
            return false;
        }
        mSpace = playerSpaceOf(camera);
        std::for_each(mpFrame->eyes.begin(), mpFrame->eyes.end(), [](HeadsetEye& eye)
        {
            eye.target = {};
            eye.rowsFromTop = 0;
        });
        addEyes(views);
        return true;
    }

    View Headset::getWideView() const
    {
        constexpr ViewEdges EDGES = { -1.45f, 1.45f, -1.4f, 1.15f };
        const Pose head = getHead();
        CORE_ASSERT(isShown());
        CORE_ASSERT(std::isfinite(head.position.x));
        View view = makeEyeView(head.position, head.orientation, EDGES, {}, { 0.0f, 0.0f, 1.0f, 1.0f });
        view.isBothEyes = true;
        return view;
    }

    EyePictures Headset::closeEyes()
    {
        return CORE_ASSERT(mIsStarted) ? mpDevice->closeEyes(mSpace) : EyePictures{};
    }

    void Headset::endFrame()
    {
        if (mIsStarted)
        {
            mpDevice->endFrame();
        }
    }
}
