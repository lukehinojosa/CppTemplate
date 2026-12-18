#pragma once

#include <engine/Math.h>

#include "TextEdit.h"

namespace engine
{
    class InputSystem;
}

namespace ui
{
    using engine::Vector2;

    // What the player does to a menu this frame, whatever they do it with
    struct Input
    {
        Vector2 pointer{}; // In pixels
        bool isPointing = false;
        bool isPointerDown = false;
        float scroll = 0.0f; // Notches of a wheel, up being positive
        Vector2 way{}; // Held on the keyboard or a controller, each part -1, 0 or 1, with down being 1
        bool isAccepting = false; // Only on the frame it's pressed
        bool isGoingBack = false;
        Typing typing; // Only used by a text box that's being typed in
    };

    // The mouse, fingers, the keyboard, every controller, and hands in VR
    Input readInput(const engine::InputSystem& input);
    // Takes what's been typed this frame, so ImGui doesn't get it as well
    Typing readTyping(const engine::InputSystem& input);
}
