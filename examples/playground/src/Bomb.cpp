#include "Bomb.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <core/Assert.h>
#include <engine/Conversions.h>
#include <engine/Effects.h>
#include <engine/SoundBank.h>
#include <objects/Body.h>
#include <objects/World.h>

#include "Player.h"

using engine::Vector3;

namespace
{
    const objects::AddComponent<Bomb> BOMB;
}

void Bomb::visit(objects::Properties& values)
{
    values("fuse", mFuse, { .help = "Being hit any harder sets it off", .unit = "m/s", .least = 0.5, .most = 100.0 });
    values("reach", mReach, { .help = "How far off things are thrown", .unit = "m", .least = 0.1, .most = 100.0 });
    values("push", mPush, { .help = "How fast they're thrown from right beside it", .unit = "m/s", .least = 0.0, .most = 100.0 });
}

void Bomb::onKnock(const objects::Knock& knock)
{
    if (knock.speed > mFuse)
    {
        light();
    }
}

void Bomb::onFixedUpdate(float /*dt*/)
{
    if (mIsLit)
    {
        mIsLit = false;
        explode();
        getWorld().remove(getObject());
    }
}

void Bomb::explode()
{
    const objects::Services& services = getWorld().getServices();
    engine::Box box;
    const Vector3 middle = getObject().findBox(box) ? (box.lowest + box.highest) * 0.5f : Vector3{};
    const Vector3 place = transform(middle, getObject().getPlace());
    CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
    if (services.pEffects != nullptr && services.pSounds != nullptr)
    {
        services.pEffects->play("explosion", place);
        services.pSounds->playAt("boom", place);
    }
    std::array<cyclone::Collider*, 64> found{};
    const int count = getWorld().getPhysics().findInSphere(engine::toCyclone(place), (cyclone::real)mReach, found);
    CORE_ASSERT(count >= 0 && (std::size_t)count <= found.size());
    for (int i = 0; i < count; i++)
    {
        objects::GameObject* pOther = getWorld().findOwner(*found[(std::size_t)i]);
        if (pOther != nullptr && pOther != &getObject())
        {
            pushAway(*pOther, place);
        }
    }
    if (Player* pPlayer = getWorld().findComponent<Player>())
    {
        const Vector3 away = pPlayer->getMiddle() - place;
        const float near = std::clamp(1.0f - length(away) / (mReach * 1.3f), 0.0f, 1.0f);
        if (near > 0.0f)
        {
            pPlayer->launch(normalize(away + Vector3{ 0.0f, 0.8f, 0.0f }) * (mPush * near));
        }
        pPlayer->shake(std::clamp(1.2f - length(away) / 25.0f, 0.0f, 1.0f));
    }
}

void Bomb::pushAway(objects::GameObject& other, Vector3 from) const
{
    const objects::Body* pOther = other.get<objects::Body>();
    cyclone::RigidBody* pBody = pOther != nullptr ? pOther->getRigidBody() : nullptr;
    if (Bomb* pBomb = other.get<Bomb>())
    {
        pBomb->light();
    }
    if (pBody == nullptr || !pBody->hasFiniteMass())
    {
        return;
    }
    const Vector3 away = engine::toEngine(pBody->getPosition()) - from + Vector3{ 0.0f, 0.6f, 0.0f };
    const float share = std::clamp(1.2f - length(away) / mReach, 0.1f, 1.0f);
    CORE_ASSERT(length(away) > 0.0f);
    pBody->setLinearVelocity(pBody->getLinearVelocity() + engine::toCyclone(normalize(away) * (mPush * share)));
    pBody->setAngularVelocity(pBody->getAngularVelocity() + engine::toCyclone(cross(away, { 1.0f, 0.0f, 0.5f }) * (4.0f * share)));
    pBody->setAwake();
}
