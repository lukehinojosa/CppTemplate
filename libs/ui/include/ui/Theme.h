#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <engine/Font.h>
#include <engine/Shader.h>
#include <engine/Texture.h>
#include <engine/WatchedFiles.h>

#include "Look.h"
#include "Motion.h"
#include "Text.h"

namespace core
{
    class Config;
}

namespace engine
{
    class Translations;
}

namespace ui
{
    // Everything about how one kind of element looks, moves and is laid out
    struct Style
    {
        Look normal;
        Look on; // Switched on, chosen, or the main one
        Look hover; // Pointed at, or chosen with a controller
        Look pressed;
        Look disabled;
        float seconds = 0.12f; // To go from one of those to another
        Move enter;
        Move leave{ Entrance::FADE, 0.15f };
        IdleMotion idle;

        std::string image; // A file in the theme's assets folder to fill it with
        float slice = 0.0f; // How far in from each side the image's corners go, in its own pixels
        float sliceSize = 0.0f; // How large to draw them, in GUI units; the same when it's 0
        engine::Shader* pShader = nullptr; // Draws the fill in its place; see Painter::drawWithShader()

        Vector2 padding{};
        float gap = 0.0f; // Between the things inside
        Vector2 size{}; // At least
        TextSpec text;
        bool usesTitleFont = false;
    };

    // The styles every theme has. A theme file can add more by name.
    enum class Part : int
    {
        PLAIN, // Nothing but room for other elements
        PANEL,
        BUTTON,
        PRIMARY, // The button most people want
        TEXT,
        TITLE,
        HEADING,
        HINT,
        TAG, // A small label to stay on screen while playing
        IMAGE,
        SLIDER,
        SWITCH,
        PICKER,
        TEXT_BOX,
        BAR,
        TRACK, // What a slider's knob runs along
        FILL, // The part of a slider's track before the knob
        KNOB,
        SWITCH_TRACK,
        SWITCH_KNOB,
        ARROW, // At either end of a picker
        FIELD, // Where a text box is typed in, which is "on" while it is
        CARET, // Where the next letter goes
        SELECTION, // Behind letters that are selected
        BAR_FILL,
        BAR_TRAIL, // What a bar has just lost
        FOCUS, // Around whatever a controller or the keyboard is on
        SCROLL, // Beside a list, showing which part of it is seen
        DIM, // Over the game, behind a menu
        LOADING, // Behind a loading bar
        COUNT
    };

    enum class Base
    {
        GLASS, // Dark and see-through, with light edges
        FLAT, // Solid and plain
        ARCADE, // Chunky, with thick outlines
        PAPER // Light, with soft shadows
    };

    struct NamedColor
    {
        std::string name;
        Color color{};
    };

    // What plays when a menu is used, by name in the SoundBank
    struct ThemeSounds
    {
        std::string move = "select";
        std::string click = "select";
    };

    // How a game's menus and on-screen display look: one of the bases, with whatever a theme file changes. It has to
    // outlive every Canvas that uses it. app/config/theme.yaml shows the layout.
    class Theme
    {
    public:
        // Uses no files until it's told to, so it needs no window
        explicit Theme(Base base = Base::GLASS);

        // Every style it comes with goes back to how that base has it
        void startFrom(Base base);
        // A style of the game's own, starting as a copy of another. The reference only lasts until the next one is added.
        Style& addStyle(const std::string& name, Part like);

        // Starts again from the settings' base, then changes what they mention. Images and fonts they name are paths in
        // the assets folder, which loadFiles() loads.
        void load(const core::Config& settings, const std::string& assets = "assets");
        // After the window opens, and again after load()
        void loadFiles();
        // Both, from a file in the config folder. False when there isn't one, leaving the theme as it was.
        [[nodiscard]] bool open(const std::string& fileName, const std::string& assets = "assets");
        // Reads the file again if it's been saved since, or a font it uses, so a theme can be edited while the game runs.
        // Quick enough for every frame.
        void reloadIfEdited();

        // Where words come from for text that starts with @, as in "@menu.play". It has to outlive the theme. Menus
        // change by themselves when another language is chosen, which may load the letters it needs.
        void setTranslations(const engine::Translations* pTranslations);
        // What to show for it: itself unless it starts with @. It lasts until the words are read again.
        const char* translate(const std::string& text) const;
        // A Canvas does this every frame
        void matchLanguage();

        // By name, or PLAIN when there's none by that name. Its number stays the same when the theme is loaded again.
        int findStyle(const std::string& name) const;
        // Every one there is. They last until the theme changes.
        std::vector<std::string_view> getStyleNames() const;
        const Style& getStyle(int number) const;
        const Style& getStyle(Part part) const { return getStyle((int)part); }
        // To change it in code
        Style& editStyle(int number);

        // One of the theme's own, such as "accent"; otherwise white
        Color getColor(const std::string& name) const;
        // A colour as theme files write it: "#RRGGBB", "#RRGGBBAA" or a name, and perhaps how solid it is, as in
        // "accent 40%". False, changing nothing, when it can't be understood.
        [[nodiscard]] bool readColor(const std::string& text, Color& color) const;

        const engine::Font3D& getFont(const Style& style) const { return style.usesTitleFont && mTitleFont.isLoaded() ? mTitleFont : mFont; }
        // Null when the style has none, or it couldn't be loaded
        const engine::Texture* getImage(int style) const;
        const ThemeSounds& getSounds() const { return mSounds; }

        // 1 as designed, 0 for no animation at all, which some players need
        float getMotion() const { return mIsStill ? 0.0f : mMotion; }
        void setMotion(float motion) { mMotion = motion; }
        // Turns animations off whatever the theme says, for players who'd rather there were none
        void setStill(bool isStill) { mIsStill = isStill; }
        // Between one element arriving and the next
        float getStagger() const { return mStagger; }
        // Goes up with every change, so what was measured with the old one can be measured again
        int getVersion() const { return mVersion; }

    private:
        struct NamedStyle
        {
            std::string name;
            Style style;
            engine::Texture image;
        };

        void loadFonts();
        void readColors(const core::Config& settings);
        Style readStyle(const core::Config& settings, const std::string& name, const Style& start) const;
        void readLook(const core::Config& settings, const std::string& section, Look& look) const;

        std::vector<NamedStyle> mStyles;
        std::vector<NamedColor> mColors;
        ThemeSounds mSounds;
        engine::Font3D mFont;
        engine::Font3D mTitleFont;
        std::string mAssets = "assets";
        std::string mFontPath;
        std::string mTitleFontPath;
        std::string mExtraLetters;
        std::string mLoadedFonts; // Which files and letters, so they're only loaded again when those change
        const engine::Translations* mpTranslations = nullptr;
        int mWordsVersion = 0;
        std::string mFileName; // Opened last
        engine::WatchedFiles mFiles;
        float mMotion = 1.0f;
        bool mIsStill = false;
        float mStagger = 0.04f;
        int mVersion = 0;
    };
}
