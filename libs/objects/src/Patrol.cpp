#include "objects/Patrol.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "objects/Character.h"
#include "objects/Model.h"
#include "objects/Sprite.h"
#include "objects/UsualEvents.h"
#include "objects/Walker.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector3;

    namespace
    {
        constexpr float ARRIVES = 0.15f; // Metres

        cyclone::Vector3 toPhysics(Vector3 v)
        {
            return { (cyclone::real)v.x, (cyclone::real)v.y, (cyclone::real)v.z };
        }
    }

    void Patrol::visit(Properties& values)
    {
        values("travel", travel, { .help = "How far it goes from where it starts, before it comes back", .unit = "m", .isUsed = places.empty() });
        values("places", places, { .help = "Objects to go by, one after another, and back again" });
        values("speed", speed, { .help = "One with a Walker goes at that one's", .unit = "m/s", .least = 0.0, .most = 1000.0, .isUsed = !hasObject() || getObject().get<Walker>() == nullptr });
        values("wait", wait, { .help = "At each end", .unit = "s", .least = 0.0, .most = 600.0 });
        values("sees", sees, { .help = "How near the player has to be for it to go after them, or 0 for never", .unit = "m", .least = 0.0, .most = 1000.0 });
        values("staysOnEdges", staysOnEdges, { .help = "Turns back rather than walk off one" });
        CORE_ASSERT(sees >= 0.0f);
    }

    void Patrol::connect(Events& events)
    {
        events.tells<Noticed>("When it goes after someone");
        events.tells<LostSight>("When it gives up on them");
        CORE_ASSERT(wait >= 0.0f);
    }

    void Patrol::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mPlayer, mStart, mLast, mNext, mStep, mWaited, mStuck, mIsChasing, mIsWaiting);
        CORE_ASSERT(mStep == 1 || mStep == -1);
    }

    void Patrol::onStart()
    {
        mStart = getObject().getWorldPosition();
        mLast = mStart;
        getObject().get<Character>() == nullptr ? letMove(getObject()) : void();
        CORE_ASSERT(std::isfinite(mStart.x + mStart.y + mStart.z));
    }

    Vector3 Patrol::findGoal() const
    {
        CORE_ASSERT(mNext >= 0);
        if (mNext == 0)
        {
            return mStart;
        }
        if (places.empty())
        {
            return mStart + travel;
        }
        const GameObject* pPlace = places[std::min((std::size_t)mNext, places.size()) - 1].get(getWorld());
        CORE_ASSERT(pPlace != &getObject());
        return pPlace != nullptr ? pPlace->getWorldPosition() : mStart;
    }

    void Patrol::goOn()
    {
        const int last = places.empty() ? 1 : (int)places.size();
        mStep = mNext >= last ? -1 : mNext <= 0 ? 1 : mStep;
        mNext = std::clamp(mNext + mStep, 0, last);
        mIsWaiting = wait > 0.0f;
        mWaited = 0.0f;
        mStuck = 0.0f;
        CORE_ASSERT(mNext >= 0 && mNext <= last);
    }

    Vector3 Patrol::flatten(Vector3 way) const
    {
        const Character* pCharacter = getObject().get<Character>();
        CORE_ASSERT(std::isfinite(way.x + way.y + way.z));
        if (pCharacter == nullptr)
        {
            return way;
        }
        const bool isAbove = pCharacter->seenFrom == SeenFrom::ABOVE;
        return { way.x, isAbove ? way.y : 0.0f, pCharacter->seenFrom == SeenFrom::ANYWHERE ? way.z : 0.0f };
    }

    bool Patrol::canSee(const GameObject& person, float within) const
    {
        const engine::Box space = findSpace(person);
        const engine::Box own = findSpace(getObject());
        const Vector3 from = { (own.lowest.x + own.highest.x) * 0.5f, own.lowest.y + (own.highest.y - own.lowest.y) * 0.8f, (own.lowest.z + own.highest.z) * 0.5f };
        const Vector3 way = (space.lowest + space.highest) * 0.5f - from;
        const float away = length(way);
        CORE_ASSERT(within >= 0.0f);
        if (away > within || away < 0.01f)
        {
            return away <= within;
        }
        const Character* pCharacter = getObject().get<Character>();
        const cyclone::WorldHit hit = getWorld().getPhysics().castRay(toPhysics(from), toPhysics(way * (1.0f / away)), (cyclone::real)away, { .pIgnore = pCharacter != nullptr ? pCharacter->getRigidBody() : nullptr });
        const GameObject* pMet = hit.isHit() ? getWorld().findOwner(*hit.pCollider) : nullptr;
        CORE_ASSERT(hit.distance >= 0);
        return !hit.isHit() || (pMet != nullptr && (person.holds(*pMet) || getObject().holds(*pMet)));
    }

    void Patrol::lookOut(const GameObject* pPlayer)
    {
        constexpr float GIVES_UP = 1.5f; // Times as far as it takes to notice them
        const bool isSeen = sees > 0.0f && pPlayer != nullptr && canSee(*pPlayer, mIsChasing ? sees * GIVES_UP : sees);
        if (isSeen == mIsChasing)
        {
            return;
        }
        mIsChasing = isSeen;
        mIsWaiting = false;
        mStuck = 0.0f;
        CORE_ASSERT(!isSeen || pPlayer != nullptr);
        if (isSeen)
        {
            tell(Noticed{ .who = Reference<GameObject>(*pPlayer) });
        }
        else
        {
            tell(LostSight{});
        }
    }

    bool Patrol::isAtEdge(const Character& character, Vector3 way) const
    {
        constexpr float AHEAD = 0.15f;
        constexpr float DEEP = 0.6f; // Further down than it could step
        CORE_ASSERT(character.radius >= 0.0f);
        if (!staysOnEdges || character.seenFrom == SeenFrom::ABOVE || !character.isOnGround())
        {
            return false;
        }
        const Vector3 from = getObject().getWorldPosition() + way * (character.radius + AHEAD) + Vector3{ 0.0f, character.stepHeight + 0.1f, 0.0f };
        const float down = character.stepHeight * 2.0f + 0.1f + DEEP;
        CORE_ASSERT(down > 0.0f);
        return !getWorld().getPhysics().castRay(toPhysics(from), { 0, -1, 0 }, (cyclone::real)down, { .pIgnore = character.getRigidBody() }).isHit();
    }

    void Patrol::face(Vector3 way) const
    {
        Sprite* pSprite = getObject().getInside<Sprite>();
        const bool isAcross = std::abs(way.x) > 0.05f;
        CORE_ASSERT(std::isfinite(way.x));
        if (pSprite != nullptr && isAcross)
        {
            pSprite->isFlipped = way.x < 0.0f;
        }
        else if (getObject().getInside<Model>() != nullptr && length(engine::Vector2{ way.x, way.z }) > 0.05f)
        {
            getObject().setTurn(engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, std::atan2(way.x, way.z)));
        }
    }

    void Patrol::go(Vector3 way, float dt)
    {
        Walker* pWalker = getObject().get<Walker>();
        Character* pCharacter = getObject().get<Character>();
        const float fast = mIsChasing ? 2.0f : 1.0f;
        CORE_ASSERT(length(way) < 1.01f);
        if (pWalker != nullptr)
        {
            pWalker->head(way);
            pWalker->run(mIsChasing);
            return;
        }
        face(way);
        if (pCharacter != nullptr)
        {
            pCharacter->walk(way * (speed * fast));
            return;
        }
        CORE_ASSERT(dt > 0.0f);
        getObject().setWorldPosition(getObject().getWorldPosition() + way * (speed * fast * dt));
    }

    bool Patrol::isStuck(bool isGoing, float dt)
    {
        constexpr float LEAST = 0.2f; // Metres a second
        constexpr float PATIENCE = 0.4f; // Seconds
        const Vector3 place = getObject().getWorldPosition();
        const bool isStill = distance(place, mLast) < LEAST * dt;
        CORE_ASSERT(dt > 0.0f);
        mLast = place;
        mStuck = isGoing && isStill ? mStuck + dt : 0.0f;
        CORE_ASSERT(mStuck >= 0.0f);
        return mStuck > PATIENCE;
    }

    void Patrol::onFixedUpdate(float dt)
    {
        const GameObject* pPlayer = mPlayer.find(getWorld(), dt);
        const Character* pCharacter = getObject().get<Character>();
        CORE_ASSERT(dt > 0.0f);
        lookOut(pPlayer);
        const Vector3 goal = mIsChasing ? pPlayer->getWorldPosition() : findGoal();
        const Vector3 left = flatten(goal - getObject().getWorldPosition());
        const float away = length(left);
        Vector3 way = away > ARRIVES ? left * (1.0f / away) : Vector3{};
        const bool isAtEnd = away <= ARRIVES;
        const bool isBlocked = !isAtEnd && pCharacter != nullptr && isAtEdge(*pCharacter, way);
        mWaited += dt;
        mIsWaiting = mIsWaiting && !mIsChasing && mWaited < wait;
        way = mIsWaiting || isBlocked ? Vector3{} : way;
        const bool isHeld = isStuck(length(way) > 0.0f, dt);
        if (!mIsChasing && !mIsWaiting && (isAtEnd || isBlocked || isHeld))
        {
            goOn();
            way = {};
        }
        go(way, dt);
        CORE_ASSERT(std::isfinite(away));
    }
}
