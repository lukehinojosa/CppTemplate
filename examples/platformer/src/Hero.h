#pragma once

#include <engine/SpriteSheet.h>
#include <engine/TileMover.h>

namespace engine
{
    class Loader;
    class Tilemap;
}

// What the player asks for
struct HeroWishes
{
    float across = 0.0f; // From -1 to 1
    bool hasJumped = false;
    bool isJumping = false; // Still holding it, for a higher jump
    bool isGoingDown = false; // Through a platform
};

// What happened in a step, for sounds and dust
struct HeroNews
{
    bool hasJumped = false;
    bool hasLanded = false;
};

// Runs and jumps. Jumps still work a moment after running off an edge, or asked for a moment before landing.
class Hero
{
public:
    void prepare(engine::Loader& loader);
    // After it's loaded
    void start(engine::Vector2 feet);

    // Once a fixed step
    HeroNews step(const engine::Tilemap& map, const HeroWishes& wishes, float dt);
    // Into the air, off a spring or a slug. Holding jump goes no higher.
    void bounce(float speed);
    // Can't do anything until the next start()
    void hurt();

    // Once a frame. True when a foot came down.
    [[nodiscard]] bool update(double dt);
    void draw(float alpha) const;

    engine::Vector2 getFeet() const { return mMover.position; }
    engine::Vector2 getVelocity() const { return mMover.velocity; }
    engine::Vector2 getShown(float alpha) const;
    engine::Rectangle getArea() const { return mMover.getArea(); }
    [[nodiscard]] bool isHurt() const { return mIsHurt; }
    [[nodiscard]] bool isOnGround() const { return mMover.isOnGround(); }

private:
    void run(float across, float dt);
    void pickMotion(float across);

    engine::SpriteSheet mSheet;
    engine::SpritePlayer mSprite;
    engine::TileMover mMover;
    engine::Vector2 mLast{}; // A step ago
    float mSinceGround = 0.0f;
    float mSinceAsked = 0.0f;
    float mLanding = 0.0f; // Seconds left of looking squashed
    bool mIsRising = false; // From a jump that letting go cuts short
    bool mIsHurt = false;
    bool mIsFacingLeft = false;
};
