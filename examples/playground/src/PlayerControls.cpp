#include <cmath>

#include <core/Assert.h>
#include <engine/Bindings.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>
#include <engine/SoundBank.h>
#include <engine/Touch.h>
#include <objects/Body.h>
#include <objects/World.h>

#include "Player.h"

// How the player is told what to do, and what they throw
using engine::Vector2;
using engine::Vector3;

namespace
{
    constexpr float DEADZONE = 0.2f;
    constexpr float MOUSE_TURN = 0.0028f; // Radians a pixel
    constexpr float TOUCH_TURN = 0.006f;
    constexpr float STICK_TURN = 2.8f; // Radians a second
    constexpr float THIRD_PERSON = 4.5f;

    Vector2 readKeys()
    {
        using engine::isKeyDown;
        using engine::Key;
        const float across = (isKeyDown(Key::D) ? 1.0f : 0.0f) - (isKeyDown(Key::A) ? 1.0f : 0.0f);
        const float back = (isKeyDown(Key::S) ? 1.0f : 0.0f) - (isKeyDown(Key::W) ? 1.0f : 0.0f);
        return { across, back };
    }
}

Player::Player()
{
    mJumpButton = mTouchControls.addButton({ .label = "Jump", .size = 1.3f });
    mThrowButton = mTouchControls.addButton({ .label = "Throw", .place = { 1.4f, 0.0f }, .color = engine::ORANGE });
    mGizmoButton = mTouchControls.addButton({ .label = "Gizmos", .corner = engine::TouchControls::Corner::TOP_RIGHT, .size = 0.8f });
    CORE_ASSERT(mJumpButton != mThrowButton);
    CORE_ASSERT(mThrowButton != mGizmoButton);
}

bool Player::hasPressed(const char* pControl) const
{
    const objects::Services& services = getWorld().getServices();
    CORE_ASSERT(pControl != nullptr);
    return services.pInput != nullptr && services.pBindings != nullptr && services.pBindings->isPressed(*services.pInput, pControl);
}

Wishes Player::readControls(float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    const engine::InputSystem& input = *getWorld().getServices().pInput;
    const engine::Headset& headset = *getWorld().getServices().pHeadset;
    if (engine::isMousePressed(engine::MouseButton::LEFT) && !mTouchControls.isVisible() && !headset.isShown())
    {
        engine::lockMouse(true);
    }
    if (engine::isKeyPressed(engine::Key::ESCAPE))
    {
        engine::lockMouse(false);
    }
    Wishes wishes;
    engine::Bindings& bindings = *getWorld().getServices().pBindings;
    mTouchControls.update();
    bindings.setHeld("jump", mTouchControls.isDown(mJumpButton));
    bindings.setHeld("throw", mTouchControls.isDown(mThrowButton) || (engine::isMouseLocked() && engine::isMouseDown(engine::MouseButton::RIGHT)));
    bindings.setHeld("gizmos", mTouchControls.isDown(mGizmoButton));
    wishes.walk = readKeys() + mTouchControls.getStick();
    if (engine::isMouseLocked())
    {
        wishes.look = engine::getMouseMovement() * MOUSE_TURN;
    }
    wishes.look += engine::touch().drag() * TOUCH_TURN;
    const int pad = input.getFirstGamepad();
    if (pad >= 0)
    {
        wishes.walk += input.getStick(pad, engine::Stick::LEFT, DEADZONE);
        wishes.look += input.getStick(pad, engine::Stick::RIGHT, DEADZONE) * (STICK_TURN * dt);
    }
    if (headset.isShown())
    {
        // Towards where they look, rather than where their space faces
        const float turn = engine::getYaw(headset.getHead()) - engine::getYaw({ {}, engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, headset.getSpace().yaw) });
        const Vector2 walk = wishes.walk;
        wishes.walk = { walk.x * std::cos(turn) + walk.y * std::sin(turn), walk.y * std::cos(turn) - walk.x * std::sin(turn) };
        wishes.look = {};
    }
    wishes.isRunning = bindings.isDown(input, "run") || length(mTouchControls.getStick()) > 0.95f;
    wishes.hasWaved = hasPressed("wave");
    wishes.isCrouching = bindings.isDown(input, "crouch");
    wishes.hasJumped = hasPressed("jump");
    CORE_ASSERT(std::isfinite(wishes.walk.x + wishes.walk.y));
    return wishes;
}

void Player::useButtons()
{
    engine::SoundBank* pSounds = getWorld().getServices().pSounds;
    CORE_ASSERT(mJumpButton != mThrowButton);
    CORE_ASSERT(mGizmoButton != mThrowButton);
    if (hasPressed("throw"))
    {
        throwOne();
    }
    if (hasPressed("jump") && getCharacter().isOnGround() && CORE_ASSERT(pSounds != nullptr))
    {
        pSounds->playAt("jump", getFeet());
    }
    if (hasPressed("view"))
    {
        mFollow.distance = mFollow.distance > 0.0f ? 0.0f : THIRD_PERSON;
    }
}

void Player::throwOne()
{
    engine::Headset& headset = *getWorld().getServices().pHeadset;
    Vector3 from = getMiddle() + Vector3{ 0.0f, 0.45f, 0.0f };
    Vector3 way = normalize(getForward() + Vector3{ 0.0f, 0.22f, 0.0f });
    if (headset.isShown())
    {
        const engine::Pose aim = headset.getHand(engine::Hand::RIGHT).aim;
        from = aim.position;
        way = rotate({ 0.0f, 0.0f, -1.0f }, aim.orientation);
        headset.rumble(engine::Hand::RIGHT, 0.5f, 0.05f);
    }
    else if (engine::InputSystem& input = *getWorld().getServices().pInput; input.getFirstGamepad() >= 0)
    {
        input.rumble(input.getFirstGamepad(), { .heavy = 0.3f, .light = 0.6f, .seconds = 0.12f });
    }
    CORE_ASSERT(length(way) > 0.5f);
    objects::GameObject* pThrown = !mThrown.empty() ? getWorld().addPrefab(mThrown) : nullptr;
    if (pThrown == nullptr)
    {
        return;
    }
    pThrown->setWorldPosition(from + way * 0.6f);
    if (objects::Body* pBody = pThrown->get<objects::Body>())
    {
        pBody->setVelocity(way * mThrowSpeed);
    }
    mInPlay.emplace_back(*pThrown);
    if ((int)mInPlay.size() > mMostThrown)
    {
        if (objects::GameObject* pFirst = mInPlay.front().get(getWorld()))
        {
            getWorld().remove(*pFirst);
        }
        mInPlay.pop_front();
    }
    if (engine::SoundBank* pSounds = getWorld().getServices().pSounds)
    {
        pSounds->playAt("throw", from);
    }
    CORE_ASSERT((int)mInPlay.size() <= mMostThrown);
}

void Player::onDraw2D()
{
    mTouchControls.draw();
}
