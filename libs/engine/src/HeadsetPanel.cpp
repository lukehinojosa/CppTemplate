#include "engine/HeadsetPanel.h"

#include <algorithm>
#include <cmath>

#include <imgui.h>
#include <raylib.h>
#include <raymath.h>
#include <rlImGui.h>
#include <rlgl.h>

#include <core/Assert.h>

#include "BothEyes.h"
#include "engine/Graphics.h"
#include "engine/View.h"

namespace engine
{
    namespace
    {
        // In metres, seconds and radians
        constexpr float PANEL_WIDTH = 1.7f;
        constexpr float PANEL_HEIGHT = 1.2f; // At most
        constexpr float TURN_BEFORE_MOVING = 0.8f;
        constexpr float WALK_BEFORE_MOVING = 0.5f;
        constexpr float CLOSE_ENOUGH = 0.03f;
        constexpr float GLIDE_SPEED = 6.0f;

        constexpr float SHORTEST_REACH = 0.5f; // For carrying the panel
        constexpr float LONGEST_REACH = 5.0f;
        constexpr float LEAST_LEVEL = 0.25f; // Nearer overhead than this, which way the panel is from the player means little
        constexpr float NARROWEST = 0.5f;
        constexpr float WIDEST = 5.0f;
        constexpr float REEL_SPEED = 1.2f; // How fast the stick sends it away, as a share of how far it is
        constexpr float CARRY_SPEED = 18.0f; // Slow enough to hide a shaking hand
        constexpr float NEAREST_RETURN = 0.6f;
        constexpr float FURTHEST_RETURN = 3.0f;
        constexpr float MOST_DROP = 0.5f;

        constexpr float BAR_BELOW = 0.06f; // From the panel's edge to the middle of the bar
        constexpr Vector2 BAR_AREA = { 0.5f, 0.09f }; // Where pointing counts, with the button at its right end
        constexpr float BAR_SHARE = 0.8f; // Of that, before the button starts
        constexpr float BAR_LEFT = 0.04f; // Where it starts and ends, as shares of the area
        constexpr float BAR_RIGHT = BAR_SHARE - 0.06f;
        constexpr float BAR_HELD_THICKNESS = 0.011f; // At its thickest
        constexpr float BUTTON_SIZE = 0.03f;
        constexpr float BAR_SECONDS = 0.7f; // It stays this long after it was last pointed near

        constexpr float PRESS_AT = 0.6f; // The trigger has to come back further than this to let go, so it can't flicker
        constexpr float RELEASE_AT = 0.4f;
        constexpr float SCROLL_SPEED = 12.0f; // Notches of a mouse wheel each second
        constexpr float SCROLL_DEADZONE = 0.25f;

        constexpr int HIDDEN_SIZE = 16; // Pixels

        constexpr Color LASER = { 120, 200, 255, 160 };
        constexpr Color BAR = { 205, 210, 222, 255 };
        constexpr Color BAR_HELD = { 120, 200, 255, 255 };
        constexpr Color BUTTON = { 38, 42, 54, 255 };
        constexpr Color HANDLE = { 70, 76, 90, 255 };

        Vector3 pointOn(const Pose& panel, Vector2 size, float x, float y)
        {
            return Vector3Add(panel.position, Vector3RotateByQuaternion({ (x - 0.5f) * size.x, (0.5f - y) * size.y, 0.0f }, panel.orientation));
        }

        Pose getBarPose(const Pose& panel, Vector2 size)
        {
            CORE_ASSERT(size.y > 0.0f);
            return { pointOn(panel, size, 0.5f, 1.0f + BAR_BELOW / size.y), panel.orientation };
        }

        // Something in the world as the player's own space has it
        Pose toSpace(const PlayerSpace& space, const Pose& pose)
        {
            const Quaternion back = QuaternionFromAxisAngle({ 0.0f, 1.0f, 0.0f }, -space.yaw);
            return { Vector3RotateByQuaternion(Vector3Subtract(pose.position, space.position), back), QuaternionMultiply(back, pose.orientation) };
        }

        // Whether the GUI wants the mouse; false before there is one
        bool isGuiUsingMouse()
        {
            return ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse;
        }
    }

    PanelPlace placePanel(const Pose& head)
    {
        return { .anchor = head.position, .yaw = getYaw(head) };
    }

    PanelPlace followHead(const PanelPlace& place, const Pose& head, float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || place.isSet)
        {
            return place;
        }
        const PanelPlace wanted = placePanel(head);
        const float turn = std::remainder(wanted.yaw - place.yaw, 2.0f * PI); // The short way round
        const Vector3 walk = Vector3Subtract(wanted.anchor, place.anchor);
        CORE_ASSERT(std::isfinite(turn));

        PanelPlace next = place;
        const bool isFar = std::abs(turn) > TURN_BEFORE_MOVING || Vector3Length(walk) > WALK_BEFORE_MOVING;
        const bool isNear = std::abs(turn) < CLOSE_ENOUGH && Vector3Length(walk) < CLOSE_ENOUGH;
        next.isMoving = isFar || (place.isMoving && !isNear);
        if (next.isMoving)
        {
            const float part = 1.0f - std::exp(-GLIDE_SPEED * dt);
            next.yaw = std::remainder(place.yaw + turn * part, 2.0f * PI);
            next.anchor = Vector3Add(place.anchor, Vector3Scale(walk, part));
        }
        return next;
    }

    Pose getPanelPose(const PanelPlace& place)
    {
        return toWorld({ place.anchor, place.yaw }, { { 0.0f, -place.drop, -place.distance }, QuaternionFromAxisAngle({ 1.0f, 0.0f, 0.0f }, place.tilt) });
    }

    PanelPlace setPanel(const PanelPlace& place, const Pose& head, Vector3 middle)
    {
        const Vector3 from = Vector3Subtract(middle, head.position);
        const float level = std::hypot(from.x, from.z);
        if (!CORE_ASSERT(std::isfinite(level)))
        {
            return place;
        }
        PanelPlace next = place;
        next.anchor = head.position;
        next.yaw = level > LEAST_LEVEL ? std::atan2(-from.x, -from.z) : place.yaw;
        next.distance = std::max(level, LEAST_LEVEL);
        next.drop = -from.y;
        next.tilt = -std::atan2(next.drop, next.distance);
        next.isMoving = false;
        next.isSet = true;
        CORE_ASSERT(std::isfinite(next.yaw + next.tilt));
        return next;
    }

    PanelPlace returnPanel(const PanelPlace& place, const Pose& head)
    {
        CORE_ASSERT(place.distance > 0.0f);
        PanelPlace next = placePanel(head);
        if (place.isSet)
        {
            next.distance = std::clamp(place.distance, NEAREST_RETURN, FURTHEST_RETURN);
            next.drop = std::clamp(place.drop, -MOST_DROP, MOST_DROP);
            next.tilt = -std::atan2(next.drop, next.distance);
            next.isSet = true;
        }
        CORE_ASSERT(std::isfinite(next.tilt));
        return next;
    }

    float stretchPanel(float width, float apartBefore, float apart)
    {
        if (!CORE_ASSERT(width > 0.0f) || !CORE_ASSERT(apartBefore >= 0.0f && apart >= 0.0f))
        {
            return width;
        }
        return std::clamp(width + apart - apartBefore, NARROWEST, WIDEST);
    }

    Vector2 getPanelSize(float width, float height)
    {
        if (!CORE_ASSERT(width > 0.0f) || !CORE_ASSERT(height > 0.0f))
        {
            return {};
        }
        const float scale = std::min(PANEL_WIDTH / width, PANEL_HEIGHT / height);
        return { width * scale, height * scale };
    }

    bool findPanelHit(const Pose& panel, Vector2 size, const Pose& aim, PanelHit& hit)
    {
        if (!CORE_ASSERT(size.x > 0.0f && size.y > 0.0f))
        {
            return false;
        }
        // Worked out as the panel sees it, where it's flat and facing +z
        const Quaternion unturned = QuaternionInvert(panel.orientation);
        const Vector3 from = Vector3RotateByQuaternion(Vector3Subtract(aim.position, panel.position), unturned);
        const Vector3 forward = Vector3RotateByQuaternion({ 0.0f, 0.0f, -1.0f }, aim.orientation);
        const Vector3 direction = Vector3RotateByQuaternion(forward, unturned);
        if (from.z <= 0.0f || direction.z >= -0.0001f)
        {
            return false;
        }
        const float distance = -from.z / direction.z;
        const Vector2 spot = { (from.x + direction.x * distance) / size.x + 0.5f, 0.5f - (from.y + direction.y * distance) / size.y };
        if (spot.x < 0.0f || spot.x > 1.0f || spot.y < 0.0f || spot.y > 1.0f)
        {
            return false;
        }
        hit = { spot, distance };
        CORE_ASSERT(distance > 0.0f);
        return true;
    }

    PanelPart findPanelPart(const Pose& panel, Vector2 size, const Pose& aim, float& distance)
    {
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        PanelHit hit;
        if (!findPanelHit(getBarPose(panel, size), BAR_AREA, aim, hit))
        {
            return PanelPart::NONE;
        }
        distance = hit.distance;
        CORE_ASSERT(distance > 0.0f);
        return hit.spot.x < BAR_SHARE ? PanelPart::BAR : PanelPart::HIDE;
    }

    void HeadsetPanel::setShown(bool isShown)
    {
        mIsReturning = mIsReturning || (isShown && !mIsShown);
        mIsShown = isShown;
    }

    bool HeadsetPanel::point(const Headset& headset, Hand hand, PanelHit& hit) const
    {
        const HandController& controller = headset.getHand(hand);
        return controller.isTracked && findPanelHit(toWorld(headset.getSpace(), getPanelPose(mPlace)), mSize, controller.aim, hit);
    }

    void HeadsetPanel::update(const Headset& headset, float dt)
    {
        if (!CORE_ASSERT(headset.isShown()) || !CORE_ASSERT(dt >= 0.0f))
        {
            return;
        }
        readMenuButton(headset);
        const Pose head = headset.getHeadInSpace();
        const bool isLost = !mIsPlaced || mIsReturning || headset.wasRecentred();
        mPlace = isLost ? returnPanel(mPlace, head) : followHead(mPlace, head, dt);
        mIsPlaced = true;
        mIsReturning = false;
        mSize = getPanelSize((float)std::max(1, GetScreenWidth()), (float)std::max(1, GetScreenHeight()));
        mSize = Vector2Scale(mSize, mScale);

        pickHand(headset);
        useBar(headset, dt);
        const HandController& hand = headset.getHand(mPointing);
        mIsHit = mIsShown && !mIsHolding && point(headset, mPointing, mHit);
        mIsDown = mIsHit && hand.trigger > (mIsDown ? RELEASE_AT : PRESS_AT);
        mIsOnMenu = mIsHit && isGuiUsingMouse();

        const float scroll = mIsOnMenu && std::abs(hand.stick.y) > SCROLL_DEADZONE ? -hand.stick.y * SCROLL_SPEED * dt : 0.0f;
        rlImGuiSetPointer(mIsHit, mHit.spot.x * (float)GetScreenWidth(), mHit.spot.y * (float)GetScreenHeight(), mIsDown, scroll);
    }

    void HeadsetPanel::readMenuButton(const Headset& headset)
    {
        CORE_ASSERT(headset.isShown());
        const bool isDown = headset.getHand(Hand::LEFT).menuButton || headset.getHand(Hand::RIGHT).menuButton;
        if (isDown && !mIsMenuDown && (!mIsShown || mMenuButton == PanelButton::TOGGLES))
        {
            setShown(!mIsShown);
            mIsMenuTaken = true;
        }
        mIsMenuTaken = mIsMenuTaken && isDown;
        mIsMenuDown = isDown;
        CORE_ASSERT(mIsMenuDown || !mIsMenuTaken);
    }

    void HeadsetPanel::pickHand(const Headset& headset)
    {
        // Pulling the other trigger, or gripping the bar with that hand, swaps them unless this one is busy
        const Hand other = mPointing == Hand::LEFT ? Hand::RIGHT : Hand::LEFT;
        CORE_ASSERT(other != mPointing);
        if (mIsDown || mIsHolding || !headset.getHand(other).isTracked)
        {
            return;
        }
        const HandController& hand = headset.getHand(other);
        float distance = 0.0f;
        const bool isGrabbing = mIsShown && mIsMovable && !mIsStretching && hand.squeeze > PRESS_AT &&
                                findPanelPart(toWorld(headset.getSpace(), getPanelPose(mPlace)), mSize, hand.aim, distance) == PanelPart::BAR;
        if (hand.trigger > PRESS_AT || isGrabbing || !headset.getHand(mPointing).isTracked)
        {
            mPointing = other;
            mIsPulled = false;
            mIsGripped = false;
        }
        CORE_ASSERT(!mIsCarrying);
    }

    void HeadsetPanel::useBar(const Headset& headset, float dt)
    {
        const HandController& hand = headset.getHand(mPointing);
        const bool wasPulled = mIsPulled;
        mIsPulled = hand.trigger > (wasPulled ? RELEASE_AT : PRESS_AT);
        const bool wasGripped = mIsGripped;
        mIsGripped = hand.squeeze > (wasGripped ? RELEASE_AT : PRESS_AT);
        mIsHolding = mIsHolding && (mIsPulled || mIsGripped) && hand.isTracked;
        mIsCarrying = mIsCarrying && mIsGripped && mIsHolding && mIsShown && mIsMovable;
        stretch(headset);
        if (mIsCarrying)
        {
            carry(headset, dt);
            return;
        }
        const Pose panel = toWorld(headset.getSpace(), getPanelPose(mPlace));
        const bool canUse = mIsShown && mIsMovable && hand.isTracked && !mIsHolding;
        mPart = canUse ? findPanelPart(panel, mSize, hand.aim, mReach) : PanelPart::NONE;
        PanelHit hit;
        // The bar shows for either hand, as either can take it
        const bool isNear = mPart != PanelPart::NONE || (canUse && (point(headset, Hand::LEFT, hit) || point(headset, Hand::RIGHT, hit)));
        mBarSeconds = isNear ? BAR_SECONDS : std::max(0.0f, mBarSeconds - dt);
        const bool isTaking = mPart == PanelPart::BAR && mIsGripped && !wasGripped;
        const bool isHiding = mPart == PanelPart::HIDE && mIsPulled && !wasPulled;
        if (!isTaking && !isHiding)
        {
            return;
        }
        mIsHolding = true;
        mIsCarrying = isTaking;
        if (mIsCarrying)
        {
            const Pose aim = toSpace(headset.getSpace(), hand.aim);
            const Vector3 away = Vector3Subtract(getBarPose(getPanelPose(mPlace), mSize).position, aim.position);
            mHeldAt = Vector3RotateByQuaternion(away, QuaternionInvert(aim.orientation));
            return;
        }
        mPart = PanelPart::NONE;
        setShown(false);
        CORE_ASSERT(!mIsShown);
    }

    void HeadsetPanel::stretch(const Headset& headset)
    {
        const HandController& hand = headset.getHand(mPointing);
        const HandController& other = headset.getHand(mPointing == Hand::LEFT ? Hand::RIGHT : Hand::LEFT);
        const bool isGripping = other.isTracked && other.squeeze > (mIsStretching ? RELEASE_AT : PRESS_AT);
        CORE_ASSERT(mSize.x > 0.0f);
        if (!mIsCarrying || !isGripping)
        {
            mIsStretching = mIsStretching && isGripping; // Still not the game's until it lets go
            mApart = -1.0f;
            return;
        }
        const float apart = Vector3Distance(hand.grip.position, other.grip.position);
        if (mApart < 0.0f)
        {
            mApart = apart;
            mWidthBefore = mSize.x;
            mIsStretching = true;
        }
        const float change = stretchPanel(mWidthBefore, mApart, apart) / mSize.x;
        mScale *= change;
        mSize = Vector2Scale(mSize, change);
        CORE_ASSERT(mScale > 0.0f);
    }

    void HeadsetPanel::carry(const Headset& headset, float dt)
    {
        CORE_ASSERT(mIsCarrying && mIsHolding);
        const HandController& hand = headset.getHand(mPointing);
        const float reach = Vector3Length(mHeldAt);
        if (!CORE_ASSERT(reach > 0.0f))
        {
            return;
        }
        const float push = std::abs(hand.stick.y) > SCROLL_DEADZONE ? -hand.stick.y : 0.0f;
        const float wanted = std::clamp(reach * (1.0f + push * REEL_SPEED * dt), SHORTEST_REACH, LONGEST_REACH);
        mHeldAt = Vector3Scale(mHeldAt, wanted / reach);
        const Pose aim = toSpace(headset.getSpace(), hand.aim);
        const Pose panel = getPanelPose(mPlace);
        const Vector3 above = Vector3Subtract(panel.position, getBarPose(panel, mSize).position); // The bar stays in the hand as it grows
        const Vector3 middle = Vector3Add(Vector3Add(aim.position, Vector3RotateByQuaternion(mHeldAt, aim.orientation)), above);
        const float part = 1.0f - std::exp(-CARRY_SPEED * dt);
        mPlace = setPanel(mPlace, headset.getHeadInSpace(), Vector3Lerp(panel.position, middle, part));
        mReach = Vector3Distance(getBarPose(getPanelPose(mPlace), mSize).position, aim.position);
        mBarSeconds = BAR_SECONDS;
        CORE_ASSERT(mPlace.isSet);
    }

    void HeadsetPanel::reset()
    {
        mPlace = {};
        mPart = PanelPart::NONE;
        mIsHolding = false;
        mIsCarrying = false;
        mIsStretching = false;
        mIsPulled = false;
        mIsGripped = false;
        mIsMenuDown = false;
        mIsMenuTaken = false;
        mBarSeconds = 0.0f;
        mIsPlaced = false;
        mIsHit = false;
        mIsDown = false;
        mIsOnMenu = false;
        rlImGuiUseMouse();
    }

    void HeadsetPanel::letGo()
    {
        mIsDown = false;
        rlImGuiSetPointer(false, 0.0f, 0.0f, false, 0.0f);
        CORE_ASSERT(!mIsDown);
    }

    void HeadsetPanel::unload()
    {
        if (mLayer.id != 0)
        {
            UnloadRenderTexture(mLayer);
            mLayer = {};
        }
    }

    void HeadsetPanel::beginLayer(Headset& headset)
    {
        CORE_ASSERT(IsWindowReady());
        mIsDrawn = mIsShown;
        // The size of the window, so 2D drawing laid out for that fits. A hidden one still has to go somewhere.
        const int width = mIsDrawn ? std::max(1, GetScreenWidth()) : HIDDEN_SIZE;
        const int height = mIsDrawn ? std::max(1, GetScreenHeight()) : HIDDEN_SIZE;
        PanelTarget apart;
        mIsApart = mIsDrawn && headset.openPanel(width, height, apart);
        mStartsAtTop = mIsApart && apart.startsAtTop;
        if (!mIsApart && (mLayer.texture.width != width || mLayer.texture.height != height))
        {
            unload();
            mLayer = LoadRenderTexture(width, height);
            SetTextureFilter(mLayer.texture, TEXTURE_FILTER_BILINEAR);
            SetTextureWrap(mLayer.texture, TEXTURE_WRAP_CLAMP); // Or the top edge shows a little of the bottom one
        }
        if (!mIsApart)
        {
            mDrawn = mLayer;
        }
        else
        {
            mDrawn = apart.target;
        }
        CORE_ASSERT(mDrawn.id != 0);
        BeginTextureMode(mDrawn);
        ClearBackground(BLANK);
        // Keeps how see-through each part is, which ordinary blending would spoil
        rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE, RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
        BeginBlendMode(BLEND_CUSTOM_SEPARATE);
    }

    void HeadsetPanel::endLayer(Headset& headset) const
    {
        CORE_ASSERT(mDrawn.id != 0);
        CORE_ASSERT(mSize.x > 0.0f);
        EndBlendMode();
        EndTextureMode();
        if (mIsDrawn)
        {
            headset.placePanel(describe());
        }
        // A menu may just have turned VR off, which takes the headset's own pictures with it
        if (!mIsApart || headset.isShown())
        {
            graphics::smoothWhenShrunk(mDrawn.texture.id);
        }
    }

    PanelDrawn HeadsetPanel::describe() const
    {
        CORE_ASSERT(mIsDrawn);
        CORE_ASSERT(mDrawn.texture.id != 0);
        PanelDrawn drawn;
        drawn.pose = getPanelPose(mPlace);
        drawn.size = mSize;
        drawn.picture = mDrawn.texture.id;
        drawn.pointing = mPointing;
        drawn.laser = hasLaser() ? getLaserLength() : 0.0f;
        if (mBarSeconds > 0.0f)
        {
            const float height = -0.5f * mSize.y - BAR_BELOW;
            drawn.bar = { (BAR_LEFT - 0.5f) * BAR_AREA.x, (BAR_RIGHT - 0.5f) * BAR_AREA.x, height, BAR_HELD_THICKNESS };
            drawn.button = { BAR_SHARE * 0.5f * BAR_AREA.x, height, BUTTON_SIZE };
        }
        return drawn;
    }

    void HeadsetPanel::beginWorld() const
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(mDrawn.id != 0);
        rlDrawRenderBatchActive();
        graphics::allowOpacity(!mIsApart); // See-through parts of the world would let what's behind it show
    }

    void HeadsetPanel::endWorld() const
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(mDrawn.id != 0);
        rlDrawRenderBatchActive();
        graphics::allowOpacity(true);
        bothEyes::sayNearness();
    }

    void HeadsetPanel::draw(const Headset& headset) const
    {
        if (!CORE_ASSERT(headset.isShown()) || !CORE_ASSERT(mIsPlaced))
        {
            return;
        }
        const Pose panel = toWorld(headset.getSpace(), getPanelPose(mPlace));
        // Over the world, so a wall can't hide the way out of a menu. The hands come after, being nearer still.
        if (mIsApart)
        {
            cutHole(panel, headset.isFillingFrames());
        }
        rlDrawRenderBatchActive();
        rlDisableDepthTest();
        rlDisableBackfaceCulling();
        if (!mIsApart && mIsDrawn)
        {
            drawPanel(panel);
        }
        if (mIsDrawn && mBarSeconds > 0.0f)
        {
            drawBar(panel);
        }
        if (hasLaser())
        {
            drawPointer(headset);
        }
        rlDrawRenderBatchActive();
        rlEnableBackfaceCulling();
        rlEnableDepthTest();
        if (headset.showsControllers())
        {
            drawController(headset.getHand(Hand::LEFT));
            drawController(headset.getHand(Hand::RIGHT));
        }
        EndBlendMode();
    }

    void HeadsetPanel::cutHole(const Pose& panel, bool isRestKept) const
    {
        CORE_ASSERT(mIsApart);
        CORE_ASSERT(mDrawn.texture.id != 0);
        // The world is dimmed by as much as the panel hides it, and the panel is added behind
        rlSetBlendFactorsSeparate(RL_ZERO, RL_ONE_MINUS_SRC_ALPHA, RL_ZERO, isRestKept ? RL_ONE_MINUS_SRC_ALPHA : RL_ZERO, RL_FUNC_ADD, RL_FUNC_ADD);
        BeginBlendMode(BLEND_CUSTOM_SEPARATE);
        rlDrawRenderBatchActive();
        rlDisableDepthTest();
        rlDisableBackfaceCulling();
        drawCorners(panel);
        if (isRestKept)
        {
            // The hole has to be clear all through, though the menu isn't quite solid
            rlSetBlendFactorsSeparate(RL_ZERO, RL_ONE, RL_ZERO, RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
            BeginBlendMode(BLEND_CUSTOM_SEPARATE);
            drawCorners(panel);
            rlDrawRenderBatchActive();
            drawCorners(panel);
        }
        // What comes next is solid again, so it hides the panel
        rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE, RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
        BeginBlendMode(BLEND_CUSTOM_SEPARATE);
    }

    void HeadsetPanel::drawBehind(const Headset& headset) const
    {
        if (!CORE_ASSERT(headset.isShown()) || !CORE_ASSERT(isApart()))
        {
            return;
        }
        rlDrawRenderBatchActive();
        rlDisableDepthTest();
        rlDisableBackfaceCulling();
        drawPanel(toWorld(headset.getSpace(), getPanelPose(mPlace)));
        rlDrawRenderBatchActive();
        rlEnableBackfaceCulling();
        rlEnableDepthTest();
    }

    void HeadsetPanel::drawPanel(const Pose& panel) const
    {
        CORE_ASSERT(mDrawn.id != 0);
        BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
        drawCorners(panel);
        EndBlendMode();
    }

    void HeadsetPanel::drawCorners(const Pose& panel) const
    {
        if (!CORE_ASSERT(mDrawn.id != 0) || !CORE_ASSERT(mSize.x > 0.0f))
        {
            return;
        }
        rlSetTexture(mDrawn.texture.id);
        rlBegin(RL_QUADS);
        rlColor4ub(255, 255, 255, 255);
        for (const Vector2 corner : { Vector2{ 0.0f, 1.0f }, Vector2{ 1.0f, 1.0f }, Vector2{ 1.0f, 0.0f }, Vector2{ 0.0f, 0.0f } })
        {
            const Vector3 place = pointOn(panel, mSize, corner.x, corner.y);
            rlTexCoord2f(corner.x, mStartsAtTop ? corner.y : 1.0f - corner.y); // Usually the bottom row is stored first
            rlVertex3f(place.x, place.y, place.z);
        }
        rlEnd();
        rlSetTexture(0);
    }

    void HeadsetPanel::drawBar(const Pose& panel) const
    {
        CORE_ASSERT(mIsShown || mIsDrawn);
        CORE_ASSERT(mSize.x > 0.0f);
        const Pose bar = getBarPose(panel, mSize);
        const bool isOnBar = mIsCarrying || mPart == PanelPart::BAR;
        const float thickness = isOnBar ? BAR_HELD_THICKNESS : 0.008f;
        DrawCapsule(pointOn(bar, BAR_AREA, BAR_LEFT, 0.5f), pointOn(bar, BAR_AREA, BAR_RIGHT, 0.5f), thickness, 10, 6, mIsCarrying ? BAR_HELD : isOnBar ? RAYWHITE : BAR);

        // A round button with a cross on it
        const bool isOnButton = mPart == PanelPart::HIDE;
        const Vector3 middle = pointOn(bar, BAR_AREA, (1.0f + BAR_SHARE) * 0.5f, 0.5f);
        const Vector3 thin = Vector3RotateByQuaternion({ 0.0f, 0.0f, 0.001f }, bar.orientation);
        DrawCylinderEx(middle, Vector3Add(middle, thin), BUTTON_SIZE, BUTTON_SIZE, 28, isOnButton ? BAR_HELD : BUTTON);
        const float arm = 0.011f;
        for (const float side : { -1.0f, 1.0f })
        {
            const Vector3 along = Vector3RotateByQuaternion({ arm * side, arm, 0.0f }, bar.orientation);
            DrawCapsule(Vector3Subtract(middle, along), Vector3Add(middle, along), 0.0022f, 6, 3, isOnButton ? BUTTON : RAYWHITE);
        }
    }

    void HeadsetPanel::drawPointer(const Headset& headset) const
    {
        const float distance = getLaserLength();
        CORE_ASSERT(distance > 0.0f);
        CORE_ASSERT(!mIsOnMenu || mIsHit);
        const Pose& aim = headset.getHand(mPointing).aim;
        const Vector3 forward = Vector3RotateByQuaternion({ 0.0f, 0.0f, -1.0f }, aim.orientation);
        const Vector3 end = Vector3Add(aim.position, Vector3Scale(forward, distance));
        DrawCylinderEx(aim.position, end, 0.0015f, 0.0015f, 6, LASER);
        DrawSphereEx(end, mIsDown || mIsHolding ? 0.006f : 0.009f, 6, 10, RAYWHITE);
    }

    void HeadsetPanel::drawController(const HandController& hand)
    {
        CORE_ASSERT(hand.trigger >= 0.0f && hand.trigger <= 1.0f);
        if (!hand.isTracked)
        {
            return;
        }
        const Matrix turn = QuaternionToMatrix(hand.grip.orientation);
        const Matrix pose = MatrixMultiply(turn, MatrixTranslate(hand.grip.position.x, hand.grip.position.y, hand.grip.position.z));
        rlPushMatrix();
        rlMultMatrixf(MatrixToFloatV(pose).v);
        DrawCube({ 0.0f, 0.0f, 0.01f }, 0.034f, 0.034f, 0.10f, HANDLE);
        DrawCubeWires({ 0.0f, 0.0f, 0.01f }, 0.034f, 0.034f, 0.10f, BLACK);
        // The front lights up as the trigger is pulled
        DrawCube({ 0.0f, 0.0f, -0.05f }, 0.044f, 0.044f, 0.02f, ColorLerp(LIGHTGRAY, ORANGE, hand.trigger));
        rlPopMatrix();
    }
}
