#pragma once

#include <engine/Atmosphere.h>
#include <engine/Clouds.h>
#include <engine/Effects.h>
#include <engine/FlyCamera.h>
#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/Sky.h>
#include <engine/SkyPicture.h>
#include <engine/TouchControls.h>
#include <engine/Wind.h>
#include <engine/WindNoise.h>
#include <ui/Canvas.h>
#include <ui/SettingsLink.h>

#include "Valley.h"

// What outdoors.yaml says it's like to begin with
struct Start
{
    int sky = 0;
    float time = 10.0f;
    float wind = 5.0f;
    float heading = 20.0f;
    float gusts = 0.5f;
    float fog = 0.3f;
    float fogHeight = 40.0f;
    float haze = 1.0f;
    int weather = 0;
    float cover = 0.35f;
    int high = 0; // 0 for wisps, 1 for a veil and 2 for rolls
    float wisps = 0.3f;
    bool hasPaths = false;
    bool showsPanel = true;
    engine::Vector3 eye = { 0.0f, 1.7f, 22.0f };
    float yaw = 0.0f;
    float pitch = 4.0f;
    float flight = 0.0f; // Metres a second
    float blur = 0.0f;
};

// A valley with one wind for its trees, smoke, leaves, mill and noise, fog that takes its colours from the sky, and light
// from the sky of real air, a made-up one or a picture of one. It's possible to go up all the way to space,
// or to fly off as a jet would, through the clouds.
class OutdoorsGame : public engine::Game
{
public:
    OutdoorsGame(const engine::GameConfig& config, const Start& start) : engine::Game(config), mStart(start) {}

private:
    void onInit() override;
    void onShutdown() override;
    void onOriginMoved(engine::Vector3 by) override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void addFlight();
    void addEffects();
    void readHud();
    void moveCamera(float dt);
    void setSun();
    void setFog();
    void climb(float dt);
    void fly(float dt);
    void goBack();
    void goToStart(engine::Vector3 ahead);
    void setFloors();
    void addWinds();
    void setClouds();
    void describeAir();
    void blow(float dt);

    Start mStart;
    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::SkyPicture mPicture;
    engine::Atmosphere mAir;
    engine::Wind mWind;
    engine::Clouds mClouds;
    engine::WindNoise mNoise;
    engine::Vector3 mLastEye{}; // For how fast the listener goes through the air
    engine::Effects mEffects;
    engine::EffectHandle mLeaves;
    engine::FlyCamera mFlyCamera;
    engine::TouchControls mTouchControls;
    Valley mValley;
    float mFlicker = 0.0f;
    float mClimbed = 0.0f; // Metres up the sliders were last put
    float mRise = 0.0f; // Metres still to go there
    bool mWasMenuDown = false;
    bool mIsAway = false; // Out of the valley, once they've flown

    ui::Theme mTheme;
    ui::Canvas mHud{ mTheme };
    ui::SettingsLink mLink{ mHud, getSettings() };
    ui::Id mPanel = ui::ROOT;
    ui::Id mWindPanel = ui::ROOT;
    ui::Id mSkies = ui::ROOT;
    ui::Id mTime = ui::ROOT;
    ui::Id mSpeed = ui::ROOT;
    ui::Id mHeading = ui::ROOT;
    ui::Id mGusts = ui::ROOT;
    ui::Id mFog = ui::ROOT;
    ui::Id mFogHeight = ui::ROOT;
    ui::Id mHaze = ui::ROOT;
    ui::Id mWeather = ui::ROOT;
    ui::Id mCover = ui::ROOT;
    ui::Id mHigh = ui::ROOT;
    ui::Id mWisps = ui::ROOT;
    ui::Id mClimb = ui::ROOT;
    ui::Id mSpace = ui::ROOT;
    ui::Id mAround = ui::ROOT;
    ui::Id mVolume = ui::ROOT;
    ui::Id mFlight = ui::ROOT;
    ui::Id mTowards = ui::ROOT;
    ui::Id mPace = ui::ROOT;
    ui::Id mWidens = ui::ROOT;
    ui::Id mBlur = ui::ROOT;
    ui::Id mBack = ui::ROOT;
    ui::Id mPaths = ui::ROOT;
    ui::Id mHint = ui::ROOT;
};
