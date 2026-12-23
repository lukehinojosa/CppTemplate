#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>

namespace engine
{
    // The settings every game has. Game applies these by itself as soon as they change, and leaves out any that can't be
    // changed where it's running, such as the monitor in a browser.
    namespace setting
    {
        constexpr const char* WINDOW_MODE = "window_mode"; // "window", "borderless" or "fullscreen"
        constexpr const char* MONITOR = "monitor"; // By its name
        constexpr const char* FRAME_RATE = "frame_rate"; // "screen" to go at the screen's, or the most per second
        constexpr const char* QUALITY = "quality"; // "low", "medium" or "high"
        constexpr const char* RESOLUTION = "resolution"; // Of the 3D scene
        constexpr const char* UPSCALER = "upscaler"; // "none", "automatic", "dlss", "xess" or "fsr", where the graphics card can
        constexpr const char* FIELD_OF_VIEW = "field_of_view"; // Degrees from top to bottom. Never in a headset, whose lenses decide it.
        constexpr const char* VOLUME = "volume"; // Of everything
        constexpr const char* MUSIC = "music";
        constexpr const char* EFFECTS = "effects";
        constexpr const char* VOICES = "voices";
        constexpr const char* SURROUNDINGS = "surroundings"; // Wind, rivers and the like
        constexpr const char* MENU_SOUNDS = "menu_sounds";
        constexpr const char* RUMBLE = "rumble"; // How hard controllers shake
    }

    // What the player can change about a game, by name: what each one is, what it can be, and what they've chosen, which is
    // saved by itself. It knows nothing of menus, so a game can show these however it likes: ui::SettingsLink connects them
    // to a menu's elements, and reading or changing one in code works as well. Games add their own in onInit().
    class Settings
    {
    public:
        enum class Kind
        {
            SWITCH,
            NUMBER,
            CHOICE, // One of a few
            TEXT
        };

        struct Range
        {
            float low = 0.0f;
            float high = 1.0f;
            float step = 0.0f; // 0 for anything between
            bool isPercent = false; // A part of a whole, which menus show as a percentage
        };

        struct Option
        {
            std::string name; // What's saved, so options can be moved around or renamed on screen later
            std::string label; // What menus show, which can be one of the translations, such as "@menu.low"
        };

        struct Setting
        {
            std::string name;
            Kind kind = Kind::SWITCH;
            Range range;
            std::vector<Option> options;
            float number = 0.0f; // The value of every kind but text
            float usualNumber = 0.0f;
            std::string text;
            std::string usualText;
            std::size_t mostLetters = 0;
        };

        // Reads what was saved, whichever settings have been added by then. Without a name nothing is saved.
        void open(const std::string& fileName);

        // With what each is until the player changes it. Adding one again replaces it, keeping what they chose.
        void addSwitch(const std::string& name, bool isOn);
        void addNumber(const std::string& name, const Range& range, float usual);
        void addChoice(const std::string& name, std::vector<Option> options, int usual);
        void addText(const std::string& name, const std::string& usual, std::size_t mostLetters = 24);
        // What menus show for one of a choice's options
        void setLabel(std::string_view name, std::string_view option, const std::string& label);
        // Changes what it is until the player chooses, or after a reset
        void setUsual(std::string_view name, float number);

        [[nodiscard]] bool has(std::string_view name) const { return findIndex(name) < mSettings.size(); }
        // Null when there's none by that name
        const Setting* find(std::string_view name) const;
        // Every one, in the order they were added, for a menu that makes itself
        const std::vector<Setting>& getAll() const { return mSettings; }

        // Quick enough for every frame, so games needn't keep copies. One that was never added is off, 0 or empty.
        [[nodiscard]] bool isOn(std::string_view name) const { return getNumber(name) != 0.0f; }
        float getNumber(std::string_view name) const;
        int getChoice(std::string_view name) const { return (int)getNumber(name); }
        const std::string& getChoiceName(std::string_view name) const;
        const std::string& getText(std::string_view name) const;

        // As the player's own choice, which is saved a moment later
        void setOn(std::string_view name, bool isOn) { setNumber(name, isOn ? 1.0f : 0.0f); }
        void setNumber(std::string_view name, float number);
        void setChoice(std::string_view name, int choice) { setNumber(name, (float)choice); }
        void setChoice(std::string_view name, std::string_view option);
        void setText(std::string_view name, const std::string& text);
        // To the next or last of a choice and round again, the other way for a switch, or a step along for a number
        void step(std::string_view name, int steps);

        // Whether the player has left it alone
        [[nodiscard]] bool isUsual(std::string_view name) const { return !mSaved.has(name); }
        void reset(std::string_view name);
        void resetAll();

        // For menus where changes can be cancelled: remember how everything is, then perhaps go back to it. What's in
        // setExtra() stays as it is.
        void mark();
        void goBack();

        // Anything else to keep in the same file, such as the controls
        const core::Data& getExtra(std::string_view name) const { return mSaved.get(name); }
        void setExtra(std::string_view name, core::Data value);

        // Goes up with every change
        int getVersion() const { return mVersion; }

        // Game does this every frame, which saves once changes have stopped for a moment
        void update(float dt);
        // Straight away, if there's anything to save. False when it couldn't be written.
        [[nodiscard]] bool save();

    private:
        std::size_t findIndex(std::string_view name) const;
        void add(Setting setting);
        // Back to what was saved, or what it usually is
        void restore(Setting& setting) const;
        static float fit(const Setting& setting, float number);
        static int findOption(const Setting& setting, std::string_view option); // -1 when it isn't there
        void change();

        std::vector<Setting> mSettings;
        core::Data mSaved = core::Data::makeGroup(); // Only what the player chose, and anything in the file that isn't known
        core::Data mMarked;
        std::string mFileName;
        float mUntilSave = 0.0f;
        bool mIsUnsaved = false;
        int mVersion = 1;
    };
}
