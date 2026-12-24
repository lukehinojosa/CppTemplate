#include "WindGame.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

#include <engine/DrawSettings.h>
#include <engine/Input.h>
#include <engine/Tools.h>

#include "core/Assert.h"

using engine::Key;
using engine::Vector3;

namespace
{
    constexpr float EDGE = 115.0f;
    constexpr float LOWEST_EYE = 0.3f;
}

void WindGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.shadowExtent = 30.0f;
    mLighting.shadowReach = 160.0f;
    mLighting.pWind = &mWind;
    mSky.ground = { 104, 124, 72, 255 };
    mAir = engine::makeEarthAir();
    mAir.ground = engine::toLight(mSky.ground);
    mSky.setAtmosphere(&mAir);
    mLighting.sun = mAir.getSun(normalize(Vector3{ 0.5f, 0.6f, -0.4f }), 0.0f);
    mFields.build(mLighting);
    mFields.addTo(mNoise);
    mFields.addTo(getAudio().getField().getSpace().getScene());
    if (!mNoise.start(getAudio()))
    {
        engine::logWarning("No sound, so the wind can't be heard");
    }
    addHud();
    goTo(std::clamp(mStart.spot, 0, (int)Fields::SPOTS - 1));
    CORE_ASSERT(mPanel != ui::ROOT);
    CORE_ASSERT(mNoise.getCount() > 0);
}

void WindGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mNoise.stop();
    mFields.unload();
    mSky.unload();
    mLighting.unload();
}

void WindGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    mPanel = mHud.addPanel();
    mHud.setAnchor(mPanel, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    mHud.setSize(mPanel, { 440.0f, 0.0f });
    mSpots = mHud.addPicker(mPanel, "Go to", { "Open grass", "Leafy wood", "Pines", "Reeds", "Wires", "Shed" }, std::clamp(mStart.spot, 0, (int)Fields::SPOTS - 1));
    mSpeed = mHud.addSlider(mPanel, "Wind", { 0.0f, 40.0f, 0.5f, 1, " m/s" }, mStart.wind);
    mFrom = mHud.addSlider(mPanel, "Blowing towards", { 0.0f, 360.0f, 5.0f, 0, " degrees" }, 270.0f); // Into the shed's door
    mGusts = mHud.addSlider(mPanel, "Gusts", { 0.0f, 100.0f, 5.0f, 0, "%" }, 50.0f);
    mHeight = mHud.addSlider(mPanel, "Above the sea", { 0.0f, 20000.0f, 250.0f, 0, " m" }, mStart.height);
    mMoving = mHud.addSlider(mPanel, "Moving through the air", { 0.0f, 400.0f, 1.0f, 0, " m/s" }, 0.0f);
    mHood = mHud.addSwitch(mPanel, "Hood up", mStart.hasHood);
    mDoor = mHud.addSwitch(mPanel, "Shed door open", true);
    mVolume = mHud.addSlider(mPanel, "Volume", { 0.0f, 200.0f, 5.0f, 0, "%" }, 100.0f);
    mHeard = mHud.addText(mPanel, " ", "hint");
    mAirText = mHud.addText(mPanel, " ", "hint");
    mHint = mHud.addText(mPanel, "Hold right mouse to look, WASD to fly, Tab to hide this", "hint");
    mHud.setUsesKeys(false);
    mHud.setVisible(mPanel, mStart.showsPanel);
    getHeadsetPanel().setMenuButton(engine::PanelButton::TOGGLES);
    CORE_ASSERT(mSpots != ui::ROOT);
    CORE_ASSERT(mHint != ui::ROOT);
}

void WindGame::goTo(int spot)
{
    CORE_ASSERT(spot >= 0 && spot < (int)Fields::SPOTS);
    engine::Camera3D& camera = getCamera();
    // A headset puts the eyes as high as the player stands, from the floor
    const Vector3 floor = getHeadset().isShown() ? Vector3{ 0.0f, Fields::getEye((std::size_t)spot).y, 0.0f } : Vector3{};
    camera.position = Fields::getEye((std::size_t)spot) - floor;
    camera.target = Fields::getLookAt((std::size_t)spot) - floor;
    mHasJumped = true;
    mWasInHeadset = getHeadset().isShown();
    mSpot = spot;
    CORE_ASSERT(distance(camera.position, camera.target) > 0.0f);
}

void WindGame::readHud()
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
    if (mHud.getChoice(mSpots) != mSpot || getHeadset().isShown() != mWasInHeadset)
    {
        goTo(mHud.getChoice(mSpots));
    }
    const float heading = engine::toRadians(mHud.getValue(mFrom));
    mWind.direction = { std::cos(heading), 0.0f, std::sin(heading) };
    mWind.speed = mHud.getValue(mSpeed);
    mWind.gusts = mHud.getValue(mGusts) / 100.0f;
    mNoise.settings.hood = mHud.isOn(mHood) ? 1.0f : 0.0f;
    mNoise.settings.volume = mHud.getValue(mVolume) / 100.0f;
    mFields.setDoor(mHud.isOn(mDoor), mNoise, getAudio().getField().getSpace().getScene());
    CORE_ASSERT(mWind.speed >= 0.0f);
}

void WindGame::listen(float dt)
{
    const engine::Ears ears = getEars();
    engine::WindListener listener;
    listener.position = ears.position;
    listener.forward = ears.forward;
    listener.up = ears.up;
    listener.velocity = ears.forward * mHud.getValue(mMoving);
    listener.hasJumped = mHasJumped;
    mHasJumped = false;
    CORE_ASSERT(length(listener.forward) > 0.0f);
    const engine::AirState air = mAir.getAir(mHud.getValue(mHeight) + ears.position.y);
    mNoise.update(dt, mWind, listener, air);
    CORE_ASSERT(air.density >= 0.0f);
}

void WindGame::showHeard()
{
    const engine::WindHeard& heard = mNoise.getHeard();
    std::array<char, 160> text{};
    int length = std::snprintf(text.data(), text.size(), "Ears %.0f dB, around %.0f dB, %.0f%% of the wind reaches you, %d placed", (double)heard.ears,
                               (double)heard.around, (double)heard.exposed * 100.0, heard.placed);
    CORE_ASSERT(length > 0 && (std::size_t)length < text.size());
    mHud.setText(mHeard, text.data());
    const engine::AirState air = mAir.getAir(mHud.getValue(mHeight) + getCamera().position.y);
    length = std::snprintf(text.data(), text.size(), "Air %.2f kg/m3, sound at %.0f m/s. Loudest whistle %.0f Hz", (double)air.density,
                           (double)air.soundSpeed, (double)heard.loudestTone);
    CORE_ASSERT(length > 0 && (std::size_t)length < text.size());
    mHud.setText(mAirText, text.data());
}

void WindGame::onUpdate(double frameDt, double alpha)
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
    place.y = std::max(place.y, isInHeadset ? 0.0f : LOWEST_EYE);
    camera.target += place - camera.position;
    camera.position = place;
    mWind.update(dt);
    listen(dt);
    showHeard();
}

void WindGame::onRenderOffscreen()
{
    const engine::Quality& quality = getQuality();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.setPlain(quality.hasPlainLight);
    mLighting.setShadowMapSize(quality.shadowMapSize);
    mLighting.shadowPages = quality.shadowPages;
    mLighting.shadowCascades = quality.shadowCascades;
    mLighting.softShadows = quality.softShadows;
    mLighting.lightsAtOnce = quality.lightsAtOnce;
    mSky.light(mLighting, getCamera().position);
    const auto drawSolids = [this]() { mFields.draw(mLighting); };
    mLighting.renderShadows(getWholeView(), getCamera().position, drawSolids);
    mLighting.renderNooks(quality.hasNooks ? getMainView() : engine::View{}, drawSolids);
    CORE_ASSERT(!mLighting.isCasting());
}

void WindGame::onDraw3D()
{
    const engine::View& view = getView();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.apply(view);
    engine::setBlend(engine::Blend::NONE);
    mFields.draw(mLighting);
    engine::setBlend(engine::Blend::NORMAL);
    mSky.draw(view, mLighting);
    CORE_ASSERT(mLighting.getShader().isLoaded());
}

void WindGame::onDraw2D()
{
    mHud.draw();
    mTouchControls.draw();
}
