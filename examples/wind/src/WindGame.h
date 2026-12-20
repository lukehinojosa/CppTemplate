#pragma once

#include <engine/Atmosphere.h>
#include <engine/FlyCamera.h>
#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/Sky.h>
#include <engine/TouchControls.h>
#include <engine/Wind.h>
#include <engine/WindNoise.h>
#include <ui/Canvas.h>

#include "Fields.h"

// What wind.yaml says it's like to begin with
struct Start
{
    int spot = 0;
    float wind = 8.0f;
    float height = 0.0f;
    bool hasHood = false;
    bool showsPanel = true;
};

// Fields, woods, reeds, wires and a shed to hear the wind in, with no recorded sound: it's all worked out from the air
class WindGame : public engine::Game
{
public:
    WindGame(const engine::GameConfig& config, const Start& start) : engine::Game(config), mStart(start) {}

private:
    void onInit() override;
    void onShutdown() override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void goTo(int spot);
    void readHud();
    void listen(float dt);
    void showHeard();

    Start mStart;
    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Atmosphere mAir;
    engine::Wind mWind;
    engine::WindNoise mNoise;
    engine::FlyCamera mFlyCamera;
    engine::TouchControls mTouchControls;
    Fields mFields;
    bool mHasJumped = true; // Went to a spot since the wind last heard
    bool mWasMenuDown = false;
    bool mWasInHeadset = false;
    int mSpot = 0;

    ui::Theme mTheme;
    ui::Canvas mHud{ mTheme };
    ui::Id mPanel = ui::ROOT;
    ui::Id mSpots = ui::ROOT;
    ui::Id mSpeed = ui::ROOT;
    ui::Id mFrom = ui::ROOT;
    ui::Id mGusts = ui::ROOT;
    ui::Id mHeight = ui::ROOT;
    ui::Id mMoving = ui::ROOT;
    ui::Id mHood = ui::ROOT;
    ui::Id mDoor = ui::ROOT;
    ui::Id mVolume = ui::ROOT;
    ui::Id mHeard = ui::ROOT;
    ui::Id mAirText = ui::ROOT;
    ui::Id mHint = ui::ROOT;
};
