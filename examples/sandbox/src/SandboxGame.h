#pragma once

#include <memory>
#include <string>
#include <vector>

#include <ai/Flocking.h>
#include <cyclone/cyclone.h>
#include <engine/FlyCamera.h>
#include <engine/Font.h>
#include <engine/Game.h>
#include <engine/GraphicsBufferManager.h>
#include <engine/InstancedMesh.h>
#include <engine/Lighting.h>
#include <engine/LiveSound.h>
#include <engine/Mesh.h>
#include <engine/Sky.h>
#include <engine/Terrain.h>
#include <engine/Unit.h>
#include <synth/Roar.h>

#include "Feature.h"
#include "InputTranslator.h"
#include "Walkers.h"

// A body in the physics playground; the world keeps pointers, so these live on the heap
enum class PlaygroundShape
{
    BOX,
    BALL,
    CONVEX
};

struct PlaygroundBody
{
    cyclone::RigidBody body;
    std::unique_ptr<cyclone::Collider> pCollider;
    PlaygroundShape shape = PlaygroundShape::BOX;
    int convexShape = -1;
    engine::Color color = engine::WHITE;
    int fractureLevelsLeft = 0; // Breaks on a hard hit while above 0
    cyclone::Vector3 velocityBeforeStep;

    // The pose before the last physics step, for drawing between steps
    cyclone::Vector3 previousPosition;
    cyclone::Quaternion previousOrientation;
};

// Everything game.yaml can change
struct SandboxSettings
{
    engine::GameConfig game{ "CppTemplate Sandbox" };
    float restitution = 0.6f;
    std::string relayUrl = "ws://localhost:9000";
};

// The starting scene: replace its contents with your project
class SandboxGame : public engine::Game
{
public:
    explicit SandboxGame(const SandboxSettings& settings);

private:
    void onInit() override;
    void onShutdown() override;
    void onFixedUpdate(double dt) override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onArrangeViews(engine::ViewList& views) override;
    void onDraw3D() override;
    void onDraw2D() override;
    void onGui() override;
    void handleEvent(const core::Event& theEvent) override;

    void resetScene();
    void spawnFlock();
    void createUnitSprites();
    void makeMeshes();
    void createSounds();
    void drawHeadsetGui();
    void drawRoarGui();
    void plantTrees();
    void handleUnitEvent(const core::Event& theEvent);
    void drawScene();
    void buildPlayground();
    void clearPlayground();
    void placePlatform();
    void stackPlayground();
    void dropConvexShapes();
    void hangChain(engine::Vector3 anchor, int links);
    PlaygroundBody* addPlaygroundBox(engine::Vector3 position, engine::Vector3 halfSize, float mass);
    PlaygroundBody* addPlaygroundBall(engine::Vector3 position, float radius, float mass);
    // Null for a shape that isn't there
    [[nodiscard]] PlaygroundBody* addPlaygroundConvex(int shapeIndex, engine::Vector3 position, float mass);
    PlaygroundBody* addPlaygroundBody(std::unique_ptr<PlaygroundBody> pBody);
    void removePlaygroundBody(PlaygroundBody* pBody);
    void stepPlayground(double dt);
    void fractureHitBodies();
    void fractureBody(PlaygroundBody* pBody);
    void addFragment(const cyclone::BoxFragment& piece, const PlaygroundBody& whole);
    // The deepest contact touching a body, or its middle
    cyclone::Vector3 findImpact(const PlaygroundBody& body) const;
    engine::Matrix interpolatedTransform(const PlaygroundBody& body) const;
    void throwBall();
    void dropBallOnGlass();
    void drawPlayground();
    void drawPlaygroundBody(const PlaygroundBody& body);
    // Lit and shadowed
    void drawSolid(const engine::Mesh& mesh, const engine::Matrix& transform, engine::Color color) const;
    void drawFlock();
    void drawPlaygroundContacts();
    void drawPlaygroundGui();
    void drawPhysicsSettings();
    void drawUpscalerGui();
    void drawQualityGui();
    void drawWorldGui();
    engine::Vector3 getSunDirection() const;

    std::string mRelayUrl;
    std::unique_ptr<InputTranslator> mpTranslator;
    engine::FlyCamera mFlyCamera;

    cyclone::RigidBody mBody;
    cyclone::Vector3 mPreviousPosition;
    engine::Vector3 mRenderPosition{};
    engine::Mesh mCube;
    engine::Matrix mCubeTransform = engine::makeIdentity();
    float mRestitution = 0.6f;
    bool mPaused = false;
    int mBounces = 0;

    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Terrain mTerrain;
    engine::TerrainSettings mTerrainSettings;
    bool mShadows = true;
    engine::InstancedMesh mTrees;
    bool mShowTrees = true;
    Walkers mWalkers;
    bool mShowWalkers = true;
    bool mCapsuleShadows = true;
    bool mShowCapsules = false;
    engine::Font mFont;
    engine::Font3D mFont3D;
    bool mShowMap = false;
    float mTimeOfDay = 0.15f; // 0 sunrise, 0.25 noon, 0.5 sunset, 0.75 midnight

    // The roar comes first, as the sound playing it must stop before it goes
    synth::Roar mRoar;
    engine::LiveSound mRoarSound;
    float mThrottle = 0.0f;
    float mAir = 1.0f;

    cyclone::World mPhysics{ 4096 };
    cyclone::BoxCollider mPlatform;
    cyclone::PlaneCollider mCatchFloor;
    cyclone::Explosion mExplosion;
    std::vector<std::unique_ptr<PlaygroundBody>> mPlayBodies;
    std::vector<PlaygroundBody*> mBroken; // Filled each step
    std::vector<cyclone::ConvexCollider> mConvexShapes;
    std::vector<engine::Mesh> mConvexMeshes; // One for each of those
    float mRenderAlpha = 1.0f;
    int mBroadPhase = 1;
    int mResolver = 0;
    std::vector<std::unique_ptr<cyclone::Joint>> mJoints;
    engine::Vector3 mPlaygroundCenter{};
    engine::Mesh mUnitCube;
    engine::Mesh mUnitSphere;
    int mThrownBalls = 0;
    bool mShowContacts = false;
    bool mShowWires = false;

    ai::Flock mFlock;
    engine::Mesh mBoidMesh;
    bool mShowFlock = true;

    engine::GraphicsBufferManager mBuffers;
    engine::UnitManager mUnits;
    engine::Animation mUnitSpin;
    engine::Animation mUnitPulse;
    bool mUnitsFrozen = false;

    std::vector<std::unique_ptr<Feature>> mFeatures;
};
