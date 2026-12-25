#include "Rules.h"

#include <core/Assert.h>
#include <engine/Conversions.h>
#include <engine/Gizmos.h>
#include <engine/Lighting.h>
#include <engine/PhysicsGizmos.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>
#include <objects/Body.h>
#include <objects/World.h>

#include "Coins.h"
#include "Player.h"

using engine::Vector3;

namespace
{
    constexpr float LABEL_REACH = 12.0f;
    constexpr const char* BEST = "best_coins"; // A Value in the Global scene, which is saved

    const objects::AddComponent<Rules> RULES;
}

void Rules::visit(objects::Properties& values)
{
    values("bottom", mBottom, { .help = "It starts again when the player falls below this", .unit = "m" });
}

void Rules::publish(objects::NamedValues& values)
{
    values("coins", mCoinsFound, { .help = "Found since the scene started", .full = (double)mCoinsInAll });
    values("behind_best", mIsBehind, { .help = "Whether more were found another time" });
}

void Rules::connect(objects::Events& events)
{
    events.on<CoinPlaced>([this](const CoinPlaced& placed) { mCoinsInAll += placed.worth; }, "Adds to how many there are");
    events.on<CoinTaken>([this](const CoinTaken& taken) { takeCoins(taken.worth); }, "Adds to those found");
}

void Rules::takeCoins(int count)
{
    mCoinsFound += count;
    if (mCoinsFound > getWorld().getValue(BEST).getWhole() && !getWorld().setValue(BEST, core::Data(mCoinsFound)))
    {
        engine::logWarning("PLAYGROUND: nothing is there to keep the most coins found");
    }
    CORE_ASSERT(mCoinsFound <= mCoinsInAll);
}

void Rules::startAgain()
{
    engine::SceneManager* pScenes = getWorld().getServices().pScenes;
    CORE_ASSERT(pScenes == nullptr || pScenes->getCurrent() != nullptr);
    if (pScenes != nullptr && pScenes->getCurrent() != nullptr)
    {
        pScenes->switchTo(pScenes->getCurrent()->getName()); // Which reads it from its file again
    }
}

void Rules::onUpdate(float /*dt*/)
{
    mIsBehind = getWorld().getValue(BEST).getWhole() > mCoinsFound;
    const objects::Services& services = getWorld().getServices();
    const Player* pPlayer = getWorld().findComponent<Player>();
    if (pPlayer == nullptr || services.pGizmos == nullptr || services.pInput == nullptr)
    {
        return;
    }
    CORE_ASSERT(mCoinsFound <= mCoinsInAll);
    CORE_ASSERT(mCoinsFound >= 0);
    if (pPlayer->hasAskedToStartAgain() || pPlayer->getFeet().y < mBottom)
    {
        startAgain();
    }
    if (pPlayer->hasAskedForGizmos())
    {
        services.pGizmos->setShown(!services.pGizmos->isShown());
    }
    showGizmos(*pPlayer);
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
