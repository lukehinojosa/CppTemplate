#pragma once

#include <array>
#include <cstddef>

#include <ui/Canvas.h>
#include <ui/ControlsLink.h>
#include <ui/SettingsLink.h>

#include "../Session.h"

// A starting point for a settings menu, in three pages. It's only the look: what each setting does, and saving it, is the
// engine's, so change, replace or take out any of this. Any scene can have one over its own menu.
class SettingsMenu
{
public:
    explicit SettingsMenu(Session& session);

    void load();
    void open();
    void close();
    [[nodiscard]] bool isOpen() const { return mCanvas.isShown(); }
    void update(const engine::InputSystem& input, float dt);
    void draw();

private:
    static constexpr std::size_t NUM_PAGES = 3;

    ui::Id addPage(std::size_t index, ui::Id tabs, ui::Id pages, const char* pLabel);
    void addDisplay(ui::Id page);
    void addSound(ui::Id page);
    void addControls(ui::Id page);
    void showPage(std::size_t index);

    Session& mSession;
    ui::Canvas mCanvas;
    ui::SettingsLink mSettings;
    ui::ControlsLink mControls;
    std::array<ui::Id, NUM_PAGES> mTabs{};
    std::array<ui::Id, NUM_PAGES> mPages{};
    ui::Id mDone = ui::ROOT;
};
