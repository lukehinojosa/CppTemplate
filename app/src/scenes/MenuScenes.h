#pragma once

#include <engine/Scene.h>
#include <engine/Shader.h>
#include <ui/Canvas.h>

#include "../Session.h"

// The first screen: the game's name, what's happened so far this run, and a way in
class TitleScene : public engine::Scene
{
public:
    explicit TitleScene(Session& session) : mSession(session), mMenu(session.theme) {}

private:
    void onLoad() override;
    void onEnter() override;
    void onUpdate(double frameDt, double alpha) override;
    void onDraw2D() override;

    void play();
    void pickQuality(int level);

    Session& mSession;
    engine::Shader mBackdropShader;

    ui::Canvas mMenu;
    ui::Id mBackdrop = ui::ROOT;
    ui::Id mTower = ui::ROOT;
    ui::Id mQuality = ui::ROOT;
    ui::Id mPlay = ui::ROOT;
    ui::Id mQuit = ui::ROOT;
    ui::Id mTally = ui::ROOT;
};

// Drawn over the paused game, which stays on screen behind it
class PauseScene : public engine::Scene
{
public:
    explicit PauseScene(Session& session) : mSession(session), mMenu(session.theme) {}

private:
    [[nodiscard]] bool isOverlay() const override { return true; }
    void onLoad() override;
    void onEnter() override;
    void onUpdate(double frameDt, double alpha) override;
    void onDraw2D() override;

    void resume();

    Session& mSession;

    ui::Canvas mMenu;
    ui::Id mDim = ui::ROOT;
    ui::Id mResume = ui::ROOT;
    ui::Id mRestart = ui::ROOT;
    ui::Id mTitle = ui::ROOT;
    ui::Id mQuit = ui::ROOT;
};
