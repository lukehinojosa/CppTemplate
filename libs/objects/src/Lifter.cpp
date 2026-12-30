#include "objects/Lifter.h"

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <cyclone/shapeQueries.h>
#include <engine/Bindings.h>
#include <engine/Conversions.h>
#include <engine/Headset.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>

#include "objects/Body.h"
#include "objects/Character.h"
#include "objects/Ground.h"
#include "objects/People.h"
#include "objects/Usable.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    using engine::toCyclone;
    using engine::toEngine;
    using engine::Vector3;

    namespace
    {
        constexpr const char* LIFT = "lift"; // The control
        constexpr float SQUEEZED = 0.5f;

        // Whether pressing the same key opens a door or the like
        [[nodiscard]] bool isBesideUsable(const World& world)
        {
            CORE_ASSERT(world.isPlaying());
            for (const std::unique_ptr<GameObject>& pObject : world.getObjects())
            {
                for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
                {
                    const Usable* pUsable = pComponent->getUsable();
                    if (pUsable != nullptr && pUsable->isWaiting())
                    {
                        return true;
                    }
                }
            }
            return false;
        }
    }

    void Lifter::visit(Properties& values)
    {
        values("reach", reach, { .help = "How far from them it can be", .unit = "m", .least = 0.5, .most = 50.0 });
        values("holdsAt", holdsAt, { .help = "How far in front of their eyes they hold it, or further for something large", .unit = "m", .least = 0.3, .most = 50.0 });
        values("strongest", strongest, { .help = "The heaviest they can lift", .unit = "kg", .least = 0.0, .most = 1000000.0 });
        values("sand", sand, { .help = "How much loose sand they take in their hands, or 0 for none", .unit = "l", .least = 0.0, .most = 4.0 });
        values("throws", throws, { .help = "How far they throw. At 0 it only drops, and at 1 it goes on as fast as it was moved.", .least = 0.0, .most = 10.0 });
    }

    void Lifter::connect(Events& events)
    {
        events.tells<Lifted>("When they pick something up");
        events.tells<LetGo>("When they let go of it");
        events.tells<TookSand>("When they take sand in their hands");
        events.tells<LetSandGo>("When they drop it or throw it, with how fast");
        events.can("lift", [this]() { lift(); }, "Picks up what they look at, or some of the sand there");
        events.can("letGo", [this]() { letGo(); }, "Drops it, or throws it if it's moving");
    }

    void Lifter::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mLifted, mAway, mHand, mWasAsked, mIsMouse, mWasLocked, mSandFrom, mHandful, mSandPlace, mSandSpeed);
        CORE_ASSERT(std::isfinite(mAway));
    }

    void Lifter::onStart()
    {
        engine::Bindings* pBindings = getWorld().getServices().pBindings;
        const std::vector<std::string> known = pBindings != nullptr ? pBindings->getActions() : std::vector<std::string>();
        if (pBindings != nullptr && std::find(known.begin(), known.end(), LIFT) == known.end())
        {
            pBindings->bind(LIFT, { engine::Key::E }, { engine::PadButton::FACE_LEFT }, LIFT); // Beside "use", which has the same
        }
        CORE_ASSERT(getWorld().isPlaying());
    }

    void Lifter::onStop()
    {
        mLifted = {};
        mSandFrom = {};
        mHandful = 0;
        CORE_ASSERT(hasObject());
    }

    GameObject* Lifter::getLifted() const
    {
        CORE_ASSERT(hasObject());
        return mLifted.get(getWorld());
    }

    bool Lifter::findEye(Eye& eye) const
    {
        const Services& services = getWorld().getServices();
        const Vector3 own = getObject().getWorldPosition();
        CORE_ASSERT(std::isfinite(own.x + own.y + own.z));
        if (services.pHeadset != nullptr && services.pHeadset->isShown() && mHand >= 0)
        {
            const engine::HandController& hand = services.pHeadset->getHand((engine::Hand)mHand);
            eye = { hand.aim.position, rotate({ 0.0f, 0.0f, -1.0f }, hand.aim.orientation), 0.0f };
            return hand.isTracked;
        }
        const Character* pCharacter = getObject().get<Character>();
        const float tall = pCharacter != nullptr ? pCharacter->getHeight() * 0.92f : 0.0f;
        if (services.pCamera == nullptr)
        {
            eye = { own + Vector3{ 0.0f, tall, 0.0f }, getObject().getForward(), 0.0f };
            return true;
        }
        const Vector3 ahead = services.pCamera->target - services.pCamera->position;
        eye = { services.pCamera->position, length(ahead) > 0.0f ? normalize(ahead) : Vector3{ 0.0f, 0.0f, -1.0f }, 0.0f };
        eye.behind = std::max(dot(own + Vector3{ 0.0f, tall, 0.0f } - eye.position, eye.ahead), 0.0f);
        return true;
    }

    // Nobody can carry what they stand on
    bool Lifter::isStoodOn(const cyclone::RigidBody& body) const
    {
        constexpr float UNDER = 0.4f; // Metres
        const Character* pCharacter = getObject().get<Character>();
        const Vector3 feet = getObject().getWorldPosition() + Vector3{ 0.0f, 0.1f, 0.0f };
        CORE_ASSERT(std::isfinite(feet.y));
        const cyclone::WorldHit hit = getWorld().getPhysics().castRay(toCyclone(feet), { 0, -1, 0 }, (cyclone::real)UNDER, { .pIgnore = pCharacter != nullptr ? pCharacter->getRigidBody() : nullptr });
        return hit.isHit() && hit.pCollider->pBody == &body;
    }

    void Lifter::lift()
    {
        constexpr float WIDE = 0.12f; // Metres, as nobody points exactly
        Eye eye;
        CORE_ASSERT(hasObject());
        if (getLifted() != nullptr || mHandful != 0 || !findEye(eye))
        {
            return;
        }
        const Character* pCharacter = getObject().get<Character>();
        const cyclone::QueryFilter filter = { .pIgnore = pCharacter != nullptr ? pCharacter->getRigidBody() : nullptr };
        const cyclone::World& physics = getWorld().getPhysics();
        const cyclone::real furthest = (cyclone::real)(eye.behind + reach);
        cyclone::WorldHit hit = physics.castRay(toCyclone(eye.position), toCyclone(eye.ahead), furthest, filter);
        if (!hit.isHit() || hit.pCollider->pBody == nullptr)
        {
            hit = physics.castSphere(toCyclone(eye.position), toCyclone(eye.ahead), (cyclone::real)WIDE, furthest, filter);
        }
        cyclone::RigidBody* pBody = hit.isHit() ? hit.pCollider->pBody : nullptr;
        GameObject* pObject = pBody != nullptr ? getWorld().findOwner(*pBody) : nullptr;
        if (pObject == nullptr || pObject->get<Body>() == nullptr || !pBody->hasFiniteMass() || (float)pBody->getMass() > strongest || isStoodOn(*pBody))
        {
            takeSand(eye);
            return;
        }
        mLifted = *pObject;
        mAway = eye.behind + std::max(holdsAt, (float)cyclone::ShapeQueries::getReach(*hit.pCollider) + 0.7f);
        tell(Lifted{ .what = *pObject });
        CORE_ASSERT(getLifted() != nullptr);
    }

    void Lifter::letGo()
    {
        GameObject* pObject = getLifted();
        CORE_ASSERT(throws >= 0.0f);
        Body* pBody = pObject != nullptr ? pObject->get<Body>() : nullptr;
        mLifted = {};
        letSandGo();
        if (pBody == nullptr)
        {
            return;
        }
        pBody->setVelocity(pBody->getVelocity() * throws);
        tell(LetGo{ .what = *pObject });
    }

    bool Lifter::findSand(Vector3& place) const
    {
        const GameObject* pFrom = mSandFrom.get(getWorld());
        const Ground* pGround = pFrom != nullptr ? pFrom->get<Ground>() : nullptr;
        const engine::LooseGrains* pGrains = pGround != nullptr ? pGround->getGrains() : nullptr;
        CORE_ASSERT(mHandful >= 0);
        if (mHandful == 0 || pGrains == nullptr || pGrains->findHandful(mHandful) == nullptr)
        {
            return false;
        }
        place = pGrains->findHandful(mHandful)->place + pFrom->getWorldPosition();
        return true;
    }

    Vector3 Lifter::findHands(const Eye& eye) const
    {
        constexpr float WIDE = 0.09f; // Metres, about as much as the ball is
        const float ahead = mHand >= 0 ? WIDE : 0.75f;
        const float furthest = eye.behind + ahead;
        const Character* pCharacter = getObject().get<Character>();
        const Vector3 from = eye.position + eye.ahead * eye.behind;
        CORE_ASSERT(std::isfinite(furthest));
        const cyclone::WorldHit hit = getWorld().getPhysics().castSphere(toCyclone(from), toCyclone(eye.ahead), (cyclone::real)WIDE, (cyclone::real)ahead, { .pIgnore = pCharacter != nullptr ? pCharacter->getRigidBody() : nullptr });
        return eye.position + eye.ahead * (hit.isHit() ? eye.behind + (float)hit.distance : furthest);
    }

    void Lifter::takeSand(const Eye& eye)
    {
        const Character* pCharacter = getObject().get<Character>();
        const cyclone::QueryFilter filter = { .pIgnore = pCharacter != nullptr ? pCharacter->getRigidBody() : nullptr };
        const cyclone::WorldHit hit = getWorld().getPhysics().castRay(toCyclone(eye.position), toCyclone(eye.ahead), (cyclone::real)(eye.behind + reach), filter);
        GameObject* pOwner = hit.isHit() ? getWorld().findOwner(*hit.pCollider) : nullptr;
        Ground* pGround = pOwner != nullptr ? pOwner->get<Ground>() : nullptr;
        CORE_ASSERT(mHandful == 0);
        if (pGround == nullptr || sand <= 0.0f)
        {
            return;
        }
        mHandful = pGround->scoop(toEngine(hit.point), sand * 0.001f);
        if (mHandful == 0)
        {
            return;
        }
        mSandFrom = *pOwner;
        mSandPlace = toEngine(hit.point);
        mSandSpeed = {};
        tell(TookSand{ .litres = pGround->getGrains()->findHandful(mHandful)->cubicMetres * 1000.0f });
    }

    void Lifter::carrySand(float dt)
    {
        constexpr float SETTLES = 14.0f; // How soon it's as fast as their hands
        Eye eye;
        Vector3 place{};
        CORE_ASSERT(dt >= 0.0f);
        if (!findSand(place) || !findEye(eye))
        {
            letSandGo();
            return;
        }
        const Vector3 hands = findHands(eye);
        if (dt > 0.0f)
        {
            const Vector3 speed = (hands - mSandPlace) / dt;
            mSandSpeed = mSandSpeed + (speed - mSandSpeed) * std::min(SETTLES * dt, 1.0f);
            mSandPlace = hands;
        }
        const GameObject& from = *mSandFrom.get(getWorld());
        from.get<Ground>()->getGrains()->carry(mHandful, hands - from.getWorldPosition());
    }

    void Lifter::letSandGo()
    {
        constexpr float FASTEST = 16.0f; // Metres a second
        Vector3 place{};
        const bool hasSand = findSand(place);
        const int handful = std::exchange(mHandful, 0);
        CORE_ASSERT(throws >= 0.0f);
        if (!hasSand)
        {
            return;
        }
        const float fast = length(mSandSpeed) * throws;
        const Vector3 speed = fast > FASTEST ? mSandSpeed * (throws * FASTEST / fast) : mSandSpeed * throws;
        mSandFrom.get(getWorld())->get<Ground>()->getGrains()->letGo(handful, speed);
        mSandFrom = {};
        tell(LetSandGo{ .speed = length(speed) });
    }

    void Lifter::onFixedUpdate(float dt)
    {
        mHandful != 0 ? carrySand(dt) : void();
        constexpr float PULLS = 9.0f; // How quickly it's where it should be
        constexpr float FASTEST = 12.0f; // Metres a second
        constexpr float MOST = 90.0f; // Metres a second, each second
        constexpr float LEANS = 15.0f; // The same, for pressing it down on something
        constexpr float SHOVES = 30.0f; // And aside
        constexpr float LOST = 3.0f; // Metres from where it should be, as when something holds it back
        constexpr float SPIN_LEFT = 0.88f;
        GameObject* pObject = getLifted();
        Body* pBody = pObject != nullptr ? pObject->get<Body>() : nullptr;
        cyclone::RigidBody* pRigid = pBody != nullptr ? pBody->getRigidBody() : nullptr;
        Eye eye;
        CORE_ASSERT(dt > 0.0f);
        if (pRigid == nullptr || !findEye(eye))
        {
            mLifted = {};
            return;
        }
        const Vector3 off = eye.position + eye.ahead * mAway - toEngine(pRigid->getPosition());
        if (length(off) > LOST + mAway - eye.behind || isStoodOn(*pRigid))
        {
            letGo();
            return;
        }
        Vector3 wanted = off * PULLS;
        wanted = length(wanted) > FASTEST ? normalize(wanted) * FASTEST : wanted;
        Vector3 change = (wanted - toEngine(pRigid->getLinearVelocity())) / dt;
        const float aside = std::hypot(change.x, change.z);
        const float share = aside > SHOVES ? SHOVES / aside : 1.0f;
        change = { change.x * share, std::clamp(change.y, -LEANS, MOST), change.z * share };
        pRigid->setAwake();
        pRigid->addForce((toCyclone(change) - pRigid->getAcceleration()) * pRigid->getMass());
        pRigid->setAngularVelocity(pRigid->getAngularVelocity() * (cyclone::real)SPIN_LEFT);
        CORE_ASSERT(std::isfinite(change.x + change.y + change.z));
    }

    bool Lifter::isWanted()
    {
        const Services& services = getWorld().getServices();
        CORE_ASSERT(hasObject());
        if (services.pInput == nullptr || services.pBindings == nullptr || !isPlayer(getObject()))
        {
            return false;
        }
        if (services.pHeadset != nullptr && services.pHeadset->isShown())
        {
            const auto isSqueezed = [&services](int hand) { return services.pHeadset->getHand((engine::Hand)hand).squeeze > SQUEEZED; };
            mHand = getLifted() != nullptr ? mHand : isSqueezed(1) ? 1 : isSqueezed(0) ? 0 : -1;
            return mHand >= 0 && isSqueezed(mHand);
        }
        mHand = -1;
        const bool isPressed = engine::isMousePressed(engine::MouseButton::LEFT) && mWasLocked; // The one that starts looking round isn't for this
        mIsMouse = engine::isMouseDown(engine::MouseButton::LEFT) && (mIsMouse || isPressed);
        mWasLocked = engine::isMouseLocked();
        return services.pBindings->isDown(*services.pInput, LIFT) || mIsMouse;
    }

    void Lifter::onUpdate(float /*dt*/)
    {
        const bool isAsked = isWanted();
        CORE_ASSERT(hasObject());
        if (isAsked && !mWasAsked && !isBesideUsable(getWorld()))
        {
            lift();
        }
        else if (!isAsked && mWasAsked)
        {
            letGo();
        }
        mWasAsked = isAsked;
        mHandful != 0 ? carrySand(0.0f) : void();
    }
}
