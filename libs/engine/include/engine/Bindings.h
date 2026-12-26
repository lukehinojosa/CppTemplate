#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <vector>

#include "Keys.h"
#include "Press.h"

namespace core
{
    class Config;
}

namespace engine
{
    class InputSystem;
    class Settings;

    // Whose names are printed on a controller's buttons
    enum class PadBrand
    {
        XBOX,
        PLAYSTATION,
        NINTENDO
    };

    // From the USB vendor ID, or a guess from the name the controller gives when that isn't known
    PadBrand padBrandFrom(int vendor, const std::string& name);

    // That of the controller the player is holding, or the first if there are several
    PadBrand findPadBrand(const InputSystem& input);

    // "Space", "A", "LeftShift" or "LeftMouse" for keys. Case doesn't matter. Unknown names give NONE, and unknown keys give "?".
    Key keyFromName(const std::string& name);
    std::string keyName(Key key);
    // Every key with a name, and the mouse's buttons at the end
    const std::vector<Key>& getNamedKeys();

    // "A", "RB" or "Start", or PlayStation's names for the same places, such as "Cross" and "R1"
    PadButton padButtonFromName(const std::string& name);

    // What that brand prints on the button: the bottom one is A on Xbox, Cross on PlayStation and B on Nintendo
    std::string padButtonName(PadButton button, PadBrand brand = PadBrand::XBOX);

    // What an action's controls are on. The mouse's buttons count as keys.
    enum class ControlKind
    {
        KEY,
        PAD
    };

    // Which keys and controller buttons do what, by the action's name. A game has its own in getBindings(), with those its
    // settings file lists under "controls" and what the player has changed. bind() adds some in code, whose defaults the file
    // can change. Show players the names for the controller they're holding, and let them pick others with listen(), which
    // ui::ControlsLink connects to the buttons of a menu.
    class Bindings
    {
    public:
        static constexpr int ANY_PAD = -1;
        static constexpr int NO_PAD = -2; // Only the keyboard

        // Two actions in the same group can't share a key or button once the player changes them. Give those that are never
        // used at once, such as driving and walking, groups of their own. What the settings file has for one stays.
        void bind(const std::string& action, const std::vector<Key>& keys, const std::vector<PadButton>& padButtons = {},
                  const std::string& group = "");

        // Reads lists such as jump: "Space, W" from the sections controls.keyboard and controls.gamepad, and adds the actions
        // it doesn't know yet. One that isn't there, or has no name that's understood, keeps what it had.
        void load(const core::Config& config);

        // Takes up what the player changed before, also for actions that are added later, and from then on saves what they
        // change. The settings have to outlive this. A game does it for its own.
        void remember(Settings& settings);

        // Waits for the player to press what should do this instead, in this place in the action's list. Escape, or waiting
        // for a while, leaves it as it was.
        void listen(const std::string& action, ControlKind kind, std::size_t place = 0);
        void stopListening();
        // Every frame, before anything asks what's pressed. True when a control has just changed.
        [[nodiscard]] bool updateListening(const InputSystem& input, float dt);
        // Until whatever was pressed is let go again. Nothing here counts as pressed meanwhile.
        [[nodiscard]] bool isListening() const { return mListening.phase != Phase::OFF; }
        [[nodiscard]] bool isListeningFor(const std::string& action, ControlKind kind, std::size_t place = 0) const;

        // As the player's own choice. If another action in the group has it, that gets what this had.
        void change(const std::string& action, Key key, std::size_t place = 0);
        void change(const std::string& action, PadButton button, std::size_t place = 0);
        // Back to what load() left
        void reset(const std::string& action);
        void resetAll();
        [[nodiscard]] bool isUsual(const std::string& action) const;
        // Goes up with every change
        int getVersion() const { return mVersion; }
        // Every action, in order of name
        std::vector<std::string> getActions() const;

        // Keys don't count while the player is typing, nor the mouse's buttons while it's on a menu
        [[nodiscard]] bool isDown(const InputSystem& input, const std::string& action, int gamepad = ANY_PAD) const;
        [[nodiscard]] bool isPressed(const InputSystem& input, const std::string& action, int gamepad = ANY_PAD) const;
        // For what isn't a key or a button, such as one of TouchControls. Say it every frame, before asking the above.
        void setHeld(const std::string& action, bool isHeld);
        // Those, in order of name
        std::vector<std::string> getHeld() const;
        // What a key or button is for, which is nothing while listening for another
        std::vector<std::string> findActions(const Press& press) const;

        // The first key or button, to show on screen, such as "Press Space to jump"; empty if there is none
        std::string getKeyLabel(const std::string& action, std::size_t place = 0) const;
        std::string getPadLabel(const std::string& action, PadBrand brand, std::size_t place = 0) const;

        const std::vector<Key>& getKeys(const std::string& action) const { return find(action).keys; }
        const std::vector<PadButton>& getPadButtons(const std::string& action) const { return find(action).padButtons; }

    private:
        struct Binding
        {
            std::vector<Key> keys;
            std::vector<PadButton> padButtons;
            std::vector<Key> usualKeys;
            std::vector<PadButton> usualPadButtons;
            std::string group;
            bool isFromFile = false;
            bool isHeld = false; // See setHeld()
            bool wasHeld = false;
        };

        enum class Phase
        {
            OFF,
            WAITING,
            LETTING_GO
        };

        struct Listening
        {
            Phase phase = Phase::OFF;
            std::string action;
            ControlKind kind = ControlKind::KEY;
            std::size_t place = 0;
            float left = 0.0f; // Seconds
            bool hasStarted = false; // What opened it isn't meant for it
            Key key = Key::NONE; // To let go of
            PadButton button = PadButton::NONE;
        };

        const Binding& find(const std::string& action) const;
        // What the player changed it to before
        void takeSaved(const std::string& action, Binding& binding) const;
        // Puts a key or button in one action's list, swapping with whichever other had it
        template <typename T> void put(const std::string& action, std::vector<T> Binding::* pList, std::size_t place, T value);
        [[nodiscard]] bool hear(const InputSystem& input);
        void save();

        std::map<std::string, Binding> mBindings;
        Listening mListening;
        Settings* mpSettings = nullptr;
        int mVersion = 0;
    };
}
