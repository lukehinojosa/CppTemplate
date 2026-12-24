#include "engine/FlyCamera.h"

#include <cmath>

#include <imgui.h>
#include <raylib.h>
#include <raymath.h>

#include "engine/Headset.h"
#include "engine/Input.h"
#include "engine/Touch.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float STICK_DEADZONE = 0.2f;
        constexpr float TURN_AT = 0.7f; // How far the stick goes to turn once
        constexpr float TURN_AGAIN_AT = 0.3f; // And how far back before it can turn again
        constexpr float TOUCH_REACH = 6.0f; // seconds of flying that a slide across TOUCH_SPAN covers
        constexpr float TOUCH_SPAN = 400.0f; // GUI units
    }

    void FlyCamera::update(Camera3D& camera, float dt, Vector2 stick)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(moveSpeed >= 0.0f))
        {
            return;
        }

        bool imguiOwnsMouse = ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse;
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && !imguiOwnsMouse)
        {
            lockMouse(true);
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT))
        {
            lockMouse(false);
        }

        if (stick.x != 0.0f || stick.y != 0.0f)
        {
            UpdateCameraPro(&camera, { -stick.y * moveSpeed * dt, stick.x * moveSpeed * dt, 0.0f }, {}, 0.0f);
        }

        // One finger looks round, two pinched apart fly forward, and two sliding together carry the view with them
        if (!imguiOwnsMouse)
        {
            const Vector2 look = touch().drag();
            const Vector2 slide = touch().slide();
            const float reach = moveSpeed * TOUCH_REACH;
            const Vector3 movement = { std::log(touch().pinch()) * reach * 2.0f, -slide.x / TOUCH_SPAN * reach,
                                       slide.y / TOUCH_SPAN * reach };
            UpdateCameraPro(&camera, movement, { -look.x * lookSensitivity, -look.y * lookSensitivity, 0.0f }, 0.0f);
        }
        if (!isMouseLocked())
        {
            return;
        }

        float forward = (float)IsKeyDown(KEY_W) - (float)IsKeyDown(KEY_S);
        float right = (float)IsKeyDown(KEY_D) - (float)IsKeyDown(KEY_A);
        float up = (float)IsKeyDown(KEY_E) - (float)IsKeyDown(KEY_Q);

        float step = moveSpeed * dt;
        if (IsKeyDown(KEY_LEFT_SHIFT))
        {
            step *= sprintMultiplier;
        }

        Vector2 mouseDelta = GetMouseDelta();
        Vector3 movement = { forward * step, right * step, up * step };
        Vector3 rotation = { mouseDelta.x * lookSensitivity, mouseDelta.y * lookSensitivity, 0.0f };

        // UpdateCameraPro wants movement as (forward, right, up) and rotation as (yaw, pitch, roll)
        UpdateCameraPro(&camera, movement, rotation, -GetMouseWheelMove());
    }

    void FlyCamera::updateInHeadset(Camera3D& camera, const Headset& headset, float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(headset.isShown()))
        {
            return;
        }
        const Vector2 move = headset.getHand(Hand::LEFT).stick;
        if (Vector2Length(move) > STICK_DEADZONE)
        {
            const Vector3 step = Vector3Scale({ move.x, 0.0f, move.y }, headsetMoveSpeed * dt);
            const Vector3 moved = Vector3RotateByQuaternion(step, headset.getHead().orientation);
            camera.position = Vector3Add(camera.position, moved);
            camera.target = Vector3Add(camera.target, moved);
        }

        // The right stick scrolls when it's on a menu
        const bool isGuiUsingStick = ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse;
        const float turn = headset.getHand(Hand::RIGHT).stick.x;
        if (std::abs(turn) < TURN_AGAIN_AT)
        {
            hasTurned = false;
        }
        else if (std::abs(turn) > TURN_AT && !hasTurned && !isGuiUsingStick)
        {
            headset.turn(camera, turn > 0.0f ? -headsetTurn * DEG2RAD : headsetTurn * DEG2RAD);
            hasTurned = true;
        }
    }
}
