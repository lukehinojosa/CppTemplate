#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <engine/Bindings.h>

#include "Canvas.h"

namespace ui
{
    // Connects a menu's buttons to the game's controls, as SettingsLink does for settings. Each shows the key or controller
    // button an action is on, and clicking it waits for another to be pressed. Where they go and how they look is up to the
    // game.
    class ControlsLink
    {
    public:
        ControlsLink(Canvas& canvas, engine::Bindings& bindings) : mCanvas(canvas), mBindings(bindings) {}

        // A row with the action's label, its first key and its first controller button. Returns the row.
        Id add(Id parent, const std::string& action, const std::string& label);

        // Or a button the game has added, for one place in the action's list of keys or controller buttons
        void connect(Id button, const std::string& action, engine::ControlKind kind, std::size_t place = 0);
        // A button that puts every control back to how it usually is
        void connectReset(Id button) { mReset = button; }

        // What a button says while it waits, and when there's nothing in its place. They can be translations.
        void setWords(const std::string& waiting, const std::string& none);

        // Every frame, after the canvas's own, which takes no notice of the player while a button waits
        void update(const engine::InputSystem& input, float dt);

    private:
        struct Link
        {
            Id id = ROOT;
            std::string action;
            engine::ControlKind kind = engine::ControlKind::KEY;
            std::size_t place = 0;
        };

        void show();

        Canvas& mCanvas;
        engine::Bindings& mBindings;
        std::vector<Link> mLinks;
        Id mReset = ROOT;
        std::string mWaiting = "Press...";
        std::string mNone = "None";
        engine::PadBrand mBrand = engine::PadBrand::XBOX;
        bool mIsWaiting = false;
        int mVersion = -1; // Shown last
    };
}
