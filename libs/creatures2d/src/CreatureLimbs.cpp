#include "creatures2d/Creature.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

namespace creatures2d
{
    using creatures::LimbKind;
    using engine::Vector2;

    namespace
    {
        constexpr float JUMP_CROUCH = 0.12f; // Seconds it crouches for before it leaps
        constexpr float JUMP_HEIGHT = 2.2f; // Times the height of its hips
        constexpr float HAND_HOLD = 0.5f; // Of its weight, held up by a hand on a pole
        constexpr int SOLVES = 6;
        constexpr float HAND_AIM_SECONDS = 0.1f;

        // The top of a ledge ahead, higher than where its feet are, to pull itself up onto
        bool findLedge(const engine::Tilemap& map, Vector2 hip, float ahead, float reach, float highest, Hold& hold)
        {
            CORE_ASSERT(ahead == 1.0f || ahead == -1.0f);
            for (int i = 1; i <= 3; i++)
            {
                const Vector2 from = hip + Vector2{ ahead * reach * 0.3f * (float)i, -reach };
                if (!isSolidAt(map, from) && castLine(map, from, from + Vector2{ 0.0f, reach * 2.0f }, Platforms::STAND, hold) && hold.out.y < -0.7f &&
                    hold.at.y < highest && engine::distance(hold.at, hip) <= reach)
                {
                    return true;
                }
            }
            CORE_ASSERT(reach > 0.0f);
            return false;
        }
    }

    void Creature::jump(Vector2 way)
    {
        CORE_ASSERT(std::isfinite(way.x) && std::isfinite(way.y));
        if (mIsLimp || mIsInAir || mJumpWait >= 0.0f || mGrip < 0.3f)
        {
            return;
        }
        const float far = engine::length(way);
        mJumpWay = far > 1.0f ? way / far : way;
        mJumpWait = JUMP_CROUCH;
        CORE_ASSERT(engine::length(mJumpWay) <= 1.001f);
    }

    void Creature::updateJump(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        if (mJumpWait < 0.0f)
        {
            return;
        }
        mJumpWait -= dt;
        mCrouch = std::max(mCrouch, 0.45f * (1.0f - std::max(mJumpWait, 0.0f) / JUMP_CROUCH));
        if (mJumpWait >= 0.0f)
        {
            return;
        }
        const float strength = std::sqrt(2.0f * mGravity * mHipHeight * JUMP_HEIGHT);
        for (int i = 0; i < (int)mPoints.points.size(); i++)
        {
            mPoints.setSpeed(i, mPoints.getSpeed(i, mLastStep) + mJumpWay * strength, mLastStep);
        }
        for (Limb& limb : mLimbs)
        {
            limb.isHolding = false;
            limb.isSwinging = false;
        }
        for (int i = 0; i < (int)mLegs.size(); i++)
        {
            mSteps.lift(i);
        }
        mIsInAir = true;
        mLooseSeconds = 0.0f;
        mCrouch = -0.15f;
        CORE_ASSERT(strength > 0.0f);
    }

    void Creature::land()
    {
        const float hard = engine::length(getSpeed()) / std::sqrt(2.0f * mGravity * mHipHeight * 3.0f);
        mIsInAir = false;
        mLooseSeconds = 0.0f;
        mSteps.landAll();
        mStumble = std::max(mStumble, std::clamp(hard - 0.6f, 0.0f, 1.0f));
        mCrouchSpeed += std::min(hard, 1.5f) * 4.0f;
        for (Limb& limb : mLimbs)
        {
            limb.sinceAim = 1.0f;
        }
        CORE_ASSERT(hard >= 0.0f);
        CORE_ASSERT(mStumble <= 1.0f);
    }

    void Creature::mirrorPoint(Point& point, Vector2 middle, Vector2 across) const
    {
        const Vector2 speed = point.at - point.before;
        point.at -= across * (2.0f * engine::dot(point.at - middle, across));
        point.before = point.at - speed;
        CORE_ASSERT(std::isfinite(point.at.x) && std::isfinite(point.at.y));
    }

    void Creature::turnRound()
    {
        CORE_ASSERT(mFacing == 1 || mFacing == -1);
        const Vector2 middle = getMiddle();
        const Vector2 across = getAlong();
        for (Point& point : mPoints.points)
        {
            mirrorPoint(point, middle, across);
        }
        for (Bend& bend : mPoints.bends)
        {
            bend.angle = -bend.angle;
        }
        for (Limb& limb : mLimbs)
        {
            Point& tip = mPoints.points[(std::size_t)limb.first];
            if (limb.isHolding)
            {
                tip.at = limb.hold.at;
                tip.before = limb.hold.at;
            }
            limb.sinceAim = 1.0f;
        }
        mFacing = -mFacing;
        mTurning = 0.0f;
        mLastAngle = getBodyAngle();
        CORE_ASSERT(mFacing == 1 || mFacing == -1);
    }

    void Creature::moveHands(const engine::Tilemap& map, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        int held = 0;
        const Limb* pBar = nullptr;
        for (Limb& limb : mLimbs)
        {
            if (limb.kind != LimbKind::ARM)
            {
                continue;
            }
            moveHand(map, limb, dt);
            held += limb.isHolding ? 1 : 0;
            pBar = limb.isHolding && limb.hold.pole == engine::Pole::ACROSS ? &limb : pBar;
        }
        if (held == 0)
        {
            return;
        }
        mGrip = std::min(mGrip + (float)held * HAND_HOLD * mTone, 1.0f);
        mLooseSeconds = 0.0f;
        mIsInAir = false;
        // Climbing up or down what it holds, or hanging from a bar and going along it hand over hand
        const float top = mSpeed * std::sqrt(mGravity * mHipHeight);
        Vector2 wanted = { getSpeed().x, mWay.y * top };
        if (pBar != nullptr)
        {
            const float below = getHip(*pBar).y - pBar->hold.at.y;
            wanted = { mWay.x * top * 0.6f, (pBar->reach * 0.85f - below) * 6.0f };
        }
        const Vector2 push = Vector2{ std::clamp((wanted.x - getSpeed().x) * 4.0f, -mGravity, mGravity),
                                      std::clamp((wanted.y - getSpeed().y) * 6.0f, -mGravity, mGravity) } * mTone;
        for (int i = 0; i < mSpineCount; i++)
        {
            mPoints.points[(std::size_t)i].push += push;
        }
        CORE_ASSERT(mGrip <= 1.0f);
    }

    void Creature::moveHand(const engine::Tilemap& map, Limb& limb, float dt)
    {
        CORE_ASSERT(limb.kind == LimbKind::ARM);
        const Vector2 hip = getHip(limb);
        limb.sinceAim += dt;
        const bool isOnGround = mGrip > 0.5f && !mIsInAir;
        const bool wantsUp = mWay.y < -0.3f || (!isOnGround && mJumpWait < 0.0f);
        if (limb.isHolding && (engine::distance(limb.hold.at, hip) > limb.reach || !wantsUp))
        {
            limb.isHolding = false;
        }
        if (!limb.isHolding && limb.canGrab && wantsUp && limb.sinceAim > HAND_AIM_SECONDS)
        {
            limb.sinceAim = 0.0f;
            const Vector2 ahead = hip + Vector2{ mWay.x * limb.reach * 0.4f, mWay.y < 0.0f ? -limb.reach * 0.7f : limb.reach * 0.3f };
            limb.isHolding = findPole(map, ahead, limb.reach * 0.9f, limb.hold) && engine::distance(limb.hold.at, hip) <= limb.reach;
            const float feet = getMiddle().y + mHipHeight * (1.0f - mCrouch) - mHipHeight * 0.4f;
            limb.isHolding = limb.isHolding || findLedge(map, hip, (float)mFacing, limb.reach, feet, limb.hold);
        }
        if (limb.isHolding)
        {
            setPin(limb, limb.hold.at, 1.0f);
            return;
        }
        const float swing = std::sin(mSteps.getPhase() * 2.0f * std::numbers::pi_v<float>) * (float)(limb.depth >= 0 ? 1 : -1);
        const Vector2 hang = hip + rotate(mirror(limb.rest.back()), getBodyTurn()) + getAlong() * (swing * limb.reach * 0.25f * mSteps.getLiveliness());
        setPin(limb, hang, 0.25f);
        CORE_ASSERT(limb.reach > 0.0f);
    }

    void Creature::solveLimbs()
    {
        CORE_ASSERT(mPoints.points.size() >= (std::size_t)mSpineCount);
        for (Limb& limb : mLimbs)
        {
            if (limb.kind == LimbKind::LEG || limb.kind == LimbKind::ARM)
            {
                solveLimb(limb);
                continue;
            }
            limb.joints[0] = mPoints.points[(std::size_t)limb.root].at;
            for (int i = 0; i < limb.count; i++)
            {
                limb.joints[(std::size_t)i + 1] = mPoints.get(limb.first + i).at;
            }
        }
        CORE_ASSERT(!mPoints.points.empty());
    }

    // Bent as it is at rest as far as it can be, while reaching from the hip to the end
    void Creature::solveLimb(Limb& limb)
    {
        const Vector2 hip = getHip(limb);
        const Vector2 end = mPoints.points[(std::size_t)limb.first].at;
        const float turn = getBodyTurn();
        const std::size_t count = limb.rest.size();
        CORE_ASSERT(count >= 2 && limb.lengths.size() == count - 1);
        for (std::size_t i = 0; i < count; i++)
        {
            limb.joints[i] = hip + rotate(mirror(limb.rest[i]), turn);
        }
        const bool isStraight = engine::distance(hip, end) >= limb.reach * 0.999f;
        for (int solve = 0; solve < (isStraight ? 1 : SOLVES); solve++)
        {
            limb.joints[count - 1] = end;
            for (std::size_t i = count - 1; i-- > 0 && !isStraight;)
            {
                limb.joints[i] = limb.joints[i + 1] + engine::normalize(limb.joints[i] - limb.joints[i + 1]) * limb.lengths[i];
            }
            limb.joints[0] = hip;
            for (std::size_t i = 1; i < count; i++)
            {
                const Vector2 way = isStraight ? end - hip : limb.joints[i] - limb.joints[i - 1];
                limb.joints[i] = limb.joints[i - 1] + engine::normalize(way) * limb.lengths[i - 1];
            }
        }
        CORE_ASSERT(std::isfinite(limb.joints[count - 1].x));
    }
}
