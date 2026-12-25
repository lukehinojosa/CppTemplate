#include "Player.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>
#include <engine/Conversions.h>
#include <engine/Effects.h>
#include <engine/Input.h>
#include <engine/Lighting.h>
#include <engine/SoundBank.h>
#include <engine/Tools.h>
#include <objects/World.h>

using engine::Vector3;

namespace
{
    constexpr float WALK_SPEED = 3.0f;
    constexpr float RUN_SPEED = 6.0f;
    constexpr float CROUCH_SPEED = 1.6f;
    constexpr float CROUCHED = 1.1f;
    constexpr float EYES = 0.14f; // Below the top of their head
    constexpr float TURNS_HEAD = 1.0f; // Radians, to look where the player does
    constexpr float HEADSET_TURN = 30.0f; // Degrees in each step, which is easier on the stomach than turning smoothly
    constexpr float TURN_AT = 0.7f;
    constexpr float TURN_AGAIN_AT = 0.4f;
    constexpr float LANDING = 2.0f; // Coming down any slower makes no sound
    constexpr float HALF_TURN = std::numbers::pi_v<float>;

    const objects::AddComponent<Player> PLAYER;

    Vector3 flatten(Vector3 v)
    {
        return { v.x, 0.0f, v.z };
    }

    engine::Quaternion turnRound(float angle)
    {
        return engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, angle);
    }

    const engine::MoveSet& getGaits()
    {
        static const engine::MoveSet GAITS = { "gaits", { { "idle", {} }, { "walk", { 0.0f, 1.6f } }, { "run", { 0.0f, 4.2f } } } };
        return GAITS;
    }
}

void Player::visit(objects::Properties& values)
{
    values("figure", mFigure, { .help = "What they look like, with animations for idle, walk, run, jump and wave", .files = ".glb" });
    values("camera", mCamera, { .help = "What follows them about" });
    values("thrown", mThrown, { .help = "What they throw", .files = ".prefab" });
    values("mostThrown", mMostThrown, { .help = "The first goes once there are more", .least = 1, .most = 100 });
    values("throwSpeed", mThrowSpeed, { .unit = "m/s", .least = 0.0, .most = 100.0 });
}

void Player::publish(objects::NamedValues& values)
{
    values("needs_help", mNeedsHelp, { .help = "Whether they have a keyboard and haven't clicked to look around" });
}

void Player::onKeep(core::Snapshot& snapshot)
{
    snapshot(mInPlay, mAnimator, mFeetOnGround, mFollow, mShake, mWishes, mWantsJump);
    snapshot(mRoomMove, mHeadInSpace, mFacing, mIsSeen, mHasTurned);
    CORE_ASSERT(std::isfinite(mFacing));
}

objects::Character& Player::getCharacter() const
{
    objects::Character* pCharacter = getObject().get<objects::Character>();
    CORE_ASSERT(pCharacter != nullptr);
    return *pCharacter;
}

void Player::onPrepare(engine::Loader& loader)
{
    getWorld().prepareModel(mFigure, loader);
}

void Player::onStart()
{
    if (getObject().get<objects::Character>() == nullptr)
    {
        engine::logWarning("The player has nothing to walk with, so they've been given a Character");
        getObject().add<objects::Character>();
    }
    const engine::Model* pFigure = engine::isWindowOpen() ? getWorld().getModel(mFigure) : nullptr;
    if (pFigure != nullptr)
    {
        mAnimator = engine::Animator(pFigure->getSkeleton());
        mFeetOnGround = engine::Feet(pFigure->getSkeleton(), { "foot_left", "foot_right" });
        mHead = pFigure->getSkeleton().findBone("head");
        mIsAnimated = true;
    }
    const Vector3 forward = getObject().getForward();
    CORE_ASSERT(std::isfinite(forward.x + forward.z));
    mFollow.yaw = std::atan2(-forward.x, -forward.z);
    mFollow.pitch = 0.2f;
    mFollow.reset();
    mFacing = std::atan2(forward.x, forward.z);
}

Vector3 Player::getFeet() const
{
    return getObject().getWorldPosition();
}

Vector3 Player::getMiddle() const
{
    return getFeet() + Vector3{ 0.0f, getCharacter().getHeight() / 2.0f, 0.0f };
}

void Player::launch(Vector3 velocity)
{
    getCharacter().launch(velocity);
}

void Player::onFixedUpdate(float dt)
{
    CORE_ASSERT(dt > 0.0f);
    objects::Character& character = getCharacter();
    land();
    const bool isLow = character.getHeight() < character.height;
    if (mWishes.isCrouching != isLow && !character.setHeight(mWishes.isCrouching ? CROUCHED : character.height))
    {
        CORE_ASSERT(isLow || character.getRigidBody() == nullptr); // There's only ever no room to stand up
    }
    if (mWantsJump)
    {
        character.jump();
        mWantsJump = false;
    }
    const float speed = isLow ? CROUCH_SPEED : mWishes.isRunning ? RUN_SPEED : WALK_SPEED;
    character.walk(mFollow.getWalk(mWishes.walk) * speed);
    character.shift(mRoomMove);
    mRoomMove = {};
}

void Player::land()
{
    const float speed = getCharacter().getFallSpeed();
    const objects::Services& services = getWorld().getServices();
    if (!getCharacter().hasLanded() || speed < LANDING || !CORE_ASSERT(services.pSounds != nullptr && services.pEffects != nullptr))
    {
        return;
    }
    CORE_ASSERT(std::isfinite(speed));
    services.pSounds->playAt("land", getFeet());
    services.pEffects->play("dust", getFeet(), { 0.0f, 1.0f, 0.0f }, std::clamp(speed / 8.0f, 0.5f, 1.5f));
}

void Player::turnBody(float dt)
{
    const Vector3 velocity = flatten(getCharacter().getVelocity());
    const float speed = length(velocity);
    CORE_ASSERT(std::isfinite(speed));
    CORE_ASSERT(dt >= 0.0f);
    if (speed > 0.3f)
    {
        const float turn = std::remainder(std::atan2(velocity.x, velocity.z) - mFacing, 2.0f * HALF_TURN);
        mFacing += turn * (1.0f - std::exp(-12.0f * dt));
    }
    getObject().setTurn(turnRound(mFacing + HALF_TURN)); // As objects face the other way from people made in Blender
    if (mIsAnimated)
    {
        animate(speed, dt);
    }
}

void Player::animate(float speed, float dt)
{
    const bool isOnGround = getCharacter().isOnGround();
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
    if (isOnGround && mAnimator.hasHappened("footstep") && CORE_ASSERT(getWorld().getServices().pSounds != nullptr))
    {
        getWorld().getServices().pSounds->playAt("step", getFeet());
    }
    mFeetOnGround.setOn(isOnGround);
    mFeetOnGround.update(mAnimator, getDrawnPlace(), getWorld().getPhysics(), getOthers(), dt);
    if (mHead >= 0)
    {
        const Vector3 way = rotate(mFollow.getForward(), turnRound(-mFacing));
        mAnimator.lookAt(mHead, mAnimator.getBonePlace(mHead).position + way, TURNS_HEAD, way.z > -0.5f ? 0.8f : 0.0f);
    }
}

engine::Matrix Player::getDrawnPlace() const
{
    const objects::Character* pCharacter = getObject().get<objects::Character>();
    const float squash = pCharacter != nullptr ? pCharacter->getHeight() / pCharacter->height : 1.0f;
    CORE_ASSERT(squash > 0.0f);
    return engine::makeScale({ 1.0f, squash, 1.0f }) * engine::makeRotation(turnRound(HALF_TURN)) * getObject().getPlace();
}

void Player::onUpdate(float dt)
{
    const objects::Services& services = getWorld().getServices();
    objects::Camera* pCamera = mCamera.get(getWorld());
    if (services.pInput == nullptr || services.pHeadset == nullptr || services.pCamera == nullptr)
    {
        return;
    }
    CORE_ASSERT(dt >= 0.0f);
    mWishes = readControls(dt);
    mNeedsHelp = !engine::isMouseLocked() && !isUsingTouch() && !services.pHeadset->isShown();
    mWantsJump = mWantsJump || mWishes.hasJumped;
    if (mWishes.hasWaved && mIsAnimated)
    {
        mAnimator.playOver("wave", { .fromBone = "spine" });
    }
    useButtons();
    turnBody(dt);
    engine::Camera3D camera = *services.pCamera;
    if (services.pHeadset->isShown())
    {
        updateInHeadset(camera, *services.pHeadset);
    }
    else
    {
        mIsInHeadset = false;
        mFollow.look(mWishes.look);
        const Vector3 eyes = getFeet() + Vector3{ 0.0f, getCharacter().getHeight() - EYES, 0.0f };
        mFollow.update(camera, eyes, dt, getWorld().getPhysics(), getOthers());
        mIsSeen = distance(camera.position, eyes) > 0.7f;
        mShake.update(dt);
        mShake.apply(camera);
    }
    if (pCamera != nullptr)
    {
        pCamera->follow(camera);
    }
    CORE_ASSERT(std::isfinite(camera.position.x + camera.position.y + camera.position.z));
}

void Player::updateInHeadset(engine::Camera3D& camera, const engine::Headset& headset)
{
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
        mHeadInSpace = rotate(mHeadInSpace, turnRound(turn));
        mHasTurned = true;
    }
    if (!mIsInHeadset)
    {
        // Wherever they happen to be facing in their room is forward
        mFollow.yaw -= engine::getYaw(headset.getHeadInSpace());
    }
    const engine::Quaternion yaw = turnRound(mFollow.yaw);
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
    camera.position = getFeet() + mRoomMove - mHeadInSpace;
    camera.target = camera.position + rotate({ 0.0f, 0.0f, -1.0f }, yaw);
    camera.up = { 0.0f, 1.0f, 0.0f };
    CORE_ASSERT(std::isfinite(mRoomMove.x + mRoomMove.z));
}

bool Player::findBox(engine::Box& box)
{
    const engine::Model* pFigure = engine::isWindowOpen() ? getWorld().getModel(mFigure) : nullptr;
    if (pFigure == nullptr)
    {
        return false;
    }
    box = pFigure->getBox();
    CORE_ASSERT(box.lowest.y <= box.highest.y);
    return true;
}

void Player::onDraw(const objects::Drawing& drawing)
{
    // Their shadow still shows when they don't
    const engine::Model* pFigure = engine::isWindowOpen() ? getWorld().getModel(mFigure) : nullptr;
    if (pFigure == nullptr || (!mIsSeen && !drawing.lighting.isCasting()))
    {
        return;
    }
    if (!mIsAnimated)
    {
        pFigure->draw(getDrawnPlace(), drawing.lighting.getShader()); // As they stand in the editor
        return;
    }
    CORE_ASSERT(drawing.lighting.getAnimatedShader().isLoaded());
    pFigure->draw(mAnimator, getDrawnPlace(), drawing.lighting.getAnimatedShader());
}
