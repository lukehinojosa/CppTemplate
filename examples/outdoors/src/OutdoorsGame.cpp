#include "OutdoorsGame.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>

#include <core/Config.h>
#include <engine/DrawSettings.h>
#include <engine/Input.h>
#include <engine/Tools.h>

#include "core/Assert.h"

using engine::Key;
using engine::Vector3;

namespace
{
    constexpr int PICTURE_SKY = 1;
    constexpr float LOWEST_EYE = 0.6f; // Above the ground
    constexpr float FURTHEST_FOG = 20000.0f; // Metres it can be seen through, at either end of the slider
    constexpr float NEAREST_FOG = 60.0f;
    constexpr float SUN_AT_NOON = 3.0f;
    constexpr float PANEL_WIDTH = 430.0f;
    constexpr std::array<float, 4> NEAR_SHADOWS = { 70.0f, 36.0f, 14.0f, 14.0f }; // With fewer cascades, the sharpest has to reach further
    constexpr float FAR_SHADOWS = 420.0f;
    constexpr float EDGE = 300.0f; // As far as the camera goes
}

void OutdoorsGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    if (!mPicture.load("assets/day.hdr"))
    {
        engine::logWarning("Couldn't read the picture of a sky, so there's only the made-up one");
    }
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.shadowReach = FAR_SHADOWS;
    mLighting.pWind = &mWind;
    mSky.ground = { 96, 112, 78, 255 };
    mSky.nightZenith = { 18, 26, 52, 255 };
    mSky.nightHorizon = { 44, 58, 92, 255 };
    mValley.build(mLighting, getQuality().hasPlainLight);
    mLighting.lights.resize(1);
    addEffects();
    if (!mNoise.start())
    {
        engine::logWarning("No sound, so the wind can't be heard");
    }
    addHud();
    const float yaw = engine::toRadians(mStart.yaw);
    const float pitch = engine::toRadians(mStart.pitch);
    engine::Camera3D& camera = getCamera();
    camera.position = mStart.eye + Vector3{ 0.0f, mValley.getHeight(mStart.eye.x, mStart.eye.z), 0.0f };
    camera.target = camera.position + Vector3{ -std::sin(yaw) * std::cos(pitch), std::sin(pitch), -std::cos(yaw) * std::cos(pitch) };
    CORE_ASSERT(mLighting.lights.size() == 1);
    CORE_ASSERT(mPanel != ui::ROOT);
}

void OutdoorsGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mNoise.stop();
    mEffects.unload();
    mValley.unload();
    mSky.unload();
    mPicture.unload();
    mLighting.unload();
}

void OutdoorsGame::addEffects()
{
    engine::ParticleSettings leaves;
    leaves.picture = "leaf.png";
    leaves.isGlowing = false;
    leaves.rate = 9.0f;
    leaves.life = { 5.0f, 9.0f };
    leaves.speed = { 0.1f, 0.6f };
    leaves.size = { 0.07f, 0.14f };
    leaves.radius = 20.0f;
    leaves.lift = -0.35f;
    leaves.drag = 0.8f;
    leaves.swirl = 1.1f;
    leaves.wind = 0.8f;
    leaves.spin = 240.0f;
    leaves.bounce = 0.0f;
    leaves.shade = 0.8f;
    leaves.colors = { engine::Color{ 190, 140, 50, 255 }, engine::Color{ 170, 96, 40, 255 }, engine::Color{ 130, 80, 40, 255 } };
    mEffects.addEffect("leaves", { leaves });
    // Thick enough that a gale doesn't pull it apart
    engine::ParticleSettings smoke;
    smoke.picture = "smoke";
    smoke.isGlowing = false;
    smoke.rate = 55.0f;
    smoke.radius = 0.3f;
    smoke.life = { 3.5f, 5.5f };
    smoke.speed = { 0.5f, 1.0f };
    smoke.size = { 0.5f, 0.8f };
    smoke.grow = 5.0f;
    smoke.spread = 12.0f;
    smoke.lift = 0.25f;
    smoke.swirl = 0.5f;
    smoke.wind = 0.8f;
    smoke.spin = 25.0f;
    smoke.fadeIn = 0.1f;
    smoke.fadeOut = 0.85f;
    smoke.shade = 0.85f;
    smoke.colors = { engine::Color{ 95, 92, 90, 90 }, engine::Color{ 130, 128, 126, 60 }, engine::Color{ 155, 153, 151, 35 } };
    mEffects.addEffect("campfire smoke", { smoke });
    mEffects.load(core::Config{}, "assets");
    mEffects.setWind(&mWind);
    mEffects.setFloor([this](Vector3 place) { return mValley.getHeight(place.x, place.z); });
    mEffects.start("fire", mValley.getFire());
    mEffects.start("campfire smoke", mValley.getFire() + Vector3{ 0.0f, 0.9f, 0.0f });
    mLeaves = mEffects.start("leaves", {});
    CORE_ASSERT(mLeaves.id != 0);
    CORE_ASSERT(mEffects.hasEffect("leaves"));
}

void OutdoorsGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    mPanel = mHud.addPanel();
    mHud.setAnchor(mPanel, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    mHud.setSize(mPanel, { PANEL_WIDTH, 0.0f });
    mSkies = mHud.addPicker(mPanel, "Sky", { "Made up", "Picture" }, mPicture.isLoaded() ? std::clamp(mStart.sky, 0, PICTURE_SKY) : 0);
    mTime = mHud.addSlider(mPanel, "Time of day", { 0.0f, 24.0f, 0.25f, 2, " h" }, mStart.time);
    mFog = mHud.addSlider(mPanel, "Fog", { 0.0f, 100.0f, 1.0f, 0, "%" }, mStart.fog * 100.0f);
    mFogHeight = mHud.addSlider(mPanel, "Fog's height", { 2.0f, 200.0f, 2.0f, 0, " m" }, mStart.fogHeight);
    mPaths = mHud.addSwitch(mPanel, "Path tracing, holding still", mStart.hasPaths && engine::Lighting::canFollowRays());
    mHud.setVisible(mPaths, engine::Lighting::canFollowRays());
    mHint = mHud.addText(mPanel, "Hold right mouse to look, WASD to fly, Tab to hide these", "hint");
    mWindPanel = mHud.addPanel();
    mHud.setAnchor(mWindPanel, ui::Anchor::TOP_RIGHT, { 20.0f, 20.0f });
    mHud.setSize(mWindPanel, { PANEL_WIDTH, 0.0f });
    mSpeed = mHud.addSlider(mWindPanel, "Wind", { 0.0f, 24.0f, 0.5f, 1, " m/s" }, mStart.wind);
    mHeading = mHud.addSlider(mWindPanel, "Blows towards", { 0.0f, 360.0f, 5.0f, 0, " deg" }, mStart.heading);
    mGusts = mHud.addSlider(mWindPanel, "Gusts", { 0.0f, 100.0f, 5.0f, 0, "%" }, mStart.gusts * 100.0f);
    mVolume = mHud.addSlider(mWindPanel, "Wind noise", { 0.0f, 100.0f, 5.0f, 0, "%" }, 60.0f);
    mHud.setUsesKeys(false);
    mHud.setVisible(mPanel, mStart.showsPanel);
    mHud.setVisible(mWindPanel, mStart.showsPanel);
    getHeadsetPanel().setMenuButton(engine::PanelButton::TOGGLES);
    CORE_ASSERT(mSkies != ui::ROOT);
    CORE_ASSERT(mPaths != ui::ROOT);
}

void OutdoorsGame::setSun()
{
    const bool hasPicture = mHud.getChoice(mSkies) == PICTURE_SKY && mPicture.isLoaded();
    mSky.setPicture(hasPicture ? &mPicture : nullptr);
    mHud.setVisible(mTime, !hasPicture);
    if (hasPicture)
    {
        CORE_ASSERT(mPicture.hasSun());
        mLighting.sun.direction = mSky.getPictureSun();
        mLighting.sun.color = mPicture.getSun().color;
        mLighting.sun.intensity = mPicture.getSun().intensity;
        return;
    }
    const float angle = (mHud.getValue(mTime) - 6.0f) / 24.0f * 2.0f * std::numbers::pi_v<float>;
    const Vector3 sun = normalize(Vector3{ std::cos(angle) * 0.9f, std::sin(angle), -0.45f });
    const float day = std::clamp(sun.y * 5.0f, 0.0f, 1.0f);
    const float gold = std::clamp(sun.y * 2.2f, 0.0f, 1.0f);
    mLighting.sun.direction = sun;
    mLighting.sun.color = { 255, (unsigned char)(150.0f + 98.0f * gold), (unsigned char)(80.0f + 152.0f * gold), 255 };
    mLighting.sun.intensity = SUN_AT_NOON * day;
    CORE_ASSERT(std::isfinite(angle));
}

void OutdoorsGame::setFog()
{
    const float amount = mHud.getValue(mFog) / 100.0f;
    CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
    engine::Fog& fog = mLighting.fog;
    fog.visibility = amount > 0.0f ? FURTHEST_FOG * std::pow(NEAREST_FOG / FURTHEST_FOG, amount) : 0.0f;
    fog.height = mHud.getValue(mFogHeight);
    fog.floor = mValley.getHeight(0.0f, 0.0f);
    CORE_ASSERT(fog.height > 0.0f);
}

void OutdoorsGame::readHud()
{
    if (engine::isKeyPressed(Key::TAB))
    {
        mHud.setVisible(mPanel, !mHud.isVisible(mPanel));
        mHud.setVisible(mWindPanel, mHud.isVisible(mPanel));
    }
    const bool isMenuDown = getHeadset().isShown() && getHeadset().getHand(engine::Hand::RIGHT).upperButton;
    if (isMenuDown && !mWasMenuDown)
    {
        getHeadsetPanel().setShown(!getHeadsetPanel().isShown());
    }
    mWasMenuDown = isMenuDown;
    mHud.setVisible(mHint, !getHeadset().isShown());
    const float heading = engine::toRadians(mHud.getValue(mHeading));
    mWind.direction = { std::cos(heading), 0.0f, std::sin(heading) };
    mWind.speed = mHud.getValue(mSpeed);
    mWind.gusts = mHud.getValue(mGusts) / 100.0f;
    CORE_ASSERT(mWind.speed >= 0.0f);
    CORE_ASSERT(mWind.gusts <= 1.0f);
}

void OutdoorsGame::moveCamera(float dt)
{
    engine::Camera3D& camera = getCamera();
    CORE_ASSERT(dt >= 0.0f);
    const bool isInHeadset = getHeadset().isShown();
    if (isInHeadset)
    {
        mFlyCamera.updateInHeadset(camera, getHeadset(), dt);
    }
    else
    {
        mFlyCamera.update(camera, dt, mTouchControls.getStick());
    }
    // Over the ground, whichever way they fly. A player in a headset stands on it, as their own height is added.
    Vector3 place = { std::clamp(camera.position.x, -EDGE, EDGE), camera.position.y, std::clamp(camera.position.z, -EDGE, EDGE) };
    place.y = std::max(place.y, mValley.getHeight(place.x, place.z) + (isInHeadset ? 0.0f : LOWEST_EYE));
    camera.target += place - camera.position;
    camera.position = place;
    CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
}

void OutdoorsGame::blow(float dt)
{
    const engine::Camera3D& camera = getCamera();
    const Vector3 right = normalize(cross(normalize(camera.target - camera.position), camera.up));
    CORE_ASSERT(dt >= 0.0f);
    mWind.update(dt);
    mValley.update(mWind, dt);
    const Vector3 air = mWind.getAt(camera.position);
    mNoise.update(air, right, mHud.getValue(mVolume) / 100.0f);
    // Leaves come from upwind, so they blow past
    mEffects.move(mLeaves, camera.position + Vector3{ 0.0f, 2.5f, 0.0f } - air * 2.0f);
    mFlicker = std::fmod(mFlicker + dt, 1000.0f);
    engine::Light& fire = mLighting.lights.front();
    fire.position = mValley.getFire() + Vector3{ 0.0f, 0.6f, 0.0f };
    fire.color = { 255, 150, 70, 255 };
    fire.intensity = 3.0f + 0.7f * std::sin(mFlicker * 11.0f) + 0.5f * std::sin(mFlicker * 17.3f);
    fire.range = 18.0f;
    mEffects.update(dt);
    CORE_ASSERT(fire.intensity > 0.0f);
}

void OutdoorsGame::onUpdate(double frameDt, double alpha)
{
    const float dt = (float)frameDt;
    CORE_ASSERT(frameDt >= 0.0);
    CORE_ASSERT(alpha >= 0.0 && alpha <= 1.0);
    mHud.update(getInput(), dt);
    mTouchControls.update();
    readHud();
    moveCamera(dt);
    setSun();
    setFog();
    // Following light round adds up over many frames, so it needs everything to keep still
    blow(mHud.isOn(mPaths) ? 0.0f : dt);
}

void OutdoorsGame::onRenderOffscreen()
{
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.shadowCascades = getQuality().shadowCascades;
    mLighting.shadowExtent = NEAR_SHADOWS[(std::size_t)std::clamp(mLighting.shadowCascades, 1, 4) - 1];
    mLighting.lightsAtOnce = getQuality().lightsAtOnce;
    mLighting.setReflectionSize(std::min(getQuality().reflectionSize, 512)); // The sky has no small things in it
    mSky.light(mLighting);
    mEffects.setFog(mLighting.fog, mLighting.sun.direction);
    const Vector3 light = mLighting.surroundings.above + engine::toLight(mLighting.sun.color, mLighting.sun.intensity) * 0.3f;
    const auto toShown = [](float amount) { return (unsigned char)(std::pow(std::clamp(amount, 0.0f, 1.0f), 1.0f / 2.2f) * 255.0f); };
    mEffects.setSurroundings({ toShown(light.x), toShown(light.y), toShown(light.z), 255 });
    const auto drawSolids = [this]() { mValley.draw(mLighting); };
    mLighting.renderShadows(getCamera().position, drawSolids);
    mLighting.renderNooks(getQuality().hasNooks ? getMainView() : engine::View{}, drawSolids);
    if (mHud.isOn(mPaths))
    {
        mLighting.renderPaths(getMainView(), drawSolids);
    }
    CORE_ASSERT(!mLighting.isCasting());
    CORE_ASSERT(mLighting.fog.height > 0.0f);
}

void OutdoorsGame::onDraw3D()
{
    const engine::View& view = getView();
    CORE_ASSERT(!mLighting.isCasting());
    if (mHud.isOn(mPaths) && mLighting.hasPaths(view))
    {
        mSky.draw(view, mLighting.sun.direction, mLighting.fog);
        mLighting.drawPaths(view);
    }
    else
    {
        mLighting.apply(view);
        engine::setBlend(engine::Blend::NONE);
        mValley.draw(mLighting);
        engine::setBlend(engine::Blend::NORMAL);
        mSky.draw(view, mLighting.sun.direction, mLighting.fog);
    }
    mEffects.draw(view);
    CORE_ASSERT(mLighting.getShader().isLoaded());
}

void OutdoorsGame::onDraw2D()
{
    mHud.draw();
    mTouchControls.draw();
}
