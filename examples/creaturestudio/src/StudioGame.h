#pragma once

#include <array>
#include <memory>
#include <string>
#include <vector>

#include <creatures/Creature.h>
#include <creatures/Moves.h>
#include <creatures/Mover.h>
#include <creatures/Skin.h>
#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/OrbitCamera.h>
#include <engine/Sky.h>
#include <ui/Canvas.h>
#include <ui/Theme.h>

// The creator's first step: one seamless skin over any creature, on a stage to walk round and look at from every side,
// underneath too, while it moves, coils and bends as far as it goes
class StudioGame : public engine::Game
{
public:
    explicit StudioGame(const engine::GameConfig& config) : engine::Game(config), mHud(mTheme) {}

private:
    enum class Doing
    {
        STANDING,
        WALKING,
        RUNNING,
        COILING,
        BENDING,
        DRIVING
    };

    void onInit() override;
    void onShutdown() override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void useHud();
    void makeCreature();
    engine::Vector3 findWanted() const;
    void move(float dt);
    void pose();
    void look(float dt);
    void drawSolids() const;

    std::string mName;
    std::unique_ptr<creatures::Creature> mpCreature;
    creatures::Mover mMover;
    creatures::Skin mSkin;
    std::array<creatures::Moves, 2> mMoves; // A dog's and a cat's
    std::vector<creatures::LimbDesign> mLimbs;
    std::vector<engine::BonePlace> mLocal;
    std::vector<engine::BonePlace> mPlaces;
    bool mIsPosed = false; // Drawn in mPlaces rather than as it stands
    float mTime = 0.0f;
    engine::Vector3 mEye = { 0.0f, 1.0f, -3.0f }; // Where the camera was last frame
    engine::Vector3 mSeen{}; // And what it looked at

    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Mesh mFloor;
    engine::Mesh mStage;
    engine::OrbitCamera mOrbit;

    ui::Theme mTheme;
    ui::Canvas mHud;
    ui::Id mWho = ui::ROOT;
    ui::Id mShape = ui::ROOT;
    ui::Id mLook = ui::ROOT;
    ui::Id mDoing = ui::ROOT;
    ui::Id mTurning = ui::ROOT;
    std::array<ui::Id, 5> mViews{};
    ui::Id mHint = ui::ROOT;
    std::vector<std::string> mNames;
    std::array<int, 3> mMade = { -1, -1, -1 }; // Which creature, skin and look the one there is
};
