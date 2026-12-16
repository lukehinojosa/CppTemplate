#include "MenuScenes.h"

#include <string>

#include <core/Platform.h>
#include <engine/Game.h>
#include <engine/Headset.h>
#include <engine/Quality.h>
#include <engine/SceneManager.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <engine/Touch.h>

#include "core/Assert.h"
#include "shaders/backdrop.frag.h"

namespace
{
    const engine::SceneTransition kFade = engine::SceneTransition::fade(0.6f);
    constexpr float MENU_WIDTH = 360.0f;

    engine::Vector3 toNumbers(engine::Color color)
    {
        return { (float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f };
    }
}

void TitleScene::onLoad()
{
    mBackdropShader = engine::Shader(ui::Painter::getVertexShader(), shaders::BACKDROP_FRAG);
    mBackdrop = mMenu.addBox(ui::ROOT, ui::Flow::STACK, "backdrop");
    mMenu.setAnchor(mBackdrop, ui::Anchor::FILL);
    mMenu.setShader(mBackdrop, &mBackdropShader);

    const ui::Id column = mMenu.addBox(ui::ROOT, ui::Flow::COLUMN);
    mMenu.setAnchor(column, ui::Anchor::MIDDLE);
    mMenu.addText(column, getConfig().title, "title");
    mMenu.addText(column, engine::touch().isPrimary() ? "Tap Play to start" : "Press Enter to play", "hint");
    mMenu.addSpace(column, 4.0f);

    const ui::Id panel = mMenu.addPanel(column);
    mMenu.setSize(panel, { MENU_WIDTH, 0.0f });
    mTower = mMenu.addSlider(panel, "Tower height", { .low = 1.0f, .high = 10.0f, .step = 1.0f }, 4.0f);
    mQuality = mMenu.addPicker(panel, "Quality", { "Low", "Medium", "High" }, (int)getQuality().level);
    mPlay = mMenu.addButton(panel, "Play", "primary");
    mQuit = mMenu.addButton(panel, "Quit");
    mMenu.setVisible(mQuit, !core::IS_WEB);
    mTally = mMenu.addText(column, "", "hint");
    mMenu.setFirst(mPlay);
    mMenu.setSound(mPlay, "start");
    mMenu.setSounds(&mSession.sounds);
    CORE_ASSERT(mBackdropShader.isLoaded());
    CORE_ASSERT(mPlay != ui::ROOT);
}

void TitleScene::onEnter()
{
    CORE_ASSERT(mSession.gamesStarted >= 0);
    CORE_ASSERT(mSession.boxesDropped >= 0);
    mSession.sounds.playMusic("theme");
    if (mSession.gamesStarted > 0)
    {
        mMenu.setText(mTally, engine::format("Games this run: %d   Boxes dropped: %d", mSession.gamesStarted, mSession.boxesDropped).c_str());
    }
    mMenu.setVisible(mTally, mSession.gamesStarted > 0);
    mMenu.show();
}

void TitleScene::play()
{
    const int towerHeight = (int)mMenu.getValue(mTower);
    CORE_ASSERT(towerHeight >= 1 && towerHeight <= 10);
    switchTo("play", towerHeight, kFade);
}

void TitleScene::onUpdate(double frameDt, double)
{
    // In VR this is a panel in the world, where a backdrop would hide it
    mMenu.setVisible(mBackdrop, !getHeadset().isShown());
    CORE_ASSERT(mMenu.isShown());
    CORE_ASSERT(frameDt >= 0.0);
    mBackdropShader.set("glowA", toNumbers(mSession.theme.getColor("accent")));
    mBackdropShader.set("glowB", toNumbers(mSession.theme.getColor("second")));
    mMenu.update(getInput(), (float)frameDt);
    if (mMenu.isChanged(mQuality))
    {
        pickQuality(mMenu.getChoice(mQuality));
    }
    if (mMenu.isClicked(mPlay))
    {
        play();
    }
    if (mMenu.isClicked(mQuit))
    {
        requestQuit();
    }
}

void TitleScene::onDraw2D()
{
    mMenu.draw();
}

void TitleScene::pickQuality(int level)
{
    CORE_ASSERT(level >= 0 && level <= 2);
    engine::Quality quality = engine::makeQuality((engine::QualityLevel)level);
    quality.autoResolution = getQuality().autoResolution;
    quality.foveation = getQuality().foveation;
    quality.sharpening = getQuality().sharpening;
    CORE_ASSERT(quality.level == (engine::QualityLevel)level);
    setQuality(quality);
    if (!engine::saveText("quality.txt", engine::getName(quality.level)))
    {
        engine::logWarning("Couldn't save the quality, so it goes back next time");
    }
}

void PauseScene::onLoad()
{
    mDim = mMenu.addBox(ui::ROOT, ui::Flow::STACK, "dim");
    mMenu.setAnchor(mDim, ui::Anchor::FILL);
    const ui::Id panel = mMenu.addPanel();
    mMenu.setAnchor(panel, ui::Anchor::MIDDLE);
    mMenu.setSize(panel, { MENU_WIDTH, 0.0f });
    mMenu.addText(panel, "Paused", "heading");
    mMenu.addSpace(panel, 4.0f);
    mResume = mMenu.addButton(panel, "Resume", "primary");
    mRestart = mMenu.addButton(panel, "Restart");
    mTitle = mMenu.addButton(panel, "Title screen");
    mQuit = mMenu.addButton(panel, "Quit");
    mMenu.setVisible(mQuit, !core::IS_WEB);
    mMenu.setFirst(mResume);
    mMenu.setSound(mResume, "none"); // Resuming makes its own
    mMenu.setSounds(&mSession.sounds);
    CORE_ASSERT(mResume != ui::ROOT);
    CORE_ASSERT(mResume != mQuit);
}

void PauseScene::onEnter()
{
    mMenu.show();
}

void PauseScene::onUpdate(double frameDt, double)
{
    // In VR this is a panel in the world, and darkening only that looks odd
    CORE_ASSERT(frameDt >= 0.0);
    mMenu.setVisible(mDim, !getHeadset().isShown());
    mMenu.update(getInput(), (float)frameDt);
    if (mSession.bindings.isPressed(getInput(), "pause") || mMenu.isGoingBack() || mMenu.isClicked(mResume))
    {
        resume();
    }
    else if (mMenu.isClicked(mRestart))
    {
        // The same value the play scene was started with, so it restarts as it began
        const engine::Scene* pPlay = getScenes().find("play");
        if (CORE_ASSERT(pPlay != nullptr))
        {
            switchTo("play", pPlay->getParameter(), kFade);
        }
    }
    else if (mMenu.isClicked(mTitle))
    {
        switchTo("title", kFade);
    }
    else if (mMenu.isClicked(mQuit))
    {
        requestQuit();
    }
    CORE_ASSERT(mMenu.isShown());
}

void PauseScene::resume()
{
    mSession.sounds.play("back");
    pop();
}

void PauseScene::onDraw2D()
{
    mMenu.draw();
}
