#pragma once

#include <array>
#include <string>
#include <vector>

#include <engine/Effects.h>
#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/OrbitCamera.h>
#include <engine/Sky.h>
#include <ui/Canvas.h>
#include <ui/Theme.h>

#include "Ground.h"
#include "Herd.h"

// Creatures of every shape that work out how to walk for themselves
class CreaturesGame : public engine::Game
{
public:
    explicit CreaturesGame(const engine::GameConfig& config) : engine::Game(config), mHud(mTheme) {}

private:
    void onInit() override;
    void onShutdown() override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void addDust();
    void addActs();
    void useHud();
    void useActs();
    void useKnocks();
    void usePointer();
    // Rolls the ball after the pointer, for them to follow, chase or run from
    void rollBall(float dt);
    engine::RayHit findPointed();
    void follow(float dt);
    HerdSettings getWanted() const;
    void drawSolids() const;

    std::array<Ground, Ground::PLACES> mPlaces;
    int mPlace = 0;
    Herd mHerd;
    HerdSettings mSettings; // What's there now

    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Effects mEffects;
    engine::Mesh mStars;
    engine::OrbitCamera mOrbit;
    engine::Mesh mBall;
    engine::Vector3 mBallPlace{};
    engine::Vector3 mBallSpeed{};
    engine::Vector2 mPressed{}; // Where the mouse went down, to tell a click from a drag

    ui::Theme mTheme;
    ui::Canvas mHud;
    ui::Id mWho = ui::ROOT;
    ui::Id mWhere = ui::ROOT;
    ui::Id mFooting = ui::ROOT;
    ui::Id mStyle = ui::ROOT;
    ui::Id mSpeed = ui::ROOT;
    ui::Id mSize = ui::ROOT;
    ui::Id mExtra = ui::ROOT;
    ui::Id mMissing = ui::ROOT;
    ui::Id mCount = ui::ROOT;
    ui::Id mShowsBones = ui::ROOT;
    ui::Id mPlays = ui::ROOT;
    ui::Id mStop = ui::ROOT;
    ui::Id mJump = ui::ROOT;
    ui::Id mStrike = ui::ROOT;
    ui::Id mCarry = ui::ROOT;
    ui::Id mWave = ui::ROOT;
    ui::Id mHurt = ui::ROOT;
    ui::Id mNudge = ui::ROOT;
    ui::Id mShove = ui::ROOT;
    ui::Id mLimp = ui::ROOT;
    ui::Id mWanders = ui::ROOT;
    std::array<ui::Id, 4> mActs{};
    ui::Id mGait = ui::ROOT;
    ui::Id mBallPicker = ui::ROOT;
    ui::Id mHint = ui::ROOT;
    std::vector<std::string> mNames; // In the order of the picker
    std::vector<std::string> mStyles;
};
