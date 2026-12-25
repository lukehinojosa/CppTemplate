#include "Hud.h"

#include <optional>
#include <string>

#include <core/Assert.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>
#include <engine/Tools.h>
#include <objects/NamedValues.h>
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
    mCoins = mCanvas.addBox(ui::ROOT, ui::Flow::COLUMN, "panel");
    mCanvas.setAnchor(mCoins, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    const ui::Id row = mCanvas.addRow(mCoins);
    mCanvas.addText(row, "Coins");
    mCanvas.addSpace(row, 40.0f, 1.0f);
    mCoinText = mCanvas.addText(row, "0", "heading");
    mCoinBar = mCanvas.addBar(mCoins, 0.0f);
    mBestText = mCanvas.addText(mCoins, "", "hint");
    mHelp = mCanvas.addBox(ui::ROOT, ui::Flow::COLUMN, "panel");
    mCanvas.addText(mHelp, "Click to look around, WASD to walk, Space to jump, Shift to run, C to crouch, E to wave, F to throw, V for the view, G for gizmos",
                    "hint");
    mCanvas.setAnchor(mHelp, ui::Anchor::BOTTOM_LEFT, { 20.0f, 20.0f });
    mCanvas.setUsesKeys(false);
    CORE_ASSERT(mCoinText != ui::ROOT);
    CORE_ASSERT(mCoinBar != ui::ROOT);
}

// Hidden where there are none to find
void Hud::showCoins()
{
    const objects::World& world = getWorld();
    const std::optional<objects::NamedValue> coins = world.findValue("coins");
    const std::optional<std::string> best = world.fillText("Best so far: {best_coins}");
    CORE_ASSERT(mCoins != ui::ROOT);
    mCanvas.setVisible(mCoins, coins.has_value());
    if (coins.has_value())
    {
        const bool isBeaten = world.getValue("best_coins").getNumber() > coins->property.read().getNumber();
        mCanvas.setText(mCoinText, world.fillText("{coins} / {coins.full}").value_or("").c_str());
        mCanvas.setValue(mCoinBar, coins->getShare());
        mCanvas.setText(mBestText, best.value_or("").c_str());
        mCanvas.setVisible(mBestText, best.has_value() && isBeaten);
    }
    CORE_ASSERT(mCoinBar != ui::ROOT);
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
    showCoins();
    mCanvas.update(*services.pInput, dt);
    CORE_ASSERT(mCoinBar != ui::ROOT);
}

void Hud::onDraw2D()
{
    mCanvas.draw();
}
