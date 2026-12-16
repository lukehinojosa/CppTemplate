#pragma once

#include <engine/Math.h>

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
    };

    // The mouse, fingers, the keyboard, every controller, and hands in VR
    Input readInput(const engine::InputSystem& input);
}
