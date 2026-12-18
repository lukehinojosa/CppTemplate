#include "MenusGame.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Draw2D.h>
#include <engine/Tools.h>

#include "shaders/energy.frag.h"

namespace
{
    constexpr float COLUMN_WIDTH = 380.0f;
    constexpr float NOTICE_SECONDS = 1.6f;
    constexpr std::array<const char*, 4> EFFECT_NAMES = { "Bump", "Shake", "Hop", "Flash" };
    constexpr std::array<ui::Effect, 4> EFFECTS = { ui::Effect::BUMP, ui::Effect::SHAKE, ui::Effect::HOP, ui::Effect::FLASH };
}

void MenusGame::onInit()
{
    mTheme.loadFiles();
    mPlate = engine::Texture("assets/plate.png");
    mPlate.setSmoothing(engine::Smoothing::SMOOTH);
    mPlate.setRepeating(false);
    mCoin = engine::Texture("assets/coin.png");
    mCoin.setSmoothing(engine::Smoothing::SMOOTH);
    mEnergy = engine::Shader(ui::Painter::getVertexShader(), shaders::ENERGY_FRAG);
    useLook(0);

    mRow = mMenu.addRow(ui::ROOT);
    mMenu.setAnchor(mRow, ui::Anchor::MIDDLE);
    mMenu.setGap(mRow, 20.0f);
    addControls(mMenu.addPanel(mRow));
    addPictures(mMenu.addPanel(mRow));
    addMotion(mMenu.addPanel(mRow));
    mMenu.setFirst(mLook);

    const ui::Id notice = mNotice.addBox(ui::ROOT, ui::Flow::ROW, "tag");
    mNotice.setAnchor(notice, ui::Anchor::BOTTOM, { 0.0f, 24.0f });
    mNoticeText = mNotice.addText(notice, "");
    mNotice.hide();

    mBindings.bind("jump", { engine::Key::SPACE, engine::Key::W }, { engine::PadButton::FACE_DOWN });
    mBindings.bind("run", { engine::Key::LEFT_SHIFT }, { engine::PadButton::FACE_LEFT });
    mBindings.remember(getSettings());
    getSettings().addText("player_name", "", 16);
    getSettings().addSwitch("subtitles", true);
    mPage.load();
    CORE_ASSERT(mPlate.isLoaded());
    CORE_ASSERT(mEnergy.isLoaded());
}

void MenusGame::addControls(ui::Id parent)
{
    mMenu.setSize(parent, { COLUMN_WIDTH, 0.0f });
    mMenu.addText(parent, "Controls", "heading");
    mLook = mMenu.addPicker(parent, "Look", { "Glass", "Flat", "Arcade", "Paper" }, 0);
    mMotion = mMenu.addSwitch(parent, "Animations", true);
    // More than fits, so it scrolls with a wheel, a finger, or whatever moves the focus
    const ui::Id list = mMenu.addList(parent, 250.0f);
    mMenu.addSlider(list, "Music", { .low = 0.0f, .high = 100.0f, .step = 5.0f, .unit = "%" }, 70.0f);
    mMenu.addSlider(list, "Aim speed", { .low = 0.1f, .high = 3.0f, .step = 0.1f, .decimals = 1 }, 1.2f);
    mMenu.addSwitch(list, "Subtitles", true);
    mMenu.addSwitch(list, "Invert camera", false);
    mMenu.addPicker(list, "Language", { "English", "Deutsch", "Français", "Español" }, 0);
    mUseless = mMenu.addButton(list, "Not available");
    mMenu.setEnabled(mUseless, false);
    mMenu.addTextBox(list, "Name", "", 16, "Type one");
    mMenu.setSecret(mMenu.addTextBox(list, "Secret", "", 16), true);
    mOpenPage = mMenu.addButton(parent, "A page of settings", "primary");
    CORE_ASSERT(mLook != ui::ROOT);
    CORE_ASSERT(mMotion != ui::ROOT);
}

void MenusGame::addPictures(ui::Id parent)
{
    mMenu.setSize(parent, { COLUMN_WIDTH, 0.0f });
    mMenu.addText(parent, "Pictures", "heading");
    mRound = mMenu.addSlider(parent, "Roundness", { .low = 0.0f, .high = 40.0f, .step = 1.0f }, 14.0f);
    // The same picture at two sizes: its rivets keep theirs, and the corners stay crisp however round they are
    for (const engine::Vector2 size : { engine::Vector2{ 330.0f, 84.0f }, engine::Vector2{ 200.0f, 56.0f } })
    {
        const ui::Id plate = mMenu.addButton(parent, size.x > 300.0f ? "One picture" : "Any size", "plate");
        mMenu.setPicture(plate, mPlate, 32.0f, 22.0f);
        mMenu.setSize(plate, size);
    }
    const ui::Id row = mMenu.addRow(parent);
    const ui::Id coin = mMenu.addImage(row, mCoin, { 56.0f, 56.0f });
    mMenu.setFrames(coin, { .columns = 8, .rows = 1, .count = 8, .perSecond = 12.0f });
    const ui::Id text = mMenu.addText(row, "Frames from one picture, and a panel filled by the game's own shader:");
    mMenu.setSize(text, { 250.0f, 0.0f });
    mEnergyBox = mMenu.addBox(parent, ui::Flow::STACK, "energy");
    mMenu.setSize(mEnergyBox, { 0.0f, 80.0f });
    mMenu.setShader(mEnergyBox, &mEnergy);
    const ui::Id label = mMenu.addText(mEnergyBox, "Shader", "light");
    mMenu.setAnchor(label, ui::Anchor::MIDDLE);
    CORE_ASSERT(mRound != ui::ROOT);
    CORE_ASSERT(mEnergyBox != ui::ROOT);
}

void MenusGame::addMotion(ui::Id parent)
{
    mMenu.setSize(parent, { COLUMN_WIDTH, 0.0f });
    mMenu.addText(parent, "Motion", "heading");
    mHealth = mMenu.addBar(parent, 0.8f);
    const ui::Id health = mMenu.addRow(parent);
    mHurt = mMenu.addButton(health, "Hurt");
    mHeal = mMenu.addButton(health, "Heal");
    mMenu.setShare(mHurt, 1.0f);
    mMenu.setShare(mHeal, 1.0f);

    // These play by themselves for as long as they're there
    const ui::Id idles = mMenu.addRow(parent);
    mMenu.addSpace(idles, 0.0f, 1.0f);
    for (const ui::Idle kind : { ui::Idle::PULSE, ui::Idle::BOB, ui::Idle::SWAY, ui::Idle::SPIN, ui::Idle::BLINK, ui::Idle::SHEEN })
    {
        const ui::Id each = mMenu.addBox(idles, ui::Flow::STACK, "chip");
        mMenu.setSize(each, { 40.0f, 40.0f });
        mMenu.setIdle(each, { kind, kind == ui::Idle::SPIN ? 4.0f : 2.0f, kind == ui::Idle::SWAY ? 4.0f : 2.0f });
    }
    mMenu.addSpace(idles, 0.0f, 1.0f);

    const ui::Id effects = mMenu.addRow(parent);
    mMenu.setGap(effects, 6.0f);
    for (std::size_t i = 0; i < mEffects.size(); i++)
    {
        mEffects[i] = mMenu.addButton(effects, EFFECT_NAMES[i], "small");
        mMenu.setShare(mEffects[i], 1.0f);
    }
    mCard = mMenu.addBox(parent, ui::Flow::STACK, "card");
    mMenu.setSize(mCard, { 220.0f, 70.0f });
    mMenu.setAnchor(mMenu.addText(mCard, "A card", "light"), ui::Anchor::MIDDLE);
    const ui::Id moves = mMenu.addRow(parent);
    mSpin = mMenu.addButton(moves, "Turn it");
    mShow = mMenu.addButton(moves, "Hide it");
    mMenu.setShare(mSpin, 1.0f);
    mMenu.setShare(mShow, 1.0f);
    CORE_ASSERT(mHealth != ui::ROOT);
    CORE_ASSERT(mCard != ui::ROOT);
}

void MenusGame::useLook(int look)
{
    CORE_ASSERT(look >= 0 && look <= 3);
    mTheme.startFrom((ui::Base)look);
    // Styles of the example's own, made from the theme's so that they suit it
    mTheme.addStyle("plate", ui::Part::PRIMARY);
    ui::Style& energy = mTheme.addStyle("energy", ui::Part::PANEL);
    for (ui::Look ui::Style::* pState : { &ui::Style::normal, &ui::Style::on, &ui::Style::hover, &ui::Style::pressed, &ui::Style::disabled })
    {
        (energy.*pState).fill = mTheme.getColor("accent");
        (energy.*pState).fillEnd = mTheme.getColor("second");
        (energy.*pState).fillAngle = 0.0f;
        (energy.*pState).shadow = engine::BLANK;
        (energy.*pState).text = engine::WHITE;
    }
    ui::Style& small = mTheme.addStyle("small", ui::Part::BUTTON);
    small.padding.x = 6.0f;
    small.text.size = 16.0f;
    mTheme.addStyle("light", ui::Part::HEADING).normal.text = engine::WHITE; // On strong colours, whatever the look
    CORE_ASSERT(small.text.size > 0.0f);
    mTheme.addStyle("card", ui::Part::PRIMARY).padding = {};
    mTheme.addStyle("chip", ui::Part::PRIMARY).padding = {};
    CORE_ASSERT(mTheme.findStyle("chip") != (int)ui::Part::PLAIN);
}

void MenusGame::onUpdate(double frameDt, double)
{
    const float dt = (float)frameDt;
    mPage.update(getInput(), dt);
    mMenu.setVisible(mRow, !mPage.isOpen());
    mMenu.setWaiting(mPage.isOpen());
    mMenu.update(getInput(), dt);
    if (mMenu.isClicked(mOpenPage))
    {
        mPage.open();
    }
    if (mMenu.isChanged(mLook))
    {
        useLook(mMenu.getChoice(mLook));
    }
    if (mMenu.isChanged(mMotion))
    {
        mTheme.setMotion(mMenu.isOn(mMotion) ? 1.0f : 0.0f);
    }
    CORE_ASSERT(mMenu.getChoice(mLook) < 4);
    // The slider sets the corners of every picture at once, through the style they share
    ui::Style& plate = mTheme.editStyle(mTheme.findStyle("plate"));
    for (ui::Look ui::Style::* pState : { &ui::Style::normal, &ui::Style::on, &ui::Style::hover, &ui::Style::pressed, &ui::Style::disabled })
    {
        (plate.*pState).corners = ui::roundAll(mMenu.getValue(mRound));
    }
    useControls();

    mNoticeTime = std::max(mNoticeTime - dt, 0.0f);
    if (mNoticeTime <= 0.0f)
    {
        mNotice.hide();
    }
    mNotice.setUsesKeys(false);
    mNotice.update(getInput(), dt);
    CORE_ASSERT(mNoticeTime <= NOTICE_SECONDS);
}

void MenusGame::useControls()
{
    const bool isHurt = mMenu.isClicked(mHurt);
    if (isHurt || mMenu.isClicked(mHeal))
    {
        mMenu.setValue(mHealth, mMenu.getValue(mHealth) + (isHurt ? -0.2f : 0.2f));
        mMenu.play(mHealth, isHurt ? ui::Effect::SHAKE : ui::Effect::BUMP);
        mNotice.setText(mNoticeText, engine::format("Health is %d%%", (int)std::lround(mMenu.getValue(mHealth) * 100.0f)).c_str());
        mNotice.show();
        mNoticeTime = NOTICE_SECONDS;
    }
    for (std::size_t i = 0; i < mEffects.size(); i++)
    {
        if (mMenu.isClicked(mEffects[i]))
        {
            mMenu.play(mCard, EFFECTS[i]);
        }
    }
    if (mMenu.isClicked(mSpin))
    {
        mIsTurned = !mIsTurned;
        mMenu.animate(mCard, ui::Property::TURN, mIsTurned ? 180.0f : 0.0f, 0.9f, ui::Ease::SPRING);
        mMenu.animate(mCard, ui::Property::SCALE, mIsTurned ? 0.8f : 1.0f, 0.4f, ui::Ease::BACK);
    }
    if (mMenu.isClicked(mShow))
    {
        const bool isHiding = mMenu.isVisible(mCard);
        mMenu.setVisible(mCard, !isHiding);
        mMenu.setText(mShow, isHiding ? "Show it" : "Hide it");
    }
    CORE_ASSERT(mMenu.getValue(mHealth) >= 0.0f);
    CORE_ASSERT(mMenu.isShown());
}

void MenusGame::onDraw2D()
{
    engine::clearTo(ui::mix(mTheme.getColor("surface"), mTheme.getColor("shade"), 0.35f));
    mMenu.draw();
    mPage.draw();
    mNotice.draw();
}
