#include "ui/Input.h"

#include <array>
#include <cmath>

#include <core/Assert.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>

namespace ui
{
    namespace
    {
        using engine::Key;
        using engine::PadButton;

        constexpr float STICK_PUSH = 0.5f; // How far counts as choosing a direction

        float getWay(bool isLow, bool isHigh)
        {
            return (isHigh ? 1.0f : 0.0f) - (isLow ? 1.0f : 0.0f);
        }

        void addPad(const engine::InputSystem& system, int pad, Input& input)
        {
            CORE_ASSERT(pad >= 0 && pad < engine::InputSystem::NUM_PADS);
            constexpr float DEADZONE = 0.2f;
            const Vector2 stick = system.getStick(pad, engine::Stick::LEFT, DEADZONE);
            // Only the way it's pushed furthest, so going down a list doesn't also move a slider
            const bool isAcross = std::abs(stick.x) > std::abs(stick.y);
            const float x = getWay(system.isGamepadButtonDown(pad, PadButton::DPAD_LEFT) || (isAcross && stick.x < -STICK_PUSH),
                                   system.isGamepadButtonDown(pad, PadButton::DPAD_RIGHT) || (isAcross && stick.x > STICK_PUSH));
            const float y = getWay(system.isGamepadButtonDown(pad, PadButton::DPAD_UP) || (!isAcross && stick.y < -STICK_PUSH),
                                   system.isGamepadButtonDown(pad, PadButton::DPAD_DOWN) || (!isAcross && stick.y > STICK_PUSH));
            input.way = { x != 0.0f ? x : input.way.x, y != 0.0f ? y : input.way.y };
            input.isAccepting = input.isAccepting || system.isGamepadButtonPressed(pad, PadButton::FACE_DOWN);
            input.isGoingBack = input.isGoingBack || system.isGamepadButtonPressed(pad, PadButton::FACE_RIGHT);
        }
    }

    Input readInput(const engine::InputSystem& system)
    {
        Input input;
        const engine::MenuPointer pointer = engine::getMenuPointer();
        input.pointer = pointer.position;
        input.isPointing = pointer.isPresent;
        input.isPointerDown = pointer.isDown;
        input.scroll = pointer.scroll;
        input.way = { getWay(engine::isKeyDown(Key::LEFT) || engine::isKeyDown(Key::A), engine::isKeyDown(Key::RIGHT) || engine::isKeyDown(Key::D)),
                      getWay(engine::isKeyDown(Key::UP) || engine::isKeyDown(Key::W), engine::isKeyDown(Key::DOWN) || engine::isKeyDown(Key::S)) };
        const bool isAltHeld = engine::isKeyDown(Key::LEFT_ALT) || engine::isKeyDown(Key::RIGHT_ALT); // With Enter it fills the screen
        input.isAccepting = (engine::isKeyPressed(Key::ENTER) && !isAltHeld) || engine::isKeyPressed(Key::SPACE);
        input.isGoingBack = engine::isKeyPressed(Key::ESCAPE);
        for (int pad = 0; pad < engine::InputSystem::NUM_PADS; pad++)
        {
            if (system.isGamepadConnected(pad))
            {
                addPad(system, pad, input);
            }
        }
        CORE_ASSERT(std::abs(input.way.x) <= 1.0f);
        CORE_ASSERT(std::abs(input.way.y) <= 1.0f);
        return input;
    }

    Typing readTyping(const engine::InputSystem& system)
    {
        Typing typing;
        int letter = engine::readTypedLetter();
        // Bounded: ends when there are no more, or the list is full
        while (letter != 0 && !typing.letters.isFull())
        {
            (void)typing.letters.push(letter); // Just checked for room
            letter = engine::readTypedLetter();
        }
        const bool isControlHeld = engine::isKeyDown(Key::LEFT_CONTROL) || engine::isKeyDown(Key::RIGHT_CONTROL);
        typing.isByWord = isControlHeld;
        typing.isSelecting = engine::isKeyDown(Key::LEFT_SHIFT) || engine::isKeyDown(Key::RIGHT_SHIFT);
        typing.across = (engine::isKeyRepeated(Key::RIGHT) ? 1 : 0) - (engine::isKeyRepeated(Key::LEFT) ? 1 : 0);
        typing.isAtStart = engine::isKeyPressed(Key::HOME);
        typing.isAtEnd = engine::isKeyPressed(Key::END);
        typing.isErasing = engine::isKeyRepeated(Key::BACKSPACE);
        typing.isDeleting = engine::isKeyRepeated(Key::DEL);
        typing.isSelectingAll = isControlHeld && engine::isKeyPressed(Key::A);
        typing.isCopying = isControlHeld && engine::isKeyPressed(Key::C);
        typing.isCutting = isControlHeld && engine::isKeyPressed(Key::X);
        typing.isPasting = isControlHeld && engine::isKeyPressed(Key::V);
        typing.isDone = engine::isKeyPressed(Key::ENTER) || engine::isKeyPressed(Key::KP_ENTER);
        typing.isLeaving = engine::isKeyPressed(Key::ESCAPE);
        for (int pad = 0; pad < engine::InputSystem::NUM_PADS; pad++)
        {
            const bool isThere = system.isGamepadConnected(pad);
            typing.isDone = typing.isDone || (isThere && system.isGamepadButtonPressed(pad, PadButton::FACE_DOWN));
            typing.isLeaving = typing.isLeaving || (isThere && system.isGamepadButtonPressed(pad, PadButton::FACE_RIGHT));
        }
        CORE_ASSERT(std::abs(typing.across) <= 1);
        return typing;
    }
}
