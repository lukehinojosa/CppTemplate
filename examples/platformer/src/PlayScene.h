#pragma once

#include <engine/FollowCamera2D.h>
#include <engine/PixelCanvas.h>
#include <engine/Scene.h>
#include <engine/TouchControls.h>
#include <ui/Canvas.h>

#include "Hero.h"
#include "Session.h"
#include "Stage.h"

// The size pixel art is drawn at, before it's made as large as the window allows
constexpr int SCREEN_WIDTH = 320;
constexpr int SCREEN_HEIGHT = 180;

// One level being played
class PlayScene : public engine::Scene
{
public:
    PlayScene(Session& session, int level);

private:
    void onPrepare(engine::Loader& loader) override;
    void onLoad() override;
    void onUnload() override;
    void onEnter() override;
    void onFixedUpdate(double dt) override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw2D() override;

    void addHud();
    void updateHud(float dt);
    void readControls();
    void startFromLantern();
    void reactTo(const HeroNews& news);
    void reactTo(const Stage::News& news);
    void save();
    void finish();

    Session& mSession;
    int mLevel = 0;
    Stage mStage;
    Hero mHero;
    HeroWishes mWishes;
    engine::FollowCamera2D mView;
    engine::PixelCanvas mScreen{ SCREEN_WIDTH, SCREEN_HEIGHT };
    float mAlpha = 0.0f;
    float mHurtSeconds = 0.0f; // Since being hurt
    float mSavedSeconds = 0.0f; // Left of showing that it's saved
    bool mIsFinished = false;

    ui::Canvas mHud;
    ui::Id mGems = ui::ROOT;
    ui::Id mGemBar = ui::ROOT;
    ui::Id mSign = ui::ROOT;
    ui::Id mSignText = ui::ROOT;
    ui::Id mSaved = ui::ROOT;
    engine::TouchControls mTouchControls;
    int mJumpButton = 0;
    int mPauseButton = 0;
};
