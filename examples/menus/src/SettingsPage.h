#pragma once

#include <engine/Bindings.h>
#include <engine/Settings.h>
#include <ui/Canvas.h>
#include <ui/ControlsLink.h>
#include <ui/SettingsLink.h>

// The same settings as the app's menu, laid out another way: everything on one screen, with the choices side by side and
// volumes as bars between two buttons. Nothing about what the settings do is in here.
class SettingsPage
{
public:
    SettingsPage(ui::Theme& theme, engine::Settings& settings, engine::Bindings& bindings);

    void load();
    void open() { mCanvas.show(); }
    [[nodiscard]] bool isOpen() const { return mCanvas.isShown(); }
    void update(const engine::InputSystem& input, float dt);
    void draw() { mCanvas.draw(); }

private:
    void addPicture(ui::Id parent);
    void addLoudness(ui::Id parent, const char* pName, const char* pLabel);
    void addControls(ui::Id parent);
    void addPlayer(ui::Id parent);

    engine::Settings& mSettings;
    ui::Canvas mCanvas;
    ui::SettingsLink mLink;
    ui::ControlsLink mControls;
    ui::Id mDone = ui::ROOT;
};
