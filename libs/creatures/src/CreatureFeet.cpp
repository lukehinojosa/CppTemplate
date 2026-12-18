#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

#include "core/Assert.h"
#include "creatures/Creature.h"

using engine::RayHit;
using engine::Vector3;

// Where a Creature puts its feet
namespace creatures
{
    namespace
    {
        constexpr float SLIP_CATCH_UP = 42.0f; // Each second, of what's left, and for small creatures this in each beat
        constexpr float SLIP_CATCH_UP_BEAT = 10.0f;
        constexpr float LOOK_SECONDS = 0.06f; // Between looks at the ground
        constexpr float LOOK_SECONDS_FAR = 0.2f;
        constexpr float LOOK_BEATS = 0.4f; // Small ones look sooner
        constexpr float SETTLED = 0.6f; // How far through a step the foot has made up its mind
        constexpr float MOST_DELAY = 0.2f; // Of a step, spent going up first when something's in the way
        constexpr float USELESS = 0.9f; // As hurt as this, a leg isn't walked on
        constexpr float HELD_UP = 0.32f; // Of its length
        constexpr float ON_TOES = 0.45f; // Radians
        constexpr float MOST_HEEL = 0.8f; // Radians a foot tips onto its toes
        constexpr float TOES_UP = -0.2f;
        constexpr float OVERSTRETCHED = 0.995f;
        constexpr float PULLED_OFF = 0.97f;
        constexpr float MOST_BUMP = 0.1f; // Hip heights a foot slides up or down at once
    }

    float Creature::getAlong(const Foot& foot, float part) const
    {
        CORE_ASSERT(part >= 0.0f && part <= 1.0f);
        CORE_ASSERT(foot.delay >= 0.0f && foot.delay < 1.0f);
        // Waiting for it to be high enough first
        const float over = std::clamp((part - foot.delay) / (1.0f - foot.delay), 0.0f, 1.0f);
        return mpMoves != nullptr ? mPerformance.getAlong(foot.step, over) : ease(over);
    }

    float Creature::getArch(const Foot& foot, float part) const
    {
        CORE_ASSERT(part >= 0.0f && part <= 1.0f);
        CORE_ASSERT(foot.step < (int)mFeet.size());
        const float usual = std::sin(std::pow(part, 0.8f) * std::numbers::pi_v<float>); // Up quickly, over gently
        const float highest = mpMoves != nullptr ? mPerformance.getHighest(foot.step) : 0.0f;
        return highest > 0.0f ? std::clamp(mPerformance.getLift(foot.step, part) / highest, 0.0f, 1.0f) : usual;
    }

    Vector3 Creature::getHome(const Foot& foot) const
    {
        const Limb& limb = mLimbs[(std::size_t)foot.limb];
        CORE_ASSERT(limb.foot >= 0);
        CORE_ASSERT(mHeight > 0.0f);
        return toBase(limb.design.spinePoint, foot.rest + getSpread(foot));
    }

    Vector3 Creature::getSpread(const Foot& foot) const
    {
        // Wider apart when there are fewer of them to stand on
        const bool isShort = mSteps.countWalking() < (int)mFeet.size();
        CORE_ASSERT(!mFeet.empty());
        CORE_ASSERT(std::isfinite(foot.rest.z));
        return isShort ? Vector3{ foot.rest.x * 0.12f, 0.0f, (foot.rest.z - mMiddle.z) * 0.12f } : Vector3{};
    }

    Vector3 Creature::findRest(const Foot& foot) const
    {
        CORE_ASSERT(foot.step >= 0);
        if (!foot.isActing || !mPerformance.isActing())
        {
            return foot.rest + getSpread(foot);
        }
        const PawPlace paw = mPerformance.getActPaw(foot.step, mPerformance.getSeconds());
        const float side = foot.rest.x < 0.0f ? -1.0f : 1.0f;
        CORE_ASSERT(std::isfinite(paw.offset.z));
        return foot.rest + Vector3{ paw.offset.x * side, 0.0f, paw.offset.z } * (mHeight * foot.share);
    }

    RayHit Creature::castRay(Vector3 from, Vector3 to) const
    {
        CORE_ASSERT(mpGround != nullptr);
        CORE_ASSERT(std::isfinite(dot(from, to)));
        const FindGround& findGround = *mpGround;
        return findGround(from, to);
    }

    bool Creature::isStandable(const RayHit& hit, Vector3 up) const
    {
        CORE_ASSERT(std::isfinite(hit.distance));
        const float steepest = mDesign.style.isClinging ? 100.0f : mDesign.style.steepest;
        return hit.isHit && dot(hit.normal, up) > std::cos(engine::toRadians(steepest));
    }

    bool Creature::probe(Vector3 spot, Vector3 up, const Foot& foot, RayHit& hit) const
    {
        const float reach = mLimbs[(std::size_t)foot.limb].shape.getLength();
        const float above = std::max(mHeight * 0.75f, reach * 0.3f);
        const float below = std::max(mHeight * 0.8f, reach * 0.5f);
        CORE_ASSERT(above > 0.0f && below > 0.0f);
        hit = castRay(spot + up * above, spot - up * below);
        return isStandable(hit, up);
    }

    Vector3 Creature::keepClear(const Foot& foot, Vector3 spot, float radius) const
    {
        const Frame& base = mSpine[(std::size_t)mLimbs[(std::size_t)foot.limb].design.spinePoint].base;
        const Vector3 way = flatten(spot - base.position, base.getUp());
        const Vector3 chest = base.getUp() * (mHeight * 0.5f);
        CORE_ASSERT(radius > 0.0f);
        CORE_ASSERT(std::isfinite(dot(way, way)));
        if (mCare != Care::FULL || !mIsNear || mDesign.style.isClinging || length(way) < radius)
        {
            return spot;
        }
        // Something too tall to step on is only seen from under the body, as looking down from above could start inside it
        const Vector3 out = normalize(way);
        const RayHit hit = castRay(base.position + chest, spot + chest + out * radius);
        if (!hit.isHit)
        {
            return spot;
        }
        // Its foot may stick out further than it does up there
        const Vector3 clear = hit.point - chest - out * (radius * 2.0f);
        const Vector3 low = base.getUp() * (radius * 2.0f);
        const RayHit foothill = castRay(base.position + low, clear + low + out * radius);
        return foothill.isHit && !isStandable(foothill, base.getUp()) ? foothill.point - low - out * (radius * 2.0f) : clear;
    }

    bool Creature::findFooting(const Foot& foot, Vector3 home, Vector3 spot, RayHit& hit) const
    {
        CORE_ASSERT(std::isfinite(dot(home, spot)));
        const Vector3 up = mSpine[(std::size_t)mLimbs[(std::size_t)foot.limb].design.spinePoint].base.getUp();
        const Vector3 chest = up * (mHeight * 0.5f);
        const float radius = std::max(mLimbs[(std::size_t)foot.limb].design.radii.back(), mHeight * 0.03f);
        const Vector3 way = spot - home;
        Vector3 wanted = spot;
        if (mCare == Care::FULL && length(way) > radius)
        {
            // Something tall in the way, to step onto or stop short of
            hit = castRay(home + chest, spot + chest + normalize(way) * radius);
            if (hit.isHit && mDesign.style.isClinging && isStandable(hit, up))
            {
                return true;
            }
            wanted = hit.isHit ? hit.point - chest - normalize(way) * (radius * 2.0f) : spot;
        }
        wanted = keepClear(foot, wanted, radius);
        if (probe(wanted, up, foot, hit))
        {
            return true;
        }
        if (mDesign.style.isClinging)
        {
            // Over an edge, and back in underneath
            const Vector3 under = up * (-mHeight * 0.2f);
            hit = castRay(wanted + under, mPlace.position + under);
            if (hit.isHit)
            {
                return true;
            }
        }
        const std::array<float, 4> shares = { 0.65f, 0.3f, 0.0f, -0.4f };
        for (const float share : shares)
        {
            if (probe(keepClear(foot, engine::lerp(home, wanted, share), radius), up, foot, hit))
            {
                return true;
            }
        }
        // Closer in, for a creature standing at an edge
        return probe(keepClear(foot, engine::lerp(home, mPlace.position, 0.5f), radius), up, foot, hit);
    }

    void Creature::clearToes(const Foot& foot, RayHit& hit) const
    {
        const Limb& limb = mLimbs[(std::size_t)foot.limb];
        const Frame& base = mSpine[(std::size_t)limb.design.spinePoint].base;
        const Vector3 up = base.getUp();
        const Vector3 ahead = base.getForward();
        const float toes = std::max(limb.design.foot.x * 0.75f, limb.design.radii.back() * 1.5f);
        const Vector3 above = up * (mHeight * 0.08f);
        CORE_ASSERT(hit.isHit);
        CORE_ASSERT(toes > 0.0f);
        const RayHit wall = castRay(hit.point + above, hit.point + above + ahead * toes);
        float back = wall.isHit ? toes - wall.distance : 0.0f;
        if (!wall.isHit)
        {
            const Vector3 tip = hit.point + ahead * toes;
            back = castRay(tip + above, tip - above * 2.0f).isHit ? 0.0f : toes * 0.8f;
        }
        RayHit better;
        if (back > 0.0f && probe(hit.point - ahead * back, up, foot, better) && std::abs(dot(better.point - hit.point, up)) < mHeight * 0.1f)
        {
            hit = better;
        }
    }

    Vector3 Creature::keepApart(const Foot& foot, Vector3 spot, float seconds) const
    {
        const LimbDesign& design = mLimbs[(std::size_t)foot.limb].design;
        const float least = std::max(design.radii.back() * 2.5f, design.foot.y * 1.1f);
        CORE_ASSERT(least > 0.0f);
        Vector3 moved = spot;
        for (const Foot& other : mFeet)
        {
            const Vector3 place = other.isUp ? other.to.position : other.place.position;
            const Vector3 away = moved - place;
            const float apart = length(away);
            // It can step right where another has been, once that's gone
            const Steps::Leg& leg = mSteps.getLegs()[(std::size_t)other.step];
            const bool isLeaving = mSteps.isMoving() && !other.isUp && !leg.isUp && (1.0f - leg.part) * mSteps.getGroundSeconds(other.step) < seconds;
            if (&other == &foot || apart >= least || isLeaving)
            {
                continue;
            }
            const Vector3 outward = apart > least * 0.1f ? away / apart : normalize(getHome(foot) - mPlace.position);
            moved += outward * (least - apart);
        }
        CORE_ASSERT(std::isfinite(dot(moved, moved)));
        return moved;
    }

    Frame Creature::predict(const Foot& foot, float ahead) const
    {
        const int point = mLimbs[(std::size_t)foot.limb].design.spinePoint;
        const Frame& base = mSpine[(std::size_t)point].base;
        const Vector3 home = getHome(foot);
        CORE_ASSERT(ahead >= 0.0f);
        CORE_ASSERT(std::isfinite(dot(mVelocity, mVelocity)));
        if (mDesign.style.isLong)
        {
            const float speed = dot(mVelocity, mPlace.getForward());
            const Frame next = findOnTrail(-mSpine[(std::size_t)point].rest.z - speed * ahead);
            return { next.toWorld(base.toLocal(home)), next.turn };
        }
        const float turning = std::clamp(length(mSpin) * ahead, 0.0f, 1.5f);
        const Vector3 axis = normalize(mSpin);
        const engine::Quaternion turn = engine::fromAxisAngle(axis, turning);
        const Vector3 travel = rotate(flatten(mVelocity, base.getUp()), engine::fromAxisAngle(axis, turning / 2.0f)) * ahead;
        return { mPlace.position + travel + rotate(home - mPlace.position, turn), turn * base.turn };
    }

    void Creature::shortenReach(const Foot& foot, RayHit& hit) const
    {
        const Frame& base = mSpine[(std::size_t)mLimbs[(std::size_t)foot.limb].design.spinePoint].base;
        const Vector3 hip = base.position + base.getUp() * mHeight;
        const Vector3 end = hit.point + hit.normal * (mHeight * 0.05f);
        CORE_ASSERT(hit.isHit);
        CORE_ASSERT(mDesign.style.isClinging);
        const RayHit nearer = castRay(hip, end);
        if (nearer.isHit && distance(nearer.point, end) > mHeight * 0.2f && isStandable(nearer, base.getUp()))
        {
            hit = nearer;
        }
    }

    void Creature::aim(Foot& foot, float seconds, float groundSeconds, Vector3 shift)
    {
        const Vector3 up = mSpine[(std::size_t)mLimbs[(std::size_t)foot.limb].design.spinePoint].base.getUp();
        CORE_ASSERT(seconds >= 0.0f && groundSeconds >= 0.0f);
        // Where its hip will be half way through its time on the ground
        const Frame next = predict(foot, seconds + groundSeconds / 2.0f);
        foot.aim = next.position + shift - (mVelocity - mStriding) * (groundSeconds / 2.0f); // It'll slide that bit of the way
        foot.hasGround = true;
        foot.to = { foot.aim, next.turn };
        if (mCare == Care::LITTLE)
        {
            return;
        }
        RayHit hit;
        foot.hasGround = findFooting(foot, getHome(foot) + shift, keepApart(foot, foot.aim, seconds), hit);
        if (foot.hasGround && mCare == Care::FULL && !mDesign.style.isClinging)
        {
            clearToes(foot, hit);
            if (mIsNear)
            {
                clearSides(foot, hit);
            }
        }
        if (foot.hasGround && mCare == Care::FULL && mDesign.style.isClinging)
        {
            shortenReach(foot, hit);
        }
        foot.to.position = foot.hasGround ? hit.point : foot.aim - up * (mHeight * 0.1f);
        const Vector3 normal = foot.hasGround ? hit.normal : up;
        foot.to.turn = engine::normalize(engine::fromTo(up, normal) * next.turn);
        CORE_ASSERT(std::isfinite(dot(foot.to.position, foot.to.position)));
    }

    float Creature::findLift(Foot& foot) const
    {
        const Vector3 up = foot.to.getUp();
        const float far = distance(foot.from.position, foot.to.position);
        const float usual = (mpMoves != nullptr ? mPerformance.getHighest(foot.step) : mSteps.getGait().lift) * mHeight * std::clamp(far / (mHeight * 0.35f), 0.35f, 1.0f);
        CORE_ASSERT(usual >= 0.0f);
        float highest = 0.0f;
        for (int i = 1; i < 4 && mCare == Care::FULL; i++)
        {
            const Vector3 line = engine::lerp(foot.from.position, foot.to.position, (float)i / 4.0f);
            const RayHit hit = castRay(line + up * (mHeight * 0.8f), line);
            highest = hit.isHit ? std::max(highest, dot(hit.point - line, up)) : highest;
        }
        CORE_ASSERT(highest >= 0.0f);
        foot.delay = std::max(foot.delay, MOST_DELAY * std::min(highest / (mHeight * 0.1f), 1.0f));
        return usual + highest * 1.2f;
    }

    void Creature::plant(Foot& foot, float strength)
    {
        CORE_ASSERT(strength >= 0.0f);
        foot.place = foot.to;
        foot.isUp = false;
        foot.isFlying = false;
        if (foot.hasGround && mFootfalls.size() < mFeet.size())
        {
            mFootfalls.push_back({ foot.limb, foot.place.position, foot.place.getUp(), std::min(strength, 1.0f) });
        }
        CORE_ASSERT(mFootfalls.size() <= mFeet.size());
    }

    void Creature::slideFoot(Foot& foot, Vector3 way)
    {
        CORE_ASSERT(!foot.isUp);
        CORE_ASSERT(std::isfinite(dot(way, way)));
        if (length(way) < mHeight * 1e-5f)
        {
            return;
        }
        const Vector3 up = mSpine[(std::size_t)mLimbs[(std::size_t)foot.limb].design.spinePoint].base.getUp();
        // Along the slope it's on
        const Vector3 normal = foot.place.getUp();
        const Vector3 spot = foot.place.position + way - up * (dot(way, normal) / std::max(dot(up, normal), 0.3f));
        RayHit hit;
        const bool hasGround = mCare != Care::LITTLE && probe(spot, up, foot, hit);
        const float bump = hasGround ? dot(hit.point - spot, up) : 0.0f;
        if (std::abs(bump) > mHeight * MOST_BUMP)
        {
            return; // Caught on it, until the leg comes away
        }
        const Vector3 before = foot.place.position;
        foot.place.position = hasGround ? hit.point : spot;
        foot.place.turn = engine::normalize(engine::fromTo(normal, hasGround ? hit.normal : normal) * foot.place.turn);
        foot.slip.now -= std::abs(bump) > mHeight * 0.02f ? up * bump : Vector3{};
        foot.aim += foot.place.position - before;
        foot.to = foot.place;
    }

    void Creature::standFoot(Foot& foot, float part, float dt)
    {
        CORE_ASSERT(part >= 0.0f && part <= 1.0f);
        if (foot.isUp)
        {
            plant(foot, 0.3f + mSteps.getRelativeSpeed() * 0.5f);
        }
        slideFoot(foot, mSkid * dt);
        const bool hasToes = mLimbs[(std::size_t)foot.limb].design.foot.x > 0.0f;
        const float forward = dot(getStriding(), foot.place.getForward()) * mBeat / mHeight * 2.2f; // All the way at a good walk
        const float most = hasToes ? MOST_HEEL * mSteps.getLiveliness() * std::clamp(forward, 0.0f, 1.0f) : 0.0f;
        const float tipped = mpMoves != nullptr ? mPerformance.getHeel(foot.step, false, part) * std::min(mPerformance.getStride(), 1.0f) * std::clamp(forward * 2.0f, 0.0f, 1.0f) : 0.0f;
        const float gone = mpMoves != nullptr ? tipped : most * ease(std::clamp(part * 2.0f - 1.0f, 0.0f, 1.0f));
        // A hurt one only rests on its toes
        const float wanted = std::max(gone, hasToes ? mSteps.getLegs()[(std::size_t)foot.step].hurt * ON_TOES : 0.0f);
        foot.heel = engine::lerp(foot.heel, wanted, catchUp(std::max(25.0f, 6.0f / mBeat), dt));
        CORE_ASSERT(std::isfinite(foot.heel));
    }

    void Creature::joinStep(Foot& foot, const Steps::Leg& leg, float left, float dt)
    {
        const Vector3 up = foot.to.getUp();
        const Vector3 travel = flatten(getStriding(), up);
        CORE_ASSERT(foot.isJoining);
        CORE_ASSERT(left >= 0.0f);
        // Where it would have left from, had it been walking all along
        const Vector3 home = foot.to.position - travel * (left + mSteps.getGroundSeconds(foot.step) / 2.0f);
        foot.from = { home - travel * (mSteps.getGroundSeconds(foot.step) / 2.0f + mSteps.getAirSeconds(foot.step) * leg.part), foot.to.turn };
        foot.heelFrom = foot.heel;
        foot.lift = findLift(foot);
        const auto find = [this, &foot, up](float part) { return engine::lerp(foot.from.position, foot.to.position, getAlong(foot, part)) + up * (foot.lift * getArch(foot, part)); };
        const Vector3 planned = find(leg.part);
        const Vector3 speed = (foot.place.position - foot.before) / mLastPiece;
        const Vector3 plannedSpeed = (planned - find(std::max(leg.part - dt / mSteps.getAirSeconds(foot.step), 0.0f))) / dt;
        foot.slip = { foot.place.position + speed * dt - planned, speed - plannedSpeed };
        foot.isJoining = false;
    }

    void Creature::stepFoot(Foot& foot, float dt)
    {
        const Steps::Leg& leg = mSteps.getLegs()[(std::size_t)foot.step];
        const float left = (1.0f - leg.part) * mSteps.getAirSeconds(foot.step);
        const float ground = mSteps.isMoving() ? mSteps.getGroundSeconds(foot.step) : 0.0f;
        const Vector3 off = mpMoves != nullptr && mSteps.isMoving() ? mPlace.getForward() * (mPerformance.getMiddle(foot.step) * mHeight) : Vector3{};
        foot.slip.update({}, std::max(SLIP_CATCH_UP, SLIP_CATCH_UP_BEAT / mBeat), dt);
        CORE_ASSERT(foot.lift >= 0.0f);
        if (!leg.isUp)
        {
            standFoot(foot, leg.part, dt);
            return;
        }
        if (!foot.isUp)
        {
            foot.isUp = true;
            foot.from = foot.place;
            foot.heelFrom = foot.heel;
            foot.delay = 0.0f;
            aim(foot, left, ground, off);
            foot.lift = findLift(foot);
            foot.sinceLook = 0.0f;
            if (foot.isJoining)
            {
                joinStep(foot, leg, left, dt);
            }
        }
        foot.sinceLook += dt;
        const float along = getAlong(foot, leg.part);
        const float wait = mCare == Care::FULL ? std::min(LOOK_SECONDS, LOOK_BEATS * mBeat) : LOOK_SECONDS_FAR;
        if (foot.sinceLook > wait && leg.part < SETTLED)
        {
            const Vector3 before = foot.to.position;
            const float liftBefore = foot.lift;
            aim(foot, left, ground, off);
            foot.lift = std::max(findLift(foot), liftBefore);
            foot.slip.now += (before - foot.to.position) * along + (foot.from.position - foot.to.position) * (getAlong(foot, leg.part) - along) + foot.to.getUp() * ((liftBefore - foot.lift) * getArch(foot, leg.part));
            foot.sinceLook = 0.0f;
        }
        const float now = getAlong(foot, leg.part);
        const Vector3 up = normalize(engine::lerp(foot.from.getUp(), foot.to.getUp(), std::clamp(now, 0.0f, 1.0f)) + mPlace.getUp() * 0.01f);
        foot.place.position = engine::lerp(foot.from.position, foot.to.position, now) + up * (foot.lift * getArch(foot, leg.part));
        foot.place.turn = slerp(foot.from.turn, foot.to.turn, std::clamp(now, 0.0f, 1.0f));
        const float toes = mLimbs[(std::size_t)foot.limb].design.foot.x > 0.0f ? TOES_UP * mSteps.getLiveliness() : 0.0f;
        const bool isEarly = leg.part < 0.7f;
        foot.heel = isEarly ? engine::lerp(foot.heelFrom, toes, ease(leg.part / 0.7f)) : toes * (1.0f - ease((leg.part - 0.7f) / 0.3f));
        if (mpMoves != nullptr)
        {
            const float folded = mPerformance.getHeel(foot.step, true, leg.part) * std::min(mPerformance.getStride() * 1.3f, 1.0f);
            foot.heel = engine::lerp(foot.heelFrom, folded, ease(std::min(leg.part * 3.0f, 1.0f)));
        }
        CORE_ASSERT(std::isfinite(dot(foot.place.position, foot.place.position)));
    }

    Vector3 Creature::findHip(const Limb& limb, float dt) const
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(limb.firstJoint >= 0);
        return mJoints[(std::size_t)limb.firstJoint] + mVelocity * dt; // The body hasn't been moved yet
    }

    Vector3 Creature::findLanding(Foot& foot, const Motion& motion, float dt)
    {
        const Limb& limb = mLimbs[(std::size_t)foot.limb];
        foot.sinceLook += dt;
        CORE_ASSERT(limb.shape.getLength() > 0.0f);
        if (foot.sinceLook > LOOK_SECONDS / 2.0f)
        {
            // Seen from where it will come down
            const Vector3 up = mPlace.getUp();
            const float seconds = std::max(motion.secondsLeft, 0.0f);
            aim(foot, seconds, mSteps.getGroundSeconds() * 0.5f, up * (dot(mVelocity, up) * seconds - mGravity * seconds * seconds / 2.0f));
            foot.sinceLook = 0.0f;
        }
        const Vector3 hip = findHip(limb, dt);
        const Vector3 way = foot.to.position - hip;
        const float far = length(way);
        const float most = limb.shape.getLength() * 0.9f;
        CORE_ASSERT(std::isfinite(far));
        return far > most ? hip + way * (most / far) : foot.to.position;
    }

    void Creature::flyFoot(Foot& foot, const Motion& motion, float dt)
    {
        const Limb& limb = mLimbs[(std::size_t)foot.limb];
        const Frame& body = mSpine[(std::size_t)limb.design.spinePoint].now;
        const Vector3 hip = findHip(limb, dt);
        if (!foot.isFlying)
        {
            const Vector3 ankle = foot.place.position + foot.place.getUp() * foot.ankle;
            if (!foot.isUp && distance(hip, ankle) < limb.shape.getLength() * PULLED_OFF)
            {
                return; // Still pushing off
            }
            foot.isFlying = true;
            foot.isUp = true;
            foot.sinceLook = 1.0f;
        }
        foot.place.position += mVelocity * dt;
        foot.slip.update({}, SLIP_CATCH_UP, dt);
        // Tucked up, and then held out for the landing
        const Vector3 rest = foot.rest - mSpine[(std::size_t)limb.design.spinePoint].rest;
        Vector3 wanted = body.toWorld(rest + Vector3{ 0.0f, mHeight * 0.3f, mHeight * -0.1f });
        const float reaching = std::clamp(1.6f - motion.secondsLeft / mBeat, 0.0f, 1.0f);
        if (reaching > 0.0f)
        {
            wanted = engine::lerp(wanted, findLanding(foot, motion, dt), ease(reaching));
        }
        const float toes = limb.design.foot.x > 0.0f ? 0.5f * (1.0f - reaching) : 0.0f;
        foot.place.position = engine::lerp(foot.place.position, wanted, catchUp(4.0f / mBeat, dt));
        foot.place.turn = slerp(foot.place.turn, body.turn, catchUp(2.0f / mBeat, dt));
        foot.heel = engine::lerp(foot.heel, toes, catchUp(3.0f / mBeat, dt));
        CORE_ASSERT(reaching >= 0.0f && reaching <= 1.0f);
        CORE_ASSERT(std::isfinite(dot(foot.place.position, foot.place.position)));
    }

    void Creature::touchDown(Foot& foot)
    {
        const Vector3 before = foot.place.position;
        CORE_ASSERT(foot.isFlying);
        aim(foot, 0.0f, mSteps.getGroundSeconds() * 0.5f);
        plant(foot, 1.0f);
        foot.slip.now = before - foot.place.position;
        CORE_ASSERT(!foot.isFlying);
    }

    void Creature::shuffle()
    {
        const std::span<const Steps::Leg> legs = mSteps.getLegs();
        const int up = (int)std::count_if(legs.begin(), legs.end(), [](const Steps::Leg& leg) { return leg.isUp; });
        CORE_ASSERT(legs.size() == mFeet.size());
        if (up >= std::max(1, (int)mFeet.size() / 4))
        {
            return;
        }
        float worst = 1.0f;
        int chosen = -1;
        for (const Foot& foot : mFeet)
        {
            const Vector3 base = mSpine[(std::size_t)mLimbs[(std::size_t)foot.limb].design.spinePoint].base.getUp();
            const Vector3 away = flatten(foot.aim - getHome(foot), base);
            // Feet bunched up under the body look worse than feet spread out
            const bool isBunched = dot(away, flatten(getHome(foot) - mPlace.position, base)) < 0.0f;
            const float off = length(away) / (mHeight * (mNext >= 0 ? READY : isBunched ? BUNCHED : COMFORTABLE));
            if (!foot.isUp && mLimbs[(std::size_t)foot.limb].job == Job::NONE && off > worst)
            {
                worst = off;
                chosen = foot.step;
            }
        }
        if (chosen >= 0)
        {
            mSteps.lift(chosen);
        }
        CORE_ASSERT(chosen < (int)mFeet.size());
    }

    float Creature::findFastestLeg() const
    {
        float fastest = 0.0f;
        for (const Foot& foot : mFeet)
        {
            const int point = mLimbs[(std::size_t)foot.limb].design.spinePoint;
            const Vector3 up = mSpine[(std::size_t)point].base.getUp();
            fastest = std::max(fastest, length(flatten(getSpeedAt(point, getHome(foot)) - mVelocity + mStriding, up)));
        }
        CORE_ASSERT(std::isfinite(fastest));
        return fastest;
    }

    void Creature::spareLegs()
    {
        CORE_ASSERT(mIsPlaced);
        CORE_ASSERT(mSteps.getLegs().size() == mFeet.size());
        for (Foot& foot : mFeet)
        {
            Limb& limb = mLimbs[(std::size_t)foot.limb];
            const bool isUseless = mSteps.getLegs()[(std::size_t)foot.step].hurt >= USELESS;
            if (isUseless && limb.job == Job::NONE && !foot.isActing && mSteps.countWalking() > 1)
            {
                const float reach = limb.shape.getLength();
                carry(foot.limb, { 0.0f, reach * HELD_UP, reach * -HELD_UP * 0.4f });
                foot.isSpared = true;
            }
            else if (!isUseless && foot.isSpared)
            {
                foot.isSpared = false;
                if (limb.job == Job::CARRY)
                {
                    release(foot.limb);
                }
            }
        }
    }

    void Creature::updateFeet(const Motion& motion, float dt)
    {
        CORE_ASSERT(mLongestStep > 0.0f);
        if (mFeet.empty())
        {
            return;
        }
        spareLegs();
        if (mIsFlying && !motion.isInAir)
        {
            mSteps.landAll();
        }
        if (!motion.isInAir)
        {
            mSteps.update(findFastestLeg(), mLongestStep, dt);
        }
        if (mpMoves != nullptr)
        {
            perform(motion, dt);
        }
        for (Foot& foot : mFeet)
        {
            foot.before = foot.place.position;
            const Limb& limb = mLimbs[(std::size_t)foot.limb];
            if (limb.job != Job::NONE)
            {
                continue;
            }
            if (foot.isActing)
            {
                actFoot(foot, motion, dt);
                clearPaw(foot, dt);
                continue;
            }
            if (motion.isInAir)
            {
                flyFoot(foot, motion, dt);
                continue;
            }
            if (foot.isFlying)
            {
                touchDown(foot);
            }
            // Only once it's being left behind, as one that just came down is about to be walked up to
            const Vector3 ankle = findAnkle(foot) - mJoints[(std::size_t)limb.firstJoint];
            const bool isTooFar = length(ankle) > limb.shape.getLength() * OVERSTRETCHED && dot(ankle, mVelocity) <= 0.0f;
            if (!foot.isUp && isTooFar)
            {
                mSteps.lift(foot.step);
            }
            stepFoot(foot, dt);
            clearPaw(foot, dt);
        }
        if (!motion.isInAir && !mSteps.isMoving() && !mPerformance.isActing())
        {
            shuffle();
        }
    }
}
