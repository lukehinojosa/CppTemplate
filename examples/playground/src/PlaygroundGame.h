#pragma once

#include <array>
#include <string>
#include <vector>

#include <core/Config.h>
#include <cyclone/cyclone.h>

#include <engine/Bindings.h>
#include <engine/Effects.h>
#include <engine/Game.h>
#include <engine/Level.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>
#include <engine/Sky.h>
#include <engine/SoundBank.h>
#include <engine/TouchControls.h>
#include <ui/Canvas.h>

#include "Player.h"

// A walk round a level made in Blender, with everything a 3D game tends to need: a character, a camera that follows
// them, effects, sounds that come from somewhere, and a look at what the physics sees. It works in VR and by touch too.
class PlaygroundGame : public engine::Game
{
public:
    PlaygroundGame(const engine::GameConfig& config, const core::Config& settings);

private:
    // Something the level moves back and forth
    struct Mover
    {
        engine::LevelObject* pObject = nullptr;
        engine::Vector3 travel{};
        float seconds = 1.0f;
        float wait = 0.0f;
        float time = 0.0f;
        bool isWanted = true; // For doors, whether it should be open
        engine::SoundHandle sound;
    };

    struct Ball
    {
        cyclone::RigidBody body;
        cyclone::SphereCollider collider;
        engine::Vector3 last{};
        engine::Vector3 next{};
        bool isInPlay = false;
    };

    void onInit() override;
    void onShutdown() override;
    void onFixedUpdate(double dt) override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    void startLevel();
    void leaveLevel();
    void startMovers();
    void startBalls();
    void bindControls();
    void addHud();

    Wishes readControls(float dt);
    void useButtons();
    void throwBall();
    void moveMovers(float dt);
    void meetTriggers();
    void enterTrigger(const cyclone::TriggerTouch& touch);
    void hearKnocks();
    void explode(engine::Vector3 place);
    void lightFuses();

    // Just out of whatever makes a sound, towards whoever is listening, so it isn't muffled by that
    engine::Vector3 findNearSide(engine::Vector3 place);
    void updateSounds();
    void updateHud(float dt);
    void spinCoins();
    void showGizmos();
    void drawSolids(const engine::Frustum* pSeen);

    core::Config mSettings;
    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Level mLevel;
    cyclone::World mWorld;
    Player mPlayer;
    engine::Effects mEffects;
    engine::SoundBank mSounds{ getAudio() };
    engine::Bindings mBindings;
    engine::TouchControls mTouchControls;
    int mJumpButton = 0;
    int mThrowButton = 0;
    int mGizmoButton = 0;

    std::vector<Mover> mMovers;
    std::vector<engine::SoundHandle> mFires;
    std::vector<bool> mFlickers; // For each of the level's lights
    std::vector<engine::LevelObject*> mCoins; // Those still to be found
    std::vector<engine::LevelObject*> mBombs; // Those that haven't gone off
    std::vector<engine::LevelObject*> mLit; // Those about to
    std::array<Ball, 12> mBalls;
    std::size_t mNextBall = 0;
    engine::Mesh mBallMesh;
    int mCoinsFound = 0;
    int mCoinsInAll = 0;
    float mTime = 0.0f;
    float mAlpha = 0.0f; // Between the last two fixed steps
    float mSinceKnock = 0.0f;
    bool mWasTriggerDown = false;

    ui::Theme mTheme;
    ui::Canvas mHud{ mTheme };
    ui::Id mCoinText = ui::ROOT;
    ui::Id mCoinBar = ui::ROOT;
    ui::Id mHelp = ui::ROOT;
};
