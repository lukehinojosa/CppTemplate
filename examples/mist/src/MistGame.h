#pragma once

#include <engine/Atmosphere.h>
#include <engine/FlyCamera.h>
#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/Sky.h>
#include <engine/TouchControls.h>
#include <engine/Wind.h>
#include <ui/Canvas.h>

#include "Glade.h"

// What mist.yaml says it's like to begin with
struct Start
{
    int view = 0;
    int detail = 2;
    float time = 8.0f;
    float fog = 0.45f;
    float fogHeight = 14.0f;
    float patches = 0.5f;
    float patchSize = 12.0f;
    float wind = 1.5f;
    bool hasBanks = true;
    float lamps = 1.0f;
    bool showsPanel = true;
};

// Woods, a barn, a lane and a pond to see fog and mist in, at any time of day
class MistGame : public engine::Game
{
public:
    MistGame(const engine::GameConfig& config, const Start& start) : engine::Game(config), mStart(start) {}

private:
    void onInit() override;
    void onShutdown() override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void goTo(int view);
    void readHud();
    void setSun();
    void setMist();

    Start mStart;
    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Atmosphere mAir;
    engine::Wind mWind;
    engine::FlyCamera mFlyCamera;
    engine::TouchControls mTouchControls;
    Glade mGlade;
    bool mWasMenuDown = false;
    int mView = 0;
    float mTimeIn = 0.0f; // Seconds

    ui::Theme mTheme;
    ui::Canvas mHud{ mTheme };
    ui::Id mPanel = ui::ROOT;
    ui::Id mViews = ui::ROOT;
    ui::Id mDetail = ui::ROOT;
    ui::Id mTime = ui::ROOT;
    ui::Id mFog = ui::ROOT;
    ui::Id mFogHeight = ui::ROOT;
    ui::Id mPatches = ui::ROOT;
    ui::Id mPatchSize = ui::ROOT;
    ui::Id mSpeed = ui::ROOT;
    ui::Id mBanks = ui::ROOT;
    ui::Id mLamps = ui::ROOT;
    ui::Id mHint = ui::ROOT;
};
