#include "objects/InputEvents.h"

#include <algorithm>
#include <array>
#include <string>
#include <utility>

#include <core/Assert.h>
#include <engine/Bindings.h>

#include "objects/Link.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        std::vector<std::string_view> look(const std::vector<std::string>& names)
        {
            CORE_ASSERT(!names.empty());
            return { names.begin(), names.end() };
        }

        const std::vector<std::string>& getKeyNames()
        {
            static std::vector<std::string> names;
            if (names.empty())
            {
                for (const engine::Key key : engine::getNamedKeys())
                {
                    if (key < engine::Key::MOUSE_LEFT) // As the mouse has events of its own
                    {
                        names.push_back(engine::keyName(key));
                    }
                }
            }
            CORE_ASSERT(!names.empty());
            return names;
        }

        const std::vector<std::string>& getPadNames()
        {
            static std::vector<std::string> names;
            if (names.empty())
            {
                for (int number = (int)engine::PadButton::DPAD_UP; number < engine::NUM_PAD_BUTTONS; number++)
                {
                    names.push_back(engine::padButtonName((engine::PadButton)number));
                }
            }
            CORE_ASSERT(!names.empty());
            return names;
        }

        [[nodiscard]] bool isSame(const engine::Press& one, const engine::Press& other)
        {
            CORE_ASSERT(one.kind <= engine::Press::Kind::PAD);
            return one.kind == other.kind && one.key == other.key && one.mouseButton == other.mouseButton && one.padButton == other.padButton && one.pad == other.pad;
        }

        // Some keys have no name to go by
        [[nodiscard]] bool isNamed(const engine::Press& press)
        {
            return press.kind != engine::Press::Kind::KEY || engine::keyName(press.key) != "?";
        }

        bool holds(const std::vector<int>& numbers, int number)
        {
            return std::find(numbers.begin(), numbers.end(), number) != numbers.end();
        }
    }

    void visitKey(Properties& values, engine::Key& key)
    {
        Property property = { .name = "key", .kind = Property::Kind::CHOICE, .hints = { .choices = look(getKeyNames()) } };
        CORE_ASSERT(key < engine::Key::MOUSE_LEFT);
        property.read = [&key]() { return core::Data(engine::keyName(key)); };
        property.write = [&key](const core::Data& data)
        {
            const engine::Key read = engine::keyFromName(data.getText());
            key = read != engine::Key::NONE ? read : key;
        };
        values.add(std::move(property));
    }

    void visitPadButton(Properties& values, engine::PadButton& button)
    {
        Property property = { .name = "button", .kind = Property::Kind::CHOICE, .hints = { .choices = look(getPadNames()) } };
        CORE_ASSERT((int)button < engine::NUM_PAD_BUTTONS);
        property.read = [&button]() { return core::Data(engine::padButtonName(button)); };
        property.write = [&button](const core::Data& data)
        {
            const engine::PadButton read = engine::padButtonFromName(data.getText());
            button = read != engine::PadButton::NONE ? read : button;
        };
        values.add(std::move(property));
    }

    void visitMouseButton(Properties& values, engine::MouseButton& button)
    {
        CORE_ASSERT(button <= engine::MouseButton::MIDDLE);
        values("button", button, { .choices = { "left", "right", "middle" } });
        CORE_ASSERT(values.holds("button"));
    }

    std::vector<Connection> listInputEvents()
    {
        const Link nobody; // As a list has to be somebody's
        Events events(nobody);
        events.tells<KeyPressed>("A key goes down");
        events.tells<KeyReleased>("A key comes up");
        events.tells<MousePressed>("A button of the mouse goes down");
        events.tells<MouseReleased>("A button of the mouse comes up");
        events.tells<GamepadPressed>("A button of a gamepad or a headset's controller goes down");
        events.tells<GamepadReleased>("A button of a gamepad or a headset's controller comes up");
        events.tells<GamepadConnected>("There's another gamepad");
        events.tells<GamepadDisconnected>("A gamepad has gone");
        CORE_ASSERT(std::all_of(events.getAll().begin(), events.getAll().end(), [](const Connection& each) { return isInputEvent(each.name); }));
        return events.getAll();
    }

    bool isInputEvent(std::string_view name)
    {
        constexpr std::array<std::string_view, 8> ALL = { KeyPressed::TYPE, KeyReleased::TYPE, MousePressed::TYPE, MouseReleased::TYPE, GamepadPressed::TYPE, GamepadReleased::TYPE, GamepadConnected::TYPE, GamepadDisconnected::TYPE };
        return std::find(ALL.begin(), ALL.end(), name) != ALL.end();
    }

    void World::tellPress(const engine::Press& press)
    {
        CORE_ASSERT(mpGlobal == nullptr);
        switch (press.kind)
        {
        case engine::Press::Kind::KEY:
            tell(KeyPressed{ press.key });
            break;
        case engine::Press::Kind::MOUSE:
            tell(MousePressed{ press.mouseButton, press.position });
            break;
        case engine::Press::Kind::PAD:
            tell(GamepadPressed{ press.padButton, press.pad });
            break;
        }
    }

    void World::tellRelease(const engine::Press& press)
    {
        CORE_ASSERT(mpGlobal == nullptr);
        switch (press.kind)
        {
        case engine::Press::Kind::KEY:
            tell(KeyReleased{ press.key });
            break;
        case engine::Press::Kind::MOUSE:
            tell(MouseReleased{ press.mouseButton });
            break;
        case engine::Press::Kind::PAD:
            tell(GamepadReleased{ press.padButton, press.pad });
            break;
        }
    }

    void World::tellGamepads(const std::vector<int>& gamepads)
    {
        const std::vector<int> before = std::exchange(mGamepads, gamepads);
        CORE_ASSERT(mpGlobal == nullptr);
        for (const int gamepad : before)
        {
            if (!holds(gamepads, gamepad))
            {
                tell(GamepadDisconnected{ gamepad });
            }
        }
        for (const int gamepad : gamepads)
        {
            CORE_ASSERT(gamepad >= 0);
            if (!holds(before, gamepad))
            {
                tell(GamepadConnected{ gamepad });
            }
        }
    }

    void World::tellInput(const InputFrame& input)
    {
        CORE_ASSERT(mpGlobal == nullptr);
        CORE_ASSERT(input.isHeld != nullptr);
        if (!mIsPlaying)
        {
            return;
        }
        tellGamepads(input.gamepads);
        const std::vector<engine::Press> before = std::exchange(mHeld, {});
        for (const engine::Press& press : before) // First, as one can come up and go down again in a frame
        {
            const bool isAgain = std::any_of(input.presses.begin(), input.presses.end(), [&press](const engine::Press& other) { return isSame(press, other); });
            if (!isAgain && input.isHeld(press))
            {
                mHeld.push_back(press);
            }
            else
            {
                tellRelease(press);
            }
        }
        for (const engine::Press& press : input.presses)
        {
            if (!input.isTaken && isNamed(press))
            {
                mHeld.push_back(press);
                tellPress(press);
            }
        }
    }
}
