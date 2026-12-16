#pragma once

#include <cyclone/cyclone.h>

#include <engine/Animator.h>
#include <engine/Camera.h>
#include <engine/Feet.h>
#include <engine/FollowCamera.h>
#include <engine/Headset.h>
#include <engine/Lighting.h>
#include <engine/Model.h>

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

// The person being played: how they move, what they look like and the camera that follows them. In VR they're seen
// through, and walking about the room moves them too.
class Player
{
public:
    void load();
    void addTo(cyclone::World& world) { mCharacter.addTo(world); }
    void removeFrom(cyclone::World& world) { mCharacter.removeFrom(world); }
    void start(engine::Vector3 feet, engine::Vector3 forward);

    // Once a frame, before update()
    void want(const Wishes& wishes);
    // Once a fixed step, before the world's
    void step(cyclone::World& world, float dt);
    void update(engine::Camera3D& camera, const engine::Headset& headset, const cyclone::World& world, float dt, float alpha);
    void draw(const engine::Lighting& lighting) const;

    void launch(engine::Vector3 velocity);
    void shake(float strength) { mShake.add(strength); }
    void switchView();

    [[nodiscard]] bool hasLanded() const { return mCharacter.hasLanded() && mFallSpeed > 2.0f; }
    float getFallSpeed() const { return mFallSpeed; }
    // True once for each footstep
    [[nodiscard]] bool takeFootstep();
    engine::Vector3 getFeet() const { return mFeet; }
    engine::Vector3 getMiddle() const;
    engine::Vector3 getForward() const { return mFollow.getForward(); }
    cyclone::Character& getCharacter() { return mCharacter; }
    cyclone::QueryFilter getOthers() const { return { .pIgnore = mpBody }; }

private:
    // Keeps the player's own space around the character, who follows their head about the room
    void updateInHeadset(engine::Camera3D& camera, const engine::Headset& headset, float dt);
    void turnBody(const cyclone::World& world, float dt);
    void animate(const cyclone::World& world, float speed, float dt);
    engine::Matrix getPlace() const;

    cyclone::Character mCharacter;
    const cyclone::RigidBody* mpBody = &mCharacter.getBody();
    engine::Model mModel;
    engine::Animator mAnimator;
    engine::Feet mFeetOnGround;
    int mHead = -1;
    engine::FollowCamera mFollow;
    engine::CameraShake mShake;
    Wishes mWishes;
    bool mWantsJump = false; // Kept until a step has seen it

    engine::Vector3 mLast{};
    engine::Vector3 mNext{};
    engine::Vector3 mFeet{}; // Between the two
    engine::Vector3 mRoomMove{}; // How far they've walked about their room since the last step
    engine::Vector3 mHeadInSpace{}; // Where their head is from the middle of their space
    float mFacing = 0.0f; // Radians
    float mFallSpeed = 0.0f;
    bool mHasStepped = false;
    bool mIsSeen = true;
    bool mIsInHeadset = false;
    bool mHasTurned = false;
};
