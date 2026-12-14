#pragma once

#include <array>

#include "Keys.h"
#include "Math.h"

namespace engine
{
    // A headset's two controllers as one gamepad: A, B, X and Y, the sticks, grips as bumpers, and the menu button as Start
    struct HeadsetPad
    {
        bool isConnected = false;
        std::array<bool, NUM_PAD_BUTTONS> buttons{}; // By PadButton
        Vector2 leftStick{};
        Vector2 rightStick{};

        void set(PadButton button, bool isDown) { buttons[(std::size_t)button] = isDown; }
        [[nodiscard]] bool isDown(PadButton button) const { return buttons[(std::size_t)button]; }
    };
}
