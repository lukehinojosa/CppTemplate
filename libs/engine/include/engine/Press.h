#pragma once

#include "Keys.h"
#include "Math.h"

namespace engine
{
    // A key, or a button of the mouse or a gamepad, that was pressed. InputSystem::getPresses() has those of this frame.
    struct Press
    {
        enum class Kind
        {
            KEY,
            MOUSE,
            PAD
        };

        Kind kind = Kind::KEY;
        Key key = Key::NONE;
        MouseButton mouseButton = MouseButton::LEFT;
        PadButton padButton = PadButton::NONE;
        int pad = -1; // Which gamepad, or -1 for none
        Vector2 position{}; // Of the mouse, in pixels from the window's top left
    };
}
