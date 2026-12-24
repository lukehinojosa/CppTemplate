#include "Rules.h"

#include <core/Assert.h>
#include <engine/Conversions.h>
#include <engine/Gizmos.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>
#include <engine/Lighting.h>
#include <engine/PhysicsGizmos.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>
#include <objects/Body.h>
#include <objects/World.h>

#include "Player.h"

using engine::Vector3;

namespace
{
    constexpr float LABEL_REACH = 12.0f;

    const objects::AddComponent<Rules> RULES;
}

void Rules::visit(objects::Properties& values)
{
    values("bottom", mBottom, { .help = "It starts again when the player falls below this", .unit = "m" });
}

void Rules::onStart()
{
    if (!engine::isWindowOpen())
    {
        return;
    }
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    const ui::Id tag = mHud.addBox(ui::ROOT, ui::Flow::COLUMN, "panel");
    mHud.setAnchor(tag, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    const ui::Id row = mHud.addRow(tag);
    mHud.addText(row, "Coins");
    mHud.addSpace(row, 40.0f, 1.0f);
    mCoinText = mHud.addText(row, "0", "heading");
    mCoinBar = mHud.addBar(tag, 0.0f);
    mHelp = mHud.addBox(ui::ROOT, ui::Flow::COLUMN, "panel");
    mHud.addText(mHelp, "Click to look around, WASD to walk, Space to jump, Shift to run, C to crouch, E to wave, F to throw, V for the view, G for gizmos",
                 "hint");
    mHud.setAnchor(mHelp, ui::Anchor::BOTTOM_LEFT, { 20.0f, 20.0f });
    mHud.setUsesKeys(false);
    CORE_ASSERT(mCoinText != ui::ROOT);
    CORE_ASSERT(mCoinBar != ui::ROOT);
}

void Rules::startAgain()
{
    engine::SceneManager* pScenes = getWorld().getServices().pScenes;
    if (pScenes != nullptr && pScenes->getCurrent() != nullptr)
    {
        pScenes->switchTo(pScenes->getCurrent()->getName()); // Which reads it from its file again
    }
}

void Rules::onUpdate(float dt)
{
    const objects::Services& services = getWorld().getServices();
    const Player* pPlayer = getWorld().findComponent<Player>();
    if (pPlayer == nullptr || services.pGizmos == nullptr || services.pInput == nullptr)
    {
        return;
    }
    CORE_ASSERT(mCoinsFound <= mCoinsInAll);
    if (pPlayer->hasAskedToStartAgain() || pPlayer->getFeet().y < mBottom)
    {
        startAgain();
    }
    if (pPlayer->hasAskedForGizmos())
    {
        services.pGizmos->setShown(!services.pGizmos->isShown());
    }
    updateHud(*pPlayer, dt);
    showGizmos(*pPlayer);
}

void Rules::updateHud(const Player& player, float dt)
{
    const bool isInHeadset = getWorld().getServices().pHeadset != nullptr && getWorld().getServices().pHeadset->isShown();
    CORE_ASSERT(mCoinsFound >= 0);
    mHud.setText(mCoinText, engine::format("%d / %d", mCoinsFound, mCoinsInAll).c_str());
    mHud.setValue(mCoinBar, mCoinsInAll > 0 ? (float)mCoinsFound / (float)mCoinsInAll : 0.0f);
    mHud.setVisible(mHelp, !engine::isMouseLocked() && !player.isUsingTouch() && !isInHeadset);
    mHud.update(*getWorld().getServices().pInput, dt);
}

void Rules::showGizmos(const Player& player) const
{
    engine::Gizmos& gizmos = *getWorld().getServices().pGizmos;
    if (!gizmos.isShown())
    {
        return;
    }
    engine::PhysicsGizmoSettings settings;
    settings.around = player.getFeet();
    showPhysics(gizmos, getWorld().getPhysics(), settings);
    for (const objects::GameObject* pObject : getWorld().list())
    {
        const Vector3 place = pObject->getWorldPosition();
        if (pObject->isInUse() && pObject->get<objects::Body>() != nullptr && distance(place, player.getFeet()) < LABEL_REACH)
        {
            gizmos.label(place + Vector3{ 0.0f, 0.6f, 0.0f }, pObject->getName().c_str(), engine::WHITE, { .isOnTop = true });
            gizmos.axes(pObject->getPlace(), 0.5f);
        }
    }
    // What's ahead, and which way the surface there faces
    const Vector3 from = player.getMiddle() + Vector3{ 0.0f, 0.6f, 0.0f };
    const cyclone::WorldHit hit = getWorld().getPhysics().castRay(engine::toCyclone(from), engine::toCyclone(player.getForward()), 30, player.getOthers());
    CORE_ASSERT(hit.distance >= 0);
    if (hit.isHit())
    {
        const Vector3 place = engine::toEngine(hit.point);
        gizmos.line(from, place, engine::MAGENTA);
        gizmos.arrow(place, place + engine::toEngine(hit.normal) * 0.6f, engine::MAGENTA, { .isOnTop = true });
    }
    CORE_ASSERT(gizmos.countLines() <= engine::Gizmos::MOST_LINES);
}

void Rules::onLightAround(engine::Lighting& lighting, engine::Vector3 eye)
{
    engine::Gizmos* pGizmos = getWorld().getServices().pGizmos;
    if (pGizmos != nullptr && pGizmos->isShown())
    {
        CORE_ASSERT(!lighting.isCasting());
        pGizmos->lights(lighting, eye);
    }
}

void Rules::onDraw2D()
{
    mHud.draw();
}
