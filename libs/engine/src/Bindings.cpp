#include "engine/Bindings.h"

#include <algorithm>
#include <cctype>
#include <utility>

#include <imgui.h>

#include "engine/Input.h"
#include "engine/InputSystem.h"
#include "engine/Settings.h"
#include "engine/Tools.h"

#include <core/Config.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        struct NamedKey
        {
            const char* name;
            Key key;
        };

        const NamedKey KEYS[] = {
            { "Space", Key::SPACE },
            { "Enter", Key::ENTER },
            { "Escape", Key::ESCAPE },
            { "Tab", Key::TAB },
            { "Backspace", Key::BACKSPACE },
            { "Insert", Key::INSERT },
            { "Delete", Key::DEL },
            { "Home", Key::HOME },
            { "End", Key::END },
            { "PageUp", Key::PAGE_UP },
            { "PageDown", Key::PAGE_DOWN },
            { "Left", Key::LEFT },
            { "Right", Key::RIGHT },
            { "Up", Key::UP },
            { "Down", Key::DOWN },
            { "LeftShift", Key::LEFT_SHIFT },
            { "RightShift", Key::RIGHT_SHIFT },
            { "LeftCtrl", Key::LEFT_CONTROL },
            { "RightCtrl", Key::RIGHT_CONTROL },
            { "LeftAlt", Key::LEFT_ALT },
            { "RightAlt", Key::RIGHT_ALT },
            { "Semicolon", Key::SEMICOLON },
            { "Comma", Key::COMMA },
            { "Period", Key::PERIOD },
            { "Slash", Key::SLASH },
            { "Backslash", Key::BACKSLASH },
            { "Apostrophe", Key::APOSTROPHE },
            { "Grave", Key::GRAVE },
            { "Minus", Key::MINUS },
            { "Equal", Key::EQUAL },
            { "LeftBracket", Key::LEFT_BRACKET },
            { "RightBracket", Key::RIGHT_BRACKET },
            { "KeypadEnter", Key::KP_ENTER },
            { "KeypadAdd", Key::KP_ADD },
            { "KeypadSubtract", Key::KP_SUBTRACT },
            { "KeypadMultiply", Key::KP_MULTIPLY },
            { "KeypadDivide", Key::KP_DIVIDE },
            { "KeypadDecimal", Key::KP_DECIMAL },
            { "CapsLock", Key::CAPS_LOCK },
            { "LeftMouse", Key::MOUSE_LEFT },
            { "RightMouse", Key::MOUSE_RIGHT },
            { "MiddleMouse", Key::MOUSE_MIDDLE },
        };

        struct NamedButton
        {
            PadButton button;
            const char* xbox;
            const char* playStation;
            const char* nintendo;
        };

        // Buttons are read by place, so one place carries each maker's own name for it
        const NamedButton BUTTONS[] = {
            { PadButton::FACE_DOWN, "A", "Cross", "B" },
            { PadButton::FACE_RIGHT, "B", "Circle", "A" },
            { PadButton::FACE_LEFT, "X", "Square", "Y" },
            { PadButton::FACE_UP, "Y", "Triangle", "X" },
            { PadButton::LEFT_BUMPER, "LB", "L1", "L" },
            { PadButton::RIGHT_BUMPER, "RB", "R1", "R" },
            { PadButton::LEFT_TRIGGER, "LT", "L2", "ZL" },
            { PadButton::RIGHT_TRIGGER, "RT", "R2", "ZR" },
            { PadButton::BACK, "Back", "Share", "Minus" },
            { PadButton::START, "Start", "Options", "Plus" },
            { PadButton::GUIDE, "Guide", "PS", "Home" },
            { PadButton::LEFT_STICK, "LeftStick", "L3", "LeftStick" },
            { PadButton::RIGHT_STICK, "RightStick", "R3", "RightStick" },
            { PadButton::DPAD_UP, "DpadUp", "DpadUp", "DpadUp" },
            { PadButton::DPAD_DOWN, "DpadDown", "DpadDown", "DpadDown" },
            { PadButton::DPAD_LEFT, "DpadLeft", "DpadLeft", "DpadLeft" },
            { PadButton::DPAD_RIGHT, "DpadRight", "DpadRight", "DpadRight" },
        };

        // The one this many places further along a run of keys
        Key keyAfter(Key first, int places)
        {
            return (Key)((int)first + places);
        }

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
            CORE_ASSERT(prefix.size() < 16);
            if (!CORE_ASSERT(!prefix.empty()))
            {
                return -1;
            }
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

        // What a list of names stands for of names, such as "Space, W", leaving out any that aren't known
        template <typename T> std::vector<T> readNames(const std::string& key, const std::string& names, T (&lookup)(const std::string&))
        {
            CORE_ASSERT(!key.empty());
            std::vector<T> values;
            for (std::size_t start = 0; start < names.size();)
            {
                const std::size_t end = std::min(names.find(',', start), names.size());
                CORE_ASSERT(end >= start);
                const std::string name = names.substr(start, end - start);
                const T value = lookup(name);
                if (value != T::NONE)
                {
                    values.push_back(value);
                }
                else
                {
                    logWarning("INPUT: %s has an unknown name, \"%s\"", key.c_str(), name.c_str());
                }
                start = end + 1;
            }
            return values;
        }

        template <typename T> void readList(const core::Config& config, const std::string& key, T (&lookup)(const std::string&), std::vector<T>& out)
        {
            std::vector<T> values = readNames(key, config.get<std::string>(key, ""), lookup);
            if (!values.empty())
            {
                out = std::move(values);
            }
        }

        constexpr float SECONDS_TO_LISTEN = 8.0f;
        constexpr const char* SAVED_AS = "controls";

        bool isOnMenu()
        {
            return ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse;
        }

        // Whether any of these passes the test, leaving out those meant for a menu
        template <typename Test> bool anyKey(const std::vector<Key>& keys, Test test)
        {
            if (keys.empty() || isTyping())
            {
                return false;
            }
            const bool hasMouse = !isOnMenu();
            return std::any_of(keys.begin(), keys.end(), [hasMouse, &test](Key key) { return (key < Key::MOUSE_LEFT || hasMouse) && test(key); });
        }

        std::string getName(Key key)
        {
            return keyName(key);
        }

        std::string getName(PadButton button)
        {
            return padButtonName(button);
        }

        // As players read it, so "LeftShift" becomes "Left Shift"
        std::string spaceOut(const std::string& name)
        {
            std::string label;
            for (const char letter : name)
            {
                const bool isNewWord = !label.empty() && std::isupper((unsigned char)letter) != 0 && std::islower((unsigned char)label.back()) != 0;
                label += isNewWord ? std::string(" ") + letter : std::string(1, letter);
            }
            CORE_ASSERT(label.size() >= name.size());
            return label;
        }

        // As settings files have them, such as "Space, W"
        template <typename T> std::string writeNames(const std::vector<T>& values)
        {
            std::string names;
            for (const T value : values)
            {
                names += (names.empty() ? "" : ", ") + getName(value);
            }
            return names;
        }

        template <typename T> void readSaved(const core::Data& group, const std::string& action, T (&lookup)(const std::string&), std::vector<T>& out)
        {
            if (group.has(action))
            {
                out = readNames(action, group.get(action).getText(), lookup);
            }
        }

        // Looks at the one gamepad, or all of them, for any of these buttons
        template <typename Test> bool anyPadButton(const InputSystem& input, int gamepad, const std::vector<PadButton>& buttons, Test test)
        {
            CORE_ASSERT(gamepad >= Bindings::NO_PAD);
            CORE_ASSERT(gamepad < InputSystem::NUM_PADS);
            for (int pad = 0; pad < InputSystem::NUM_PADS; pad++)
            {
                if ((gamepad != Bindings::ANY_PAD && gamepad != pad) || !input.isGamepadConnected(pad))
                {
                    continue;
                }
                if (std::any_of(buttons.begin(), buttons.end(), [pad, &test](PadButton button) { return test(pad, button); }))
                {
                    return true;
                }
            }
            return false;
        }
    }

    PadBrand padBrandFrom(int vendor, const std::string& name)
    {
        if (!CORE_ASSERT(vendor >= 0) || !CORE_ASSERT(vendor <= 0xFFFF))
        {
            return PadBrand::XBOX;
        }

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

    PadBrand findPadBrand(const InputSystem& input)
    {
        const int pad = input.getFirstGamepad();
        CORE_ASSERT(pad < InputSystem::NUM_PADS);
        return pad >= 0 && pad != InputSystem::HEADSET_PAD ? padBrandFrom(input.getGamepadVendor(pad), input.getGamepadName(pad)) : PadBrand::XBOX;
    }

    Key keyFromName(const std::string& name)
    {
        static_assert((int)Key::Z - (int)Key::A == 25 && (int)Key::NINE - (int)Key::ZERO == 9, "Letters and digits must have numbers in a row");
        static_assert((int)Key::F12 - (int)Key::F1 == 11 && (int)Key::KP_9 - (int)Key::KP_0 == 9, "So must function and keypad keys");
        const std::string wanted = plain(name);
        if (wanted.size() == 1 && wanted[0] >= 'a' && wanted[0] <= 'z')
        {
            return keyAfter(Key::A, wanted[0] - 'a');
        }
        if (wanted.size() == 1 && wanted[0] >= '0' && wanted[0] <= '9')
        {
            return keyAfter(Key::ZERO, wanted[0] - '0');
        }
        const int function = numberAfter(wanted, "f");
        if (function >= 1 && function <= 12)
        {
            return keyAfter(Key::F1, function - 1);
        }
        const int keypad = numberAfter(wanted, "keypad");
        if (keypad >= 0 && keypad <= 9)
        {
            return keyAfter(Key::KP_0, keypad);
        }
        for (const NamedKey& named : KEYS)
        {
            if (plain(named.name) == wanted)
            {
                return named.key;
            }
        }
        return Key::NONE;
    }

    std::string keyName(Key key)
    {
        CORE_ASSERT((int)key >= 0);
        if (key >= Key::A && key <= Key::Z)
        {
            return std::string(1, (char)('A' + ((int)key - (int)Key::A)));
        }
        if (key >= Key::ZERO && key <= Key::NINE)
        {
            return std::string(1, (char)('0' + ((int)key - (int)Key::ZERO)));
        }
        if (key >= Key::F1 && key <= Key::F12)
        {
            return "F" + std::to_string((int)key - (int)Key::F1 + 1);
        }
        if (key >= Key::KP_0 && key <= Key::KP_9)
        {
            return "Keypad" + std::to_string((int)key - (int)Key::KP_0);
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

    const std::vector<Key>& getNamedKeys()
    {
        static std::vector<Key> keys;
        if (keys.empty())
        {
            for (int number = 1; number <= (int)Key::MOUSE_MIDDLE; number++)
            {
                if (keyName((Key)number) != "?")
                {
                    keys.push_back((Key)number);
                }
            }
        }
        CORE_ASSERT(!keys.empty());
        return keys;
    }

    PadButton padButtonFromName(const std::string& name)
    {
        const std::string wanted = plain(name);
        for (const NamedButton& named : BUTTONS)
        {
            if (plain(named.xbox) == wanted || plain(named.playStation) == wanted)
            {
                return named.button;
            }
        }
        return PadButton::NONE;
    }

    std::string padButtonName(PadButton button, PadBrand brand)
    {
        CORE_ASSERT((int)button >= 0 && (int)button < NUM_PAD_BUTTONS);
        for (const NamedButton& named : BUTTONS)
        {
            if (named.button == button)
            {
                return brand == PadBrand::PLAYSTATION ? named.playStation : brand == PadBrand::NINTENDO ? named.nintendo : named.xbox;
            }
        }
        return "?";
    }

    void Bindings::bind(const std::string& action, const std::vector<Key>& keys, const std::vector<PadButton>& padButtons, const std::string& group)
    {
        if (!CORE_ASSERT(!action.empty()) || !CORE_ASSERT(!keys.empty() || !padButtons.empty()))
        {
            return;
        }
        Binding& binding = mBindings[action];
        const bool hasKeys = binding.isFromFile && !binding.usualKeys.empty();
        const bool hasPadButtons = binding.isFromFile && !binding.usualPadButtons.empty();
        binding.usualKeys = hasKeys ? binding.usualKeys : keys;
        binding.usualPadButtons = hasPadButtons ? binding.usualPadButtons : padButtons;
        binding.keys = binding.usualKeys;
        binding.padButtons = binding.usualPadButtons;
        binding.group = group;
        takeSaved(action, binding);
        mVersion++;
    }

    void Bindings::takeSaved(const std::string& action, Binding& binding) const
    {
        CORE_ASSERT(!action.empty());
        if (mpSettings != nullptr)
        {
            const core::Data& saved = mpSettings->getExtra(SAVED_AS);
            readSaved(saved.get("keyboard"), action, keyFromName, binding.keys);
            readSaved(saved.get("gamepad"), action, padButtonFromName, binding.padButtons);
        }
    }

    void Bindings::load(const core::Config& config)
    {
        for (const char* pSection : { "controls.keyboard", "controls.gamepad" })
        {
            for (const std::string& action : config.getKeys(pSection))
            {
                CORE_ASSERT(!action.empty());
                mBindings[action].isFromFile = true;
            }
        }
        for (std::pair<const std::string, Binding>& entry : mBindings)
        {
            Binding& binding = entry.second;
            readList(config, "controls.keyboard." + entry.first, keyFromName, binding.usualKeys);
            readList(config, "controls.gamepad." + entry.first, padButtonFromName, binding.usualPadButtons);
            binding.keys = binding.usualKeys;
            binding.padButtons = binding.usualPadButtons;
            takeSaved(entry.first, binding);
        }
        mVersion++;
        CORE_ASSERT(mVersion > 0);
    }

    void Bindings::remember(Settings& settings)
    {
        mpSettings = &settings;
        for (std::pair<const std::string, Binding>& entry : mBindings)
        {
            takeSaved(entry.first, entry.second);
        }
        CORE_ASSERT(mpSettings != nullptr);
    }

    void Bindings::save()
    {
        mVersion++;
        if (mpSettings == nullptr)
        {
            return;
        }
        // Only what's different, so a new version of the game can change the rest
        core::Data keyboard = core::Data::makeGroup();
        core::Data gamepad = core::Data::makeGroup();
        for (const std::pair<const std::string, Binding>& entry : mBindings)
        {
            const Binding& binding = entry.second;
            if (binding.keys != binding.usualKeys)
            {
                keyboard.set(entry.first, writeNames(binding.keys));
            }
            if (binding.padButtons != binding.usualPadButtons)
            {
                gamepad.set(entry.first, writeNames(binding.padButtons));
            }
        }
        core::Data controls = core::Data::makeGroup();
        controls.set("keyboard", keyboard);
        controls.set("gamepad", gamepad);
        CORE_ASSERT(controls.getCount() == 2);
        mpSettings->setExtra(SAVED_AS, controls);
    }

    template <typename T> void Bindings::put(const std::string& action, std::vector<T> Binding::* pList, std::size_t place, T value)
    {
        const auto it = mBindings.find(action);
        if (!CORE_ASSERT(it != mBindings.end()) || !CORE_ASSERT(value != T::NONE))
        {
            return;
        }
        std::vector<T>& list = it->second.*pList;
        const auto already = std::find(list.begin(), list.end(), value);
        if (already != list.end())
        {
            std::swap(*already, list[std::min(place, list.size() - 1)]);
            save();
            return;
        }
        const T before = place < list.size() ? list[place] : T::NONE;
        if (before != T::NONE)
        {
            list[place] = value;
        }
        else
        {
            list.push_back(value);
        }
        for (std::pair<const std::string, Binding>& entry : mBindings)
        {
            std::vector<T>& other = entry.second.*pList;
            const auto found = std::find(other.begin(), other.end(), value);
            if (entry.first == action || entry.second.group != it->second.group || found == other.end())
            {
                continue;
            }
            if (before != T::NONE && std::find(other.begin(), other.end(), before) == other.end())
            {
                *found = before;
            }
            else
            {
                other.erase(found);
            }
        }
        save();
    }

    void Bindings::change(const std::string& action, Key key, std::size_t place)
    {
        put(action, &Binding::keys, place, key);
    }

    void Bindings::change(const std::string& action, PadButton button, std::size_t place)
    {
        put(action, &Binding::padButtons, place, button);
    }

    void Bindings::reset(const std::string& action)
    {
        const auto it = mBindings.find(action);
        if (CORE_ASSERT(it != mBindings.end()))
        {
            it->second.keys = it->second.usualKeys;
            it->second.padButtons = it->second.usualPadButtons;
            save();
        }
    }

    void Bindings::resetAll()
    {
        for (std::pair<const std::string, Binding>& entry : mBindings)
        {
            entry.second.keys = entry.second.usualKeys;
            entry.second.padButtons = entry.second.usualPadButtons;
        }
        save();
    }

    bool Bindings::isUsual(const std::string& action) const
    {
        const Binding& binding = find(action);
        return binding.keys == binding.usualKeys && binding.padButtons == binding.usualPadButtons;
    }

    std::vector<std::string> Bindings::getActions() const
    {
        std::vector<std::string> actions;
        actions.reserve(mBindings.size());
        for (const std::pair<const std::string, Binding>& entry : mBindings)
        {
            actions.push_back(entry.first);
        }
        return actions;
    }

    void Bindings::listen(const std::string& action, ControlKind kind, std::size_t place)
    {
        if (CORE_ASSERT(mBindings.find(action) != mBindings.end()))
        {
            mListening = {};
            mListening.phase = Phase::WAITING;
            mListening.action = action;
            mListening.kind = kind;
            mListening.place = place;
            mListening.left = SECONDS_TO_LISTEN;
        }
    }

    void Bindings::stopListening()
    {
        mListening = {};
    }

    bool Bindings::isListeningFor(const std::string& action, ControlKind kind, std::size_t place) const
    {
        return mListening.phase == Phase::WAITING && mListening.kind == kind && mListening.place == place && mListening.action == action;
    }

    bool Bindings::hear(const InputSystem& input)
    {
        CORE_ASSERT(mListening.phase == Phase::WAITING);
        if (mListening.kind == ControlKind::KEY)
        {
            const std::vector<Key>& keys = getNamedKeys();
            const auto it = std::find_if(keys.begin(), keys.end(), isKeyPressed);
            mListening.key = it != keys.end() ? *it : Key::NONE;
            return mListening.key != Key::NONE;
        }
        CORE_ASSERT(mListening.key == Key::NONE);
        for (int number = (int)PadButton::DPAD_UP; number < NUM_PAD_BUTTONS; number++)
        {
            const PadButton button = (PadButton)number;
            for (int pad = 0; pad < InputSystem::NUM_PADS; pad++)
            {
                if (button != PadButton::GUIDE && input.isGamepadConnected(pad) && input.isGamepadButtonPressed(pad, button))
                {
                    mListening.button = button;
                    return true;
                }
            }
        }
        return false;
    }

    bool Bindings::updateListening(const InputSystem& input, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (mListening.phase == Phase::LETTING_GO)
        {
            const PadButton button = mListening.button;
            const bool isHeld = (mListening.key != Key::NONE && isKeyDown(mListening.key)) ||
                                (button != PadButton::NONE && anyPadButton(input, ANY_PAD, { button },
                                                                           [&input](int pad, PadButton held) { return input.isGamepadButtonDown(pad, held); }));
            mListening.phase = isHeld ? Phase::LETTING_GO : Phase::OFF;
        }
        if (mListening.phase != Phase::WAITING)
        {
            return false;
        }
        mListening.left -= dt;
        if (!mListening.hasStarted)
        {
            mListening.hasStarted = true;
            return false;
        }
        if (isKeyPressed(Key::ESCAPE) || mListening.left <= 0.0f)
        {
            mListening.key = Key::ESCAPE;
            mListening.phase = Phase::LETTING_GO;
            return false;
        }
        if (!hear(input))
        {
            return false;
        }
        mListening.phase = Phase::LETTING_GO;
        if (mListening.kind == ControlKind::KEY)
        {
            change(mListening.action, mListening.key, mListening.place);
        }
        else
        {
            change(mListening.action, mListening.button, mListening.place);
        }
        CORE_ASSERT(isListening());
        return true;
    }

    const Bindings::Binding& Bindings::find(const std::string& action) const
    {
        CORE_ASSERT(!action.empty());
        static const Binding none;
        const auto it = mBindings.find(action);
        return it != mBindings.end() ? it->second : none;
    }

    bool Bindings::isDown(const InputSystem& input, const std::string& action, int gamepad) const
    {
        const Binding& binding = find(action);
        if (isListening())
        {
            return false;
        }
        if (binding.isHeld || anyKey(binding.keys, isKeyDown))
        {
            return true;
        }
        return anyPadButton(input, gamepad, binding.padButtons,
                            [&input](int pad, PadButton button) { return input.isGamepadButtonDown(pad, button); });
    }

    bool Bindings::isPressed(const InputSystem& input, const std::string& action, int gamepad) const
    {
        const Binding& binding = find(action);
        if (isListening())
        {
            return false;
        }
        if ((binding.isHeld && !binding.wasHeld) || anyKey(binding.keys, isKeyPressed))
        {
            return true;
        }
        return anyPadButton(input, gamepad, binding.padButtons,
                            [&input](int pad, PadButton button) { return input.isGamepadButtonPressed(pad, button); });
    }

    void Bindings::setHeld(const std::string& action, bool isHeld)
    {
        const auto it = mBindings.find(action);
        if (CORE_ASSERT(it != mBindings.end()))
        {
            it->second.wasHeld = std::exchange(it->second.isHeld, isHeld);
        }
    }

    std::vector<std::string> Bindings::getHeld() const
    {
        std::vector<std::string> held;
        for (const std::pair<const std::string, Binding>& entry : mBindings)
        {
            CORE_ASSERT(!entry.first.empty());
            if (entry.second.isHeld && !isListening())
            {
                held.push_back(entry.first);
            }
        }
        return held;
    }

    std::vector<std::string> Bindings::findActions(const Press& press) const
    {
        const Key key = press.kind == Press::Kind::MOUSE ? (Key)((int)Key::MOUSE_LEFT + (int)press.mouseButton) : press.key;
        std::vector<std::string> actions;
        CORE_ASSERT(press.kind <= Press::Kind::PAD);
        for (const std::pair<const std::string, Binding>& entry : mBindings)
        {
            const std::vector<Key>& keys = entry.second.keys;
            const std::vector<PadButton>& buttons = entry.second.padButtons;
            const bool isIt = press.kind == Press::Kind::PAD ? std::find(buttons.begin(), buttons.end(), press.padButton) != buttons.end() : std::find(keys.begin(), keys.end(), key) != keys.end();
            if (isIt && !isListening())
            {
                actions.push_back(entry.first);
            }
        }
        return actions;
    }

    std::string Bindings::getKeyLabel(const std::string& action, std::size_t place) const
    {
        const Binding& binding = find(action);
        return place < binding.keys.size() ? spaceOut(keyName(binding.keys[place])) : "";
    }

    std::string Bindings::getPadLabel(const std::string& action, PadBrand brand, std::size_t place) const
    {
        const Binding& binding = find(action);
        return place < binding.padButtons.size() ? padButtonName(binding.padButtons[place], brand) : "";
    }
}
