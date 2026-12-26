#pragma once

#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <engine/Press.h>

#include "Events.h"

namespace engine
{
    class Bindings;
}

namespace objects
{
    // What the player does with the keyboard, the mouse and gamepads. No object tells of these, so they're heard from anyone:
    // events.on<KeyPressed>([this](const KeyPressed& pressed) { ... }). Nothing is pressed while a menu is open or the player
    // is typing, but what already was still comes up. ControlPressed is best for most, as players can change what it's on.
    [[nodiscard]] bool isInputEvent(std::string_view name);
    // All of them, with what they carry
    std::vector<Connection> listInputEvents();

    // As their names, such as "Space", "RB" and "left"
    void visitKey(Properties& values, engine::Key& key);
    void visitPadButton(Properties& values, engine::PadButton& button);
    void visitMouseButton(Properties& values, engine::MouseButton& button);

    // One of the game's controls goes down, such as "jump", whichever key or button it's on. See engine::Bindings.
    struct ControlPressed
    {
        static constexpr const char* TYPE = "ControlPressed";

        std::string control;
        int gamepad = 0; // The one it was on, or -1 for the keyboard, the mouse and the screen

        void visit(Properties& values)
        {
            values("control", control);
            values("gamepad", gamepad, { .isUsed = gamepad >= 0 });
        }
    };

    // Once nothing that it's on is down any more
    struct ControlReleased
    {
        static constexpr const char* TYPE = "ControlReleased";

        std::string control;
        int gamepad = 0;

        void visit(Properties& values)
        {
            values("control", control);
            values("gamepad", gamepad, { .isUsed = gamepad >= 0 });
        }
    };

    struct KeyPressed
    {
        static constexpr const char* TYPE = "KeyPressed";

        engine::Key key = engine::Key::SPACE;

        void visit(Properties& values) { visitKey(values, key); }
    };

    struct KeyReleased
    {
        static constexpr const char* TYPE = "KeyReleased";

        engine::Key key = engine::Key::SPACE;

        void visit(Properties& values) { visitKey(values, key); }
    };

    struct MousePressed
    {
        static constexpr const char* TYPE = "MousePressed";

        engine::MouseButton button = engine::MouseButton::LEFT;
        engine::Vector2 position{}; // In pixels from the window's top left

        void visit(Properties& values)
        {
            visitMouseButton(values, button);
            values("position", position);
        }
    };

    struct MouseReleased
    {
        static constexpr const char* TYPE = "MouseReleased";

        engine::MouseButton button = engine::MouseButton::LEFT;

        void visit(Properties& values) { visitMouseButton(values, button); }
    };

    struct GamepadPressed
    {
        static constexpr const char* TYPE = "GamepadPressed";

        engine::PadButton button = engine::PadButton::FACE_DOWN;
        int gamepad = 0; // As InputSystem numbers them

        void visit(Properties& values)
        {
            visitPadButton(values, button);
            values("gamepad", gamepad);
        }
    };

    struct GamepadReleased
    {
        static constexpr const char* TYPE = "GamepadReleased";

        engine::PadButton button = engine::PadButton::FACE_DOWN;
        int gamepad = 0;

        void visit(Properties& values)
        {
            visitPadButton(values, button);
            values("gamepad", gamepad);
        }
    };

    // Also of those that are there as the first scene starts
    struct GamepadConnected
    {
        static constexpr const char* TYPE = "GamepadConnected";

        int gamepad = 0;

        void visit(Properties& values) { values("gamepad", gamepad); }
    };

    struct GamepadDisconnected
    {
        static constexpr const char* TYPE = "GamepadDisconnected";

        int gamepad = 0;

        void visit(Properties& values) { values("gamepad", gamepad); }
    };

    // What World::tellInput() goes by, which update() fills in from the game's InputSystem
    struct InputFrame
    {
        std::span<const engine::Press> presses{};
        std::function<bool(const engine::Press&)> isHeld{}; // Still down
        std::vector<int> gamepads{}; // Those that are connected
        bool isTaken = false; // By a menu or a text box
        const engine::Bindings* pBindings = nullptr; // Which controls those are for
    };
}
