#pragma once

#include <string>
#include <vector>

#include <engine/Settings.h>

#include "Canvas.h"

namespace ui
{
    // Connects a menu's elements to the player's settings. Each shows what its setting is and changes it, so the menu can be
    // laid out in any way, with any elements, in any theme: a list of rows, a page of large buttons, or one switch among
    // other things. Several can be connected to one setting. app/src/scenes/SettingsScene.cpp and examples/menus have two
    // quite different menus made with it.
    class SettingsLink
    {
    public:
        SettingsLink(Canvas& canvas, engine::Settings& settings) : mCanvas(canvas), mSettings(settings) {}

        // The usual element for what kind it is: a slider, switch, picker or text box. ROOT, with nothing added, when
        // there's no choice to make here, such as the monitor when there's only one.
        Id add(Id parent, const std::string& name, const std::string& label);

        // Or one the game has added. A slider or bar shows a number as far along as the setting is, whatever its own range. A
        // button goes to the next choice. Text shows what it is. One whose setting isn't there is hidden.
        void connect(Id id, const std::string& name);
        // A button that moves the setting along by this many, such as -1 and 1 for a pair of arrows
        void connectStep(Id button, const std::string& name, int steps);
        // A button for one of the choices, which is "on" while that's the one
        void connectOption(Id button, const std::string& name, const std::string& option);
        // A button that puts one back to how it usually is, or every one without a name
        void connectReset(Id button, const std::string& name = "");

        // For text that shows a switch. They can be translations, as in "@menu.on".
        void setWords(const std::string& on, const std::string& off);
        // What the setting is, as menus show it
        std::string describe(const std::string& name) const;

        // Every frame, after the canvas's own
        void update();

    private:
        enum class Use
        {
            VALUE,
            STEP,
            OPTION,
            RESET
        };

        struct Link
        {
            Id id = ROOT;
            Use use = Use::VALUE;
            std::string name;
            std::string option;
            int steps = 0;
        };

        void addLink(const Link& link);
        void change(const Link& link);
        void changeValue(const Link& link);
        void show(const Link& link);
        std::vector<std::string> getLabels(const std::string& name) const;

        Canvas& mCanvas;
        engine::Settings& mSettings;
        std::vector<Link> mLinks;
        std::string mOn = "On";
        std::string mOff = "Off";
        int mVersion = -1; // Shown last
    };
}
