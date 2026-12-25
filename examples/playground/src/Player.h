#pragma once

#include <deque>
#include <string>

#include <engine/Animator.h>
#include <engine/Bindings.h>
#include <engine/Camera.h>
#include <engine/Feet.h>
#include <engine/FollowCamera.h>
#include <engine/Headset.h>
#include <engine/Model.h>
#include <engine/TouchControls.h>
#include <objects/Camera.h>
#include <objects/Character.h>
#include <objects/GameObject.h>

// What someone wants this frame, from whichever controls they have
struct Wishes
{
    engine::Vector2 walk{}; // Back is +y
    engine::Vector2 look{}; // Radians
    bool isRunning = false;
    bool isCrouching = false;
    bool hasJumped = false;
    bool hasWaved = false;
};

// The person being played: how they move, what they look like, what they throw and the camera that follows them. In VR
// they're seen through, and walking about the room moves them too. It goes beside a Character.
class Player : public objects::Component
{
public:
    static constexpr const char* TYPE = "Player";

    Player();

    void launch(engine::Vector3 velocity);
    void shake(float strength) { mShake.add(strength); }

    engine::Vector3 getFeet() const;
    engine::Vector3 getMiddle() const;
    engine::Vector3 getForward() const { return mFollow.getForward(); }
    const engine::Bindings& getBindings() const { return mBindings; }
    [[nodiscard]] bool isUsingTouch() const { return mTouchControls.isVisible(); }
    // This frame, by key, button or touch
    [[nodiscard]] bool hasAskedForGizmos() const;
    [[nodiscard]] bool hasAskedToStartAgain() const;
    // For what the physics is asked
    cyclone::QueryFilter getOthers() const { return { .pIgnore = getCharacter().getRigidBody() }; }

    void visit(objects::Properties& values) override;
    void publish(objects::NamedValues& values) override;
    void onKeep(core::Snapshot& snapshot) override;
    void onPrepare(engine::Loader& loader) override;
    void onStart() override;
    void onFixedUpdate(float dt) override;
    void onUpdate(float dt) override;
    void onDraw(const objects::Drawing& drawing) override;
    void onDraw2D() override;
    [[nodiscard]] bool findBox(engine::Box& box) override;

private:
    objects::Character& getCharacter() const;

    // In PlayerControls.cpp
    Wishes readControls(float dt);
    void useButtons();
    void throwOne();

    void land();
    // Keeps the player's own space around the character, who follows their head about the room
    void updateInHeadset(engine::Camera3D& camera, const engine::Headset& headset);
    void turnBody(float dt);
    void animate(float speed, float dt);
    engine::Matrix getDrawnPlace() const;

    std::string mFigure = "assets/figure.glb";
    std::string mThrown = "assets/ball.prefab";
    int mMostThrown = 12;
    float mThrowSpeed = 16.0f;
    objects::Reference<objects::Camera> mCamera;

    engine::Bindings mBindings;
    engine::TouchControls mTouchControls;
    int mJumpButton = 0;
    int mThrowButton = 0;
    int mGizmoButton = 0;
    bool mNeedsHelp = false; // With the keyboard, until they've clicked to look around
    std::deque<objects::Reference<objects::GameObject>> mInPlay;

    engine::Animator mAnimator;
    engine::Feet mFeetOnGround;
    int mHead = -1;
    bool mIsAnimated = false; // It isn't until it starts, such as in the editor
    engine::FollowCamera mFollow;
    engine::CameraShake mShake;
    Wishes mWishes;
    bool mWantsJump = false; // Kept until a step has seen it

    engine::Vector3 mRoomMove{}; // How far they've walked about their room since the last step
    engine::Vector3 mHeadInSpace{}; // Where their head is from the middle of their space
    float mFacing = 0.0f; // Radians
    bool mIsSeen = true;
    bool mIsInHeadset = false;
    bool mHasTurned = false;
    bool mWasTriggerDown = false;
};
