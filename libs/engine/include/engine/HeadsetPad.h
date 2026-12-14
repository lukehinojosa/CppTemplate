#pragma once

#include <array>

#include <raylib.h>

namespace engine
{
    // A headset's two controllers as one gamepad: A, B, X and Y, the sticks, grips as bumpers, and the menu button as Start
    struct HeadsetPad
    {
        static constexpr int NUM_BUTTONS = GAMEPAD_BUTTON_RIGHT_THUMB + 1;

        bool isConnected = false;
        std::array<bool, NUM_BUTTONS> buttons{};
        Vector2 leftStick{};
        Vector2 rightStick{};
    };
}
