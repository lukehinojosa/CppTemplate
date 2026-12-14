#include "engine/Bindings.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <utility>

#include <imgui.h>
#include <raylib.h>

#include "engine/InputSystem.h"

#ifdef TEMPLATE_HAS_CONFIG
#include <core/Config.h>
#endif

namespace engine
{
    namespace
    {
        struct NamedKey
        {
            const char* name;
            int key;
        };

        const NamedKey KEYS[] = {
            { "Space", KEY_SPACE },
            { "Enter", KEY_ENTER },
            { "Escape", KEY_ESCAPE },
            { "Tab", KEY_TAB },
            { "Backspace", KEY_BACKSPACE },
            { "Insert", KEY_INSERT },
            { "Delete", KEY_DELETE },
            { "Home", KEY_HOME },
            { "End", KEY_END },
            { "PageUp", KEY_PAGE_UP },
            { "PageDown", KEY_PAGE_DOWN },
            { "Left", KEY_LEFT },
            { "Right", KEY_RIGHT },
            { "Up", KEY_UP },
            { "Down", KEY_DOWN },
            { "LeftShift", KEY_LEFT_SHIFT },
            { "RightShift", KEY_RIGHT_SHIFT },
            { "LeftCtrl", KEY_LEFT_CONTROL },
            { "RightCtrl", KEY_RIGHT_CONTROL },
            { "LeftAlt", KEY_LEFT_ALT },
            { "RightAlt", KEY_RIGHT_ALT },
            { "Semicolon", KEY_SEMICOLON },
            { "Comma", KEY_COMMA },
            { "Period", KEY_PERIOD },
            { "Slash", KEY_SLASH },
            { "Backslash", KEY_BACKSLASH },
            { "Apostrophe", KEY_APOSTROPHE },
            { "Grave", KEY_GRAVE },
            { "Minus", KEY_MINUS },
            { "Equal", KEY_EQUAL },
            { "LeftBracket", KEY_LEFT_BRACKET },
            { "RightBracket", KEY_RIGHT_BRACKET },
            { "KeypadEnter", KEY_KP_ENTER },
            { "KeypadAdd", KEY_KP_ADD },
            { "KeypadSubtract", KEY_KP_SUBTRACT },
        };

        struct NamedButton
        {
            int button;
            const char* xbox;
            const char* playStation;
            const char* nintendo;
        };

        // Buttons are read by place, so one place carries each maker's own name for it
        const NamedButton BUTTONS[] = {
            { GAMEPAD_BUTTON_RIGHT_FACE_DOWN, "A", "Cross", "B" },
            { GAMEPAD_BUTTON_RIGHT_FACE_RIGHT, "B", "Circle", "A" },
            { GAMEPAD_BUTTON_RIGHT_FACE_LEFT, "X", "Square", "Y" },
            { GAMEPAD_BUTTON_RIGHT_FACE_UP, "Y", "Triangle", "X" },
            { GAMEPAD_BUTTON_LEFT_TRIGGER_1, "LB", "L1", "L" },
            { GAMEPAD_BUTTON_RIGHT_TRIGGER_1, "RB", "R1", "R" },
            { GAMEPAD_BUTTON_LEFT_TRIGGER_2, "LT", "L2", "ZL" },
            { GAMEPAD_BUTTON_RIGHT_TRIGGER_2, "RT", "R2", "ZR" },
            { GAMEPAD_BUTTON_MIDDLE_LEFT, "Back", "Share", "Minus" },
            { GAMEPAD_BUTTON_MIDDLE_RIGHT, "Start", "Options", "Plus" },
            { GAMEPAD_BUTTON_MIDDLE, "Guide", "PS", "Home" },
            { GAMEPAD_BUTTON_LEFT_THUMB, "LeftStick", "L3", "LeftStick" },
            { GAMEPAD_BUTTON_RIGHT_THUMB, "RightStick", "R3", "RightStick" },
            { GAMEPAD_BUTTON_LEFT_FACE_UP, "DpadUp", "DpadUp", "DpadUp" },
            { GAMEPAD_BUTTON_LEFT_FACE_DOWN, "DpadDown", "DpadDown", "DpadDown" },
            { GAMEPAD_BUTTON_LEFT_FACE_LEFT, "DpadLeft", "DpadLeft", "DpadLeft" },
            { GAMEPAD_BUTTON_LEFT_FACE_RIGHT, "DpadRight", "DpadRight", "DpadRight" },
        };

        // Lower case and without spaces, so "Left Shift" is understood too
        std::string plain(const std::string& text)
        {
            std::string out;
            for (char letter : text)
            {
                if (!std::isspace((unsigned char)letter))
                {
                    out += (char)std::tolower((unsigned char)letter);
                }
            }
            return out;
        }

        // The number after a prefix, or -1 when the name isn't that prefix and a number
        int numberAfter(const std::string& name, const std::string& prefix)
        {
            if (name.size() <= prefix.size() || name.size() > prefix.size() + 2 || name.compare(0, prefix.size(), prefix) != 0)
            {
                return -1;
            }
            int number = 0;
            for (std::size_t i = prefix.size(); i < name.size(); i++)
            {
                if (!std::isdigit((unsigned char)name[i]))
                {
                    return -1;
                }
                number = number * 10 + (name[i] - '0');
            }
            return number;
        }

#ifdef TEMPLATE_HAS_CONFIG
        void readList(const core::Config& config, const std::string& key, int (*lookup)(const std::string&), std::vector<int>& out)
        {
            std::stringstream names(config.get<std::string>(key, ""));
            std::vector<int> values;
            std::string name;
            while (std::getline(names, name, ','))
            {
                const int value = lookup(name);
                if (value != 0)
                {
                    values.push_back(value);
                }
                else
                {
                    TraceLog(LOG_WARNING, "INPUT: %s has an unknown name, \"%s\"", key.c_str(), name.c_str());
                }
            }
            if (!values.empty())
            {
                out = std::move(values);
            }
        }
#endif

        bool isTyping()
        {
            return ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantTextInput;
        }

        template <typename Test>
        bool anyPad(const InputSystem& input, int gamepad, Test test)
        {
            for (int pad = 0; pad < InputSystem::MAX_PADS; pad++)
            {
                if ((gamepad == Bindings::ANY_PAD || gamepad == pad) && input.isGamepadConnected(pad) && test(pad))
                {
                    return true;
                }
            }
            return false;
        }
    }

    PadBrand padBrandFrom(int vendor, const std::string& name)
    {
        switch (vendor)
        {
        case 0x054C:
            return PadBrand::PLAYSTATION;
        case 0x057E:
            return PadBrand::NINTENDO;
        case 0x045E:
            return PadBrand::XBOX;
        default:
            break;
        }

        // Browsers often put the vendor ID in the name. A DualShock 4 calls itself plain "Wireless Controller".
        const std::string lower = plain(name);
        const auto has = [&lower](const char* part) { return lower.find(part) != std::string::npos; };
        if (has("playstation") || has("ps3") || has("ps4") || has("ps5") || has("dualshock") || has("dualsense") || has("sony") ||
            has("054c") || (has("wirelesscontroller") && !has("xbox")))
        {
            return PadBrand::PLAYSTATION;
        }
        if (has("nintendo") || has("switch") || has("procontroller") || has("joy-con") || has("joycon") || has("057e"))
        {
            return PadBrand::NINTENDO;
        }
        return PadBrand::XBOX;
    }

    int keyFromName(const std::string& name)
    {
        const std::string wanted = plain(name);
        if (wanted.size() == 1 && wanted[0] >= 'a' && wanted[0] <= 'z')
        {
            return KEY_A + (wanted[0] - 'a');
        }
        if (wanted.size() == 1 && wanted[0] >= '0' && wanted[0] <= '9')
        {
            return KEY_ZERO + (wanted[0] - '0');
        }
        const int function = numberAfter(wanted, "f");
        if (function >= 1 && function <= 12)
        {
            return KEY_F1 + function - 1;
        }
        const int keypad = numberAfter(wanted, "keypad");
        if (keypad >= 0 && keypad <= 9)
        {
            return KEY_KP_0 + keypad;
        }
        for (const NamedKey& named : KEYS)
        {
            if (plain(named.name) == wanted)
            {
                return named.key;
            }
        }
        return KEY_NULL;
    }

    std::string keyName(int key)
    {
        if (key >= KEY_A && key <= KEY_Z)
        {
            return std::string(1, (char)('A' + (key - KEY_A)));
        }
        if (key >= KEY_ZERO && key <= KEY_NINE)
        {
            return std::string(1, (char)('0' + (key - KEY_ZERO)));
        }
        if (key >= KEY_F1 && key <= KEY_F12)
        {
            return "F" + std::to_string(key - KEY_F1 + 1);
        }
        if (key >= KEY_KP_0 && key <= KEY_KP_9)
        {
            return "Keypad" + std::to_string(key - KEY_KP_0);
        }
        for (const NamedKey& named : KEYS)
        {
            if (named.key == key)
            {
                return named.name;
            }
        }
        return "?";
    }

    int padButtonFromName(const std::string& name)
    {
        const std::string wanted = plain(name);
        for (const NamedButton& named : BUTTONS)
        {
            if (plain(named.xbox) == wanted || plain(named.playStation) == wanted)
            {
                return named.button;
            }
        }
        return GAMEPAD_BUTTON_UNKNOWN;
    }

    std::string padButtonName(int button, PadBrand brand)
    {
        for (const NamedButton& named : BUTTONS)
        {
            if (named.button == button)
            {
                return brand == PadBrand::PLAYSTATION ? named.playStation : brand == PadBrand::NINTENDO ? named.nintendo : named.xbox;
            }
        }
        return "?";
    }

    void Bindings::bind(const std::string& action, std::vector<int> keys, std::vector<int> padButtons)
    {
        mBindings[action] = { std::move(keys), std::move(padButtons) };
    }

#ifdef TEMPLATE_HAS_CONFIG
    void Bindings::load(const core::Config& config)
    {
        for (auto& [action, binding] : mBindings)
        {
            readList(config, "controls.keyboard." + action, keyFromName, binding.keys);
            readList(config, "controls.gamepad." + action, padButtonFromName, binding.padButtons);
        }
    }
#endif

    const Bindings::Binding& Bindings::find(const std::string& action) const
    {
        static const Binding none;
        const auto found = mBindings.find(action);
        return found != mBindings.end() ? found->second : none;
    }

    bool Bindings::isDown(const InputSystem& input, const std::string& action, int gamepad) const
    {
        const Binding& binding = find(action);
        if (!isTyping() && std::any_of(binding.keys.begin(), binding.keys.end(), [](int key) { return IsKeyDown(key); }))
        {
            return true;
        }
        return std::any_of(binding.padButtons.begin(), binding.padButtons.end(), [&](int button)
        {
            return anyPad(input, gamepad, [&](int pad) { return input.isGamepadButtonDown(pad, button); });
        });
    }

    bool Bindings::isPressed(const InputSystem& input, const std::string& action, int gamepad) const
    {
        const Binding& binding = find(action);
        if (!isTyping() && std::any_of(binding.keys.begin(), binding.keys.end(), [](int key) { return IsKeyPressed(key); }))
        {
            return true;
        }
        return std::any_of(binding.padButtons.begin(), binding.padButtons.end(), [&](int button)
        {
            return anyPad(input, gamepad, [&](int pad) { return input.isGamepadButtonPressed(pad, button); });
        });
    }

    std::string Bindings::getKeyLabel(const std::string& action) const
    {
        const Binding& binding = find(action);
        return binding.keys.empty() ? "" : keyName(binding.keys.front());
    }

    std::string Bindings::getPadLabel(const std::string& action, PadBrand brand) const
    {
        const Binding& binding = find(action);
        return binding.padButtons.empty() ? "" : padButtonName(binding.padButtons.front(), brand);
    }
}
