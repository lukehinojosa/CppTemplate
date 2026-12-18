#pragma once

#include <array>

#include <cyclone/cyclone.h>

#include <engine/FollowCamera.h>
#include <engine/Game.h>
#include <engine/Lighting.h>
#include <engine/Sky.h>
#include <engine/TouchControls.h>
#include <ui/Canvas.h>

#include "Comparison.h"
#include "Place.h"

// Walk round a field, a gorge, a hall, a small room and a cave, and hear what each does to a sound. The walls and echoes can be
// worked out by the processor, by a ray tracing graphics card, or not at all.
class EchoesGame : public engine::Game
{
public:
    explicit EchoesGame(const engine::GameConfig& config) : engine::Game(config) {}

private:
    void onInit() override;
    void onShutdown() override;
    void onFixedUpdate(double dt) override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void addReadings();
    void readControls(float dt);
    void readHud();
    void placeCamera(float dt, float alpha);
    void placeInHeadset(engine::Vector3 feet);
    void goTo(Spot spot);
    void playSounds(float dt);
    engine::Vector3 findSource();
    void showReadings(float dt);
    void drawGraph() const;

    Place mPlace;
    cyclone::World mWorld;
    cyclone::Character mVisitor;
    engine::FollowCamera mEyes;
    engine::TouchControls mTouchControls;
    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Mesh mSpeaker;
    Comparison mComparison;

    engine::Vector2 mWalk{};
    engine::Vector3 mLast{};
    engine::Vector3 mNext{};
    engine::SoundHandle mTune;
    engine::Vector3 mHeadAtStart{}; // In their room, which is where the visitor stands
    bool mIsInHeadset = false;
    bool mHasTurned = false;
    bool mWasPlayDown = false;
    bool mWasMenuDown = false;
    bool mHasAsked = false; // For a sound, with a button
    float mSincePlayed = 0.0f;
    std::array<float, acoustics::GRAPH_STEPS> mGraph{}; // Blended, as each picture's own jumps about

    ui::Theme mTheme;
    ui::Canvas mHud{ mTheme };
    ui::Id mPanel = ui::ROOT;
    ui::Id mTracing = ui::ROOT;
    ui::Id mSound = ui::ROOT;
    ui::Id mSource = ui::ROOT;
    ui::Id mSmoothing = ui::ROOT;
    ui::Id mRays = ui::ROOT;
    ui::Id mEchoes = ui::ROOT;
    ui::Id mRepeats = ui::ROOT;
    ui::Id mDoor = ui::ROOT;
    ui::Id mCompare = ui::ROOT;
    std::array<ui::Id, (std::size_t)Spot::COUNT> mSpots{};
    std::array<ui::Id, Comparison::ROUNDS> mLines{};
    ui::Id mReading = ui::ROOT;
    ui::Id mWork = ui::ROOT;
    ui::Id mHint = ui::ROOT;
    ui::Id mTravel = ui::ROOT;
    ui::Id mDoppler = ui::ROOT;
    ui::Id mBounces = ui::ROOT;
};
