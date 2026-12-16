#include "Hero.h"

#include <algorithm>
#include <cmath>

#include <engine/Loader.h>
#include <engine/Tilemap.h>

#include "core/Assert.h"

using engine::Vector2;

namespace
{
    // In pixels and seconds
    constexpr float RUN_SPEED = 122.0f;
    constexpr float SPEED_UP = 900.0f;
    constexpr float SPEED_UP_IN_AIR = 620.0f;
    constexpr float JUMP_SPEED = 322.0f;
    constexpr float GRAVITY = 920.0f;
    constexpr float FASTEST_FALL = 360.0f;
    constexpr float CUT_SHORT = 0.45f; // Of the speed that's kept on letting go of a jump
    constexpr float GRACE = 0.1f;
    constexpr float LONG_AGO = 10.0f;
    constexpr float HURT_SPEED = 210.0f;
    constexpr float LANDING_SECONDS = 0.08f;
}

void Hero::prepare(engine::Loader& loader)
{
    loader.load(mSheet, "assets/platformer/hero.json");
}

void Hero::start(Vector2 feet)
{
    mSprite = engine::SpritePlayer(mSheet);
    mMover = engine::TileMover();
    mMover.position = feet;
    mMover.size = { 9.0f, 18.0f };
    mLast = feet;
    mSinceGround = LONG_AGO;
    mSinceAsked = LONG_AGO;
    mLanding = 0.0f;
    mIsRising = false;
    mIsHurt = false;
    mIsFacingLeft = false;
    CORE_ASSERT(mSheet.getFrameCount() > 0);
}

void Hero::run(float across, float dt)
{
    CORE_ASSERT(std::abs(across) <= 1.0f);
    CORE_ASSERT(dt > 0.0f);
    const float most = (mMover.isOnGround() ? SPEED_UP : SPEED_UP_IN_AIR) * dt;
    const float wanted = across * RUN_SPEED;
    mMover.velocity.x += std::clamp(wanted - mMover.velocity.x, -most, most);
    if (across != 0.0f)
    {
        mIsFacingLeft = across < 0.0f;
    }
}

HeroNews Hero::step(const engine::Tilemap& map, const HeroWishes& wishes, float dt)
{
    CORE_ASSERT(dt > 0.0f);
    HeroNews news;
    mLast = mMover.position;
    mMover.velocity.y = std::min(mMover.velocity.y + GRAVITY * dt, FASTEST_FALL);
    if (mIsHurt)
    {
        mMover.position += mMover.velocity * dt; // Falls through everything
        return news;
    }
    run(wishes.across, dt);
    mSinceGround = mMover.isOnGround() ? 0.0f : mSinceGround + dt;
    mSinceAsked = wishes.hasJumped ? 0.0f : mSinceAsked + dt;
    if (mSinceAsked < GRACE && mSinceGround < GRACE)
    {
        mMover.velocity.y = -JUMP_SPEED;
        mSinceAsked = LONG_AGO;
        mSinceGround = LONG_AGO;
        mIsRising = true;
        news.hasJumped = true;
    }
    if (mIsRising && !wishes.isJumping && mMover.velocity.y < 0.0f)
    {
        mMover.velocity.y *= CUT_SHORT;
        mIsRising = false;
    }
    mMover.isDroppingThrough = wishes.isGoingDown;
    mMover.move(map, dt);
    news.hasLanded = mMover.hasLanded();
    mIsRising = mIsRising && mMover.velocity.y < 0.0f;
    mLanding = news.hasLanded ? LANDING_SECONDS : std::max(mLanding - dt, 0.0f);
    pickMotion(wishes.across);
    CORE_ASSERT(std::isfinite(mMover.position.x) && std::isfinite(mMover.position.y));
    return news;
}

void Hero::pickMotion(float across)
{
    CORE_ASSERT(!mIsHurt);
    CORE_ASSERT(mLanding >= 0.0f);
    const float speed = std::abs(mMover.velocity.x);
    if (!mMover.isOnGround())
    {
        mSprite.play(mMover.velocity.y < 0.0f ? "jump" : "fall");
    }
    else if (across != 0.0f && speed > 1.0f)
    {
        mSprite.play("run");
    }
    else
    {
        mSprite.play(mLanding > 0.0f ? "land" : "idle");
    }
    mSprite.setSpeed(mSprite.getPlaying() == "run" ? std::max(speed / RUN_SPEED, 0.3f) : 1.0f);
}

void Hero::bounce(float speed)
{
    CORE_ASSERT(speed > 0.0f);
    mMover.velocity.y = -speed;
    mSinceGround = LONG_AGO;
    mIsRising = false;
}

void Hero::hurt()
{
    CORE_ASSERT(!mIsHurt);
    mIsHurt = true;
    mMover.velocity = { mIsFacingLeft ? 40.0f : -40.0f, -HURT_SPEED };
    mSprite.play("hurt");
    mSprite.setSpeed(1.0f);
}

bool Hero::update(double dt)
{
    CORE_ASSERT(dt >= 0.0);
    (void)mSheet.reloadIfEdited(); // The player finds its place again by itself
    mSprite.update(dt);
    return mSprite.getPlaying() == "run" && (mSprite.hasReached(0) || mSprite.hasReached(3));
}

Vector2 Hero::getShown(float alpha) const
{
    CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
    return lerp(mLast, mMover.position, alpha);
}

void Hero::draw(float alpha) const
{
    const Vector2 place = getShown(alpha);
    mSprite.draw({ std::round(place.x), std::round(place.y) + 1.0f }, { .isFlipped = mIsFacingLeft });
    CORE_ASSERT(mSheet.getFrameCount() > 0);
}
