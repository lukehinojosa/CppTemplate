#include "Hud.h"

#include <algorithm>

#include <core/Assert.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>
#include <engine/Tools.h>
#include <objects/World.h>

#include "Player.h"

namespace
{
    const objects::AddComponent<Hud> HUD;
}

void Hud::onStart()
{
    if (!engine::isWindowOpen())
    {
        return;
    }
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    const ui::Id tag = mCanvas.addBox(ui::ROOT, ui::Flow::COLUMN, "panel");
    mCanvas.setAnchor(tag, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    const ui::Id row = mCanvas.addRow(tag);
    mCanvas.addText(row, "Coins");
    mCanvas.addSpace(row, 40.0f, 1.0f);
    mCoinText = mCanvas.addText(row, "0", "heading");
    mCoinBar = mCanvas.addBar(tag, 0.0f);
    mBestText = mCanvas.addText(tag, "", "hint");
    mCanvas.setVisible(mBestText, false);
    mHelp = mCanvas.addBox(ui::ROOT, ui::Flow::COLUMN, "panel");
    mCanvas.addText(mHelp, "Click to look around, WASD to walk, Space to jump, Shift to run, C to crouch, E to wave, F to throw, V for the view, G for gizmos",
                    "hint");
    mCanvas.setAnchor(mHelp, ui::Anchor::BOTTOM_LEFT, { 20.0f, 20.0f });
    mCanvas.setUsesKeys(false);
    CORE_ASSERT(mCoinText != ui::ROOT);
    CORE_ASSERT(mCoinBar != ui::ROOT);
}

void Hud::showCoins(int found, int inAll)
{
    CORE_ASSERT(found >= 0 && found <= inAll);
    mBest = std::max(mBest, found);
    if (mCoinText == ui::ROOT) // Without a window
    {
        return;
    }
    mCanvas.setText(mCoinText, engine::format("%d / %d", found, inAll).c_str());
    mCanvas.setValue(mCoinBar, inAll > 0 ? (float)found / (float)inAll : 0.0f);
    mCanvas.setText(mBestText, engine::format("Best so far: %d", mBest).c_str());
    mCanvas.setVisible(mBestText, mBest > found); // Once it has started again
    CORE_ASSERT(mBest >= found);
}

void Hud::onUpdate(float dt)
{
    const objects::Services& services = getWorld().getServices();
    const objects::World* pLevel = getWorld().getLevel();
    const Player* pPlayer = pLevel != nullptr ? pLevel->findComponent<Player>() : nullptr;
    if (services.pInput == nullptr || mHelp == ui::ROOT)
    {
        return;
    }
    const bool isInHeadset = services.pHeadset != nullptr && services.pHeadset->isShown();
    mCanvas.setVisible(mHelp, pPlayer != nullptr && !engine::isMouseLocked() && !pPlayer->isUsingTouch() && !isInHeadset);
    mCanvas.update(*services.pInput, dt);
    CORE_ASSERT(mCoinBar != ui::ROOT);
}

void Hud::onDraw2D()
{
    CORE_ASSERT(mBest >= 0);
    mCanvas.draw();
}
