#include <algorithm>
#include <cmath>

#include <engine/Conversions.h>
#include <engine/DrawSettings.h>
#include <engine/Frustum.h>
#include <engine/Input.h>
#include <engine/PhysicsGizmos.h>
#include <engine/Tools.h>
#include <engine/Touch.h>

#include "PlaygroundGame.h"
#include "core/Assert.h"

// The playground's controls and what it draws
using engine::LevelObject;
using engine::Vector2;
using engine::Vector3;

namespace
{
    constexpr float DEADZONE = 0.2f;
    constexpr float MOUSE_TURN = 0.0028f; // Radians a pixel
    constexpr float TOUCH_TURN = 0.006f;
    constexpr float STICK_TURN = 2.8f; // Radians a second
    constexpr float LABEL_REACH = 12.0f;

    Vector2 readKeys()
    {
        using engine::isKeyDown;
        using engine::Key;
        const float across = (isKeyDown(Key::D) ? 1.0f : 0.0f) - (isKeyDown(Key::A) ? 1.0f : 0.0f);
        const float back = (isKeyDown(Key::S) ? 1.0f : 0.0f) - (isKeyDown(Key::W) ? 1.0f : 0.0f);
        return { across, back };
    }
}

Wishes PlaygroundGame::readControls(float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    if (engine::isMousePressed(engine::MouseButton::LEFT) && !mTouchControls.isVisible() && !getHeadset().isShown())
    {
        engine::lockMouse(true);
    }
    if (engine::isKeyPressed(engine::Key::ESCAPE))
    {
        engine::lockMouse(false);
    }
    Wishes wishes;
    const engine::InputSystem& input = getInput();
    mTouchControls.update();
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
    if (getHeadset().isShown())
    {
        // Towards where they look, rather than where their space faces
        const float turn = engine::getYaw(getHeadset().getHead()) - engine::getYaw({ {}, engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, getHeadset().getSpace().yaw) });
        const Vector2 walk = wishes.walk;
        wishes.walk = { walk.x * std::cos(turn) + walk.y * std::sin(turn), walk.y * std::cos(turn) - walk.x * std::sin(turn) };
        wishes.look = {};
    }
    wishes.isRunning = mBindings.isDown(input, "run") || length(mTouchControls.getStick()) > 0.95f;
    wishes.hasWaved = mBindings.isPressed(input, "wave");
    wishes.isCrouching = mBindings.isDown(input, "crouch");
    wishes.hasJumped = mBindings.isPressed(input, "jump") || mTouchControls.isPressed(mJumpButton);
    CORE_ASSERT(std::isfinite(wishes.walk.x + wishes.walk.y));
    return wishes;
}

void PlaygroundGame::useButtons()
{
    CORE_ASSERT(mJumpButton != mThrowButton);
    const engine::InputSystem& input = getInput();
    const bool isTriggerDown = getHeadset().isShown() && getHeadset().getHand(engine::Hand::RIGHT).trigger > 0.6f;
    const bool hasClicked = engine::isMouseLocked() && engine::isMousePressed(engine::MouseButton::RIGHT);
    if (mBindings.isPressed(input, "throw") || mTouchControls.isPressed(mThrowButton) || hasClicked || (isTriggerDown && !mWasTriggerDown))
    {
        throwBall();
    }
    mWasTriggerDown = isTriggerDown;
    if (mBindings.isPressed(input, "jump") && mPlayer.getCharacter().isOnGround())
    {
        mSounds.playAt("jump", mPlayer.getFeet());
    }
    if (mBindings.isPressed(input, "view"))
    {
        mPlayer.switchView();
    }
    if (mBindings.isPressed(input, "gizmos") || mTouchControls.isPressed(mGizmoButton))
    {
        getGizmos().setShown(!getGizmos().isShown());
    }
    if (mBindings.isPressed(input, "again"))
    {
        startLevel();
    }
    CORE_ASSERT(mNextBall < mBalls.size());
}

void PlaygroundGame::updateHud(float dt)
{
    CORE_ASSERT(mCoinsFound <= mCoinsInAll);
    mHud.setText(mCoinText, engine::format("%d / %d", mCoinsFound, mCoinsInAll).c_str());
    mHud.setValue(mCoinBar, mCoinsInAll > 0 ? (float)mCoinsFound / (float)mCoinsInAll : 0.0f);
    mHud.setVisible(mHelp, !engine::isMouseLocked() && !mTouchControls.isVisible() && !getHeadset().isShown());
    mHud.update(getInput(), dt);
}

void PlaygroundGame::showGizmos()
{
    engine::Gizmos& gizmos = getGizmos();
    if (!gizmos.isShown())
    {
        return;
    }
    engine::PhysicsGizmoSettings settings;
    settings.around = mPlayer.getFeet();
    showPhysics(gizmos, mWorld, settings);
    gizmos.lights(mLighting, mPlayer.getMiddle());
    for (const LevelObject& object : mLevel.getObjects())
    {
        if (!object.kind.empty() && !object.isHidden && distance(object.getPosition(), mPlayer.getFeet()) < LABEL_REACH)
        {
            gizmos.label(object.getPosition() + Vector3{ 0.0f, 0.6f, 0.0f }, object.kind.c_str(), engine::WHITE, { .isOnTop = true });
            gizmos.axes(object.place, 0.5f);
        }
    }
    // What's ahead, and which way the surface there faces
    const Vector3 from = mPlayer.getMiddle() + Vector3{ 0.0f, 0.6f, 0.0f };
    const cyclone::WorldHit hit = mWorld.castRay(engine::toCyclone(from), engine::toCyclone(mPlayer.getForward()), 30, mPlayer.getOthers());
    CORE_ASSERT(hit.distance >= 0);
    if (hit.isHit())
    {
        const Vector3 place = engine::toEngine(hit.point);
        gizmos.line(from, place, engine::MAGENTA);
        gizmos.arrow(place, place + engine::toEngine(hit.normal) * 0.6f, engine::MAGENTA, { .isOnTop = true });
    }
    CORE_ASSERT(gizmos.countLines() <= engine::Gizmos::MOST_LINES);
}

void PlaygroundGame::drawSolids(const engine::Frustum* pSeen)
{
    CORE_ASSERT(mBallMesh.isLoaded());
    engine::setBlend(engine::Blend::NONE); // Everything here is solid
    mLevel.draw(mLighting, pSeen);
    for (const Ball& ball : mBalls)
    {
        if (ball.isInPlay)
        {
            const engine::Matrix place = engine::makeTranslation(lerp(ball.last, ball.next, mAlpha));
            engine::drawMesh(mBallMesh, place, { &mLighting.getShader(), { 240, 130, 60, 255 } });
        }
    }
    mPlayer.draw(mLighting);
    engine::setBlend(engine::Blend::NORMAL);
    CORE_ASSERT(mAlpha >= 0.0f && mAlpha <= 1.0f);
}

void PlaygroundGame::onRenderOffscreen()
{
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.shadowPages = getQuality().shadowPages;
    mLighting.setLightShadowMapSize(getQuality().lightShadowMapSize);
    mLighting.lightsAtOnce = getQuality().lightsAtOnce;
    mLighting.surroundings = mSky.getSurroundings(mLighting.sun.direction);
    mLighting.renderShadows(getWholeView(), mPlayer.getFeet(), [this]() { drawSolids(&mLighting.getCasterFrustum()); });
    mLighting.renderNooks(getQuality().hasNooks ? getMainView() : engine::View{}, [this]() { drawSolids(&mLighting.getCasterFrustum()); });
    mLighting.rays = getQuality().rays;
    mLighting.renderRays(getDrawnViews(), [this]() { drawSolids(&mLighting.getCasterFrustum()); });
}

void PlaygroundGame::onDraw3D()
{
    const engine::View& view = getView();
    CORE_ASSERT(view.projection.m0 != 0.0f);
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.apply(view);
    const engine::Frustum seen(view.view * view.projection);
    drawSolids(&seen);
    mSky.draw(mLighting.sun.direction);
    mEffects.setSurroundings({ 235, 235, 240, 255 });
    mEffects.draw(view);
}

void PlaygroundGame::onDraw2D()
{
    mHud.draw();
    mTouchControls.draw();
}
