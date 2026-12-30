#pragma once

#include <array>

#include "Keys.h"
#include "Math.h"

namespace engine
{
    // What a controller does that isn't plugged in here. A headset's two are one: its grips are bumpers, and the menu button is Start.
    struct PadState
    {
        bool isConnected = false;
        std::array<bool, NUM_PAD_BUTTONS> buttons{}; // By PadButton
        Vector2 leftStick{};
        Vector2 rightStick{};

        void set(PadButton button, bool isDown) { buttons[(std::size_t)button] = isDown; }
        [[nodiscard]] bool isDown(PadButton button) const { return buttons[(std::size_t)button]; }
    };
}
