#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"
#include "creatures/Creature.h"

using engine::Quaternion;
using engine::Vector3;

// How a Creature carries its body over its feet
namespace creatures
{
    namespace
    {
        constexpr float MOST_LIFT = 1.4f; // Radians, to get an end of the body out of a wall
        constexpr float LIFT_CATCH_UP = 12.0f; // In each beat that suits its size
        constexpr float SETTLE_CATCH_UP = 3.0f;
        constexpr float WHOLE_TURN = 2.0f * std::numbers::pi_v<float>;
        constexpr float GROUND_CATCH_UP = 9.0f; // Each second, of what's left
        constexpr float BALANCE_CATCH_UP = 9.0f;
        constexpr float SPARED = 0.6f; // How much less of it a leg that's as sore as can be carries
        constexpr float NODDING = 2.5f; // How quickly it lifts itself off one, each beat
        constexpr float NOD = 0.05f; // Hip heights
        constexpr float NOD_TIP = 0.07f; // Radians
        constexpr float SHIFT_CATCH_UP = 4.0f;
        constexpr float STANCE_CATCH_UP = 2.6f; // In each beat that suits its size
        constexpr float STANCE_LETTING_GO = 1.1f; // The same once it's walking
        constexpr float FITTED = 0.95f; // How much of the slope under its paws it leans along
        constexpr float MOST_STANCE = 0.36f; // Hip heights
        constexpr float MOST_STANCE_TURN = 0.2f; // Radians
        constexpr float MOST_DROP = 0.4f; // Hip heights that it goes down for a foot that's too far off
        constexpr float MOST_DROP_RUNNING = 0.07f; // It lets go of the ground instead
        constexpr float LEAST_CROUCH_UP = 0.3f;
        constexpr float LEAST_CROUCH = 0.42f; // Of a leg's length that stays between its ends as it does
        constexpr float DROP_CATCH_UP = 60.0f;
        constexpr float RISE_CATCH_UP = 3.0f; // In each beat that suits its size
        constexpr float LETTING_UP = 0.35f; // The same while it runs, so it stays down instead of bobbing to every foot
        constexpr float LETTING_UP_WALKING = 12.0f;
        constexpr float SPRING = 2.2f;
        constexpr float LOWEST = 0.34f; // Of the hip height, before a jump
        constexpr float HIGHEST = 0.12f; // As it leaves the ground
        constexpr float DEEPEST = 0.5f; // Of the hip height
        constexpr float MOST_LEAN = 25.0f; // Degrees
        constexpr Vector3 ASIDE = { 1.0f, 0.0f, 0.0f };
        constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
        constexpr Vector3 AHEAD = { 0.0f, 0.0f, 1.0f };

        float wave(float phase)
        {
            return std::cos(phase * WHOLE_TURN);
        }

        float limitLength(float value, float most)
        {
            CORE_ASSERT(most >= 0.0f);
            return std::clamp(value, -most, most);
        }
    }

    void Creature::feelGround(float dt)
    {
        // The best flat fit to where the feet are, as if each stood on a board under the body
        const Vector3 up = mPlace.getUp();
        float height = 0.0f;
        Vector3 middle{};
        for (const Foot& foot : mFeet)
        {
            const Vector3 place = mPlace.toLocal(foot.isUp && !foot.isFlying ? foot.to.position : foot.place.position);
            height += place.y / (float)mFeet.size();
            middle += place / (float)mFeet.size();
        }
        const float slack = mHeight * mHeight * 0.02f;
        float alongZ = slack;
        float alongX = slack;
        float riseZ = 0.0f;
        float riseX = 0.0f;
        for (const Foot& foot : mFeet)
        {
            const Vector3 place = mPlace.toLocal(foot.isUp && !foot.isFlying ? foot.to.position : foot.place.position) - middle;
            alongZ += place.z * place.z;
            alongX += place.x * place.x;
            riseZ += place.z * place.y;
            riseX += place.x * place.y;
        }
        const float share = mIsFlying ? 0.0f : catchUp(GROUND_CATCH_UP, dt);
        // A movement made for flat ground is turned to lie along this, or its legs wouldn't fit
        mFitting = engine::lerp(mFitting, isOnTheSpot() ? 1.0f : 0.0f, catchUp(STANCE_CATCH_UP / mBeat, dt));
        const float tilt = engine::lerp(mDesign.style.tilt, std::max(mDesign.style.tilt, FITTED), mFitting);
        height -= middle.z * riseZ / alongZ * tilt * mFitting;
        mRise = engine::lerp(mRise, limitLength(height, mHeight * 0.6f), share);
        mSlopeForward = engine::lerp(mSlopeForward, std::atan(riseZ / alongZ) * tilt, share);
        mSlopeAside = engine::lerp(mSlopeAside, std::atan(riseX / alongX) * tilt, share);
        for (SpineState& point : mSpine)
        {
            point.rise = mDesign.style.isLong ? engine::lerp(point.rise, findRise(point), share) : mRise;
        }
        CORE_ASSERT(std::isfinite(mSlopeForward) && std::isfinite(mSlopeAside));
        CORE_ASSERT(length(up) > 0.9f);
    }

    float Creature::findRise(const SpineState& point) const
    {
        // Mostly that of the nearest feet
        const float reach = std::max(mLongestStep, mSpacing);
        const Vector3 up = point.base.getUp();
        float sum = 0.0f;
        float weight = 1.0e-4f;
        for (const Foot& foot : mFeet)
        {
            const Vector3 place = foot.isUp && !foot.isFlying ? foot.to.position : foot.place.position;
            const float apart = std::abs(mLimbs[(std::size_t)foot.limb].design.joints.front().z - point.rest.z);
            const float share = std::max(1.0f - apart / (reach * 2.0f), 0.0f);
            sum += dot(place - point.base.position, up) * share;
            weight += share;
        }
        CORE_ASSERT(weight > 0.0f);
        CORE_ASSERT(std::isfinite(sum));
        return limitLength(sum / weight, mHeight * 0.8f);
    }

    Vector3 Creature::findStance() const
    {
        Vector3 restMiddle{};
        Vector3 middle{};
        float down = 0.0f;
        const auto isPlanted = [this](const Foot& foot) { return !foot.isUp && !foot.isFlying && mLimbs[(std::size_t)foot.limb].job == Job::NONE; };
        for (const Foot& foot : mFeet)
        {
            const float share = isPlanted(foot) ? 1.0f : 0.0f;
            restMiddle += findRest(foot) * share;
            middle += mAsked.toLocal(foot.place.position) * share;
            down += share;
        }
        if (down < 1.0f)
        {
            return {};
        }
        restMiddle = restMiddle / down;
        middle = middle / down;
        float along = mHeight * mHeight * 0.05f;
        float across = 0.0f;
        for (const Foot& foot : mFeet)
        {
            const Vector3 rest = findRest(foot) - restMiddle;
            const Vector3 place = mAsked.toLocal(foot.place.position) - middle;
            along += isPlanted(foot) ? place.x * rest.x + place.z * rest.z : 0.0f;
            across += isPlanted(foot) ? place.x * rest.z - place.z * rest.x : 0.0f;
        }
        const float turn = limitLength(std::atan2(across, along), MOST_STANCE_TURN);
        const Vector3 shift = flatten(middle - rotate(restMiddle, engine::fromAxisAngle(UP, turn)), UP);
        const float far = length(shift);
        const float most = mHeight * MOST_STANCE;
        CORE_ASSERT(std::isfinite(far) && std::isfinite(turn));
        CORE_ASSERT(down <= (float)mFeet.size());
        const Vector3 held = far > most ? shift * (most / far) : shift;
        return { held.x, turn, held.z };
    }

    Vector3 Creature::fitStance(Vector3 stance) const
    {
        const Vector3 shift = { stance.x, 0.0f, stance.z };
        const float far = length(shift);
        CORE_ASSERT(std::isfinite(far));
        CORE_ASSERT(!mSpine.empty());
        if (!mIsNear || far < mHeight * 0.01f)
        {
            return stance;
        }
        const Vector3 way = shift / far;
        const float front = std::max(mSnout.z + mSnoutRadius, mSpine.back().rest.z + mHeight * 0.2f);
        const float back = mHeight * 0.3f - mSpine.front().rest.z;
        const float sticks = std::abs(way.z) * (way.z > 0.0f ? front : back) + std::abs(way.x) * mHeight * 0.3f;
        float room = far;
        for (const float up : { 0.35f, 0.75f, 1.2f })
        {
            const Vector3 from = { 0.0f, mHeight * up, 0.0f };
            const engine::RayHit hit = castRay(mAsked.toWorld(from), mAsked.toWorld(from + way * (sticks + far)));
            const bool isWall = hit.isHit && !isStandable(hit, mAsked.getUp());
            room = isWall ? std::clamp(hit.distance - sticks, 0.0f, room) : room;
        }
        return { way.x * room, stance.y * room / far, way.z * room };
    }

    void Creature::settle(const Motion& motion, float dt)
    {
        // Those that cling go round corners, and long ones follow their heads
        const bool canSettle = !mDesign.style.isClinging && !mDesign.style.isLong;
        const bool isStanding = canSettle && !motion.isInAir && !mIsFlying && motion.untilLeap <= 0.0f && !mSteps.isMoving();
        CORE_ASSERT(dt > 0.0f);
        mStance.update(isStanding ? fitStance(findStance()) : Vector3{}, (isStanding ? STANCE_CATCH_UP : STANCE_LETTING_GO) / mBeat, dt);
        CORE_ASSERT(std::isfinite(dot(mStance.now, mStance.now)));
    }

    void Creature::feelBalance(float dt)
    {
        float down = 0.0f;
        float support = 0.0f;
        float walking = 0.0f;
        Vector3 middle{};
        Vector3 all{};
        float nod = 0.0f;
        float tip = 0.0f;
        for (const Foot& foot : mFeet)
        {
            const Steps::Leg& leg = mSteps.getLegs()[(std::size_t)foot.step];
            const float isFree = mLimbs[(std::size_t)foot.limb].job == Job::NONE ? 1.0f - leg.hurt * SPARED : 0.0f;
            // Its head and that end go up off a sore leg, and down onto a good one
            const float favoured = leg.isWalking && !foot.isUp ? leg.hurt * mSteps.getLiveliness() : 0.0f;
            nod += favoured;
            tip += favoured * limitLength((foot.rest.z - mMiddle.z) / mHeight * 2.0f, 1.0f);
            const float isDown = foot.isUp ? 0.0f : 1.0f;
            support += foot.rest.x * isDown;
            down += isDown;
            middle += foot.rest * isFree;
            walking += isFree;
            all += foot.rest;
        }
        const float side = down > 0.0f && mHalfWidth > 0.0f ? limitLength(support / down / std::max(mHalfWidth, 0.001f), 1.0f) : 0.0f;
        mSupport = mpMoves != nullptr ? 0.0f : engine::lerp(mSupport, side * mSteps.getLiveliness(), catchUp(1.5f / mBeat, dt)); // Already in its movements
        mNod = engine::lerp(mNod, std::min(nod, 1.0f), catchUp(NODDING / mBeat, dt));
        mNodTip = engine::lerp(mNodTip, limitLength(tip, 1.0f), catchUp(NODDING / mBeat, dt));
        // Over the legs that are left, when some are busy or sore
        Vector3 shift{};
        if (walking > 0.0f && walking < (float)mFeet.size())
        {
            shift = (middle / walking - all / (float)mFeet.size()) * 0.7f;
            shift = { limitLength(shift.x, mHeight * 0.35f), 0.0f, limitLength(shift.z, mHeight * 0.35f) };
        }
        mShift = engine::lerp(mShift, shift, catchUp(SHIFT_CATCH_UP, dt));
        const Vector3 up = mPlace.getUp();
        const Vector3 round = rotate(cross(mSpin, mVelocity), inverse(mPlace.turn));
        const Vector3 push = flatten(mPush + round, UP);
        const float most = std::tan(engine::toRadians(MOST_LEAN));
        const Vector3 asked = push * (isBracing() ? 0.0f : mDesign.style.lean / mGravity); // It leans back enough for that as it is
        const Vector3 held = length(asked) > most ? normalize(asked) * most : asked;
        mLean = slerp(mLean, engine::fromTo(UP, normalize(UP + held)), catchUp(BALANCE_CATCH_UP, dt));
        const float turning = limitLength(dot(mSpin, up) * 0.25f, engine::toRadians(28.0f)) * mDesign.style.bendiness;
        mTurning = engine::lerp(mTurning, turning, catchUp(BALANCE_CATCH_UP, dt));
        CORE_ASSERT(down <= (float)mFeet.size());
        CORE_ASSERT(std::isfinite(mSupport) && std::isfinite(mTurning));
    }

    void Creature::pushOff(const Motion& motion)
    {
        // Up from its lowest, and leaving the ground at just the speed it needs
        const float s = std::clamp(1.0f - motion.untilLeap / motion.pushing, 0.0f, 1.0f);
        const float speed = dot(motion.launch, mPlace.getUp()) * motion.pushing;
        CORE_ASSERT(motion.pushing > 0.0f);
        CORE_ASSERT(std::isfinite(speed));
        mBounce = mHeight * engine::lerp(-LOWEST, HIGHEST, ease(s)) + (s * s * s - s * s) * speed;
        mBounceSpeed = 0.0f; // From here on the whole of it goes up
    }

    void Creature::bounce(const Motion& motion, float dt)
    {
        const float rate = SPRING * mDesign.style.crouchSpring / mBeat;
        CORE_ASSERT(rate > 0.0f);
        if (mIsFlying && !motion.isInAir)
        {
            mBounceSpeed -= mFall; // Its legs take up the fall
        }
        const bool isPushing = mpMoves == nullptr && motion.untilLeap >= 0.0f && motion.untilLeap < motion.pushing;
        if (isPushing)
        {
            pushOff(motion);
            return;
        }
        const float wanted = mpMoves != nullptr ? 0.0f : std::max(motion.crouch, 0.0f) * mHeight * -LOWEST;
        // Steady however long the frame is
        const float away = mBounce - wanted;
        const float fade = std::exp(-rate * dt);
        const float pull = mBounceSpeed + rate * away;
        mBounce = wanted + (away + pull * dt) * fade;
        mBounceSpeed = (mBounceSpeed - rate * pull * dt) * fade;
        if (mBounce < -DEEPEST * mHeight)
        {
            mBounce = -DEEPEST * mHeight;
            mBounceSpeed = std::max(mBounceSpeed, 0.0f);
        }
        const Vector3 up = mPlace.getUp();
        const float rising = dot(mVelocity, up);
        const float level = length(flatten(mVelocity, up));
        const bool isHeadFirst = mDesign.style.tilt > 0.5f; // Those that stand up straight stay that way
        const float flying = motion.isInAir && isHeadFirst && mpMoves == nullptr ? std::atan2(rising, std::max(level, mHeight * 2.0f)) * 0.6f : 0.0f;
        mPitch = engine::lerp(mPitch, std::max(flying, 0.0f) + std::min(flying, 0.0f), catchUp(2.5f / mBeat, dt));
        CORE_ASSERT(std::isfinite(mBounce) && std::isfinite(mBounceSpeed));
    }

    Creature::Sway Creature::findSway() const
    {
        const Gait& gait = mSteps.getGait();
        const float phase = mSteps.getPhase();
        const float ground = mSteps.getGroundShare();
        // Gallops rise and fall once in a whole step, and everything else twice
        const float once = std::clamp((0.5f - gait.across) / 0.2f, 0.0f, 1.0f);
        // Walking goes over a straight leg, and running sinks onto a bent one
        const float vault = std::clamp((ground - 0.52f) / 0.06f, -1.0f, 1.0f);
        const float lively = mSteps.getLiveliness();
        const float twice = vault * wave(2.0f * (phase - ground / 2.0f));
        const float single = -wave(phase - (gait.along + gait.across + ground) / 2.0f);
        Sway sway;
        sway.rise = lively * engine::lerp(gait.bob * mHeight * engine::lerp(twice, single, once), mSteps.getRise(), mSteps.getSpring());
        sway.pitch = engine::toRadians(gait.pitch) * lively * engine::lerp(wave(2.0f * phase + 0.25f), wave(phase - (gait.across + ground) / 2.0f), once);
        sway.flex = engine::toRadians(gait.flex) * lively * wave(phase - gait.across / 2.0f + 0.04f);
        const float breath = std::sin(mSeconds * 0.35f / std::sqrt(mBeat) * WHOLE_TURN);
        sway.rise += mHeight * 0.006f * breath * (1.0f - lively);
        sway.aside = mHeight * 0.012f * std::sin(mSeconds * 0.13f / std::sqrt(mBeat) * WHOLE_TURN) * (1.0f - lively) * (mDesign.style.isLong ? 0.0f : 1.0f);
        CORE_ASSERT(std::isfinite(sway.rise) && std::isfinite(sway.pitch));
        CORE_ASSERT(once >= 0.0f && once <= 1.0f);
        return sway;
    }

    Frame Creature::findBody(const Sway& sway) const
    {
        const Style& style = mDesign.style;
        const float lively = mSteps.getLiveliness();
        CORE_ASSERT(std::isfinite(mRise) && std::isfinite(mDrop.now.y));
        const Quaternion slope = engine::fromAxisAngle(AHEAD, mSlopeAside) * engine::fromAxisAngle(ASIDE, -mSlopeForward - mPitch - sway.pitch - mNodTip * NOD_TIP);
        const Quaternion roll = engine::fromAxisAngle(AHEAD, engine::toRadians(style.roll) * mSupport * lively);
        Frame body;
        body.turn = engine::normalize(mPlace.turn * mLean * slope * roll);
        const Vector3 aside = { mShift.x + sway.aside + mSupport * style.sway * mHeight, mRise + mBounce - mDrop.now.y - mDuck + sway.rise + mNod * NOD * mHeight, mShift.z };
        const Vector3 middle = { 0.0f, mMiddle.y, mMiddle.z };
        body.position = mPlace.toWorld(middle + aside) - rotate(middle, body.turn);
        CORE_ASSERT(std::isfinite(dot(body.position, body.position)));
        return body;
    }

    void Creature::twist(float dt)
    {
        float back = 0.0f;
        float front = 0.0f;
        int last = 0;
        for (const Steps::Leg& leg : mSteps.getLegs())
        {
            last = std::max(last, leg.pair);
        }
        for (const Foot& foot : mFeet)
        {
            const Steps::Leg& leg = mSteps.getLegs()[(std::size_t)foot.step];
            const Frame& base = mSpine[(std::size_t)mLimbs[(std::size_t)foot.limb].design.spinePoint].base;
            const float ahead = dot(foot.place.position - getHome(foot), base.getForward()) / mLongestStep;
            const float turned = -limitLength(ahead, 0.6f) * (float)leg.side;
            back += leg.pair == 0 ? turned : 0.0f;
            front += leg.pair == last ? turned : 0.0f;
        }
        const float most = engine::toRadians(mDesign.style.twist) * (mDesign.style.isLong ? 0.0f : 1.5f);
        const float share = catchUp(4.0f / mBeat, dt);
        // With one pair of legs the shoulders go the other way from the hips
        mTwistBack = engine::lerp(mTwistBack, back * most, share);
        mTwistFront = engine::lerp(mTwistFront, (last == 0 ? -0.6f * back : front) * most, share);
        CORE_ASSERT(std::isfinite(mTwistBack) && std::isfinite(mTwistFront));
        CORE_ASSERT(last >= 0);
    }

    void Creature::bendSpine(const Sway& sway)
    {
        const Style& style = mDesign.style;
        const float waving = engine::toRadians(style.wave) * mSteps.getLiveliness();
        CORE_ASSERT(std::isfinite(waving));
        for (SpineState& point : mSpine)
        {
            const float fromMiddle = point.along * 2.0f - 1.0f;
            const float wiggle = -waving * wave(mSteps.getPhase() - style.waves * point.along);
            point.yaw = wiggle + engine::lerp(mTwistBack, mTwistFront, point.along) + (style.isLong ? 0.0f : mTurning * fromMiddle);
            point.pitch = sway.flex * fromMiddle;
        }
        CORE_ASSERT(mSpine.size() >= 2);
    }

    float Creature::findClearance(Vector3 from, Vector3 way, float thickness) const
    {
        CORE_ASSERT(std::isfinite(dot(from, way)));
        const float far = length(way);
        CORE_ASSERT(thickness >= 0.0f);
        if (far < 1e-5f)
        {
            return 0.0f;
        }
        const Vector3 ahead = way / far;
        const engine::RayHit hit = castRay(from, from + ahead * (far + thickness));
        const float facing = hit.isHit ? -dot(ahead, hit.normal) : 0.0f;
        if (facing <= 0.0f)
        {
            return 0.0f;
        }
        const float room = std::max(dot(from - hit.point, hit.normal) - thickness, 0.0f);
        const float allowed = std::acos(std::clamp(room / far, 0.0f, 1.0f));
        return std::clamp(allowed - std::acos(std::clamp(facing, 0.0f, 1.0f)), 0.0f, MOST_LIFT);
    }

    void Creature::liftEnds()
    {
        const std::size_t middle = mSpine.size() / 2;
        const Frame& hub = mSpine[middle].now;
        CORE_ASSERT(middle < mSpine.size());
        CORE_ASSERT(mLiftBack >= 0.0f && mLiftFront >= 0.0f);
        for (std::size_t i = 0; i < mSpine.size(); i++)
        {
            const float lift = i < middle ? mLiftBack : -mLiftFront;
            if (i == middle || lift == 0.0f)
            {
                continue;
            }
            Frame& now = mSpine[i].now;
            const Quaternion turn = engine::fromAxisAngle(rotate(ASIDE, hub.turn), lift);
            now.position = hub.position + rotate(now.position - hub.position, turn);
            now.turn = engine::normalize(turn * now.turn);
        }
    }

    void Creature::clearEnds(float dt)
    {
        // Out of the way quickly, and back gently
        const auto move = [this, dt](float now, float wanted) { return engine::lerp(now, wanted, catchUp((wanted > now ? LIFT_CATCH_UP : SETTLE_CATCH_UP) / mBeat, dt)); };
        const bool isLooking = mCare == Care::FULL;
        const std::size_t middle = mSpine.size() / 2;
        const Vector3 from = mSpine[middle].now.position;
        const auto reach = [this, middle](std::size_t end) { return rotate(mSpine[end].rest - mSpine[middle].rest, mSpine[middle].now.turn); };
        CORE_ASSERT(mDesign.spine.size() == mSpine.size());
        const bool isStiff = isLooking && !mDesign.style.isLong;
        float fatBack = 0.0f;
        float fatFront = 0.0f;
        for (std::size_t i = 0; i < mSpine.size(); i++)
        {
            fatBack = i < middle ? std::max(fatBack, mDesign.spine[i].radius) : fatBack;
            fatFront = i > middle ? std::max(fatFront, mDesign.spine[i].radius) : fatFront;
        }
        mLiftBack = move(mLiftBack, isStiff ? findClearance(from, reach(0), fatBack) : 0.0f);
        mLiftFront = move(mLiftFront, isStiff ? findClearance(from, reach(mSpine.size() - 1), fatFront) : 0.0f);
        for (Limb& limb : mLimbs)
        {
            const LimbDesign& design = limb.design;
            if (design.kind != LimbKind::NECK && design.kind != LimbKind::TAIL)
            {
                continue;
            }
            const SpineState& point = mSpine[(std::size_t)design.spinePoint];
            const Vector3 start = point.now.toWorld(design.joints.front() - point.rest);
            const Vector3 way = rotate(design.joints.back() - design.joints.front(), point.now.turn);
            limb.lift = move(limb.lift, isLooking ? findClearance(start, way, design.radii.back()) : 0.0f);
        }
        CORE_ASSERT(std::isfinite(mLiftBack) && std::isfinite(mLiftFront));
    }

    void Creature::placeSpine(const Frame& body, const Sway& sway)
    {
        const auto bend = [](float yaw, float pitch) { return engine::fromAxisAngle(UP, yaw) * engine::fromAxisAngle(ASIDE, pitch); };
        const std::size_t middle = mSpine.size() / 2;
        const float waving = engine::toRadians(mDesign.style.wave) * mSteps.getLiveliness();
        for (SpineState& point : mSpine)
        {
            point.now.turn = mDesign.style.isLong ? point.base.turn * bend(point.yaw, point.pitch) : body.turn * bend(point.yaw, point.pitch);
            if (mDesign.style.isLong)
            {
                // Swinging aside as far as facing that way takes it
                const float waves = mDesign.style.waves;
                const float aside = waves == 0.0f ? 0.0f : waving * mBodyLength * std::sin((mSteps.getPhase() - waves * point.along) * WHOLE_TURN) / (WHOLE_TURN * waves);
                const Vector3 rest = { point.rest.x + aside, point.rest.y + point.rise + mBounce - mDrop.now.y + sway.rise, 0.0f };
                point.now.position = point.base.toWorld(rest);
            }
        }
        mSpine[middle].now.position = mDesign.style.isLong ? mSpine[middle].now.position : body.toWorld(mSpine[middle].rest);
        for (std::size_t i = middle + 1; i < mSpine.size() && !mDesign.style.isLong; i++)
        {
            const SpineState& before = mSpine[i - 1];
            const Quaternion turn = slerp(before.now.turn, mSpine[i].now.turn, 0.5f);
            mSpine[i].now.position = before.now.position + rotate(mSpine[i].rest - before.rest, turn);
        }
        for (std::size_t i = middle; i > 0 && !mDesign.style.isLong; i--)
        {
            const SpineState& after = mSpine[i];
            const Quaternion turn = slerp(after.now.turn, mSpine[i - 1].now.turn, 0.5f);
            mSpine[i - 1].now.position = after.now.position - rotate(after.rest - mSpine[i - 1].rest, turn);
        }
        CORE_ASSERT(middle < mSpine.size());
        CORE_ASSERT(std::isfinite(waving));
    }

    void Creature::turnSpine()
    {
        for (std::size_t i = 0; i < mSpineTurns.size(); i++)
        {
            const SpineState& from = mSpine[i];
            const SpineState& to = mSpine[i + 1];
            const Quaternion turn = mpMoves != nullptr ? from.now.turn : slerp(from.now.turn, to.now.turn, 0.5f);
            const Vector3 way = to.now.position - from.now.position;
            const Vector3 rest = rotate(to.rest - from.rest, turn);
            mSpineTurns[i] = length(way) > 1e-6f ? engine::normalize(engine::fromTo(rest, way) * turn) : turn;
            mTurns[i] = mSpineTurns[i];
        }
        CORE_ASSERT(mSpineTurns.size() + 1 == mSpine.size());
        CORE_ASSERT(mTurns.size() >= mSpineTurns.size());
    }

    Vector3 Creature::findAnkle(const Foot& foot) const
    {
        const float length = mLimbs[(std::size_t)foot.limb].design.foot.x;
        // Tipped over its toes, or back on its heel
        const float pivot = foot.heel > 0.0f ? length * 0.65f : length * -0.2f;
        const Vector3 fromPivot = { 0.0f, foot.ankle, -pivot };
        const Vector3 ankle = Vector3{ 0.0f, 0.0f, pivot } + rotate(fromPivot, engine::fromAxisAngle(ASIDE, foot.heel));
        CORE_ASSERT(std::isfinite(foot.heel));
        return foot.place.position + foot.slip.now + foot.dodge.now + rotate(ankle, foot.place.turn);
    }

    void Creature::keepInReach(float dt)
    {
        const Vector3 up = mPlace.getUp();
        float needed = -mHeight;
        const float running = mSteps.getSpring() * mSteps.getLiveliness();
        float most = mHeight * engine::lerp(MOST_DROP, MOST_DROP_RUNNING, running);
        for (const Foot& foot : mFeet)
        {
            const Limb& limb = mLimbs[(std::size_t)foot.limb];
            if (limb.job != Job::NONE)
            {
                continue;
            }
            const SpineState& point = mSpine[(std::size_t)limb.design.spinePoint];
            const Vector3 hip = point.now.toWorld(limb.design.joints.front() - point.rest);
            const Vector3 way = hip - findAnkle(foot);
            const float height = dot(way, up);
            const float reach = limb.shape.getEasyReach();
            most = std::min(most, mDrop.now.y + height - reach * (foot.isUp ? LEAST_CROUCH_UP : LEAST_CROUCH));
            if (foot.isUp)
            {
                continue;
            }
            const float room = reach * reach - (dot(way, way) - height * height);
            needed = room > 0.0f ? std::max(needed, height - std::sqrt(room)) : needed;
        }
        const float wanted = std::clamp(mDrop.now.y + needed, 0.0f, std::max(most, 0.0f));
        const float before = mDrop.now.y;
        mHeldDrop = std::clamp(mHeldDrop * (1.0f - catchUp(std::lerp(LETTING_UP_WALKING, LETTING_UP, running) / mBeat, dt)), wanted, std::max(most, wanted));
        const float quick = std::max(DROP_CATCH_UP, 16.0f / mBeat);
        mDrop.update({ 0.0f, mHeldDrop, 0.0f }, mHeldDrop > before ? quick : engine::lerp(RISE_CATCH_UP / mBeat, quick, running), dt);
        mDrop.now.y = std::max(mDrop.now.y, 0.0f);
        for (SpineState& point : mSpine)
        {
            point.now.position += up * (before - mDrop.now.y);
        }
        CORE_ASSERT(mDrop.now.y >= 0.0f);
        CORE_ASSERT(std::isfinite(needed));
    }

    void Creature::updateBody(const Motion& motion, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(mSpine.size() >= 2);
        mDuck = motion.duck;
        feelAround();
        if (!mFeet.empty())
        {
            feelGround(dt);
            feelBalance(dt);
        }
        bounce(motion, dt);
        if (mpMoves != nullptr)
        {
            poseSpine(findBody({}));
            if (!motion.isInAir && mPushing <= 0.0f)
            {
                reachOut(dt);
                keepInReach(dt);
            }
            clearBelly(dt);
            turnSpine();
            return;
        }
        twist(dt);
        const Sway sway = findSway();
        bendSpine(sway);
        placeSpine(findBody(sway), sway);
        if (!motion.isInAir)
        {
            keepInReach(dt);
        }
        liftEnds();
        turnSpine();
        clearEnds(dt);
    }
}
