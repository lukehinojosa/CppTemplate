#pragma once

#include <vector>

#include <cyclone/cyclone.h>
#include <engine/FlyCamera.h>
#include <engine/Scene.h>
#include <engine/TouchControls.h>
#include <ui/Canvas.h>

#include "../Session.h"

// A physics box, plus its pose before the last physics step so drawing can blend between steps
struct Box
{
    cyclone::RigidBody body;
    cyclone::BoxCollider collider;
    cyclone::Vector3 previousPosition;
    cyclone::Vector3 previousVelocity;
    cyclone::Quaternion previousOrientation;
    engine::Color color{};
};

// Drops physics boxes on a floor: where game code goes. Escape or P pauses.
class PlayScene : public engine::Scene
{
public:
    explicit PlayScene(Session& session);

private:
    void onLoad() override;
    void onEnter() override;
    void onFixedUpdate(double dt) override;
    void onUpdate(double frameDt, double alpha) override;
    void onDraw3D() override;
    void onDraw2D() override;

    void addHud();
    void nameButtons();
    void updateHud(float dt);
    void resetScene();
    void addBox(engine::Vector3 position, engine::Vector3 halfSize, engine::Color color,
                engine::Quaternion orientation = engine::identity());
    void dropBox();
    void pause();

    cyclone::World mWorld;
    cyclone::PlaneCollider mGround;
    std::vector<Box> mBoxes; // The world points into it, so it never grows past the room made in onLoad()

    Session& mSession; // counts each game and box, for the title screen to show
    int mTowerHeight = 4;
    engine::FlyCamera mFlyCamera;
    float mAlpha = 0.0f;

    ui::Canvas mHud; // Stays up while playing
    ui::Id mCount = ui::ROOT;
    ui::Id mRoom = ui::ROOT;
    ui::Id mDetails = ui::ROOT;
    ui::Id mDrop = ui::ROOT;
    ui::Id mReset = ui::ROOT;
    ui::Id mHelp = ui::ROOT;

    // A stick and buttons for phones, shown once the screen is touched
    engine::TouchControls mTouchControls;
    int mDropButton = 0;
    int mResetButton = 0;
    int mPauseButton = 0;
};
