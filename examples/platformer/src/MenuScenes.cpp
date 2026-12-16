#include "MenuScenes.h"

#include <algorithm>
#include <cmath>

#include <core/Platform.h>
#include <engine/Draw2D.h>
#include <engine/Loader.h>
#include <engine/SceneManager.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <engine/Transform.h>

#include "PlayScene.h"
#include "Sounds.h"
#include "core/Assert.h"

namespace
{
    const engine::SceneTransition FADE = engine::SceneTransition::fade(0.5f, { 24, 20, 37, 255 });
    constexpr float MENU_WIDTH = 340.0f;
    constexpr float SLOTS_WIDTH = 620.0f;
    constexpr float PAN_SPEED = 14.0f; // Pixels a second

    ui::Id addDim(ui::Canvas& menu)
    {
        const ui::Id dim = menu.addBox(ui::ROOT, ui::Flow::STACK, "dim");
        menu.setAnchor(dim, ui::Anchor::FILL);
        const ui::Id panel = menu.addPanel();
        menu.setAnchor(panel, ui::Anchor::MIDDLE);
        menu.setSize(panel, { MENU_WIDTH, 0.0f });
        CORE_ASSERT(panel != dim);
        return panel;
    }
}

TitleScene::TitleScene(Session& session) : mSession(session), mScreen(SCREEN_WIDTH, SCREEN_HEIGHT), mMenu(session.theme)
{
}

void TitleScene::onPrepare(engine::Loader& loader)
{
    loader.load(mMap, "assets/platformer/meadow.tmj");
    prepareSounds(getAudio(), loader);
}

void TitleScene::onLoad()
{
    mScreen.load();
    mView.size = { (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT };
    mView.bounds = mMap.getArea();
    mMenu.setSounds(&mSession.sounds);
    addMain();
    addSlots();
}

void TitleScene::onUnload()
{
    mScreen.unload();
}

void TitleScene::addMain()
{
    mMain = mMenu.addBox(ui::ROOT, ui::Flow::COLUMN);
    mMenu.setAnchor(mMain, ui::Anchor::MIDDLE);
    mMenu.addText(mMain, "@menu.name", "title");
    mMenu.addSpace(mMain, 6.0f);
    const ui::Id panel = mMenu.addPanel(mMain);
    mMenu.setSize(panel, { MENU_WIDTH, 0.0f });
    mContinue = mMenu.addButton(panel, "@menu.continue", "primary");
    mPlay = mMenu.addButton(panel, "@menu.play");
    mLanguage = mMenu.addPicker(panel, "@menu.language", mSession.words.getNames(), mSession.words.getChoice());
    mQuit = mMenu.addButton(panel, "@menu.quit");
    mMenu.setVisible(mQuit, !core::IS_WEB);
    CORE_ASSERT(mContinue != ui::ROOT);
    CORE_ASSERT(mLanguage != mQuit);
}

void TitleScene::addSlots()
{
    mSlotPanel = mMenu.addPanel();
    mMenu.setAnchor(mSlotPanel, ui::Anchor::MIDDLE);
    mMenu.setSize(mSlotPanel, { SLOTS_WIDTH, 0.0f });
    mMenu.addText(mSlotPanel, "@menu.slots", "heading");
    for (SlotButtons& slot : mSlots)
    {
        const ui::Id row = mMenu.addRow(mSlotPanel);
        slot.play = mMenu.addButton(row, "", "slot");
        mMenu.setShare(slot.play, 1.0f);
        slot.erase = mMenu.addButton(row, "@menu.erase");
    }
    mBack = mMenu.addButton(mSlotPanel, "@menu.back");
    mMenu.setVisible(mSlotPanel, false);
    CORE_ASSERT(mSlotPanel != ui::ROOT);
    CORE_ASSERT(mBack != ui::ROOT);
}

void TitleScene::onEnter()
{
    mSession.sounds.playMusic("tune");
    const int latest = mSession.saves.findLatest(SLOTS);
    mMenu.setVisible(mContinue, latest >= 0);
    openSlots(false);
    mMenu.show();
    if (latest < 0)
    {
        getScenes().prepare(LEVELS.front()); // While they read the menu
    }
    CORE_ASSERT(latest < SLOTS);
}

void TitleScene::openSlots(bool isOpen)
{
    mIsChoosingSlot = isOpen;
    if (isOpen)
    {
        showSlots();
    }
    mMenu.setVisible(mMain, !isOpen);
    mMenu.setVisible(mSlotPanel, isOpen);
    mMenu.setFirst(isOpen ? mSlots.front().play : mMenu.isVisible(mContinue) ? mContinue : mPlay);
    CORE_ASSERT(mMain != mSlotPanel);
}

std::string TitleScene::describe(int slot) const
{
    const engine::SaveInfo info = mSession.saves.getInfo(slot);
    const engine::Translations& words = mSession.words;
    const std::string number = std::to_string(slot + 1);
    CORE_ASSERT(slot >= 0 && slot < SLOTS);
    CORE_ASSERT(info.secondsPlayed >= 0.0);
    if (info.state == engine::SaveState::EMPTY)
    {
        return words.fill("menu.empty", { { "slot", number } });
    }
    Progress progress;
    if (!info.isUsable() || !mSession.saves.load(slot, progress))
    {
        return words.fill(info.state == engine::SaveState::NEWER ? "menu.newer" : "menu.broken", { { "slot", number } });
    }
    return words.fill("menu.slot", { { "slot", number },
                                     { "level", mSession.theme.translate(info.title) },
                                     { "gems", words.count("menu.gems", progress.countGems()) },
                                     { "time", engine::writeDuration(info.secondsPlayed) } });
}

void TitleScene::showSlots()
{
    for (int i = 0; i < SLOTS; i++)
    {
        SlotButtons& slot = mSlots[(std::size_t)i];
        const engine::SaveState state = mSession.saves.getInfo(i).state;
        slot.isSure = false;
        mMenu.setText(slot.play, describe(i).c_str());
        mMenu.setEnabled(slot.play, state != engine::SaveState::NEWER && state != engine::SaveState::BROKEN);
        mMenu.setText(slot.erase, "@menu.erase");
        mMenu.setEnabled(slot.erase, state != engine::SaveState::EMPTY);
    }
    CORE_ASSERT(mSlots.front().play != ui::ROOT);
}

void TitleScene::play(int slot)
{
    CORE_ASSERT(slot >= 0 && slot < SLOTS);
    mSession.slot = slot;
    mSession.progress = Progress();
    mSession.seconds = mSession.saves.load(slot, mSession.progress) ? mSession.saves.getInfo(slot).secondsPlayed : 0.0;
    mSession.progress.repair();
    switchTo(LEVELS[(std::size_t)mSession.progress.level], FADE);
    CORE_ASSERT(mSession.seconds >= 0.0);
}

void TitleScene::chooseLanguage(int choice)
{
    mSession.words.choose(choice);
    if (!engine::saveText("language.txt", mSession.words.getLanguage()))
    {
        engine::logWarning("Couldn't save the language, so it goes back next time");
    }
    CORE_ASSERT(mSession.words.getChoice() == choice);
}

void TitleScene::updateMain()
{
    CORE_ASSERT(mPlay != ui::ROOT);
    if (mMenu.isClicked(mContinue))
    {
        play(std::max(mSession.saves.findLatest(SLOTS), 0));
    }
    else if (mMenu.isClicked(mPlay))
    {
        openSlots(true);
    }
    else if (mMenu.isChanged(mLanguage))
    {
        chooseLanguage(mMenu.getChoice(mLanguage));
    }
    else if (mMenu.isClicked(mQuit))
    {
        requestQuit();
    }
    CORE_ASSERT(mMenu.isShown());
}

void TitleScene::updateSlots()
{
    if (mMenu.isClicked(mBack) || mMenu.isGoingBack())
    {
        openSlots(false);
        mMenu.setVisible(mContinue, mSession.saves.findLatest(SLOTS) >= 0);
        return;
    }
    for (int i = 0; i < SLOTS; i++)
    {
        SlotButtons& slot = mSlots[(std::size_t)i];
        if (mMenu.isClicked(slot.play))
        {
            play(i);
        }
        else if (mMenu.isClicked(slot.erase) && !slot.isSure)
        {
            slot.isSure = true;
            mMenu.setText(slot.erase, "@menu.sure");
        }
        else if (mMenu.isClicked(slot.erase))
        {
            mSession.saves.remove(i);
            showSlots();
        }
    }
    CORE_ASSERT(mIsChoosingSlot);
}

void TitleScene::onUpdate(double frameDt, double)
{
    CORE_ASSERT(frameDt >= 0.0);
    mMap.update(frameDt);
    mAcross = std::fmod(mAcross + PAN_SPEED * (float)frameDt, mMap.getArea().width * 2.0f);
    // There and back again
    const float place = mAcross < mMap.getArea().width ? mAcross : mMap.getArea().width * 2.0f - mAcross;
    mView.update({ place, mMap.getArea().height - 90.0f }, (float)frameDt);
    mMenu.update(getInput(), (float)frameDt);
    if (mIsChoosingSlot)
    {
        updateSlots();
    }
    else
    {
        updateMain();
    }
    CORE_ASSERT(place >= 0.0f);
}

void TitleScene::onRenderOffscreen()
{
    mScreen.begin();
    engine::clearTo(mMap.getBackground());
    engine::beginCamera2D(mView.getView());
    mMap.draw(mView.getSeen());
    engine::endCamera2D();
    mScreen.end();
}

void TitleScene::onDraw2D()
{
    mScreen.present();
    mMenu.draw();
}

void PauseScene::onLoad()
{
    const ui::Id panel = addDim(mMenu);
    mMenu.addText(panel, "@menu.paused", "heading");
    mResume = mMenu.addButton(panel, "@menu.resume", "primary");
    mRestart = mMenu.addButton(panel, "@menu.restart");
    mTitle = mMenu.addButton(panel, "@menu.title");
    mMenu.setFirst(mResume);
    mMenu.setSounds(&mSession.sounds);
    CORE_ASSERT(mResume != ui::ROOT);
    CORE_ASSERT(mTitle != ui::ROOT);
}

void PauseScene::onEnter()
{
    mMenu.show();
}

void PauseScene::onUpdate(double frameDt, double)
{
    CORE_ASSERT(frameDt >= 0.0);
    mMenu.update(getInput(), (float)frameDt);
    if (mMenu.isClicked(mResume) || mMenu.isGoingBack() || mSession.bindings.isPressed(getInput(), "pause"))
    {
        pop();
    }
    else if (mMenu.isClicked(mRestart))
    {
        mSession.progress.getCurrent() = LevelProgress();
        switchTo(LEVELS[(std::size_t)mSession.progress.level], FADE);
    }
    else if (mMenu.isClicked(mTitle))
    {
        mSession.save();
        switchTo("title", FADE);
    }
    CORE_ASSERT(mMenu.isShown());
}

void PauseScene::onDraw2D()
{
    mMenu.draw();
}

void DoneScene::onLoad()
{
    const ui::Id panel = addDim(mMenu);
    mHeading = mMenu.addText(panel, "@menu.done", "heading");
    const ui::Id row = mMenu.addRow(panel);
    mMenu.addText(row, "@hud.gems");
    mMenu.addSpace(row, 0.0f, 1.0f);
    mGems = mMenu.addText(row, "", "heading");
    mNext = mMenu.addButton(panel, "@menu.next", "primary");
    mTitle = mMenu.addButton(panel, "@menu.title");
    mMenu.setSounds(&mSession.sounds);
    CORE_ASSERT(mHeading != ui::ROOT);
    CORE_ASSERT(mNext != mTitle);
}

void DoneScene::onEnter()
{
    const Report report = getParameter(Report{});
    CORE_ASSERT(!report.gems.empty());
    mMenu.setText(mHeading, report.isLast ? "@menu.all_done" : "@menu.done");
    mMenu.setText(mGems, report.gems.c_str());
    mMenu.setVisible(mNext, !report.isLast);
    mMenu.setFirst(report.isLast ? mTitle : mNext);
    mMenu.show();
    CORE_ASSERT(mNext != ui::ROOT);
}

void DoneScene::onUpdate(double frameDt, double)
{
    CORE_ASSERT(frameDt >= 0.0);
    mMenu.update(getInput(), (float)frameDt);
    if (mMenu.isClicked(mNext))
    {
        switchTo(LEVELS[(std::size_t)mSession.progress.level], FADE);
    }
    else if (mMenu.isClicked(mTitle) || mMenu.isGoingBack())
    {
        switchTo("title", FADE);
    }
    CORE_ASSERT(mMenu.isShown());
}

void DoneScene::onDraw2D()
{
    mMenu.draw();
}
