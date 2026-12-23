#include "SettingsMenu.h"

#include <engine/Settings.h>

#include "core/Assert.h"

namespace
{
    constexpr float WIDTH = 560.0f;
    constexpr float PAGE_HEIGHT = 330.0f;
    constexpr float LEAST_WIDTH = 120.0f;

    // Those side by side come out equally wide
    void shareRow(ui::Canvas& canvas, ui::Id button)
    {
        canvas.setSize(button, { LEAST_WIDTH, 0.0f });
        canvas.setShare(button, 1.0f);
    }
}

SettingsMenu::SettingsMenu(Session& session)
    : mSession(session), mCanvas(session.theme), mSettings(mCanvas, session.settings), mControls(mCanvas, session.bindings)
{
    mCanvas.hide();
}

void SettingsMenu::load()
{
    const ui::Id panel = mCanvas.addPanel();
    mCanvas.setAnchor(panel, ui::Anchor::MIDDLE);
    mCanvas.setSize(panel, { WIDTH, 0.0f });
    mCanvas.addText(panel, "Settings", "heading");
    const ui::Id tabs = mCanvas.addRow(panel);
    const ui::Id pages = mCanvas.addBox(panel, ui::Flow::STACK);
    mCanvas.setSize(pages, { 0.0f, PAGE_HEIGHT });
    addDisplay(addPage(0, tabs, pages, "Display"));
    addSound(addPage(1, tabs, pages, "Sound"));
    addControls(addPage(2, tabs, pages, "Controls"));

    const ui::Id ends = mCanvas.addRow(panel);
    const ui::Id reset = mCanvas.addButton(ends, "Reset settings");
    mDone = mCanvas.addButton(ends, "Done", "primary");
    shareRow(mCanvas, reset);
    shareRow(mCanvas, mDone);
    mSettings.connectReset(reset);
    mCanvas.setSounds(&mSession.sounds);
    mCanvas.setSound(mDone, "back");
    showPage(0);
    CORE_ASSERT(mDone != ui::ROOT);
    CORE_ASSERT(!isOpen());
}

ui::Id SettingsMenu::addPage(std::size_t index, ui::Id tabs, ui::Id pages, const char* pLabel)
{
    CORE_ASSERT(index < NUM_PAGES);
    mTabs[index] = mCanvas.addButton(tabs, pLabel);
    shareRow(mCanvas, mTabs[index]);
    mPages[index] = mCanvas.addList(pages, PAGE_HEIGHT);
    mCanvas.setAnchor(mPages[index], ui::Anchor::FILL);
    CORE_ASSERT(mPages[index] != ui::ROOT);
    return mPages[index];
}

// Any that can't be changed where the game is running add nothing
void SettingsMenu::addDisplay(ui::Id page)
{
    CORE_ASSERT(page != ui::ROOT);
    mSettings.add(page, engine::setting::WINDOW_MODE, "Window");
    mSettings.add(page, engine::setting::MONITOR, "Monitor");
    mSettings.add(page, engine::setting::FRAME_RATE, "Frame rate");
    mSettings.add(page, engine::setting::QUALITY, "Quality");
    mSettings.add(page, engine::setting::RESOLUTION, "Resolution");
    mSettings.add(page, engine::setting::UPSCALER, "Upscaling");
    mSettings.add(page, engine::setting::FIELD_OF_VIEW, "Field of view");
    mSettings.add(page, MENU_MOTION, "Menu animations");
}

void SettingsMenu::addSound(ui::Id page)
{
    CORE_ASSERT(page != ui::ROOT);
    mSettings.add(page, engine::setting::VOLUME, "Volume");
    mSettings.add(page, engine::setting::MUSIC, "Music");
    mSettings.add(page, engine::setting::EFFECTS, "Effects");
    mSettings.add(page, engine::setting::VOICES, "Voices");
    mSettings.add(page, engine::setting::SURROUNDINGS, "Surroundings");
    mSettings.add(page, engine::setting::MENU_SOUNDS, "Menus");
}

void SettingsMenu::addControls(ui::Id page)
{
    CORE_ASSERT(page != ui::ROOT);
    mControls.add(page, "drop", "Drop a box");
    mControls.add(page, "reset", "Start again");
    mControls.add(page, "pause", "Pause");
    mSettings.add(page, engine::setting::RUMBLE, "Rumble");
    const ui::Id reset = mCanvas.addButton(page, "Reset controls");
    mControls.connectReset(reset);
    CORE_ASSERT(reset != ui::ROOT);
}

void SettingsMenu::showPage(std::size_t index)
{
    CORE_ASSERT(index < NUM_PAGES);
    for (std::size_t i = 0; i < NUM_PAGES; i++)
    {
        mCanvas.setVisible(mPages[i], i == index);
        mCanvas.setOn(mTabs[i], i == index);
    }
    mCanvas.setFirst(mTabs[index]);
    CORE_ASSERT(mCanvas.isVisible(mPages[index]));
}

void SettingsMenu::open()
{
    mCanvas.show();
}

void SettingsMenu::close()
{
    mCanvas.hide();
}

void SettingsMenu::update(const engine::InputSystem& input, float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    mCanvas.update(input, dt);
    if (!isOpen())
    {
        return;
    }
    mSettings.update();
    mControls.update(input, dt);
    for (std::size_t i = 0; i < NUM_PAGES; i++)
    {
        if (mCanvas.isClicked(mTabs[i]))
        {
            showPage(i);
        }
    }
    if (mCanvas.isClicked(mDone) || mCanvas.isGoingBack())
    {
        close();
    }
    CORE_ASSERT(mDone != ui::ROOT);
}

void SettingsMenu::draw()
{
    mCanvas.draw();
}
