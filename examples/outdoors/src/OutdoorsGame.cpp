#include "OutdoorsGame.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdio>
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
    constexpr int REAL_AIR = 0;
    constexpr int PICTURE_SKY = 2;
    constexpr std::size_t HAZE = 1; // Which of the layers of Earth's air it is
    constexpr float HIGHEST = 400000.0f; // Metres, where space stations are
    constexpr float HIGH_WIND_TURN = 30.0f; // Degrees
    constexpr float HIGHEST_LEAF = 60.0f;
    constexpr float LOWEST_EYE = 0.6f; // Above the ground
    constexpr float FURTHEST_FOG = 20000.0f; // Metres it can be seen through, at either end of the slider
    constexpr float NEAREST_FOG = 60.0f;
    constexpr float FOG_FADES = 1000.0f; // Metres up where it starts to go
    constexpr float SUN_AT_NOON = 3.0f;
    constexpr float PANEL_WIDTH = 430.0f;
    constexpr std::array<float, 4> NEAR_SHADOWS = { 70.0f, 36.0f, 14.0f, 14.0f }; // With fewer cascades, the sharpest has to reach further
    constexpr float FAR_SHADOWS = 420.0f;
    constexpr float EDGE = 300.0f; // As far as the camera goes without flying
    constexpr float FURTHEST = 2000000.0f; // And with
    constexpr float VALLEY_HEIGHT = 30.0f; // Over the sea

    constexpr float FASTEST = 3400.0f; // Metres a second, which is ten times as fast as sound near the ground
    constexpr float SOUND = 340.0f;
    constexpr float CLIMB = 5000.0f; // Metres up the first slider goes, and the other from there to space
    constexpr int COMPASS = 8; // How many ways there are to fly, before the one for where they look
    constexpr float WIDER = 1.35f; // What's seen at full speed

    float toSpeed(float slider)
    {
        const float part = slider / 100.0f;
        CORE_ASSERT(part >= 0.0f);
        return FASTEST * part * part * part;
    }

    // The slider for it goes up slowly at first
    float toHeight(float slider)
    {
        const float part = slider / 100.0f;
        CORE_ASSERT(part >= 0.0f);
        return HIGHEST * part * part * part * part;
    }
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
    mAir = engine::makeEarthAir();
    mAir.ground = engine::toLight(mSky.ground);
    addWinds();
    setFloors();
    mClouds.layers = { engine::makeHeapClouds(), engine::makeWispClouds() };
    mLighting.lights.resize(1);
    addEffects();
    mValley.addTo(mNoise);
    if (!mNoise.start(getAudio()))
    {
        engine::logWarning("No sound, so the wind can't be heard");
    }
    addHud();
    const float yaw = engine::toRadians(mStart.yaw);
    const float pitch = engine::toRadians(mStart.pitch);
    goToStart({ -std::sin(yaw) * std::cos(pitch), std::sin(pitch), -std::cos(yaw) * std::cos(pitch) });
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
    leaves.colors = engine::spreadColors(std::array{ engine::Color{ 190, 140, 50, 255 }, engine::Color{ 170, 96, 40, 255 }, engine::Color{ 130, 80, 40, 255 } });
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
    smoke.sizes = engine::growTo(5.0f);
    smoke.spread = 12.0f;
    smoke.lift = 0.25f;
    smoke.swirl = 0.5f;
    smoke.wind = 0.8f;
    smoke.spin = 25.0f;
    smoke.fadeIn = 0.1f;
    smoke.fadeOut = 0.85f;
    smoke.shade = 0.85f;
    smoke.colors = engine::spreadColors(std::array{ engine::Color{ 95, 92, 90, 90 }, engine::Color{ 130, 128, 126, 60 }, engine::Color{ 155, 153, 151, 35 } });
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
    mSkies = mHud.addPicker(mPanel, "Sky", { "Real air", "Made up", "Picture" }, mPicture.isLoaded() || mStart.sky < PICTURE_SKY ? std::clamp(mStart.sky, 0, PICTURE_SKY) : REAL_AIR);
    mTime = mHud.addSlider(mPanel, "Time of day", { 0.0f, 24.0f, 0.25f, 2, " h" }, mStart.time);
    mFog = mHud.addSlider(mPanel, "Fog", { 0.0f, 100.0f, 1.0f, 0, "%" }, mStart.fog * 100.0f);
    mFogHeight = mHud.addSlider(mPanel, "Fog's height", { 2.0f, 200.0f, 2.0f, 0, " m" }, mStart.fogHeight);
    mHaze = mHud.addSlider(mPanel, "Haze", { 0.0f, 100.0f, 1.0f, 0, " x" }, mStart.haze);
    mWeather = mHud.addPicker(mPanel, "Clouds", { "Heaps", "Blanket", "Storm", "Towers" }, std::clamp(mStart.weather, 0, 3));
    mCover = mHud.addSlider(mPanel, "Cover", { 0.0f, 100.0f, 1.0f, 0, "%" }, mStart.cover * 100.0f);
    mHigh = mHud.addPicker(mPanel, "High clouds", { "Wisps", "Veil", "Rolls" }, std::clamp(mStart.high, 0, 2));
    mWisps = mHud.addSlider(mPanel, "High cover", { 0.0f, 100.0f, 1.0f, 0, "%" }, mStart.wisps * 100.0f);
    mClimb = mHud.addSlider(mPanel, "Climb", { 0.0f, CLIMB, 10.0f, 0, " m" }, 0.0f);
    mSpace = mHud.addSlider(mPanel, "And on to space", { 0.0f, 100.0f, 0.1f, 1, "%" }, 0.0f);
    mAround = mHud.addText(mPanel, "Air", "hint");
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
    addFlight();
    mHud.setUsesKeys(false);
    mHud.setVisible(mPanel, mStart.showsPanel);
    mHud.setVisible(mWindPanel, mStart.showsPanel);
    getHeadsetPanel().setMenuButton(engine::PanelButton::TOGGLES);
    CORE_ASSERT(mSkies != ui::ROOT);
    CORE_ASSERT(mPaths != ui::ROOT);
}

void OutdoorsGame::addFlight()
{
    mFlight = mHud.addSlider(mWindPanel, "Flying speed", { 0.0f, 100.0f, 0.5f, 0, "%" }, 100.0f * std::cbrt(std::clamp(mStart.flight / FASTEST, 0.0f, 1.0f)));
    mPace = mHud.addText(mWindPanel, "Hovering", "hint");
    mTowards = mHud.addPicker(mWindPanel, "Fly to the", { "North", "North-east", "East", "South-east", "South", "South-west", "West", "North-west", "Way I look" }, 0);
    mLink.add(mWindPanel, engine::setting::UPSCALER, "Upscaling");
    mLink.add(mWindPanel, engine::setting::FIELD_OF_VIEW, "Field of view");
    mWidens = mHud.addSwitch(mWindPanel, "Wider with speed", true);
    mBlur = mHud.addSlider(mWindPanel, "Motion blur", { 0.0f, 100.0f, 5.0f, 0, "%" }, mStart.blur * 100.0f);
    mBack = mHud.addButton(mWindPanel, "Back to the valley");
    mHud.setVisible(mBack, false);
    CORE_ASSERT(mFlight != ui::ROOT);
    CORE_ASSERT(mBack != ui::ROOT);
}

void OutdoorsGame::goBack()
{
    mIsAway = false;
    mHud.setValue(mFlight, 0.0f);
    mHud.setValue(mClimb, 0.0f);
    mHud.setValue(mSpace, 0.0f);
    mClimbed = 0.0f;
    mRise = 0.0f;
    goToStart(getCamera().target - getCamera().position);
    getFieldOfView().finish();
    CORE_ASSERT(!mIsAway);
    CORE_ASSERT(mRise == 0.0f);
}

void OutdoorsGame::goToStart(Vector3 ahead)
{
    // Moving the origin moves the valley with it, so the height of its ground is asked for before
    const Vector3 valley = engine::WorldPlace{} - getOrigin();
    const float ground = mValley.getHeight(valley.x + mStart.eye.x, valley.z + mStart.eye.z) - valley.y;
    placeCamera(engine::WorldPlace{} + mStart.eye + Vector3{ 0.0f, ground, 0.0f }, ahead);
    CORE_ASSERT(std::isfinite(ground));
    CORE_ASSERT(engine::length(ahead) > 0.0f);
}

void OutdoorsGame::setFloors()
{
    // Worked out afresh each time, as adding up many moves would slowly go wrong
    const Vector3 valley = engine::WorldPlace{} - getOrigin();
    mValley.moveTo(valley);
    mLighting.fog.floor = mValley.getHeight(valley.x, valley.z);
    mAir.floor = mLighting.fog.floor - VALLEY_HEIGHT;
    mWind.floor = mAir.floor;
    mClouds.floor = mAir.floor;
    CORE_ASSERT(std::isfinite(mAir.floor));
}

void OutdoorsGame::onOriginMoved(Vector3 by)
{
    CORE_ASSERT(engine::length(by) > 0.0f);
    mWind.moveOrigin(by);
    mNoise.moveOrigin(by);
    mLastEye -= by;
    mClouds.moveOrigin(by);
    mEffects.moveOrigin(by);
    mLighting.moveOrigin(by);
    setFloors();
}

void OutdoorsGame::fly(float dt)
{
    const float speed = toSpeed(mHud.getValue(mFlight));
    engine::Camera3D& camera = getCamera();
    const int towards = mHud.getChoice(mTowards);
    const float turned = engine::toRadians(360.0f / (float)COMPASS * (float)towards);
    Vector3 ahead = { std::sin(turned), 0.0f, -std::cos(turned) };
    if (towards == COMPASS)
    {
        // A headset turns by itself, without the camera
        const bool isInHeadset = getHeadset().isShown();
        ahead = isInHeadset ? rotate({ 0.0f, 0.0f, -1.0f }, getHeadset().getHead().orientation) : normalize(camera.target - camera.position);
    }
    const Vector3 moved = ahead * (speed * dt);
    CORE_ASSERT(dt >= 0.0f);
    CORE_ASSERT(speed >= 0.0f);
    mIsAway = mIsAway || speed > 0.0f;
    camera.position += moved;
    camera.target += moved;
    engine::FieldOfView& view = getFieldOfView();
    view.speed = mHud.isOn(mWidens) ? speed : 0.0f;
    view.topSpeed = FASTEST;
    view.atTopSpeed = WIDER;
    getLook().blur = { .amount = mHud.getValue(mBlur) / 100.0f, .pSolids = &mLighting.getNooks(), .pSky = &mSky };
    std::array<char, 64> text{};
    const int length = speed > 0.0f ? std::snprintf(text.data(), text.size(), "%.0f m/s, Mach %.1f", speed, speed / SOUND) : std::snprintf(text.data(), text.size(), "Hovering");
    CORE_ASSERT((std::size_t)length < text.size());
    mHud.setText(mPace, text.data());
    mHud.setVisible(mBack, mIsAway);
    if (mHud.isClicked(mBack))
    {
        goBack();
    }
}

void OutdoorsGame::setSun()
{
    const bool hasPicture = mHud.getChoice(mSkies) == PICTURE_SKY && mPicture.isLoaded();
    mSky.setPicture(hasPicture ? &mPicture : nullptr);
    const bool hasAir = mHud.getChoice(mSkies) == REAL_AIR;
    mAir.layers[HAZE].amount = mHud.getValue(mHaze);
    mSky.setAtmosphere(hasAir ? &mAir : nullptr);
    mHud.setVisible(mHaze, hasAir);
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
    if (hasAir)
    {
        mLighting.sun = mAir.getSun(sun, getCamera().position.y - mAir.floor);
        return;
    }
    const float day = std::clamp(sun.y * 5.0f, 0.0f, 1.0f);
    const float gold = std::clamp(sun.y * 2.2f, 0.0f, 1.0f);
    mLighting.sun.direction = sun;
    mLighting.sun.color = { 255, (unsigned char)(150.0f + 98.0f * gold), (unsigned char)(80.0f + 152.0f * gold), 255 };
    mLighting.sun.intensity = SUN_AT_NOON * day;
    CORE_ASSERT(std::isfinite(angle));
}

void OutdoorsGame::addWinds()
{
    // It picks up out of the ground's way, up to the jet stream, and there's none without air
    mWind.layers = { { .height = 1000.0f, .speed = 12.0f, .gusts = 0.2f },
                     { .height = 11000.0f, .speed = 45.0f },
                     { .height = 20000.0f, .speed = 10.0f },
                     { .height = 90000.0f, .speed = 0.0f } };
    CORE_ASSERT(mWind.layers.size() <= engine::Wind::MOST_LAYERS);
    CORE_ASSERT(mAir.top > 0.0f);
}

void OutdoorsGame::setClouds()
{
    const bool hasPicture = mHud.getChoice(mSkies) == PICTURE_SKY && mPicture.isLoaded(); // Which has clouds of its own
    mSky.setClouds(hasPicture ? nullptr : &mClouds);
    const float cover = mHud.getValue(mCover) / 100.0f;
    const int kind = mHud.getChoice(mWeather);
    mClouds.layers[0] = kind == 0 ? engine::makeHeapClouds(cover) : kind == 1 ? engine::makeBlanketClouds(cover) : kind == 2 ? engine::makeStormClouds(cover) : engine::makeTowerClouds(cover);
    const float highCover = mHud.getValue(mWisps) / 100.0f;
    const int high = mHud.getChoice(mHigh);
    mClouds.layers[1] = high == 0 ? engine::makeWispClouds(highCover) : high == 1 ? engine::makeVeilClouds(highCover) : engine::makeRollClouds(highCover);
    mClouds.detail = getQuality().clouds;
    CORE_ASSERT(cover >= 0.0f && cover <= 1.0f);
    CORE_ASSERT(mClouds.layers.size() == 2);
}

void OutdoorsGame::climb(float dt)
{
    constexpr float EASE = 4.0f; // Times a second
    const float height = mHud.getValue(mClimb) + toHeight(mHud.getValue(mSpace));
    engine::Camera3D& camera = getCamera();
    CORE_ASSERT(height >= 0.0f);
    if (height != mClimbed)
    {
        mClimbed = height;
        mRise = mValley.getHeight(camera.position.x, camera.position.z) + LOWEST_EYE + height - camera.position.y;
    }
    const float step = std::abs(mRise) > 0.01f ? mRise * (1.0f - std::exp(-EASE * dt)) : mRise;
    mRise -= step;
    camera.position.y += step;
    camera.target.y += step;
    CORE_ASSERT(std::isfinite(camera.position.y));
}

void OutdoorsGame::describeAir()
{
    constexpr float FREEZING = 273.15f;
    const Vector3 eye = getCamera().position;
    const float height = std::max(eye.y - mAir.floor, 0.0f);
    const engine::AirState air = mAir.getAir(height);
    std::array<char, 128> text{};
    const int length = std::snprintf(text.data(), text.size(), "%.2f km up: %.0f C, %.1f hPa, wind %.0f m/s", height / 1000.0f,
                                     air.kelvin - FREEZING, air.pascals / 100.0f, engine::length(mWind.getAt(eye)));
    CORE_ASSERT(length > 0);
    CORE_ASSERT((std::size_t)length < text.size());
    mHud.setText(mAround, text.data());
}

void OutdoorsGame::setFog()
{
    // It's only in the valley, so it goes as they leave it behind
    const float left = std::clamp(1.0f - (getCamera().position.y - mAir.floor - FOG_FADES) / FOG_FADES, 0.0f, 1.0f);
    const float amount = mHud.getValue(mFog) / 100.0f * left;
    CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
    engine::Fog& fog = mLighting.fog;
    fog.visibility = amount > 0.0f ? FURTHEST_FOG * std::pow(NEAREST_FOG / FURTHEST_FOG, amount) : 0.0f;
    fog.height = mHud.getValue(mFogHeight);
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
    // The ground drags it round to one side
    const float higher = heading + engine::toRadians(HIGH_WIND_TURN);
    for (engine::WindLayer& layer : mWind.layers)
    {
        layer.direction = { std::cos(higher), 0.0f, std::sin(higher) };
    }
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
    const float edge = mIsAway ? FURTHEST : EDGE;
    const Vector3 valley = engine::WorldPlace{} - getOrigin();
    Vector3 place = { std::clamp(camera.position.x, valley.x - edge, valley.x + edge), camera.position.y, std::clamp(camera.position.z, valley.z - edge, valley.z + edge) };
    place.y = std::max(place.y, mValley.getHeight(place.x, place.z) + (isInHeadset ? 0.0f : LOWEST_EYE));
    camera.target += place - camera.position;
    camera.position = place;
    CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
}

void OutdoorsGame::blow(float dt)
{
    const engine::Camera3D& camera = getCamera();
    CORE_ASSERT(dt >= 0.0f);
    mWind.update(dt);
    mLighting.mist.update(dt, mWind);
    mLighting.mist.detail = getQuality().mist;
    mValley.update(mWind, dt);
    mClouds.update(dt, mWind);
    const Vector3 air = mWind.getAt(camera.position);
    const engine::Ears ears = getEars();
    engine::WindListener listener;
    listener.position = ears.position;
    listener.forward = ears.forward;
    listener.up = ears.up;
    // A jump to somewhere else isn't flying there
    listener.hasJumped = distance(camera.position, mLastEye) > 200.0f;
    mLastEye = camera.position;
    mNoise.settings.volume = mHud.getValue(mVolume) / 100.0f;
    mNoise.update(dt, mWind, listener, mAir.getAir(std::max(camera.position.y - mAir.floor, 0.0f)));
    // Leaves come from upwind, so they blow past
    Vector3 leaves = camera.position + Vector3{ 0.0f, 2.5f, 0.0f } - air * 2.0f;
    leaves.y = std::min(leaves.y, mValley.getHeight(leaves.x, leaves.z) + HIGHEST_LEAF);
    mEffects.move(mLeaves, leaves);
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
    mLink.update();
    mTouchControls.update();
    readHud();
    climb(dt);
    fly(dt);
    moveCamera(dt);
    describeAir();
    setSun();
    setClouds();
    setFog();
    // Following light round adds up over many frames, so it needs everything to keep still
    blow(mHud.isOn(mPaths) ? 0.0f : dt);
}

void OutdoorsGame::onRenderOffscreen()
{
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.shadowCascades = getQuality().shadowCascades;
    mLighting.shadowPages = getQuality().shadowPages;
    mLighting.softShadows = getQuality().softShadows;
    mLighting.shadowExtent = NEAR_SHADOWS[(std::size_t)std::clamp(mLighting.shadowCascades, 1, 4) - 1];
    mLighting.lightsAtOnce = getQuality().lightsAtOnce;
    mLighting.setReflectionSize(std::min(getQuality().reflectionSize, 512)); // The sky has no small things in it
    mSky.light(mLighting, getCamera().position);
    const engine::View wide = getWholeView();
    mSky.renderClouds(wide);
    mEffects.setFog(mLighting.fog, mLighting.sun.direction);
    const Vector3 light = mLighting.surroundings.above + engine::toLight(mLighting.sun.color, mLighting.sun.intensity) * (0.3f * mLighting.cloudShade.atEye);
    const auto toShown = [](float amount) { return (unsigned char)(std::pow(std::clamp(amount, 0.0f, 1.0f), 1.0f / 2.2f) * 255.0f); };
    mEffects.setSurroundings({ toShown(light.x), toShown(light.y), toShown(light.z), 255 });
    const auto drawSolids = [this]() { mValley.draw(mLighting); };
    mLighting.renderShadows(wide, getCamera().position, drawSolids);
    mLighting.renderMist(wide);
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
        mSky.draw(view, mLighting);
    }
    mEffects.draw(view);
    CORE_ASSERT(mLighting.getShader().isLoaded());
}

void OutdoorsGame::onDraw2D()
{
    mHud.draw();
    mTouchControls.draw();
}
