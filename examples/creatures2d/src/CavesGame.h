#pragma once

#include <engine/FollowCamera2D.h>
#include <engine/Game.h>
#include <engine/PixelCanvas.h>
#include <ui/Canvas.h>
#include <ui/Theme.h>

#include "Cave.h"
#include "Pack.h"

// Every animal of the creature garden in 2D, in a cave seen from the side. Drive any of them with the keys, pull them
// about with the mouse, and watch the others find their own ways round.
class CavesGame : public engine::Game
{
public:
    explicit CavesGame(const engine::GameConfig& config) : engine::Game(config), mScreen(480, 270), mHud(mTheme) {}

private:
    void onInit() override;
    void onShutdown() override;
    void onFixedUpdate(double dt) override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw2D() override;

    void addHud();
    void useHud();
    void readKeys();
    void usePointer();
    void drawWorld() const;
    [[nodiscard]] bool isPixelArt() const;
    engine::Vector2 findPointer() const;

    Cave mCave;
    Pack mPack;
    Controls mControls;
    bool mWantsJump = false;
    int mDriven = 0;

    engine::FollowCamera2D mView;
    engine::PixelCanvas mScreen;
    ui::Theme mTheme;
    ui::Canvas mHud;
    ui::Id mWho = ui::ROOT;
    ui::Id mSpeed = ui::ROOT;
    ui::Id mLimp = ui::ROOT;
    ui::Id mWanders = ui::ROOT;
    ui::Id mPixels = ui::ROOT;
    ui::Id mShowsPoints = ui::ROOT;
    ui::Id mBlob = ui::ROOT;
    ui::Id mSplit = ui::ROOT;
};
