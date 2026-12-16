#pragma once

#include <string>

#include "Keys.h"
#include "Math.h"

// The keyboard and mouse as they are this frame, even while a menu is using them. For controls players can change, use
// Bindings; for controllers, InputSystem.
namespace engine
{
    [[nodiscard]] bool isKeyDown(Key key);
    // Only on the frame it goes down or comes up
    [[nodiscard]] bool isKeyPressed(Key key);
    [[nodiscard]] bool isKeyReleased(Key key);
    // The next letter typed this frame as a Unicode number, or 0 when there are no more
    int readTypedLetter();

    [[nodiscard]] bool isMouseDown(MouseButton button);
    [[nodiscard]] bool isMousePressed(MouseButton button);
    [[nodiscard]] bool isMouseReleased(MouseButton button);
    // In pixels from the window's top left
    Vector2 getMousePosition();
    void setMousePosition(Vector2 position);
    // Since the last frame
    Vector2 getMouseMovement();
    // Notches, away from the player being positive
    float getMouseWheel();

    // What points at menus: the mouse, a finger, or a hand at the panel in VR
    struct MenuPointer
    {
        Vector2 position{}; // In pixels
        bool isPresent = false; // False while it's over an ImGui window, which is using it
        bool isDown = false;
        float scroll = 0.0f;
    };

    MenuPointer getMenuPointer();
    // Says a menu that isn't ImGui's is using it, so a click on that doesn't also turn the camera. Every frame it is.
    void claimMenuPointer();

    // Shows a hand for this frame, as something that can be clicked is under the mouse
    void showHand();
    void useCursor(); // Called by Game
    // Hides the cursor and keeps it in the window, so the mouse can turn a camera without end
    void lockMouse(bool isLocked);
    [[nodiscard]] bool isMouseLocked();
    [[nodiscard]] bool isMouseInWindow();

    std::string getClipboard();
    void setClipboard(const std::string& text);
}
