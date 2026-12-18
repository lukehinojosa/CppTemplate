#include "MenuScenes.h"

#include <string>

#include <core/Platform.h>
#include <engine/Game.h>
#include <engine/Headset.h>
#include <engine/SceneManager.h>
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

    mColumn = mMenu.addBox(ui::ROOT, ui::Flow::COLUMN);
    mMenu.setAnchor(mColumn, ui::Anchor::MIDDLE);
    mMenu.addText(mColumn, getConfig().title, "title");
    mMenu.addText(mColumn, engine::touch().isPrimary() ? "Tap Play to start" : "Press Enter to play", "hint");
    mMenu.addSpace(mColumn, 4.0f);

    const ui::Id panel = mMenu.addPanel(mColumn);
    mMenu.setSize(panel, { MENU_WIDTH, 0.0f });
    mTower = mMenu.addSlider(panel, "Tower height", { .low = 1.0f, .high = 10.0f, .step = 1.0f }, 4.0f);
    mPlay = mMenu.addButton(panel, "Play", "primary");
    mOpenSettings = mMenu.addButton(panel, "Settings");
    mQuit = mMenu.addButton(panel, "Quit");
    mMenu.setVisible(mQuit, !core::IS_WEB);
    mTally = mMenu.addText(mColumn, "", "hint");
    mMenu.setFirst(mPlay);
    mMenu.setSound(mPlay, "start");
    mMenu.setSounds(&mSession.sounds);
    mSettings.load();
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
    mSettings.update(getInput(), (float)frameDt);
    mMenu.setVisible(mColumn, !mSettings.isOpen());
    mMenu.setWaiting(mSettings.isOpen());
    mMenu.update(getInput(), (float)frameDt);
    useMenu();
}

void TitleScene::useMenu()
{
    if (mMenu.isClicked(mPlay))
    {
        play();
    }
    else if (mMenu.isClicked(mOpenSettings))
    {
        mSettings.open();
    }
    else if (mMenu.isClicked(mQuit))
    {
        requestQuit();
    }
}

void TitleScene::onDraw2D()
{
    mMenu.draw();
    mSettings.draw();
}

void PauseScene::onLoad()
{
    mDim = mMenu.addBox(ui::ROOT, ui::Flow::STACK, "dim");
    mMenu.setAnchor(mDim, ui::Anchor::FILL);
    mPanel = mMenu.addPanel();
    mMenu.setAnchor(mPanel, ui::Anchor::MIDDLE);
    mMenu.setSize(mPanel, { MENU_WIDTH, 0.0f });
    mMenu.addText(mPanel, "Paused", "heading");
    mMenu.addSpace(mPanel, 4.0f);
    mResume = mMenu.addButton(mPanel, "Resume", "primary");
    mOpenSettings = mMenu.addButton(mPanel, "Settings");
    mRestart = mMenu.addButton(mPanel, "Restart");
    mTitle = mMenu.addButton(mPanel, "Title screen");
    mQuit = mMenu.addButton(mPanel, "Quit");
    mMenu.setVisible(mQuit, !core::IS_WEB);
    mMenu.setFirst(mResume);
    mMenu.setSound(mResume, "none"); // Resuming makes its own
    mMenu.setSounds(&mSession.sounds);
    mSettings.load();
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
    const bool wasOpen = mSettings.isOpen(); // What closes it isn't for this as well
    mSettings.update(getInput(), (float)frameDt);
    mMenu.setVisible(mPanel, !mSettings.isOpen());
    mMenu.setWaiting(mSettings.isOpen());
    mMenu.update(getInput(), (float)frameDt);
    if (!wasOpen)
    {
        useMenu();
    }
    CORE_ASSERT(mMenu.isShown());
}

void PauseScene::useMenu()
{
    if (mSession.bindings.isPressed(getInput(), "pause") || mMenu.isGoingBack() || mMenu.isClicked(mResume))
    {
        resume();
    }
    else if (mMenu.isClicked(mOpenSettings))
    {
        mSettings.open();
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
    CORE_ASSERT(mPanel != ui::ROOT);
}

void PauseScene::resume()
{
    mSession.sounds.play("back");
    pop();
}

void PauseScene::onDraw2D()
{
    mMenu.draw();
    mSettings.draw();
}
