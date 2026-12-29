#include "objects/Character.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/Conversions.h>

#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    using cyclone::real;
    using engine::toCyclone;
    using engine::toEngine;
    using engine::Vector3;

    void Character::visit(Properties& values)
    {
        const bool canFall = seenFrom != SeenFrom::ABOVE;
        values("seenFrom", seenFrom, { .help = "In flat games they only walk across, or up and down as well when seen from above, where nothing falls", .choices = getSeenFromNames() });
        values("height", height, { .unit = "m", .least = 0.1, .most = 100.0, .isUsed = canFall });
        values("radius", radius, { .help = "How far they reach to each side", .unit = "m", .least = 0.05, .most = 50.0 });
        values("stepHeight", stepHeight, { .help = "What they climb without jumping, which is always less than the radius", .unit = "m", .least = 0.0, .most = 50.0, .isUsed = canFall });
        values("steepest", steepest, { .help = "They slide down anything steeper", .unit = "degrees", .least = 0.0, .most = 89.0, .isUsed = canFall });
        values("jumpHeight", jumpHeight, { .unit = "m", .least = 0.0, .most = 1000.0, .isUsed = canFall });
        values("gravity", gravity, { .help = "The real one is 9.8, which feels floaty in games", .least = 0.1, .most = 1000.0, .isUsed = canFall });
        values("mass", mass, { .help = "Presses down on what they stand on", .unit = "kg", .least = 0.0, .most = 1000000.0, .isUsed = canFall });
        values("strength", strength, { .help = "For pushing loose things along", .unit = "N", .least = 0.0, .most = 1000000.0 });
        values("swims", swims, { .help = "Where water is too deep to stand. Off, they walk on along the bottom.", .isUsed = seenFrom == SeenFrom::ANYWHERE });
    }

    void Character::connect(Events& events)
    {
        events.tells<Knocked>("When they run into something solid, or it into them");
        events.tells<EnteredWater>("When they go into water");
        events.tells<LeftWater>("When they're out of that again");
        events.tells<WentUnder>("When their head goes under water");
        events.tells<CameUp>("When it's out again, with how long that was");
    }

    void Character::onStart()
    {
        CORE_ASSERT(mpCharacter == nullptr);
        cyclone::CharacterSettings settings;
        settings.radius = (real)radius;
        settings.height = (real)std::max(height, radius * 2.0f);
        settings.stepHeight = (real)stepHeight;
        settings.steepest = (real)steepest;
        settings.jumpHeight = (real)jumpHeight;
        settings.gravity = (real)gravity;
        settings.mass = (real)mass;
        settings.strength = (real)strength;
        settings.swims = swims;
        settings.view = seenFrom == SeenFrom::SIDE ? cyclone::CharacterView::SIDE : seenFrom == SeenFrom::ABOVE ? cyclone::CharacterView::ABOVE : cyclone::CharacterView::AROUND;
        mpCharacter = std::make_unique<cyclone::Character>(settings);
        getWorld().addSolid(*this, &mpCharacter->getCollider(), &mpCharacter->getBody());
        putIn();
        CORE_ASSERT(mIsIn);
    }

    void Character::onStop()
    {
        CORE_ASSERT(mpCharacter != nullptr);
        takeOut();
        getWorld().removeSolid(*this);
        mpCharacter.reset();
        CORE_ASSERT(!mIsIn);
    }

    void Character::onChanged()
    {
        if (mpCharacter != nullptr)
        {
            const Vector3 velocity = getVelocity();
            onStop();
            onStart();
            launch(velocity);
        }
    }

    void Character::onKeep(core::Snapshot& snapshot)
    {
        bool isIn = mIsIn;
        cyclone::Character::State state = mpCharacter != nullptr ? mpCharacter->getState() : cyclone::Character::State();
        Id ground = mpCharacter != nullptr ? getWorld().findSolid(mpCharacter->getGround()) : Id();
        snapshot(isIn, state, ground);
        if (snapshot.isPuttingBack() && mpCharacter != nullptr)
        {
            if (isIn != mIsIn)
            {
                isIn ? putIn() : takeOut();
            }
            mpCharacter->setState(state, getWorld().findCollider(ground));
            CORE_ASSERT(mIsIn == isIn);
        }
        snapshot(mWanted, mShift, mLast, mNext, mShown, mFallSpeed, mPush, mPushedFor, mIsSwimming, mUp, mIsUnder, mUnderFor);
        keepWater(snapshot);
        CORE_ASSERT(std::isfinite(mShown.x + mShown.y + mShown.z));
    }

    void Character::putIn()
    {
        CORE_ASSERT(!mIsIn);
        mShown = getObject().getWorldPosition();
        mLast = mShown;
        mNext = mShown;
        mpCharacter->setFeet(toCyclone(mShown));
        mpCharacter->addTo(getWorld().getPhysics());
        mIsIn = true;
        CORE_ASSERT(std::isfinite(mShown.x + mShown.y + mShown.z));
    }

    void Character::takeOut()
    {
        if (mIsIn)
        {
            CORE_ASSERT(mpCharacter != nullptr);
            getWorld().tellGone(mpCharacter->getCollider());
            mpCharacter->removeFrom(getWorld().getPhysics());
            mIsIn = false;
        }
    }

    void Character::beforeStep(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(mpCharacter != nullptr);
        if (isInUse() != mIsIn)
        {
            mIsIn ? takeOut() : putIn();
        }
        const Vector3 position = getObject().getWorldPosition();
        if (mIsIn && distance(position, mShown) > 0.0f) // Something else put them there
        {
            mpCharacter->setFeet(toCyclone(position));
            mShown = position;
            mNext = position;
        }
    }

    void Character::stepLast(float dt)
    {
        if (!mIsIn)
        {
            return;
        }
        CORE_ASSERT(dt > 0.0f);
        mFallSpeed = std::max(-(float)mpCharacter->getVelocity().y, 0.0f);
        const std::vector<cyclone::Collider*>& colliders = getWorld().getPhysics().colliders;
        const cyclone::Collider* pGround = mpCharacter->getGround();
        if (getWorld().findSolid(pGround).isNone() && std::find(colliders.begin(), colliders.end(), pGround) == colliders.end())
        {
            mpCharacter->forgetGround(); // It may have been taken away since
        }
        findSwimming(dt);
        mpCharacter->swim((real)mUp);
        mpCharacter->move(getWorld().getPhysics(), toCyclone(mPushedFor > 0.0f ? mPush : mWanted), (real)dt);
        mPushedFor = std::max(mPushedFor - dt, 0.0f);
        makeShift();
        mLast = mNext;
        mNext = toEngine(mpCharacter->getFeet());
        CORE_ASSERT(std::isfinite(mNext.x + mNext.y + mNext.z));
        show(1.0f); // So that others find them where they are while they step
    }

    void Character::meetWater(float surface, engine::Vector2 flow)
    {
        CORE_ASSERT(std::isfinite(surface + flow.x + flow.y));
        if (seenFrom == SeenFrom::ANYWHERE && (real)surface > mWater.surface)
        {
            mWater = { (real)surface, cyclone::Vector3((real)flow.x, 0, (real)flow.y) };
        }
    }

    void Character::findSwimming(float dt)
    {
        constexpr float SWIMS_FROM = 0.72f; // Of their height
        constexpr float WALKS_FROM = 0.62f;
        CORE_ASSERT(mpCharacter != nullptr);
        mpCharacter->setWater(std::exchange(mWater, {})); // It's told of again in each step that they're in it
        const float share = getWaterOverFeet() / getHeight();
        mIsSwimming = swims && share > (mIsSwimming ? WALKS_FROM : SWIMS_FROM);
        noteWater(std::min(share, 1.0f), length(getVelocity()));
        noteUnder(share, dt);
        CORE_ASSERT(share >= 0.0f);
    }

    void Character::noteUnder(float share, float dt)
    {
        constexpr float GOES_UNDER = 1.0f; // Of their height
        constexpr float COMES_UP = 0.9f; // About where their eyes are
        CORE_ASSERT(share >= 0.0f && dt > 0.0f);
        const bool wasUnder = std::exchange(mIsUnder, share >= (mIsUnder ? COMES_UP : GOES_UNDER));
        mUnderFor = mIsUnder && wasUnder ? mUnderFor + dt : mUnderFor;
        if (mIsUnder && !wasUnder)
        {
            mUnderFor = 0.0f;
            tell(WentUnder{});
        }
        else if (wasUnder && !mIsUnder)
        {
            tell(CameUp{ .seconds = mUnderFor });
        }
        CORE_ASSERT(mUnderFor >= 0.0f);
    }

    float Character::getWaterOverFeet() const
    {
        return mpCharacter != nullptr ? (float)mpCharacter->findUnder() : 0.0f;
    }

    void Character::makeShift()
    {
        const Vector3 by = seenFrom == SeenFrom::ANYWHERE ? mShift : Vector3{ mShift.x, mShift.y, 0.0f };
        mShift = {};
        if (length(by) <= 0.0f)
        {
            return;
        }
        CORE_ASSERT(mpCharacter != nullptr);
        const cyclone::QueryFilter others = { .pIgnore = &mpCharacter->getBody() };
        const cyclone::WorldHit hit = getWorld().getPhysics().castSphere(mpCharacter->getMiddle(), toCyclone(by), mpCharacter->getSettings().radius, (real)length(by), others);
        if (!hit.isHit())
        {
            const cyclone::Vector3 velocity = mpCharacter->getVelocity();
            mpCharacter->setFeet(mpCharacter->getFeet() + toCyclone(by));
            mpCharacter->launch(velocity);
        }
        CORE_ASSERT(length(mShift) <= 0.0f);
    }

    void Character::push(Vector3 velocity)
    {
        constexpr float LASTS = 0.25f; // Seconds
        CORE_ASSERT(std::isfinite(velocity.x + velocity.y + velocity.z));
        launch(velocity - getVelocity());
        mPush = { velocity.x, seenFrom == SeenFrom::ABOVE ? velocity.y : 0.0f, velocity.z };
        mPushedFor = LASTS;
        CORE_ASSERT(mPushedFor > 0.0f);
    }

    void Character::show(float alpha)
    {
        CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
        if (!mIsIn || distance(getObject().getWorldPosition(), mShown) > 0.0f)
        {
            return; // Or something else moved them, which the next step sees to
        }
        getObject().setWorldPosition(lerp(mLast, mNext, alpha));
        mShown = getObject().getWorldPosition();
        CORE_ASSERT(std::isfinite(mShown.x + mShown.y + mShown.z));
    }

    void Character::jump()
    {
        if (mpCharacter != nullptr)
        {
            mpCharacter->jump();
        }
    }

    bool Character::dropDown()
    {
        return mpCharacter != nullptr && mpCharacter->dropDown();
    }

    void Character::launch(Vector3 velocityChange)
    {
        if (mpCharacter != nullptr)
        {
            mpCharacter->launch(toCyclone(velocityChange));
        }
    }

    bool Character::setHeight(float newHeight)
    {
        CORE_ASSERT(newHeight > 0.0f);
        return mpCharacter != nullptr && mpCharacter->setHeight(getWorld().getPhysics(), (real)std::max(newHeight, radius * 2.0f));
    }

    float Character::getHeight() const
    {
        return mpCharacter != nullptr ? (float)mpCharacter->getSettings().height : height;
    }

    bool Character::isOnGround() const
    {
        return mpCharacter != nullptr && mpCharacter->isOnGround();
    }

    bool Character::hasLanded() const
    {
        return mpCharacter != nullptr && mpCharacter->hasLanded();
    }

    Vector3 Character::getVelocity() const
    {
        return mpCharacter != nullptr ? toEngine(mpCharacter->getVelocity()) : Vector3{};
    }

    const cyclone::RigidBody* Character::getRigidBody() const
    {
        return mpCharacter != nullptr ? &mpCharacter->getBody() : nullptr;
    }
}
