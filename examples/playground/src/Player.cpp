#include "Player.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <engine/Conversions.h>

#include "core/Assert.h"

using engine::toCyclone;
using engine::toEngine;
using engine::Vector3;

namespace
{
    constexpr float WALK_SPEED = 3.0f;
    constexpr float RUN_SPEED = 6.0f;
    constexpr float CROUCH_SPEED = 1.6f;
    constexpr float HEIGHT = 1.8f;
    constexpr float CROUCHED = 1.1f;
    constexpr float EYES = 0.14f; // Below the top of their head
    constexpr float TURNS_HEAD = 1.0f; // Radians, to look where the player does
    constexpr float THIRD_PERSON = 4.5f;
    constexpr float HEADSET_TURN = 30.0f; // Degrees in each step, which is easier on the stomach than turning smoothly
    constexpr float TURN_AT = 0.7f;
    constexpr float TURN_AGAIN_AT = 0.4f;

    Vector3 flatten(Vector3 v)
    {
        return { v.x, 0.0f, v.z };
    }

    const engine::MoveSet& getGaits()
    {
        static const engine::MoveSet GAITS = { "gaits", { { "idle", {} }, { "walk", { 0.0f, 1.6f } }, { "run", { 0.0f, 4.2f } } } };
        return GAITS;
    }
}

void Player::load()
{
    mModel = engine::Model("assets/figure.glb");
    if (mModel.isLoaded())
    {
        mAnimator = engine::Animator(mModel.getSkeleton());
        mFeetOnGround = engine::Feet(mModel.getSkeleton(), { "foot_left", "foot_right" });
        mHead = mModel.getSkeleton().findBone("head");
    }
    CORE_ASSERT(mCharacter.getSettings().height > 0);
}

void Player::start(Vector3 feet, Vector3 forward)
{
    CORE_ASSERT(std::isfinite(feet.x + feet.y + feet.z));
    CORE_ASSERT(length(flatten(forward)) > 0.0f);
    mCharacter.setFeet(toCyclone(feet));
    mLast = feet;
    mNext = feet;
    mFeet = feet;
    mRoomMove = {};
    mFollow.yaw = std::atan2(-forward.x, -forward.z);
    mFollow.pitch = 0.2f;
    mFollow.reset();
    mFacing = std::atan2(forward.x, forward.z);
    mIsInHeadset = false; // Which turns them to face that way again
}

void Player::want(const Wishes& wishes)
{
    CORE_ASSERT(std::isfinite(wishes.walk.x + wishes.walk.y));
    mWishes = wishes;
    mWantsJump = mWantsJump || wishes.hasJumped;
    if (wishes.hasWaved && mModel.isLoaded())
    {
        mAnimator.playOver("wave", { .fromBone = "spine" });
    }
}

void Player::launch(Vector3 velocity)
{
    mCharacter.launch(toCyclone(velocity));
}

void Player::switchView()
{
    mFollow.distance = mFollow.distance > 0.0f ? 0.0f : THIRD_PERSON;
}

Vector3 Player::getMiddle() const
{
    return mFeet + Vector3{ 0.0f, (float)mCharacter.getSettings().height / 2.0f, 0.0f };
}

bool Player::takeFootstep()
{
    const bool hasStepped = mHasStepped;
    mHasStepped = false;
    return hasStepped;
}

void Player::step(cyclone::World& world, float dt)
{
    CORE_ASSERT(dt > 0.0f);
    const float height = mWishes.isCrouching ? CROUCHED : HEIGHT;
    const bool isLow = (float)mCharacter.getSettings().height < HEIGHT;
    if ((mWishes.isCrouching != isLow) && !mCharacter.setHeight(world, (cyclone::real)height))
    {
        CORE_ASSERT(isLow); // There's only ever no room to stand up
    }
    if (mWantsJump)
    {
        mCharacter.jump();
        mWantsJump = false;
    }
    const float speed = isLow ? CROUCH_SPEED : mWishes.isRunning ? RUN_SPEED : WALK_SPEED;
    mFallSpeed = std::max(-(float)mCharacter.getVelocity().y, 0.0f);
    mCharacter.move(world, toCyclone(mFollow.getWalk(mWishes.walk) * speed), (cyclone::real)dt);
    if (length(mRoomMove) > 0.0f)
    {
        // Their own steps count in full, but can't go through walls
        const cyclone::WorldHit hit = world.castSphere(mCharacter.getMiddle(), toCyclone(mRoomMove), mCharacter.getSettings().radius,
                                                       (cyclone::real)length(mRoomMove), getOthers());
        if (!hit.isHit())
        {
            const cyclone::Vector3 velocity = mCharacter.getVelocity();
            mCharacter.setFeet(mCharacter.getFeet() + toCyclone(mRoomMove));
            mCharacter.launch(velocity);
        }
        mRoomMove = {};
    }
    mLast = mNext;
    mNext = toEngine(mCharacter.getFeet());
}

void Player::turnBody(const cyclone::World& world, float dt)
{
    const Vector3 velocity = flatten(toEngine(mCharacter.getVelocity()));
    const float speed = length(velocity);
    CORE_ASSERT(std::isfinite(speed));
    CORE_ASSERT(dt >= 0.0f);
    if (speed > 0.3f)
    {
        const float turn = std::remainder(std::atan2(velocity.x, velocity.z) - mFacing, 2.0f * std::numbers::pi_v<float>);
        mFacing += turn * (1.0f - std::exp(-12.0f * dt));
    }
    if (mModel.isLoaded())
    {
        animate(world, speed, dt);
    }
}

void Player::animate(const cyclone::World& world, float speed, float dt)
{
    const bool isOnGround = mCharacter.isOnGround();
    CORE_ASSERT(mModel.isLoaded());
    CORE_ASSERT(speed >= 0.0f);
    mAnimator.setMove(speed);
    if (isOnGround)
    {
        mAnimator.play(getGaits());
    }
    else
    {
        mAnimator.play("jump");
    }
    mAnimator.update(dt);
    mHasStepped = mHasStepped || (isOnGround && mAnimator.hasHappened("footstep"));
    mFeetOnGround.setOn(isOnGround);
    mFeetOnGround.update(mAnimator, getPlace(), world, getOthers(), dt);
    if (mHead >= 0)
    {
        const Vector3 way = rotate(mFollow.getForward(), engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, -mFacing));
        mAnimator.lookAt(mHead, mAnimator.getBonePlace(mHead).position + way, TURNS_HEAD, way.z > -0.5f ? 0.8f : 0.0f);
    }
}

engine::Matrix Player::getPlace() const
{
    const float squash = (float)mCharacter.getSettings().height / HEIGHT;
    CORE_ASSERT(squash > 0.0f);
    return engine::makeScale({ 1.0f, squash, 1.0f }) * engine::makeRotation(engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mFacing)) *
           engine::makeTranslation(mFeet);
}

void Player::update(engine::Camera3D& camera, const engine::Headset& headset, const cyclone::World& world, float dt, float alpha)
{
    CORE_ASSERT(dt >= 0.0f);
    CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
    mFeet = lerp(mLast, mNext, alpha);
    turnBody(world, dt);
    if (headset.isShown())
    {
        updateInHeadset(camera, headset, dt);
        return;
    }
    mIsInHeadset = false;
    mFollow.look(mWishes.look);
    const float height = (float)mCharacter.getSettings().height;
    mFollow.update(camera, mFeet + Vector3{ 0.0f, height - EYES, 0.0f }, dt, world, getOthers());
    mIsSeen = distance(camera.position, mFeet + Vector3{ 0.0f, height - EYES, 0.0f }) > 0.7f;
    mShake.update(dt);
    mShake.apply(camera);
}

void Player::updateInHeadset(engine::Camera3D& camera, const engine::Headset& headset, float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    CORE_ASSERT(headset.isShown());
    const float stick = headset.getHand(engine::Hand::RIGHT).stick.x;
    if (std::abs(stick) < TURN_AGAIN_AT)
    {
        mHasTurned = false;
    }
    else if (std::abs(stick) > TURN_AT && !mHasTurned)
    {
        const float turn = engine::toRadians(stick > 0.0f ? -HEADSET_TURN : HEADSET_TURN);
        mFollow.yaw += turn;
        mHeadInSpace = rotate(mHeadInSpace, engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, turn));
        mHasTurned = true;
    }
    if (!mIsInHeadset)
    {
        // Wherever they happen to be facing in their room is forward
        mFollow.yaw -= engine::getYaw(headset.getHeadInSpace());
    }
    const engine::Quaternion yaw = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mFollow.yaw);
    const Vector3 head = flatten(rotate(headset.getHeadInSpace().position, yaw));
    if (!mIsInHeadset || headset.wasRecentred())
    {
        mHeadInSpace = head;
        mIsInHeadset = true;
    }
    mRoomMove += head - mHeadInSpace;
    mHeadInSpace = head;
    mIsSeen = false;
    // Where they've yet to be moved to shows at once, so the view never lags behind their head
    camera.position = mFeet + mRoomMove - mHeadInSpace;
    camera.target = camera.position + rotate({ 0.0f, 0.0f, -1.0f }, yaw);
    camera.up = { 0.0f, 1.0f, 0.0f };
}

void Player::draw(const engine::Lighting& lighting) const
{
    // Their shadow still shows when they don't
    if (!mModel.isLoaded() || (!mIsSeen && !lighting.isCasting()))
    {
        return;
    }
    CORE_ASSERT(lighting.getAnimatedShader().isLoaded());
    mModel.draw(mAnimator, getPlace(), lighting.getAnimatedShader());
}
