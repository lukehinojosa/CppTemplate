#include "MotionImages.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <core/Assert.h>

#include "../BothEyes.h"
#include "OpenXrTools.h"

namespace engine::openxr
{
    namespace
    {
        // How much further than in the last frame the player can be moved, or turned, before it counts as a jump
        constexpr float JUMP = 1.0f; // Metres
        constexpr float SNAP = 0.15f; // Radians

        constexpr double NEAREST = 0.25; // In metres. A Quest 2 leaves parts of the picture black when it's told of less.
        constexpr float NO_HAND = -1.0f;
        constexpr float ALMOST_FURTHEST = 0.9f; // Of the furthest that's drawn

        ViewEdges findEdges(const XrFovf& angles)
        {
            CORE_ASSERT(angles.angleLeft < angles.angleRight);
            CORE_ASSERT(angles.angleDown < angles.angleUp);
            return { std::tan(angles.angleLeft), std::tan(angles.angleRight), std::tan(angles.angleDown), std::tan(angles.angleUp) };
        }
    }

    bool MotionImages::prepare(const OpenXrSession& session)
    {
        CORE_ASSERT(session.getSession() != XR_NULL_HANDLE);
        if (!mIsTried)
        {
            mIsTried = true; // Trying again each frame wouldn't help
            mIsReady = session.canFillFrames() && create(session);
            TraceLog(LOG_INFO, "HEADSET: %s every other frame by itself", mIsReady ? "makes" : "can't make");
        }
        CORE_ASSERT(!mIsReady || mWidth > 0);
        return mIsReady;
    }

    bool MotionImages::create(const OpenXrSession& session)
    {
        const bothEyes::MotionKinds kinds = bothEyes::getMotionKinds();
        XrSystemSpaceWarpPropertiesFB wanted{};
        wanted.type = XR_TYPE_SYSTEM_SPACE_WARP_PROPERTIES_FB;
        XrSystemProperties properties{};
        properties.type = XR_TYPE_SYSTEM_PROPERTIES;
        properties.next = &wanted;
        if (kinds.moves == 0 || !worked(xrGetSystemProperties(session.getInstance(), session.getSystem(), &properties), "Asking how to say what moved") ||
            wanted.recommendedMotionVectorImageRectWidth == 0 || wanted.recommendedMotionVectorImageRectHeight == 0)
        {
            return false;
        }
        mWidth = (int)wanted.recommendedMotionVectorImageRectWidth;
        mHeight = (int)wanted.recommendedMotionVectorImageRectHeight;
        XrSwapchainCreateInfo info = describePictures(kinds.moves, (uint32_t)mWidth, (uint32_t)mHeight);
        info.arraySize = (uint32_t)Headset::NUM_EYES;
        if (!mMoves.create(session.getSession(), info))
        {
            return false;
        }
        info.format = kinds.depth;
        info.usageFlags = XR_SWAPCHAIN_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT;
        CORE_ASSERT(mWidth > 0 && mHeight > 0);
        return mDepth.create(session.getSession(), info);
    }

    XrRect2Di MotionImages::findPart(const Rectangle& part) const
    {
        CORE_ASSERT(part.width > 0.0f && part.height > 0.0f);
        CORE_ASSERT(mWidth > 0 && mHeight > 0);
        const int left = (int)std::round(part.x * (float)mWidth);
        const int bottom = (int)std::round(part.y * (float)mHeight);
        const int right = (int)std::round((part.x + part.width) * (float)mWidth);
        const int top = (int)std::round((part.y + part.height) * (float)mHeight);
        return { { left, bottom }, { std::max(1, right - left), std::max(1, top - bottom) } };
    }

    bool MotionImages::isJump(const Pose& moved) const
    {
        const float turned = std::abs(getYaw(moved) - getYaw(mLastMoved));
        CORE_ASSERT(std::isfinite(turned));
        CORE_ASSERT(std::isfinite(moved.position.x));
        return distance(moved.position, mLastMoved.position) > JUMP || turned > SNAP;
    }

    void MotionImages::placeCarried(bothEyes::Motion& motion, const OpenXrSession::Eyes& places, const Carried& carried) const
    {
        std::array<Pose, 3> now = { carried.hands[0].aim, carried.hands[1].aim, carried.panel.pose };
        std::array<Pose, 3> before = { mLastCarried.hands[0].aim, mLastCarried.hands[1].aim, mLastCarried.panel.pose };
        for (std::size_t i = 0; i < carried.hands.size(); i++)
        {
            const HandController& hand = carried.hands[i];
            const Vector3 fist = Vector3Transform(hand.grip.position, MatrixInvert(toMatrix(hand.aim)));
            const float laser = carried.hasPanel && carried.panel.pointing == (Hand)i ? carried.panel.laser : 0.0f;
            motion.hands[i] = { fist.x, fist.y, fist.z, hand.isTracked ? laser : NO_HAND };
            before[i] = mHasLast && mLastCarried.hands[i].isTracked ? before[i] : now[i];
        }
        before[2] = mHasLast && mLastCarried.hasPanel ? before[2] : now[2];
        if (carried.hasPanel)
        {
            motion.panel = { carried.panel.size.x * 0.5f, carried.panel.size.y * 0.5f };
            motion.panelPicture = carried.panel.picture;
            motion.bar = carried.panel.bar;
            motion.button = carried.panel.button;
        }
        for (std::size_t i = 0; i < motion.carriedMoves.size(); i++)
        {
            const std::size_t eye = i % Headset::NUM_EYES;
            const std::size_t thing = i / Headset::NUM_EYES;
            CORE_ASSERT(thing < now.size());
            const Pose place = toPose(places[eye].pose);
            motion.carriedMoves[i] = findWayBack(place, toPose(mHasLast ? mLastEyes[eye].pose : places[eye].pose), findCarried(now[thing], before[thing]));
            motion.intoCarried[i] = MatrixMultiply(toMatrix(place), MatrixInvert(toMatrix(now[thing])));
        }
        CORE_ASSERT(motion.panel.x >= 0.0f);
    }

    void MotionImages::draw(const EyeImages& eyes, const OpenXrSession::Eyes& places, const PlayerSpace& space, const Carried& carried)
    {
        CORE_ASSERT(mIsReady && !mIsDrawn);
        CORE_ASSERT(eyes.areTogether());
        if (!mMoves.take() || !mDepth.take())
        {
            return;
        }
        bothEyes::Motion motion;
        motion.eyes = eyes.getTexture();
        motion.part = eyes.getPart();
        motion.moves = mMoves.getTextures()[mMoves.getCurrent()];
        motion.movesDepth = mDepth.getTextures()[mDepth.getCurrent()];
        motion.size = { mWidth, mHeight };
        mPart = findPart(motion.part);
        motion.nearestSaid = std::max(NEAREST, rlGetCullDistanceNear());
        mMoved = mHasLast ? findMove(mLastSpace, space) : Pose{};
        // Right after the pictures change size, a Quest 2 makes one up by reading the last frame at this one's size, which
        // makes the whole world jump. It shows the last one again instead.
        const XrExtent2Di size = eyes.describe(0).imageRect.extent;
        const bool isResized = size.width != mLastSize.width || size.height != mLastSize.height;
        const bool isCut = !mHasLast || isResized || isJump(mMoved);
        for (std::size_t i = 0; i < places.size(); i++)
        {
            const XrView& before = mHasLast ? mLastEyes[i] : places[i];
            motion.edges[i] = findEdges(places[i].fov);
            motion.oldEdges[i] = findEdges(before.fov);
            motion.worldMoves[i] = findWayBack(toPose(places[i].pose), toPose(before.pose), toMatrix(mMoved));
            mInfos[i].layerFlags = isCut ? XR_COMPOSITION_LAYER_SPACE_WARP_INFO_FRAME_SKIP_BIT_FB : 0;
        }
        placeCarried(motion, places, carried);
        mLastEyes = places;
        mLastCarried = carried;
        mLastMoved = mMoved;
        mLastSpace = space;
        mLastSize = size;
        mHasLast = true;
        mIsDrawn = bothEyes::drawMotion(motion);
        if (!mIsDrawn)
        {
            TraceLog(LOG_WARNING, "HEADSET: couldn't draw what moved, so every frame is ours to make");
            mIsReady = false;
        }
    }

    void MotionImages::addTo(OpenXrSession::Layers& layers)
    {
        if (!mIsDrawn)
        {
            return;
        }
        mIsDrawn = false;
        mMoves.release();
        mDepth.release();
        for (std::size_t i = 0; i < layers.size(); i++)
        {
            XrCompositionLayerSpaceWarpInfoFB& info = mInfos[i];
            info.type = XR_TYPE_COMPOSITION_LAYER_SPACE_WARP_INFO_FB;
            info.motionVectorSubImage = { mMoves.getHandle(), mPart, (uint32_t)i };
            info.depthSubImage = { mDepth.getHandle(), mPart, (uint32_t)i };
            info.appSpaceDeltaPose = toXrPose(mMoved);
            info.minDepth = 0.0f;
            info.maxDepth = 1.0f;
            // Only which things are in front matters, so both are far off. A Quest 2 moves the whole picture along with the head
            // as if it was all as near as the first, and with the furthest there instead, it leaves out all other movement.
            info.nearZ = (float)rlGetCullDistanceFar() * ALMOST_FURTHEST;
            info.farZ = (float)rlGetCullDistanceFar();
            CORE_ASSERT(info.farZ > info.nearZ);
            CORE_ASSERT(layers[i].next == nullptr);
            layers[i].next = &info;
        }
    }
}
