#include "SettingsPage.h"

#include <core/Assert.h>

namespace
{
    constexpr float COLUMN_WIDTH = 520.0f;
    constexpr float SQUARE = 46.0f;
}

SettingsPage::SettingsPage(ui::Theme& theme, engine::Settings& settings, engine::Bindings& bindings)
    : mSettings(settings), mCanvas(theme), mLink(mCanvas, settings), mControls(mCanvas, bindings)
{
    mCanvas.hide();
}

void SettingsPage::load()
{
    const ui::Id page = mCanvas.addBox(ui::ROOT, ui::Flow::COLUMN);
    mCanvas.setAnchor(page, ui::Anchor::MIDDLE);
    mCanvas.setGap(page, 18.0f);
    const ui::Id columns = mCanvas.addRow(page);
    mCanvas.setGap(columns, 22.0f);
    const ui::Id left = mCanvas.addPanel(columns);
    const ui::Id right = mCanvas.addPanel(columns);
    mCanvas.setSize(left, { COLUMN_WIDTH, 0.0f });
    mCanvas.setSize(right, { COLUMN_WIDTH, 0.0f });
    addPicture(left);
    mCanvas.addText(left, "Sound", "heading");
    addLoudness(left, engine::setting::VOLUME, "All");
    addLoudness(left, engine::setting::MUSIC, "Music");
    addLoudness(left, engine::setting::EFFECTS, "Effects");
    addLoudness(left, engine::setting::MENU_SOUNDS, "Menus");
    addPlayer(right);
    addControls(right);

    const ui::Id ends = mCanvas.addRow(page);
    const ui::Id reset = mCanvas.addButton(ends, "Put everything back");
    mDone = mCanvas.addButton(ends, "Done", "primary");
    mCanvas.setShare(reset, 1.0f);
    mCanvas.setShare(mDone, 1.0f);
    mLink.connectReset(reset);
    mCanvas.setFirst(mDone);
    CORE_ASSERT(mDone != ui::ROOT);
    CORE_ASSERT(!isOpen());
}

// Each choice is a button of its own, however many there turn out to be
void SettingsPage::addPicture(ui::Id parent)
{
    mCanvas.addText(parent, "Picture", "heading");
    for (const char* pName : { engine::setting::WINDOW_MODE, engine::setting::QUALITY })
    {
        const engine::Settings::Setting* pSetting = mSettings.find(pName);
        if (pSetting == nullptr)
        {
            continue;
        }
        const ui::Id row = mCanvas.addRow(parent);
        for (const engine::Settings::Option& option : pSetting->options)
        {
            const ui::Id button = mCanvas.addButton(row, option.label);
            mCanvas.setSize(button, { SQUARE, 0.0f });
            mCanvas.setShare(button, 1.0f);
            mLink.connectOption(button, pName, option.name);
        }
        CORE_ASSERT(!pSetting->options.empty());
    }
    CORE_ASSERT(mSettings.has(engine::setting::QUALITY));
}

void SettingsPage::addLoudness(ui::Id parent, const char* pName, const char* pLabel)
{
    const ui::Id row = mCanvas.addRow(parent);
    mCanvas.setSize(mCanvas.addText(row, pLabel), { 80.0f, 0.0f });
    const ui::Id down = mCanvas.addButton(row, "-");
    const ui::Id bar = mCanvas.addBar(row, 1.0f);
    const ui::Id up = mCanvas.addButton(row, "+");
    const ui::Id number = mCanvas.addText(row, "");
    mCanvas.setSize(down, { SQUARE, SQUARE });
    mCanvas.setSize(up, { SQUARE, SQUARE });
    mCanvas.setSize(number, { 60.0f, 0.0f });
    mCanvas.setShare(bar, 1.0f);
    // Four things on one setting, which all stay in step
    mLink.connectStep(down, pName, -1);
    mLink.connect(bar, pName);
    mLink.connectStep(up, pName, 1);
    mLink.connect(number, pName);
    CORE_ASSERT(mSettings.has(pName));
    CORE_ASSERT(number != ui::ROOT);
}

void SettingsPage::addControls(ui::Id parent)
{
    mCanvas.addText(parent, "Controls", "heading");
    for (const char* pAction : { "jump", "run" })
    {
        const ui::Id row = mCanvas.addRow(parent);
        mCanvas.setSize(mCanvas.addText(row, pAction[0] == 'j' ? "Jump" : "Run"), { 80.0f, 0.0f });
        // Two keys and a controller button for each
        for (std::size_t place = 0; place < 3; place++)
        {
            const ui::Id button = mCanvas.addButton(row, "");
            mCanvas.setSize(button, { SQUARE, 0.0f });
            mCanvas.setShare(button, 1.0f);
            mControls.connect(button, pAction, place < 2 ? engine::ControlKind::KEY : engine::ControlKind::PAD, place % 2);
        }
        CORE_ASSERT(row != ui::ROOT);
    }
    const ui::Id reset = mCanvas.addButton(parent, "Usual controls");
    mControls.connectReset(reset);
    CORE_ASSERT(reset != ui::ROOT);
}

void SettingsPage::addPlayer(ui::Id parent)
{
    mCanvas.addText(parent, "Player", "heading");
    const ui::Id name = mCanvas.addTextBox(parent, "Name", "", 16, "Type one");
    mLink.connect(name, "player_name");
    mLink.add(parent, "subtitles", "Subtitles");
    mLink.add(parent, engine::setting::RUMBLE, "Rumble");
    CORE_ASSERT(name != ui::ROOT);
    CORE_ASSERT(mSettings.has("player_name"));
}

void SettingsPage::update(const engine::InputSystem& input, float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    mCanvas.update(input, dt);
    if (!isOpen())
    {
        return;
    }
    mLink.update();
    mControls.update(input, dt);
    if (mCanvas.isClicked(mDone) || mCanvas.isGoingBack())
    {
        mCanvas.hide();
    }
    CORE_ASSERT(mDone != ui::ROOT);
}
