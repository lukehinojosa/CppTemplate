#pragma once

#include <array>

#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/OrbitCamera.h>
#include <engine/Picking.h>
#include <engine/Sky.h>
#include <ui/Canvas.h>
#include <ui/Theme.h>

#include "Bodies.h"
#include "Travellers.h"
#include "Worlds.h"

// Several odd places with people, beetles and birds finding their way about them. Click to send them somewhere.
class PathsGame : public engine::Game
{
public:
    explicit PathsGame(const engine::GameConfig& config) : engine::Game(config), mHud(mTheme) {}

private:
    void onInit() override;
    void onShutdown() override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void prepareWorlds();
    void enter(int world);
    void usePointer();
    // What's under the mouse or the finger
    ai::TriangleTree::Hit findPointed();
    void showMap();
    void drawSolids() const;

    std::array<World, WORLDS> mWorlds;
    engine::Loader mLoader; // After the worlds, which it fills
    int mWorld = -1; // None until it's ready
    int mWanted = 0;
    Bodies mBodies;
    Travellers mTravellers;

    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Mesh mStars;
    engine::OrbitCamera mOrbit;
    engine::Vector2 mPressed{}; // Where the mouse went down, to tell a click from a drag

    ui::Theme mTheme;
    ui::Canvas mHud;
    ui::Id mPicker = ui::ROOT;
    ui::Id mAbout = ui::ROOT;
    ui::Id mShowsMap = ui::ROOT;
    ui::Id mShowsPaths = ui::ROOT;
    ui::Id mPutsCrates = ui::ROOT;
    ui::Id mClear = ui::ROOT;
};
