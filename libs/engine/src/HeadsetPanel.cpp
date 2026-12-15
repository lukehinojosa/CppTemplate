#include "engine/HeadsetPanel.h"

#include <algorithm>
#include <cmath>

#include <imgui.h>
#include <raylib.h>
#include <raymath.h>
#include <rlImGui.h>
#include <rlgl.h>

#include <core/Assert.h>

#include "engine/Graphics.h"
#include "engine/View.h"
#include "files/Roboto.h"

namespace engine
{
    namespace
    {
        // In metres, seconds and radians
        constexpr float PANEL_DISTANCE = 1.6f;
        constexpr float PANEL_DROP = 0.1f; // Below eye level, where it's comfortable to look
        constexpr float PANEL_WIDTH = 1.7f;
        constexpr float PANEL_HEIGHT = 1.2f; // At most
        constexpr float TURN_BEFORE_MOVING = 0.8f;
        constexpr float WALK_BEFORE_MOVING = 0.5f;
        constexpr float CLOSE_ENOUGH = 0.03f;
        constexpr float GLIDE_SPEED = 6.0f;

        constexpr float PRESS_AT = 0.6f; // The trigger has to come back further than this to let go, so it can't flicker
        constexpr float RELEASE_AT = 0.4f;
        constexpr float SCROLL_SPEED = 12.0f; // Notches of a mouse wheel each second
        constexpr float SCROLL_DEADZONE = 0.25f;

        constexpr float LETTER_SIZE = 15.0f; // About as tall as the usual 13 in the built-in font

        constexpr Color LASER = { 120, 200, 255, 160 };
        constexpr Color HANDLE = { 70, 76, 90, 255 };

        Vector3 pointOn(const Pose& panel, Vector2 size, float x, float y)
        {
            return Vector3Add(panel.position, Vector3RotateByQuaternion({ (x - 0.5f) * size.x, (0.5f - y) * size.y, 0.0f }, panel.orientation));
        }

        // Whether the GUI wants the mouse; false before there is one
        bool isGuiUsingMouse()
        {
            return ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse;
        }
    }

    PanelPlace placePanel(const Pose& head)
    {
        return { head.position, getYaw(head), false };
    }

    PanelPlace followHead(const PanelPlace& place, const Pose& head, float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f))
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
        return toWorld({ place.anchor, place.yaw }, { { 0.0f, -PANEL_DROP, -PANEL_DISTANCE }, QuaternionIdentity() });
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
        const Pose head = headset.getHeadInSpace();
        mPlace = mIsPlaced && !headset.wasRecentred() ? followHead(mPlace, head, dt) : placePanel(head);
        mIsPlaced = true;
        mSize = getPanelSize((float)std::max(1, GetScreenWidth()), (float)std::max(1, GetScreenHeight()));

        // Pulling the other trigger swaps hands, unless this one is in the middle of a drag
        const Hand other = mPointing == Hand::LEFT ? Hand::RIGHT : Hand::LEFT;
        if (!mIsDown && (headset.getHand(other).trigger > PRESS_AT || !headset.getHand(mPointing).isTracked) && headset.getHand(other).isTracked)
        {
            mPointing = other;
        }
        const HandController& hand = headset.getHand(mPointing);
        mIsHit = point(headset, mPointing, mHit);
        mIsDown = mIsHit && hand.trigger > (mIsDown ? RELEASE_AT : PRESS_AT);
        mIsOnMenu = mIsHit && isGuiUsingMouse();

        const float scroll = mIsOnMenu && std::abs(hand.stick.y) > SCROLL_DEADZONE ? -hand.stick.y * SCROLL_SPEED * dt : 0.0f;
        rlImGuiSetPointer(mIsHit, mHit.spot.x * (float)GetScreenWidth(), mHit.spot.y * (float)GetScreenHeight(), mIsDown, scroll);
    }

    void HeadsetPanel::reset()
    {
        mIsPlaced = false;
        mIsHit = false;
        mIsDown = false;
        mIsOnMenu = false;
        rlImGuiUseMouse();
    }

    void HeadsetPanel::unload()
    {
        if (mLayer.id != 0)
        {
            UnloadRenderTexture(mLayer);
            mLayer = {};
        }
    }

    void HeadsetPanel::beginGui()
    {
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        CORE_ASSERT(!mIsFontChanged);
        const ImGuiIO& io = ImGui::GetIO();
        if (io.FontDefault != nullptr)
        {
            return;
        }
        if (mpFont == nullptr)
        {
            ImFontConfig config;
            config.FontDataOwnedByAtlas = false;
            mpFont = io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char*>(files::ROBOTO), (int)sizeof(files::ROBOTO), 0.0f, &config);
            rlImGuiAddIcons();
        }
        ImGui::PushFont(mpFont, LETTER_SIZE);
        mIsFontChanged = true;
    }

    void HeadsetPanel::endGui()
    {
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        if (mIsFontChanged)
        {
            ImGui::PopFont();
            mIsFontChanged = false;
        }
        CORE_ASSERT(!mIsFontChanged);
    }

    void HeadsetPanel::beginLayer(Headset& headset)
    {
        CORE_ASSERT(IsWindowReady());
        // The size of the window, so 2D drawing laid out for that fits
        const int width = std::max(1, GetScreenWidth());
        const int height = std::max(1, GetScreenHeight());
        mIsApart = headset.openPanel(width, height, mDrawn);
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
        if (mIsApart)
        {
            headset.placePanel(getPanelPose(mPlace), mSize);
        }
        // A menu may just have turned VR off, which takes the headset's own pictures with it
        if (!mIsApart || headset.isShown())
        {
            graphics::smoothWhenShrunk(mDrawn.texture.id);
        }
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
            cutHole(panel);
        }
        rlDrawRenderBatchActive();
        rlDisableDepthTest();
        rlDisableBackfaceCulling();
        if (!mIsApart)
        {
            drawPanel(panel);
        }
        if (mIsOnMenu)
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

    void HeadsetPanel::cutHole(const Pose& panel) const
    {
        CORE_ASSERT(mIsApart);
        CORE_ASSERT(mDrawn.texture.id != 0);
        // The world is dimmed by as much as the panel hides it, and the panel is added behind
        rlSetBlendFactorsSeparate(RL_ZERO, RL_ONE_MINUS_SRC_ALPHA, RL_ZERO, RL_ZERO, RL_FUNC_ADD, RL_FUNC_ADD);
        BeginBlendMode(BLEND_CUSTOM_SEPARATE);
        rlDrawRenderBatchActive();
        rlDisableDepthTest();
        rlDisableBackfaceCulling();
        drawCorners(panel);
        // What comes next is solid again, so it hides the panel
        rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE, RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
        BeginBlendMode(BLEND_CUSTOM_SEPARATE);
    }

    void HeadsetPanel::drawPanel(const Pose& panel) const
    {
        CORE_ASSERT(!mIsApart);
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
            rlTexCoord2f(corner.x, 1.0f - corner.y); // The GPU counts rows from the bottom
            rlVertex3f(place.x, place.y, place.z);
        }
        rlEnd();
        rlSetTexture(0);
    }

    void HeadsetPanel::drawPointer(const Headset& headset) const
    {
        CORE_ASSERT(mIsHit);
        CORE_ASSERT(mHit.distance > 0.0f);
        const Pose& aim = headset.getHand(mPointing).aim;
        const Vector3 forward = Vector3RotateByQuaternion({ 0.0f, 0.0f, -1.0f }, aim.orientation);
        const Vector3 end = Vector3Add(aim.position, Vector3Scale(forward, mHit.distance));
        DrawCylinderEx(aim.position, end, 0.0015f, 0.0015f, 6, LASER);
        DrawSphereEx(end, mIsDown ? 0.006f : 0.009f, 6, 10, RAYWHITE);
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
