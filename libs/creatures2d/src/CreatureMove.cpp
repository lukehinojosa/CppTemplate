#include "creatures2d/Creature.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

namespace creatures2d
{
    using creatures::LimbKind;
    using creatures::Steps;
    using engine::Vector2;

    namespace
    {
        constexpr float PI = std::numbers::pi_v<float>;
        constexpr float LIMP_TONE = 0.03f;
        constexpr float TONE_SPEED = 2.0f; // Of tightening up again, each second
        constexpr float TURN_SECONDS = 0.22f;
        constexpr float STAND_SPRING = 400.0f;
        constexpr float STAND_DAMPING = 36.0f;
        constexpr float DRIVE = 6.0f; // How quickly it gets up to the speed it wants
        constexpr float POSTURE_SPRING = 160.0f;
        constexpr float POSTURE_DAMPING = 22.0f;
        constexpr float AIM_SECONDS = 0.08f; // Between looks for where a swinging foot will land
        constexpr float FALL_SECONDS = 0.25f; // With nothing held, before it counts as falling
        constexpr float CROUCH_SPRING = 150.0f;
        constexpr float CROUCH_DAMPING = 22.0f;
        constexpr float NECK_CARRY = 140.0f;
        constexpr float TAIL_CARRY = 35.0f;
        constexpr float WING_CARRY = 90.0f;
        constexpr float FEELER_CARRY = 45.0f;

        float findCarry(const Limb& limb)
        {
            CORE_ASSERT(limb.count >= 0);
            CORE_ASSERT(limb.root >= 0);
            switch (limb.kind)
            {
            case LimbKind::NECK:
                return NECK_CARRY;
            case LimbKind::TAIL:
                return limb.depth != 0 ? WING_CARRY : TAIL_CARRY;
            case LimbKind::FEELER:
                return FEELER_CARRY;
            default:
                return 0.0f;
            }
        }

        float ease(float part)
        {
            return part * part * (3.0f - 2.0f * part);
        }
    }

    void Creature::setGoal(Vector2 way, float speed)
    {
        CORE_ASSERT(std::isfinite(way.x) && std::isfinite(way.y));
        CORE_ASSERT(speed >= 0.0f);
        const float far = engine::length(way);
        mWay = far > 1.0f ? way / far : way;
        mSpeed = speed;
    }

    void Creature::setLimp(bool isLimp)
    {
        CORE_ASSERT(mTone > 0.0f && mTone <= 1.0f);
        mIsLimp = isLimp;
        mJumpWait = -1.0f;
        for (Limb& limb : mLimbs)
        {
            limb.isHolding = false;
            limb.isSwinging = false;
        }
        mIsInAir = !isLimp;
        CORE_ASSERT(mTone >= 0.0f);
    }

    void Creature::knock(Vector2 speed)
    {
        for (std::size_t i = 0; i < mPoints.points.size(); i++)
        {
            mPoints.setSpeed((int)i, mPoints.getSpeed((int)i, mLastStep) + speed, mLastStep);
        }
        const float hard = engine::length(speed) / std::sqrt(mGravity * mHipHeight);
        mStumble = std::max(mStumble, std::clamp(hard - 0.5f, 0.0f, 1.0f));
        CORE_ASSERT(mStumble >= 0.0f && mStumble <= 1.0f);
    }

    void Creature::update(const engine::Tilemap& map, const PhysicsSettings& settings, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(!mPoints.points.empty());
        mLastStep = dt;
        senseWall(map);
        updateFrame(dt);
        clearPins();
        if (!mIsLimp)
        {
            updateJump(dt);
            updateFeet(map, dt);
            moveHands(map, dt);
            holdUp(dt);
            pushAlong(dt);
            keepPosture(dt);
            carryParts(dt);
        }
        mPoints.tone = mTone * (1.0f - mStumble * 0.5f);
        mPoints.step(&map, settings, dt);
        solveLimbs();
    }

    void Creature::updateFrame(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        mTone = std::clamp(mTone + (mIsLimp ? -TONE_SPEED * 4.0f : TONE_SPEED) * dt, LIMP_TONE, 1.0f);
        mStumble = std::max(mStumble - dt * 2.0f, 0.0f);
        mTurning = std::min(mTurning + dt / TURN_SECONDS, 1.0f);
        const float spring = CROUCH_SPRING * mDesign.style.crouchSpring;
        mCrouchSpeed += (-mCrouch * spring - mCrouchSpeed * CROUCH_DAMPING) * dt;
        mCrouch = std::clamp(mCrouch + mCrouchSpeed * dt, -0.2f, 0.7f);
        Vector2 out{};
        const Vector2 middle = getMiddle();
        const Vector2 ahead = getAlong() * (float)mFacing;
        for (const Limb& limb : mLimbs)
        {
            // A climber goes the way its leading feet do
            const float lead = mIsClinging ? std::clamp(1.0f + engine::dot(limb.hold.at - middle, ahead) / mHipHeight, 0.2f, 3.0f) : 1.0f;
            out += limb.isHolding && limb.hold.pole == engine::Pole::NONE ? limb.hold.out * lead : Vector2{};
        }
        out += mWallOut * engine::length(out);
        Vector2 wanted = { 0.0f, -1.0f };
        if (engine::dot(out, out) > 1e-6f)
        {
            wanted = mIsClinging ? engine::normalize(out) : engine::normalize(engine::lerp(wanted, engine::normalize(out), mDesign.style.tilt * 0.6f));
        }
        const bool isHolding = engine::dot(out, out) > 1e-6f;
        const float rate = isHolding ? 10.0f : mIsInAir ? 3.0f : 0.0f;
        mUp = engine::normalize(engine::lerp(mUp, wanted, 1.0f - std::exp(-rate * dt)));
        CORE_ASSERT(std::abs(engine::length(mUp) - 1.0f) < 0.01f);
    }

    void Creature::senseWall(const engine::Tilemap& map)
    {
        mWallOut = {};
        const Vector2 ahead = getAlong() * (float)mFacing;
        if (!mIsClinging || mIsInAir || mIsLimp || findWayAlong() * (float)mFacing < 0.3f)
        {
            return;
        }
        float front = 0.0f;
        float shoulders = 0.0f;
        float reach = 0.0f;
        const Vector2 middle = getMiddle();
        for (const Point& point : mPoints.points)
        {
            front = std::max(front, engine::dot(point.at - middle, ahead) + point.radius);
        }
        for (const Limb& limb : mLimbs)
        {
            reach = std::max(reach, limb.step >= 0 ? limb.reach : 0.0f);
            shoulders = std::max(shoulders, limb.step >= 0 ? engine::dot(getHip(limb) - middle, ahead) : 0.0f);
        }
        Hold wall;
        if (castLine(map, middle, middle + ahead * (front + reach * 0.5f), Platforms::PASS, wall) && engine::dot(wall.out, ahead) < -0.5f)
        {
            mWallOut = wall.out;
            return;
        }
        // Once its front legs are past an edge they find nothing under them, and it curls round onto the far side
        const Vector2 tip = middle + ahead * shoulders;
        const Vector2 round = tip - mUp * (mHipHeight * 1.5f);
        if (!castLine(map, tip, tip - mUp * (mHipHeight * 2.0f), Platforms::PASS, wall) && castLine(map, round, round - ahead * (front + reach), Platforms::PASS, wall) &&
            engine::dot(wall.out, ahead) > 0.5f)
        {
            mWallOut = wall.out;
        }
        CORE_ASSERT(front >= 0.0f);
        CORE_ASSERT(reach >= 0.0f);
    }

    float Creature::findWayAlong() const
    {
        CORE_ASSERT(engine::length(mWay) <= 1.001f);
        const float along = engine::dot(mWay, getAlong());
        if (!mIsClinging || std::abs(mUp.y) > 0.7f)
        {
            return along;
        }
        const float into = std::max(-engine::dot(mWay, mUp), 0.0f);
        CORE_ASSERT(std::abs(engine::length(mUp) - 1.0f) < 0.01f);
        return std::clamp(along + into * (float)mFacing, -1.0f, 1.0f);
    }

    void Creature::clearPins()
    {
        mPoints.pins.clear();
        std::fill(mRootHolds.begin(), mRootHolds.end(), 0);
    }

    void Creature::setPin(const Limb& limb, Vector2 at, float strength)
    {
        CORE_ASSERT(limb.first >= 0);
        CORE_ASSERT(mPoints.pins.size() < mPoints.pins.capacity());
        mPoints.pins.push_back({ limb.first, at, strength });
    }

    void Creature::updateFeet(const engine::Tilemap& map, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        const float along = std::abs(engine::dot(getSpeed(), getAlong()));
        const float wanted = std::abs(findWayAlong()) * mSpeed * std::sqrt(mGravity * mHipHeight);
        if (!mIsInAir)
        {
            mSteps.update(std::max(along, wanted * 0.6f), mLongestStep, dt);
        }
        int holding = 0;
        for (const int leg : mLegs)
        {
            Limb& limb = mLimbs[(std::size_t)leg];
            updateFoot(map, limb, dt);
            holding += limb.isHolding ? 1 : 0;
            mRootHolds[(std::size_t)limb.root] += limb.isHolding ? 1 : 0;
        }
        const float needed = std::max(1.0f, (float)mLegs.size() * 0.5f);
        mGrip = std::min((float)holding / needed, 1.0f) * mTone;
        mLooseSeconds = holding > 0 ? 0.0f : mLooseSeconds + dt;
        mIsInAir = mIsInAir || (mLooseSeconds > FALL_SECONDS && mJumpWait < 0.0f);
        bool isTouching = false;
        for (const Point& point : mPoints.points)
        {
            isTouching = isTouching || (engine::dot(point.touching, point.touching) > 0.5f && (mIsClinging || point.touching.y < -0.5f));
        }
        if (mIsInAir && isTouching && mLooseSeconds > 0.1f)
        {
            land();
        }
        CORE_ASSERT(mGrip >= 0.0f && mGrip <= 1.0f);
    }

    void Creature::updateFoot(const engine::Tilemap& map, Limb& limb, float dt)
    {
        CORE_ASSERT(limb.step >= 0 && limb.step < (int)mSteps.getLegs().size());
        if (mIsInAir)
        {
            reachInAir(map, limb);
            return;
        }
        const Steps::Leg& leg = mSteps.getLegs()[(std::size_t)limb.step];
        limb.sinceAim += dt;
        if (leg.isUp)
        {
            swingFoot(map, limb, leg, dt);
        }
        else
        {
            plantFoot(limb, leg);
        }
        if (!limb.isHolding && !limb.isSwinging && limb.sinceAim > AIM_SECONDS)
        {
            Hold hold;
            limb.sinceAim = 0.0f;
            if (findFoothold(map, limb, getRestFoot(limb), hold))
            {
                limb.hold = hold;
                limb.isHolding = true;
            }
        }
        CORE_ASSERT(limb.reach > 0.0f);
    }

    void Creature::swingFoot(const engine::Tilemap& map, Limb& limb, const Steps::Leg& leg, float dt)
    {
        const Point& tip = mPoints.points[(std::size_t)limb.first];
        if (!limb.isSwinging)
        {
            limb.isSwinging = true;
            limb.isHolding = false;
            limb.from = tip.at;
            limb.sinceAim = AIM_SECONDS;
        }
        const Vector2 speed = getAlong() * engine::dot(getSpeed(), getAlong());
        const float left = (1.0f - leg.part) * mSteps.getAirSeconds() + mSteps.getGroundSeconds() * 0.5f;
        const Vector2 ideal = getRestFoot(limb) + speed * left;
        if (limb.sinceAim >= AIM_SECONDS)
        {
            limb.sinceAim = 0.0f;
            limb.hasTarget = findFoothold(map, limb, ideal, limb.target);
        }
        const float lift = std::min(std::max(mSteps.getGait().lift, 0.08f) * mHipHeight * 1.3f, limb.reach * 0.4f);
        const Vector2 to = limb.hasTarget ? limb.target.at : ideal;
        setPin(limb, engine::lerp(limb.from, to, ease(leg.part)) + mUp * (lift * std::sin(PI * leg.part)), 0.7f);
        CORE_ASSERT(leg.part >= 0.0f && leg.part <= 1.0f);
        CORE_ASSERT(dt > 0.0f);
    }

    void Creature::plantFoot(Limb& limb, const Steps::Leg& leg)
    {
        CORE_ASSERT(limb.step >= 0);
        if (limb.isSwinging)
        {
            limb.isSwinging = false;
            limb.isHolding = limb.hasTarget;
            limb.hold = limb.target;
        }
        if (!limb.isHolding)
        {
            setPin(limb, getRestFoot(limb), 0.15f);
            return;
        }
        const float far = engine::distance(limb.hold.at, getHip(limb));
        if (!isStandable(limb.hold, limb) || far > limb.reach * 1.25f)
        {
            limb.isHolding = false; // Slipped, or pulled away
            return;
        }
        const bool isStill = !mSteps.isMoving() && mSteps.getLiveliness() < 0.1f;
        const bool isOut = isStill && engine::distance(limb.hold.at, getRestFoot(limb)) > limb.reach * 0.4f;
        bool isAnyUp = false;
        for (const Steps::Leg& other : mSteps.getLegs())
        {
            isAnyUp = isAnyUp || other.isUp;
        }
        if (far > limb.reach * 1.03f || (isOut && !isAnyUp))
        {
            mSteps.lift(limb.step);
        }
        setPin(limb, limb.hold.at, 1.0f);
        CORE_ASSERT(leg.part >= 0.0f && leg.part <= 1.0f);
    }

    void Creature::reachInAir(const engine::Tilemap& map, Limb& limb)
    {
        limb.isHolding = false;
        limb.isSwinging = false;
        const Vector2 ahead = getRestFoot(limb) + getSpeed() * 0.04f;
        setPin(limb, ahead, 0.2f);
        CORE_ASSERT(map.getTileWidth() > 0);
        CORE_ASSERT(limb.first >= 0);
    }

    bool Creature::isStandable(const Hold& hold, const Limb& limb) const
    {
        if (hold.pole != engine::Pole::NONE)
        {
            return limb.canGrab;
        }
        return mIsClinging || -hold.out.y >= std::cos(engine::toRadians(mDesign.style.steepest));
    }

    bool Creature::findFoothold(const engine::Tilemap& map, const Limb& limb, Vector2 ideal, Hold& hold) const
    {
        CORE_ASSERT(limb.step >= 0);
        const Vector2 hip = getHip(limb);
        const Vector2 down = -mUp;
        const Vector2 ahead = getAlong() * (float)mFacing;
        const auto isGood = [this, &limb, hip](const Hold& found) { return isStandable(found, limb) && engine::distance(found.at, hip) <= limb.reach; };
        CORE_ASSERT(limb.reach > 0.0f);
        if (mIsClinging && castLine(map, hip, hip + ahead * limb.reach, Platforms::PASS, hold) && isGood(hold))
        {
            return true; // A wall in the way, to climb
        }
        const Vector2 high = hip + ahead * (limb.reach * 0.6f) + mUp * (limb.reach * 0.4f);
        Hold wall;
        if (findWayAlong() * (float)mFacing > 0.3f && castLine(map, hip, hip + ahead * (limb.reach * 0.6f), Platforms::PASS, wall) && !isSolidAt(map, high) &&
            castLine(map, high, high + down * (limb.reach * 1.2f), Platforms::STAND, hold) && isGood(hold))
        {
            return true; // Up onto what's in the way
        }
        if (castLine(map, hip, ideal + down * (limb.reach * 0.3f), Platforms::STAND, hold) && isGood(hold))
        {
            return true;
        }
        const Vector2 below = ideal + down * (limb.reach * 0.6f);
        if (mIsClinging && !isSolidAt(map, below) && castLine(map, below, below - ahead * limb.reach, Platforms::PASS, hold) && isGood(hold))
        {
            return true; // Round an edge, onto the side going down
        }
        if (!isSolidAt(map, ideal) && castLine(map, ideal, ideal + down * limb.reach, Platforms::STAND, hold) && isGood(hold))
        {
            return true;
        }
        // Feeling about with its foot, for a corner the straight reaches miss
        for (const float angle : { 0.45f, -0.45f, 0.9f, -0.9f })
        {
            if (mIsClinging && castLine(map, hip, hip + rotate(down, angle) * limb.reach, Platforms::PASS, hold) && isGood(hold))
            {
                return true;
            }
        }
        return limb.canGrab && findPole(map, ideal, limb.reach * 0.6f, hold) && isGood(hold);
    }

    void Creature::holdUp(float dt)
    {
        CORE_ASSERT(mGrip >= 0.0f && mGrip <= 1.0f);
        if (mGrip <= 0.0f)
        {
            return;
        }
        const Vector2 lift = Vector2{ 0.0f, -mGravity } * mGrip;
        for (Point& point : mPoints.points)
        {
            point.push += lift;
        }
        for (const Limb& limb : mLimbs)
        {
            if (limb.step < 0 || !limb.isHolding)
            {
                continue;
            }
            Point& root = mPoints.points[(std::size_t)limb.root];
            const float now = engine::dot(getHip(limb) - limb.hold.at, mUp);
            const float wanted = std::min(limb.height * (1.0f - mCrouch) + mSteps.getRise(), limb.reach * 0.95f);
            const float rising = engine::dot(root.at - root.before, mUp) / dt;
            const float holds = (float)std::max(mRootHolds[(std::size_t)limb.root], 1);
            root.push += mUp * ((wanted - now) * STAND_SPRING - rising * STAND_DAMPING) * (mTone / holds);
        }
        CORE_ASSERT(dt > 0.0f);
    }

    void Creature::pushAlong(float dt)
    {
        const Vector2 along = getAlong();
        const float top = mSpeed * std::sqrt(mGravity * mHipHeight);
        const float wanted = findWayAlong() * top;
        const float now = engine::dot(getSpeed(), along);
        if (!mIsSideways && wanted * (float)mFacing < -top * 0.05f && now * (float)mFacing < top * 0.3f && mGrip > 0.3f && mTurning >= 1.0f)
        {
            turnRound();
        }
        const float most = mGravity * mGrip;
        const float push = std::clamp((wanted - now) * DRIVE, -most, most) * mTone;
        for (int i = 0; i < (int)mPoints.points.size(); i++)
        {
            mPoints.points[(std::size_t)i].push += along * push;
        }
        for (const Limb& limb : mLimbs)
        {
            for (int i = limb.first; limb.count > 0 && limb.kind != LimbKind::NECK && i < limb.first + limb.count; i++)
            {
                mPoints.points[(std::size_t)i].push -= along * push; // Only the body and head are pushed; the rest is pulled along
            }
        }
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(std::isfinite(push));
    }

    void Creature::keepPosture(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        const float now = getBodyAngle();
        const float error = wrapAngle(getRestAngle() - now);
        const float turning = wrapAngle(now - mLastAngle) / dt;
        mLastAngle = now;
        if (mSpineCount < 2)
        {
            return;
        }
        const float strength = mTone * (0.35f + 0.65f * mGrip) * (1.0f - mStumble * 0.7f);
        const float spin = (error * POSTURE_SPRING - turning * POSTURE_DAMPING) * strength;
        const Vector2 middle = getMiddle();
        for (int i = 0; i < mSpineCount; i++)
        {
            Point& point = mPoints.points[(std::size_t)i];
            point.push += turnRight(point.at - middle) * spin;
        }
        CORE_ASSERT(std::isfinite(spin));
    }

    void Creature::carryParts(float dt)
    {
        const float turn = getBodyTurn();
        const float strength = mTone * (0.4f + 0.6f * mGrip) * (1.0f - mStumble * 0.6f);
        for (const Limb& limb : mLimbs)
        {
            const float carry = findCarry(limb) * strength * (limb.kind == LimbKind::TAIL ? mDesign.style.tailStiffness : 1.0f);
            if (carry <= 0.0f)
            {
                continue;
            }
            const Point& root = mPoints.points[(std::size_t)limb.root];
            const Vector2 rootSpeed = (root.at - root.before) / dt;
            const float damping = 1.4f * std::sqrt(carry);
            for (int i = limb.first; i < limb.first + limb.count; i++)
            {
                Point& point = mPoints.points[(std::size_t)i];
                const Vector2 wanted = root.at + rotate(mirror(mRest[(std::size_t)i] - mRest[(std::size_t)limb.root]), turn);
                const Vector2 speed = (point.at - point.before) / dt - rootSpeed;
                point.push += (wanted - point.at) * carry - speed * damping;
            }
        }
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(strength >= 0.0f);
    }
}
