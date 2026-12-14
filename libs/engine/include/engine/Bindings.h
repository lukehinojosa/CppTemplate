#pragma once

#include <map>
#include <string>
#include <vector>

namespace core
{
    class Config;
}

namespace engine
{
    class InputSystem;

    // Whose names are printed on a controller's buttons
    enum class PadBrand
    {
        XBOX,
        PLAYSTATION,
        NINTENDO
    };

    // From the USB vendor ID, or a guess from the name the controller gives when that isn't known
    PadBrand padBrandFrom(int vendor, const std::string& name);

    // "Space", "A" or "LeftShift" for keys. Case doesn't matter. Unknown names give 0, and unknown keys give "?".
    int keyFromName(const std::string& name);
    std::string keyName(int key);

    // "A", "RB" or "Start", or PlayStation's names for the same places, such as "Cross" and "R1"
    int padButtonFromName(const std::string& name);

    // What that brand prints on the button: the bottom one is A on Xbox, Cross on PlayStation and B on Nintendo
    std::string padButtonName(int button, PadBrand brand = PadBrand::XBOX);

    // Which keys and controller buttons do what, by the action's name. Set defaults with bind(), then let a settings
    // file change them, and show players the names for the controller they're holding.
    class Bindings
    {
    public:
        static constexpr int ANY_PAD = -1;
        static constexpr int NO_PAD = -2; // Only the keyboard

        // raylib's KeyboardKey and GamepadButton values
        void bind(const std::string& action, std::vector<int> keys, std::vector<int> padButtons = {});

#ifdef TEMPLATE_HAS_CONFIG
        // Reads lists such as jump: "Space, W" from the sections controls.keyboard and controls.gamepad. An action
        // that isn't there, or has no name that's understood, keeps what it had.
        void load(const core::Config& config);
#endif

        // Keys don't count while the player is typing in an ImGui text box
        bool isDown(const InputSystem& input, const std::string& action, int gamepad = ANY_PAD) const;
        bool isPressed(const InputSystem& input, const std::string& action, int gamepad = ANY_PAD) const;

        // The first key or button, to show on screen, such as "Press Space to jump"; empty if there is none
        std::string getKeyLabel(const std::string& action) const;
        std::string getPadLabel(const std::string& action, PadBrand brand) const;

        const std::vector<int>& getKeys(const std::string& action) const { return find(action).keys; }
        const std::vector<int>& getPadButtons(const std::string& action) const { return find(action).padButtons; }

    private:
        struct Binding
        {
            std::vector<int> keys;
            std::vector<int> padButtons;
        };

        const Binding& find(const std::string& action) const;

        std::map<std::string, Binding> mBindings;
    };
}
