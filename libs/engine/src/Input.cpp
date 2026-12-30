#include "engine/Input.h"

#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>

#include <core/Assert.h>

#include "MouseLock.h"
#include "Platform.h"
#include "WindowStandIn.h"

namespace engine
{
    // Both follow the same numbering, so nothing needs looking up
    static_assert((int)Key::A == KEY_A && (int)Key::SPACE == KEY_SPACE && (int)Key::DEL == KEY_DELETE && (int)Key::KB_MENU == KEY_KB_MENU);
    static_assert((int)MouseButton::LEFT == MOUSE_BUTTON_LEFT && (int)MouseButton::MIDDLE == MOUSE_BUTTON_MIDDLE);
    static_assert((int)PadButton::DPAD_UP == GAMEPAD_BUTTON_LEFT_FACE_UP && (int)PadButton::FACE_DOWN == GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
    static_assert((int)PadButton::LEFT_BUMPER == GAMEPAD_BUTTON_LEFT_TRIGGER_1 && (int)PadButton::BACK == GAMEPAD_BUTTON_MIDDLE_LEFT);
    static_assert((int)PadButton::RIGHT_STICK == GAMEPAD_BUTTON_RIGHT_THUMB);

    namespace
    {
        bool gHasHand = false;
        int gTypingFrames = 0; // Left until the claim runs out
        bool gIsMouseLocked = false; // As the game last asked
        bool gIsMouseKeptFree = false;

        bool isMouse(Key key)
        {
            return key >= Key::MOUSE_LEFT;
        }

        MouseButton toMouse(Key key)
        {
            CORE_ASSERT(key <= Key::MOUSE_MIDDLE);
            return (MouseButton)((int)key - (int)Key::MOUSE_LEFT);
        }
    }

    bool isKeyDown(Key key)
    {
        return isMouse(key) ? isMouseDown(toMouse(key)) : IsKeyDown((int)key);
    }

    bool isKeyPressed(Key key)
    {
        return isMouse(key) ? isMousePressed(toMouse(key)) : IsKeyPressed((int)key);
    }

    bool isKeyReleased(Key key)
    {
        return isMouse(key) ? isMouseReleased(toMouse(key)) : IsKeyReleased((int)key);
    }

    bool isKeyRepeated(Key key)
    {
        CORE_ASSERT(!isMouse(key));
        return IsKeyPressed((int)key) || IsKeyPressedRepeat((int)key);
    }

    int readTypedLetter()
    {
        return GetCharPressed();
    }

    bool isMouseDown(MouseButton button)
    {
        return IsMouseButtonDown((int)button);
    }

    bool isMousePressed(MouseButton button)
    {
        return IsMouseButtonPressed((int)button);
    }

    bool isMouseReleased(MouseButton button)
    {
        return IsMouseButtonReleased((int)button);
    }

    Vector2 getMousePosition()
    {
        return GetMousePosition();
    }

    void setMousePosition(Vector2 position)
    {
        const Vector2 corner = GetWindowStandInCorner();
        const float scale = GetWindowStandInScale();
        CORE_ASSERT(scale > 0.0f);
        if (MoveWindowStandInPointer(position.x, position.y))
        {
            return;
        }
        SetMousePosition((int)(position.x / scale + corner.x), (int)(position.y / scale + corner.y));
    }

    Vector2 getMouseMovement()
    {
        return GetMouseDelta();
    }

    float getMouseWheel()
    {
        return GetMouseWheelMove();
    }

    MenuPointer getMenuPointer()
    {
        CORE_ASSERT(IsWindowReady());
        MenuPointer pointer;
        if (!rlImGuiGetPointer(&pointer.isPresent, &pointer.position.x, &pointer.position.y, &pointer.isDown, &pointer.scroll))
        {
            pointer = { GetMousePosition(), true, IsMouseButtonDown(MOUSE_BUTTON_LEFT), GetMouseWheelMove() };
        }
        constexpr ImGuiHoveredFlags ANY_WINDOW = ImGuiHoveredFlags_AnyWindow | ImGuiHoveredFlags_AllowWhenBlockedByActiveItem;
        if (ImGui::GetCurrentContext() != nullptr && ImGui::IsWindowHovered(ANY_WINDOW))
        {
            pointer.isPresent = false;
        }
        return pointer;
    }

    void claimMenuPointer()
    {
        if (CORE_ASSERT(ImGui::GetCurrentContext() != nullptr))
        {
            ImGui::SetNextFrameWantCaptureMouse(true);
        }
    }

    void claimTyping()
    {
        gTypingFrames = 2; // Through the next frame, whatever order things are updated in
    }

    bool isTyping()
    {
        return gTypingFrames > 0 || (ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantTextInput);
    }

    void showKeyboard(bool isShown)
    {
        platform::showKeyboard(isShown);
    }

    void startInput()
    {
        CORE_ASSERT(gTypingFrames >= 0);
        gTypingFrames = gTypingFrames > 0 ? gTypingFrames - 1 : 0;
        if (ImGui::GetCurrentContext() != nullptr)
        {
            // It shows the cursor whenever its shape changes, which would let go of a locked mouse
            ImGuiConfigFlags& flags = ImGui::GetIO().ConfigFlags;
            flags = isMouseLocked() ? flags | ImGuiConfigFlags_NoMouseCursorChange : flags & ~ImGuiConfigFlags_NoMouseCursorChange;
        }
    }

    void showHand()
    {
        gHasHand = true;
    }

    void useCursor()
    {
        // ImGui is what sets the cursor, so it's told instead
        if (gHasHand && CORE_ASSERT(ImGui::GetCurrentContext() != nullptr))
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        }
        gHasHand = false;
    }

    void lockMouse(bool isLocked)
    {
        CORE_ASSERT(IsWindowReady());
        gIsMouseLocked = isLocked;
        if (isLocked && !gIsMouseKeptFree)
        {
            DisableCursor();
        }
        else
        {
            EnableCursor();
        }
    }

    bool isMouseLocked()
    {
        return gIsMouseKeptFree ? gIsMouseLocked : IsCursorHidden();
    }

    void keepMouseFree(bool isKeptFree)
    {
        CORE_ASSERT(IsWindowReady());
        if (isKeptFree == gIsMouseKeptFree)
        {
            return;
        }
        gIsMouseKeptFree = isKeptFree;
        if (gIsMouseLocked)
        {
            lockMouse(true);
        }
        CORE_ASSERT(!isKeptFree || !gIsMouseLocked || !IsCursorHidden());
    }

    bool isMouseInWindow()
    {
        return IsCursorOnScreen();
    }

    std::string getClipboard()
    {
        const char* pText = GetClipboardText();
        return pText == nullptr ? std::string() : std::string(pText);
    }

    void setClipboard(const std::string& text)
    {
        SetClipboardText(text.c_str());
    }
}
