#include "MistGame.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

#include <engine/DrawSettings.h>
#include <engine/Input.h>
#include <engine/Tools.h>

#include "core/Assert.h"

using engine::Key;
using engine::Vector3;

namespace
{
    constexpr float FURTHEST_FOG = 3000.0f; // Metres it can be seen through, at either end of the slider
    constexpr float NEAREST_FOG = 12.0f;
    constexpr float LAMPS_ON = 0.12f; // How high the sun is when they come on
    constexpr float LOWEST_EYE = 0.4f; // Above the ground
    constexpr float EDGE = 120.0f;

    struct Spot
    {
        Vector3 eye{}; // Above the ground
        Vector3 target{};
    };
    constexpr std::array<Spot, 5> SPOTS = { { { { 1.0f, 1.7f, -12.0f }, { 5.0f, 4.0f, -40.0f } },
                                              { { -41.0f, 1.7f, 25.5f }, { -42.5f, 2.0f, 14.0f } },
                                              { { 43.5f, 1.7f, 60.0f }, { 41.0f, 1.9f, 20.0f } },
                                              { { 3.0f, 4.5f, 84.0f }, { -2.0f, 0.5f, 46.0f } },
                                              { { 30.0f, 34.0f, 95.0f }, { 0.0f, 0.0f, 10.0f } } } };
}

void MistGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.shadowExtent = 22.0f;
    mLighting.shadowReach = 150.0f;
    mSky.ground = { 92, 104, 70, 255 };
    mSky.nightZenith = { 14, 20, 40, 255 };
    mSky.nightHorizon = { 30, 40, 64, 255 };
    mAir = engine::makeEarthAir();
    mAir.ground = engine::toLight(mSky.ground);
    mSky.setAtmosphere(&mAir);
    mWind.direction = { 0.8f, 0.0f, 0.6f };
    mGlade.build(mLighting);
    addHud();
    goTo(std::clamp(mStart.view, 0, (int)SPOTS.size() - 1));
    CORE_ASSERT(mPanel != ui::ROOT);
}

void MistGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mGlade.unload();
    mSky.unload();
    mLighting.unload();
}

void MistGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    mPanel = mHud.addPanel();
    mHud.setAnchor(mPanel, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    mHud.setSize(mPanel, { 430.0f, 0.0f });
    mViews = mHud.addPicker(mPanel, "Go to", { "Woods", "Barn", "Lane", "Pond", "Above" }, std::clamp(mStart.view, 0, (int)SPOTS.size() - 1));
    const int finest = getQuality().hasPlainLight ? 1 : 2; // More than that is too slow for phones and headsets
    mDetail = mHud.addPicker(mPanel, "Light in the fog", { "None", "Coarse", "Fine" }, std::clamp(mStart.detail, 0, finest));
    mTime = mHud.addSlider(mPanel, "Time of day", { 0.0f, 24.0f, 0.25f, 2, " h" }, mStart.time);
    mFog = mHud.addSlider(mPanel, "Fog", { 0.0f, 100.0f, 1.0f, 0, "%" }, mStart.fog * 100.0f);
    mFogHeight = mHud.addSlider(mPanel, "Fog's height", { 0.5f, 60.0f, 0.5f, 1, " m" }, mStart.fogHeight);
    mPatches = mHud.addSlider(mPanel, "Patches", { 0.0f, 100.0f, 1.0f, 0, "%" }, mStart.patches * 100.0f);
    mPatchSize = mHud.addSlider(mPanel, "Patch size", { 2.0f, 60.0f, 1.0f, 0, " m" }, mStart.patchSize);
    mSpeed = mHud.addSlider(mPanel, "Wind", { 0.0f, 12.0f, 0.1f, 1, " m/s" }, mStart.wind);
    mBanks = mHud.addSwitch(mPanel, "Mist on the pond and in the barn", mStart.hasBanks);
    mLamps = mHud.addSlider(mPanel, "Lamps light it", { 0.0f, 300.0f, 5.0f, 0, "%" }, mStart.lamps * 100.0f);
    mHint = mHud.addText(mPanel, "Hold right mouse to look, WASD to fly, Tab to hide this. The lamps come on at dusk.", "hint");
    mHud.setUsesKeys(false);
    mHud.setVisible(mPanel, mStart.showsPanel);
    getHeadsetPanel().setMenuButton(engine::PanelButton::TOGGLES);
    CORE_ASSERT(mViews != ui::ROOT);
    CORE_ASSERT(mHint != ui::ROOT);
}

void MistGame::goTo(int view)
{
    CORE_ASSERT(view >= 0 && view < (int)SPOTS.size());
    const Spot& spot = SPOTS[(std::size_t)view];
    engine::Camera3D& camera = getCamera();
    const float ground = Glade::getHeight(spot.eye.x, spot.eye.z);
    camera.position = spot.eye + Vector3{ 0.0f, ground, 0.0f };
    camera.target = spot.target;
    mView = view;
    CORE_ASSERT(std::isfinite(ground));
}

void MistGame::readHud()
{
    if (engine::isKeyPressed(Key::TAB))
    {
        mHud.setVisible(mPanel, !mHud.isVisible(mPanel));
    }
    const bool isMenuDown = getHeadset().isShown() && getHeadset().getHand(engine::Hand::RIGHT).upperButton;
    if (isMenuDown && !mWasMenuDown)
    {
        getHeadsetPanel().setShown(!getHeadsetPanel().isShown());
    }
    mWasMenuDown = isMenuDown;
    mHud.setVisible(mHint, !getHeadset().isShown());
    if (mHud.getChoice(mViews) != mView)
    {
        goTo(mHud.getChoice(mViews));
    }
    mWind.speed = mHud.getValue(mSpeed);
    CORE_ASSERT(mWind.speed >= 0.0f);
    CORE_ASSERT(mPanel != ui::ROOT);
}

void MistGame::setSun()
{
    const float angle = (mHud.getValue(mTime) - 6.0f) / 24.0f * 2.0f * std::numbers::pi_v<float>;
    const Vector3 sun = normalize(Vector3{ std::cos(angle) * 0.9f, std::sin(angle), -0.45f });
    CORE_ASSERT(std::isfinite(angle));
    mLighting.sun = mAir.getSun(sun, 0.0f);
    mLighting.lights = Glade::makeLights(sun.y < LAMPS_ON, mTimeIn);
    CORE_ASSERT(!mLighting.lights.empty());
}

void MistGame::setMist()
{
    const float amount = mHud.getValue(mFog) / 100.0f;
    CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
    engine::Fog& fog = mLighting.fog;
    fog.visibility = amount > 0.0f ? FURTHEST_FOG * std::pow(NEAREST_FOG / FURTHEST_FOG, amount) : 0.0f;
    fog.height = mHud.getValue(mFogHeight);
    engine::Mist& mist = mLighting.mist;
    mist.detail = std::min((engine::MistDetail)mHud.getChoice(mDetail), engine::MistDetail::FULL);
    mist.patches = mHud.getValue(mPatches) / 100.0f;
    mist.patchSize = mHud.getValue(mPatchSize);
    mist.lamps = mHud.getValue(mLamps) / 100.0f;
    mist.banks = mHud.isOn(mBanks) ? Glade::makeBanks() : std::vector<engine::MistBank>{};
    CORE_ASSERT(fog.height > 0.0f);
}

void MistGame::onUpdate(double frameDt, double alpha)
{
    const float dt = (float)frameDt;
    CORE_ASSERT(frameDt >= 0.0);
    CORE_ASSERT(alpha >= 0.0 && alpha <= 1.0);
    mHud.update(getInput(), dt);
    mTouchControls.update();
    readHud();
    engine::Camera3D& camera = getCamera();
    const bool isInHeadset = getHeadset().isShown();
    if (isInHeadset)
    {
        mFlyCamera.updateInHeadset(camera, getHeadset(), dt);
    }
    else
    {
        mFlyCamera.update(camera, dt, mTouchControls.getStick());
    }
    Vector3 place = { std::clamp(camera.position.x, -EDGE, EDGE), camera.position.y, std::clamp(camera.position.z, -EDGE, EDGE) };
    place.y = std::max(place.y, Glade::getHeight(place.x, place.z) + (isInHeadset ? 0.0f : LOWEST_EYE));
    camera.target += place - camera.position;
    camera.position = place;
    mTimeIn += dt;
    setSun();
    setMist();
    mWind.update(dt);
    mLighting.mist.update(dt, mWind);
}

void MistGame::onRenderOffscreen()
{
    const engine::Quality& quality = getQuality();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.setPlain(quality.hasPlainLight);
    mLighting.setShadowMapSize(quality.shadowMapSize);
    mLighting.shadowPages = quality.shadowPages;
    mLighting.setLightShadowMapSize(quality.lightShadowMapSize);
    mLighting.shadowCascades = quality.shadowCascades;
    mLighting.softShadows = quality.softShadows;
    mLighting.lightsAtOnce = quality.lightsAtOnce;
    mLighting.setReflectionSize(std::min(quality.reflectionSize, 512));
    mSky.light(mLighting, getCamera().position);
    const auto drawSolids = [this]() { mGlade.draw(mLighting); };
    mLighting.renderShadows(getWholeView(), getCamera().position, drawSolids);
    mLighting.renderMist(getWholeView());
    mLighting.renderNooks(quality.hasNooks ? getMainView() : engine::View{}, drawSolids);
    CORE_ASSERT(mLighting.fog.height > 0.0f);
}

void MistGame::onDraw3D()
{
    const engine::View& view = getView();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.apply(view);
    engine::setBlend(engine::Blend::NONE);
    mGlade.draw(mLighting);
    engine::setBlend(engine::Blend::NORMAL);
    mSky.draw(view, mLighting);
    CORE_ASSERT(mLighting.getShader().isLoaded());
}

void MistGame::onDraw2D()
{
    mHud.draw();
    mTouchControls.draw();
}
