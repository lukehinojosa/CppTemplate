#pragma once

#include <array>
#include <cstddef>
#include <optional>

#include <core/FixedVector.h>

#include "InputSystem.h"
#include "Keys.h"
#include "Math.h"

// What's done somewhere else than on this computer, such as on a phone that shows the game, as it is in one frame
namespace engine
{
    struct FarMouse
    {
        std::optional<Vector2> at; // Shares of the picture's width and height, from its top left. Where it was if there's none.
        Vector2 moved{}; // From there, in the picture's pixels
        std::array<bool, 3> buttons{}; // By MouseButton
        Vector2 wheel{}; // Notches
        bool isFinger = false; // So no cursor is shown
    };

    struct FarInput
    {
        static constexpr std::size_t MOST = 16; // Raylib keeps no more than that in a frame either

        std::optional<FarMouse> mouse; // In place of this computer's own
        core::FixedVector<Key, MOST> keys; // That are down
        core::FixedVector<Key, MOST> repeats; // Of those, the ones that count again as they're held
        core::FixedVector<int, MOST> letters; // That were typed, as Unicode numbers
        std::array<FarPad, InputSystem::MAX_FAR_PADS> pads;
    };

    // What the game wants of the controllers there
    struct FarWishes
    {
        struct Shake
        {
            float heavy = 0.0f; // As in Rumble, right now
            float light = 0.0f;
        };

        std::array<Shake, InputSystem::MAX_FAR_PADS> shakes{};
        bool isMotionWanted = false;
    };
}
