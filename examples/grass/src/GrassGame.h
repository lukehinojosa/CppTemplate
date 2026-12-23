#pragma once

#include <engine/Atmosphere.h>
#include <engine/FlyCamera.h>
#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/Sky.h>
#include <engine/TouchControls.h>
#include <engine/Wind.h>
#include <ui/Canvas.h>
#include <ui/SettingsLink.h>

#include "Field.h"

// What grass.yaml says it's like to begin with
struct Start
{
    float height = 10.0f; // Centimetres
    float density = 30000.0f;
    float bladeReach = 0.0f; // Metres, or 0 for what suits the quality
    float bladeWidth = 0.0f; // Times as wide as real ones, or 0 for what suits the quality
    int mostBlades = 0; // Drawn at once, or 0 for what suits the quality
    engine::GrassLight light;
    float wind = 5.0f;
    float time = 15.0f; // Hours
    float x = 0.0f;
    float z = -14.0f;
    float eye = 1.7f; // Above the ground
    float yaw = 10.0f; // Degrees
    float pitch = -20.0f;
    bool showsPanel = true;
    bool tufts = false;
    bool cards = false;
    bool grass = true; // Blades
    bool flat = false; // Grass as pictures on the ground, in their place
    bool upright = false; // Tufts standing in flat grass
    float reach = 0.0f; // Metres, or 0 for what suits the quality
    int pictures = 0; // Pixels across flat grass's, or 0 for what suits the quality
};

// A field of grass to walk through, with the panel to change how tall and thick it grows and how the wind and sun fall on it
class GrassGame : public engine::Game
{
public:
    GrassGame(const engine::GameConfig& config, const Start& start) : engine::Game(config), mStart(start) {}

private:
    void onInit() override;
    void onShutdown() override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void readHud();
    void showRate();
    // Draws flat grass's pictures again when the slider for how fine they are has moved
    void repaint(float dt);
    void placeSun(float hours);

    Start mStart;
    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Atmosphere mAir;
    engine::Wind mWind;
    engine::FlyCamera mFlyCamera;
    engine::TouchControls mTouchControls;
    Field mField;
    bool mWasMenuDown = false;

    ui::Theme mTheme;
    ui::Canvas mHud{ mTheme };
    ui::SettingsLink mLink{ mHud, getSettings() };
    ui::Id mPanel = ui::ROOT;
    ui::Id mHeight = ui::ROOT;
    ui::Id mDensity = ui::ROOT;
    ui::Id mBladeReach = ui::ROOT;
    ui::Id mBladeWidth = ui::ROOT;
    ui::Id mMostBlades = ui::ROOT;
    ui::Id mShine = ui::ROOT;
    ui::Id mSoftShadows = ui::ROOT;
    ui::Id mNooks = ui::ROOT;
    ui::Id mBend = ui::ROOT;
    ui::Id mDryness = ui::ROOT;
    ui::Id mSpeed = ui::ROOT;
    ui::Id mFrom = ui::ROOT;
    ui::Id mGusts = ui::ROOT;
    ui::Id mTime = ui::ROOT;
    ui::Id mShown = ui::ROOT;
    ui::Id mTufts = ui::ROOT;
    ui::Id mCards = ui::ROOT;
    ui::Id mFlat = ui::ROOT;
    ui::Id mUpright = ui::ROOT;
    ui::Id mReach = ui::ROOT;
    ui::Id mPictures = ui::ROOT;
    int mWanted = 0; // Pixels across flat grass's pictures
    float mSinceMoved = 0.0f; // Seconds
    ui::Id mSpaceWarp = ui::ROOT;
    ui::Id mRate = ui::ROOT;
    ui::Id mCount = ui::ROOT;
    ui::Id mHint = ui::ROOT;
};
