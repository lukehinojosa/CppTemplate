#include "GalleryGame.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <engine/Conversions.h>
#include <engine/DrawSettings.h>
#include <engine/Frustum.h>
#include <engine/Input.h>
#include <engine/Tools.h>
#include <engine/Touch.h>

#include "core/Assert.h"

using engine::Key;
using engine::toCyclone;
using engine::toEngine;
using engine::Vector2;
using engine::Vector3;

namespace
{
    constexpr float DEADZONE = 0.2f;
    constexpr float MOUSE_TURN = 0.0025f; // Radians a pixel
    constexpr float TOUCH_TURN = 0.006f;
    constexpr float STICK_TURN = 2.5f; // Radians a second
    constexpr float WALK_SPEED = 2.4f;
    constexpr float RUN_SPEED = 5.0f;
    constexpr float EYE_HEIGHT = 1.66f;
    constexpr float SPIN_SECONDS = 14.0f;
    constexpr float HEADSET_TURN = 30.0f; // Degrees in each step, which is easier on the stomach than turning smoothly
    constexpr float TURN_AT = 0.7f;
    constexpr float TURN_AGAIN_AT = 0.4f;

    constexpr std::array<const char*, 10> LABELS = { "1  Sun",          "2  Lamps",       "3  Shadows",       "4  Baked light",
                                                     "5  Dark corners", "6  Reflections", "7  Screen effects",
                                                     "8  Ray tracing",  "9  Path tracing", "0  Quick bounced light" };
}

GalleryGame::GalleryGame(const engine::GameConfig& config, const core::Config& settings) : engine::Game(config), mSettings(settings)
{
    static_assert(LABELS.size() == PARTS);
    mIsOn.fill(true);
    mIsOn[(std::size_t)Part::RAYS] = config.quality.rays.hasShadows;
    mIsOn[(std::size_t)Part::QUICK_BOUNCES] = config.quality.rays.bounces == engine::Bounces::QUICK;
    mIsOn[(std::size_t)Part::PATHS] = false;
    mLook.exposure = settings.get("look.exposure", mLook.exposure);
    mLook.bloom = settings.get("look.bloom", mLook.bloom);
    mLook.contrast = settings.get("look.contrast", mLook.contrast);
    mLook.saturation = settings.get("look.saturation", mLook.saturation);
    mLook.warmth = settings.get("look.warmth", mLook.warmth);
    mLook.vignette = settings.get("look.vignette", mLook.vignette);
    mLook.grain = settings.get("look.grain", mLook.grain);
    CORE_ASSERT(mLook.exposure > 0.0f);
}

void GalleryGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the hall will look plain");
    }
    mLighting.shadowExtent = 13.0f;
    mSky.ground = { 118, 138, 98, 255 };
    addHud();
    if (!mLevel.load("assets/gallery.glb"))
    {
        engine::logWarning("Couldn't load the hall");
        return;
    }
    mLevel.addTo(mWorld);
    mLevel.addTo(mLighting.blockers);
    mVisitor.addTo(mWorld);
    const engine::LevelObject* pStart = mLevel.find("start");
    CORE_ASSERT(pStart != nullptr);
    mNext = pStart != nullptr ? pStart->getPosition() : Vector3{};
    mLast = mNext;
    mVisitor.setFeet(toCyclone(mNext));
    mEyes.distance = 0.0f;
    mEyes.pitch = 0.02f;
    mEyes.yaw = 0.12f;
    CORE_ASSERT(mLevel.getBakedLight().isLoaded());
}

void GalleryGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mVisitor.removeFrom(mWorld);
    mLevel.removeFrom(mWorld);
    mLevel.unload();
    mSky.unload();
    mLighting.unload();
}

bool GalleryGame::canUse(std::size_t part)
{
    CORE_ASSERT(part < PARTS);
    return (part != (std::size_t)Part::RAYS && part != (std::size_t)Part::PATHS && part != (std::size_t)Part::QUICK_BOUNCES) || engine::Lighting::canFollowRays();
}

void GalleryGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    mPanel = mHud.addPanel();
    mHud.setAnchor(mPanel, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    for (std::size_t i = 0; i < PARTS; i++)
    {
        mSwitches[i] = mHud.addSwitch(mPanel, LABELS[i], mIsOn[i]);
        mHud.setEnabled(mSwitches[i], canUse(i));
    }
    mHint = mHud.addText(mPanel, "Click to look around, Escape to let go, Tab to hide this", "hint");
    mHud.setUsesKeys(false);
    CORE_ASSERT(mPanel != ui::ROOT);
    CORE_ASSERT(mSwitches.back() != ui::ROOT);
}

void GalleryGame::readControls(float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    mTouchControls.update();
    if (engine::isMousePressed(engine::MouseButton::LEFT) && !mHud.isHovered(mPanel) && !mTouchControls.isVisible() && !getHeadset().isShown() &&
        engine::getMousePosition().x > 340.0f)
    {
        engine::lockMouse(true);
    }
    if (engine::isKeyPressed(Key::ESCAPE))
    {
        engine::lockMouse(false);
    }
    const auto push = [](Key more, Key less) { return (engine::isKeyDown(more) ? 1.0f : 0.0f) - (engine::isKeyDown(less) ? 1.0f : 0.0f); };
    mWalk = Vector2{ push(Key::D, Key::A), push(Key::S, Key::W) } + mTouchControls.getStick();
    Vector2 look = engine::touch().drag() * TOUCH_TURN;
    look += engine::isMouseLocked() ? engine::getMouseMovement() * MOUSE_TURN : Vector2{};
    const engine::InputSystem& input = getInput();
    const int pad = input.getFirstGamepad();
    if (pad >= 0)
    {
        mWalk += input.getStick(pad, engine::Stick::LEFT, DEADZONE);
        look += input.getStick(pad, engine::Stick::RIGHT, DEADZONE) * (STICK_TURN * dt);
    }
    if (getHeadset().isShown())
    {
        // Towards where they look, rather than where their space faces
        const float turn = engine::getYaw(getHeadset().getHeadInSpace());
        mWalk = { mWalk.x * std::cos(turn) + mWalk.y * std::sin(turn), mWalk.y * std::cos(turn) - mWalk.x * std::sin(turn) };
        look = {};
    }
    mEyes.look(look);
    mIsRunning = engine::isKeyDown(Key::LEFT_SHIFT);
    CORE_ASSERT(std::isfinite(mWalk.x + mWalk.y));
}

void GalleryGame::readSwitches()
{
    for (std::size_t i = 0; i < PARTS; i++)
    {
        if (engine::isKeyPressed((Key)((int)Key::ZERO + ((int)i + 1) % 10)) && canUse(i))
        {
            mHud.setOn(mSwitches[i], !mHud.isOn(mSwitches[i]));
        }
        mNeedsReflections = mNeedsReflections || mIsOn[i] != mHud.isOn(mSwitches[i]);
        mIsOn[i] = mHud.isOn(mSwitches[i]);
    }
    if (engine::isKeyPressed(Key::TAB))
    {
        mHud.setVisible(mPanel, !mHud.isVisible(mPanel));
    }
    // There's less room in a headset, and no mouse or keys
    const bool isInHeadset = getHeadset().isShown();
    mHud.setVisible(mHint, !isInHeadset);
    for (std::size_t i = 0; i < PARTS; i++)
    {
        mHud.setVisible(mSwitches[i], !isInHeadset || canUse(i));
    }
    CORE_ASSERT(mPanel != ui::ROOT);
}

void GalleryGame::onFixedUpdate(double dt)
{
    CORE_ASSERT(dt > 0.0);
    if (mLevel.getObjects().empty())
    {
        return;
    }
    // Paths take a while to add up, and only while nothing moves
    mSpin = std::fmod(mSpin + (isOn(Part::PATHS) ? 0.0f : (float)dt / SPIN_SECONDS), 1.0f);
    const engine::Quaternion turn = engine::fromAxisAngle(normalize(Vector3{ 0.2f, 1.0f, 0.1f }), mSpin * 2.0f * std::numbers::pi_v<float>);
    for (engine::LevelObject& object : mLevel.getObjects())
    {
        if (object.kind == "spin" && object.pBody != nullptr)
        {
            mLevel.carry(object, object.getStart(), turn, (float)dt);
        }
    }
    const float speed = mIsRunning ? RUN_SPEED : WALK_SPEED;
    mVisitor.move(mWorld, toCyclone(mEyes.getWalk(mWalk) * speed), (cyclone::real)dt);
    mWorld.runPhysics((cyclone::real)dt);
    mLevel.afterStep();
    mLast = mNext;
    mNext = toEngine(mVisitor.getFeet());
    CORE_ASSERT(std::isfinite(mNext.x + mNext.y + mNext.z));
}

void GalleryGame::placeInHeadset(Vector3 feet)
{
    const engine::Headset& headset = getHeadset();
    CORE_ASSERT(headset.isShown());
    const float stick = headset.getHand(engine::Hand::RIGHT).stick.x;
    if (std::abs(stick) > TURN_AT && !mHasTurned)
    {
        mEyes.yaw += engine::toRadians(stick > 0.0f ? -HEADSET_TURN : HEADSET_TURN);
        mHasTurned = true;
    }
    mHasTurned = mHasTurned && std::abs(stick) > TURN_AGAIN_AT;
    if (!mIsInHeadset)
    {
        // Wherever they happen to be facing in their room is forward
        mEyes.yaw -= engine::getYaw(headset.getHeadInSpace());
    }
    if (!mIsInHeadset || headset.wasRecentred())
    {
        const Vector3 head = headset.getHeadInSpace().position;
        mHeadAtStart = { head.x, 0.0f, head.z };
        mIsInHeadset = true;
    }
    const engine::Quaternion yaw = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mEyes.yaw);
    engine::Camera3D& camera = getCamera();
    camera.position = feet - rotate(mHeadAtStart, yaw);
    camera.target = camera.position + rotate({ 0.0f, 0.0f, -1.0f }, yaw);
    camera.up = { 0.0f, 1.0f, 0.0f };
    CORE_ASSERT(std::isfinite(camera.position.x + camera.position.z));
}

void GalleryGame::placeCamera(float dt, float alpha)
{
    CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
    const Vector3 feet = lerp(mLast, mNext, alpha);
    engine::Camera3D& camera = getCamera();
    if (getHeadset().isShown())
    {
        placeInHeadset(feet);
        return;
    }
    mIsInHeadset = false;
    const cyclone::QueryFilter others = { .pIgnore = &mVisitor.getBody() };
    mEyes.update(camera, feet + Vector3{ 0.0f, EYE_HEIGHT, 0.0f }, dt, mWorld, others);
    CORE_ASSERT(distance(camera.position, camera.target) > 0.0f);
}

void GalleryGame::onUpdate(double frameDt, double alpha)
{
    CORE_ASSERT(frameDt >= 0.0);
    const float dt = (float)frameDt;
    readControls(dt);
    mHud.update(getInput(), dt);
    readSwitches();
    mLevel.update((float)alpha);
    placeCamera(dt, (float)alpha);
    setUpGraphics();
    CORE_ASSERT(mLighting.lights.size() <= mLevel.getLights().size());
}

void GalleryGame::setUpGraphics()
{
    mLevel.setUpLights(mLighting);
    if (!isOn(Part::SUN))
    {
        mLighting.sun.intensity = 0.0f;
    }
    if (!isOn(Part::LAMPS))
    {
        mLighting.lights.clear();
    }
    if (!isOn(Part::BAKED_LIGHT))
    {
        mLighting.pBakedLight = nullptr;
    }
    mLighting.shadowsEnabled = isOn(Part::SHADOWS);
    const bool hasRays = isOn(Part::RAYS);
    // The finer way comes along with the other rays, unless the settings file says otherwise
    const engine::RayParts& asked = getQuality().rays;
    const bool isFine = hasRays ? !asked.hasShadows || asked.bounces != engine::Bounces::NONE : !asked.hasShadows && asked.bounces == engine::Bounces::FINE;
    const engine::Bounces bounces = isOn(Part::QUICK_BOUNCES) ? engine::Bounces::QUICK : isFine ? engine::Bounces::FINE : engine::Bounces::NONE;
    mLighting.rays = { .hasShadows = hasRays, .hasReflections = hasRays && isOn(Part::REFLECTIONS), .bounces = bounces };
    getLook() = isOn(Part::EFFECTS) ? mLook : engine::ScreenLook{ .exposure = mLook.exposure, .bloom = 0.0f };
    mLighting.exposure = getQuality().hasScreenEffects ? 1.0f : mLook.exposure;
    CORE_ASSERT(mLighting.exposure > 0.0f);
    CORE_ASSERT(mLighting.sun.intensity >= 0.0f);
}

void GalleryGame::drawSolids(const engine::Frustum* pSeen)
{
    CORE_ASSERT(pSeen != nullptr);
    engine::setBlend(engine::Blend::NONE);
    mLevel.draw(mLighting, pSeen);
    engine::setBlend(engine::Blend::NORMAL);
    CORE_ASSERT(mLighting.getShader().isLoaded());
}

void GalleryGame::onRenderOffscreen()
{
    CORE_ASSERT(getQuality().lightsAtOnce >= 0);
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.setLightShadowMapSize(getQuality().lightShadowMapSize);
    mLighting.lightsAtOnce = getQuality().lightsAtOnce;
    mLighting.surroundings = mSky.getSurroundings(mLighting.sun.direction);
    mLighting.shadowPages = getQuality().shadowPages;
    mLighting.renderShadows(getWholeView(), {}, [this]() { drawSolids(&mLighting.getCasterFrustum()); });
    const bool hasNooks = getQuality().hasNooks && isOn(Part::NOOKS);
    mLighting.renderNooks(hasNooks ? getMainView() : engine::View{}, [this]() { drawSolids(&mLighting.getCasterFrustum()); });
    mLighting.renderRays(getDrawnViews(), [this]() { drawSolids(&mLighting.getCasterFrustum()); });
    if (isOn(Part::PATHS))
    {
        mLighting.renderPaths(getMainView(), [this]() { drawSolids(&mLighting.getCasterFrustum()); });
    }
    if (mNeedsReflections)
    {
        mLighting.setReflectionSize(isOn(Part::REFLECTIONS) ? getQuality().reflectionSize : 0);
        mLighting.renderReflections(mLevel.getRooms(), [this](const engine::View& view) { drawAll(view); });
        mNeedsReflections = false;
    }
    CORE_ASSERT(!mLighting.isCasting());
}

void GalleryGame::onDraw3D()
{
    drawAll(getView());
}

void GalleryGame::drawAll(const engine::View& view)
{
    CORE_ASSERT(view.projection.m0 != 0.0f);
    CORE_ASSERT(!mLighting.isCasting());
    if (isOn(Part::PATHS) && mLighting.hasPaths(view))
    {
        mSky.draw(mLighting.sun.direction);
        mLighting.drawPaths(view);
        return;
    }
    mLighting.apply(view);
    const engine::Frustum seen(view.view * view.projection);
    drawSolids(&seen);
    mSky.draw(mLighting.sun.direction);
}

void GalleryGame::onDraw2D()
{
    mHud.draw();
    mTouchControls.draw();
}
