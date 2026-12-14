#include "engine/OrbitCamera.h"

#include <algorithm>
#include <cmath>

#include <imgui.h>
#include <raylib.h>
#include <raymath.h>

#include "engine/Display.h"
#include "engine/Touch.h"
#include "core/Assert.h"

namespace engine
{
    void OrbitCamera::updateHeld(bool panelUnderMouse)
    {
        // A drag only starts outside the panels, but keeps going if the mouse then passes over one
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && !panelUnderMouse)
        {
            mOrbiting = true;
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE) && !panelUnderMouse)
        {
            mLifting = true;
        }
        mOrbiting = mOrbiting && IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
        mLifting = mLifting && IsMouseButtonDown(MOUSE_BUTTON_MIDDLE);
    }

    void OrbitCamera::turn(Vector2 drag)
    {
        if (!CORE_ASSERT(std::isfinite(drag.x)) || !CORE_ASSERT(std::isfinite(drag.y)))
        {
            return;
        }
        // Upside down, the screen's left and right are swapped, so turning is too
        const float side = std::cos(pitch) < 0.0f ? -1.0f : 1.0f;
        yaw -= drag.x * orbitSensitivity * side;
        pitch += drag.y * orbitSensitivity;
    }

    void OrbitCamera::followMouse()
    {
        if (!CORE_ASSERT(std::isfinite(distance)))
        {
            return;
        }
        if (!CORE_ASSERT(pixelDensity() > 0.0f))
        {
            return;
        }
        // In the browser's own pixels, so a dense screen doesn't make dragging faster
        const Vector2 mouseDelta = Vector2Scale(GetMouseDelta(), 1.0f / pixelDensity());
        if (mOrbiting)
        {
            turn(mouseDelta);
        }
        if (mLifting)
        {
            focus.y += mouseDelta.y * distance * 0.002f;
        }
    }

    void OrbitCamera::followTouch(bool panelUnderMouse)
    {
        if (!CORE_ASSERT(std::isfinite(distance)) || !CORE_ASSERT(distance > 0.0f))
        {
            return;
        }

        // The same goes for fingers: those that land on a panel are left to it
        const Touch& fingers = touch();
        if (!mTouchDown || !fingers.pointer().visible)
        {
            mTouching = fingers.pointer().visible && !panelUnderMouse;
        }
        mTouchDown = fingers.pointer().down;
        if (!mTouching || !CORE_ASSERT(fingers.pinch() > 0.0f))
        {
            return;
        }
        if (orbitByTouch)
        {
            turn(fingers.drag());
        }
        distance /= fingers.pinch();
        focus.y += fingers.slide().y * distance * 0.002f;
    }

    void OrbitCamera::limitTilt()
    {
        CORE_ASSERT(distance > 0.0f);
        CORE_ASSERT(minPitch <= maxPitch);
        if (freeTilt)
        {
            pitch = std::remainder(pitch, 2.0f * PI);
            return;
        }
        // The tilt that would put the camera at the floor or ceiling height becomes the limit
        const float lowest = std::asin(std::clamp((minCameraHeight - focus.y) / distance, -1.0f, 1.0f));
        const float highest = std::asin(std::clamp((maxCameraHeight - focus.y) / distance, -1.0f, 1.0f));
        // A floor so high that even looking straight down can't clear it leaves the steepest tilt allowed
        const float ceiling = std::min(maxPitch, highest);
        pitch = std::clamp(pitch, std::min(std::max(minPitch, lowest), ceiling), ceiling);
    }

    void OrbitCamera::update(Camera3D& camera, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        CORE_ASSERT(minDistance > 0.0f);
        const bool hasImGui = ImGui::GetCurrentContext() != nullptr;
        const bool imguiOwnsMouse = hasImGui && ImGui::GetIO().WantCaptureMouse;
        const bool imguiOwnsKeyboard = hasImGui && ImGui::GetIO().WantCaptureKeyboard;
        updateHeld(imguiOwnsMouse);

        // Left upside down by free tilt, it's the same spot seen from the far side, so it's turned the right way up.
        // This comes before the drag, so a fast drag past the limit clamps instead of flipping round.
        if (!freeTilt && std::cos(pitch) < 0.0f)
        {
            pitch = std::remainder(PI - pitch, 2.0f * PI);
            yaw += PI;
        }

        followMouse();
        followTouch(imguiOwnsMouse);
        if (!imguiOwnsMouse)
        {
            distance *= std::pow(1.0f - zoomStep, GetMouseWheelMove());
        }
        if (liftWithKeys && !imguiOwnsKeyboard)
        {
            const float lift = (float)IsKeyDown(KEY_W) - (float)IsKeyDown(KEY_S);
            focus.y += lift * liftSpeed * distance * dt;
        }
        distance = std::clamp(distance, minDistance, maxDistance);
        focus.y = std::clamp(focus.y, minFocusHeight, maxFocusHeight);
        limitTilt();
        apply(camera);
    }

    void OrbitCamera::apply(Camera3D& camera) const
    {
        if (!CORE_ASSERT(std::isfinite(yaw) && std::isfinite(pitch)) || !CORE_ASSERT(distance > 0.0f))
        {
            return;
        }

        const float flat = distance * std::cos(pitch);
        const Vector3 offset = { flat * std::sin(yaw), distance * std::sin(pitch), flat * std::cos(yaw) };

        // Sliding the camera sideways, rather than turning it, moves the focus on screen without tilting the view
        const float halfHeight = std::max(1.0f, (float)GetScreenHeight() * 0.5f / uiScale());
        const float viewHalfHeight = distance * std::tan(camera.fovy * DEG2RAD * 0.5f);
        const float slide = (leftInset - rightInset) * 0.5f / halfHeight * viewHalfHeight;
        const Vector3 right = { std::cos(yaw), 0.0f, -std::sin(yaw) };
        const Vector3 target = { focus.x - right.x * slide, focus.y, focus.z - right.z * slide };

        camera.target = Vector3RotateByQuaternion(target, frame);
        camera.position = Vector3RotateByQuaternion({ target.x + offset.x, target.y + offset.y, target.z + offset.z }, frame);
        // Up tips over with the tilt, so the view rolls smoothly through straight up and down
        const Vector3 up = { -std::sin(pitch) * std::sin(yaw), std::cos(pitch), -std::sin(pitch) * std::cos(yaw) };
        camera.up = Vector3RotateByQuaternion(up, frame);
        camera.projection = Projection::PERSPECTIVE;
    }
}
