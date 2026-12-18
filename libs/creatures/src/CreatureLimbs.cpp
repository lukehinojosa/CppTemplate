#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"
#include "creatures/Creature.h"

using engine::Quaternion;
using engine::Vector3;

// A Creature's legs, arms, neck, tail and feelers, and the jobs they can be given
namespace creatures
{
    namespace
    {
        constexpr float WHOLE_TURN = 2.0f * std::numbers::pi_v<float>;
        constexpr float DRAWING_BACK = 1.0f; // Times the beat that suits its size
        constexpr float HITTING = 0.75f;
        constexpr float COMING_BACK = 1.1f;
        constexpr float LOOK_CATCH_UP = 2.6f; // In each beat that suits its size
        constexpr float MOST_LOOK = 1.3f; // Radians
        constexpr float SWING_STEP = 1.0f / 60.0f; // The longest that tails move in one go
        constexpr float DAMPING = 0.55f;
        constexpr float MOST_CURL = 1.5f; // How far a whole tail can bend round, in radians
        constexpr float BIRD_HOLD = 0.6f; // The share of each step a bird's head waits for
    }

    Vector3 Creature::getTip(int limb) const
    {
        if (!CORE_ASSERT(isLimb(limb)))
        {
            return {};
        }
        const Limb& chosen = mLimbs[(std::size_t)limb];
        return chosen.design.kind == LimbKind::NECK && chosen.design.hasJaw ? findMouth(chosen) : findTip(chosen);
    }

    Vector3 Creature::findTip(const Limb& limb) const
    {
        CORE_ASSERT(!limb.design.joints.empty());
        return mJoints[(std::size_t)limb.firstJoint + limb.design.joints.size() - 1];
    }

    float Creature::getReach(int limb) const
    {
        return CORE_ASSERT(isLimb(limb)) ? mLimbs[(std::size_t)limb].shape.getEasyReach() : 0.0f;
    }

    void Creature::start(int limb, Job job)
    {
        Limb& chosen = mLimbs[(std::size_t)limb];
        CORE_ASSERT(job != Job::NONE);
        CORE_ASSERT(mIsPlaced); // Limbs are given jobs once the creature is somewhere
        if (chosen.job == Job::NONE)
        {
            chosen.tip = getTip(limb);
            if (chosen.foot >= 0)
            {
                Foot& foot = mFeet[(std::size_t)chosen.foot];
                mSteps.setWalking(foot.step, false);
                foot.isUp = true;
                foot.isActing = false;
                foot.slip = {};
                foot.heel = 0.0f;
            }
        }
        chosen.jobAfter = job == Job::STRIKE && chosen.job != Job::STRIKE ? chosen.job : job == Job::STRIKE ? chosen.jobAfter : Job::NONE;
        chosen.job = job;
        chosen.seconds = 0.0f;
        chosen.hasStruck = false;
        chosen.hasStruckInFrame = false;
    }

    void Creature::reach(int limb, Vector3 place)
    {
        if (!CORE_ASSERT(isLimb(limb)) || !CORE_ASSERT(std::isfinite(dot(place, place))))
        {
            return;
        }
        if (mLimbs[(std::size_t)limb].job != Job::REACH)
        {
            start(limb, Job::REACH);
        }
        mLimbs[(std::size_t)limb].place = place;
    }

    void Creature::carry(int limb, Vector3 offset)
    {
        if (!CORE_ASSERT(isLimb(limb)) || !CORE_ASSERT(std::isfinite(dot(offset, offset))))
        {
            return;
        }
        if (mLimbs[(std::size_t)limb].job != Job::CARRY)
        {
            start(limb, Job::CARRY);
        }
        mLimbs[(std::size_t)limb].place = offset;
    }

    void Creature::strike(int limb, Vector3 place)
    {
        if (!CORE_ASSERT(isLimb(limb)) || !CORE_ASSERT(std::isfinite(dot(place, place))))
        {
            return;
        }
        if (mBite >= 0 && mLimbs[(std::size_t)limb].design.kind == LimbKind::NECK && mLimbs[(std::size_t)limb].job == Job::NONE)
        {
            if (!mPerformance.isActing(mJumping))
            {
                mLimbs[(std::size_t)limb].target = place;
                mStriker = limb;
                startAct(mBite, false);
            }
            return;
        }
        start(limb, Job::STRIKE);
        mLimbs[(std::size_t)limb].target = place;
        mLimbs[(std::size_t)limb].from = mLimbs[(std::size_t)limb].tip;
    }

    int Creature::findStriker(Vector3 place) const
    {
        const Vector3 local = mPlace.toLocal(place);
        int best = -1;
        float least = 1.0e9f;
        CORE_ASSERT(std::isfinite(dot(local, local)));
        for (std::size_t i = 0; i < mLimbs.size(); i++)
        {
            const Limb& limb = mLimbs[i];
            const Vector3 hip = limb.design.joints.front();
            const bool isKnown = mBite >= 0 && limb.design.kind == LimbKind::NECK;
            const float far = distance(hip, local) / std::max(limb.shape.getLength(), 0.001f) - (isKnown ? 2.0f : 0.0f);
            const bool isBetter = limb.design.canStrike && far < least;
            best = isBetter ? (int)i : best;
            least = isBetter ? far : least;
        }
        CORE_ASSERT(best < (int)mLimbs.size());
        return best;
    }

    bool Creature::hasStruck(int limb) const
    {
        return CORE_ASSERT(isLimb(limb)) && mLimbs[(std::size_t)limb].hasStruckInFrame;
    }

    void Creature::setHurt(int limb, float hurt)
    {
        if (!CORE_ASSERT(isLimb(limb)) || !CORE_ASSERT(std::isfinite(hurt)) || mLimbs[(std::size_t)limb].foot < 0)
        {
            return;
        }
        mSteps.setHurt(mFeet[(std::size_t)mLimbs[(std::size_t)limb].foot].step, hurt);
    }

    float Creature::getHurt(int limb) const
    {
        const int foot = CORE_ASSERT(isLimb(limb)) ? mLimbs[(std::size_t)limb].foot : -1;
        return foot < 0 ? 0.0f : mSteps.getLegs()[(std::size_t)mFeet[(std::size_t)foot].step].hurt;
    }

    float Creature::getLameness() const
    {
        float hurt = 0.0f;
        for (const Steps::Leg& leg : mSteps.getLegs())
        {
            hurt += leg.hurt;
        }
        CORE_ASSERT(std::isfinite(hurt));
        return mFeet.empty() ? 0.0f : hurt / (float)mFeet.size();
    }

    bool Creature::isBusy(int limb) const
    {
        return CORE_ASSERT(isLimb(limb)) && (mLimbs[(std::size_t)limb].job != Job::NONE || mStriker == limb);
    }

    bool Creature::isStretched(int limb) const
    {
        return CORE_ASSERT(isLimb(limb)) && mLimbs[(std::size_t)limb].isStretched;
    }

    void Creature::release(int limb)
    {
        if (!CORE_ASSERT(isLimb(limb)) || mLimbs[(std::size_t)limb].job == Job::NONE)
        {
            return;
        }
        Limb& chosen = mLimbs[(std::size_t)limb];
        chosen.job = Job::NONE;
        chosen.jobAfter = Job::NONE;
        if (chosen.foot >= 0)
        {
            // It steps back down from wherever it was
            Foot& foot = mFeet[(std::size_t)chosen.foot];
            const Frame& base = mSpine[(std::size_t)chosen.design.spinePoint].base;
            foot.place = { getTip(limb) - base.getUp() * foot.ankle, base.turn };
            foot.isUp = mIsFlying;
            foot.isFlying = mIsFlying;
            mSteps.setWalking(foot.step, true);
            chosen.strength = 0.0f;
        }
        CORE_ASSERT(!isBusy(limb));
    }

    void Creature::lookAt(Vector3 place)
    {
        if (CORE_ASSERT(std::isfinite(dot(place, place))))
        {
            mIsLooking = true;
            mLookAt = place;
        }
    }

    Frame Creature::getHold(const Limb& limb) const
    {
        const SpineState& point = mSpine[(std::size_t)limb.design.spinePoint];
        CORE_ASSERT(!limb.design.joints.empty());
        const Vector3 place = point.now.toWorld(limb.design.joints.front() - point.rest);
        const float lift = limb.design.kind == LimbKind::TAIL ? limb.lift : -limb.lift;
        return { place, engine::normalize(point.now.turn * engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, lift)) };
    }

    Vector3 Creature::getIdleTip(const Limb& limb) const
    {
        const Frame hold = getHold(limb);
        const Vector3 rest = limb.design.joints.back() - limb.design.joints.front();
        if (limb.design.kind != LimbKind::ARM)
        {
            return limb.foot >= 0 ? hold.toWorld(rest) : findTip(limb);
        }
        // Arms swing against the leg on their side
        float ahead = 0.0f;
        for (const Foot& foot : mFeet)
        {
            const bool isSameSide = foot.rest.x * rest.x + foot.rest.x * limb.design.joints.front().x > 0.0f;
            const Vector3 away = foot.place.position - getHome(foot);
            ahead = isSameSide ? dot(away, mPlace.getForward()) : ahead; // The last is the furthest forward
        }
        const float most = limb.shape.getLength() * 0.4f;
        const float swing = -std::clamp(ahead * 0.6f, -most, most) * mSteps.getLiveliness();
        CORE_ASSERT(std::isfinite(swing));
        return hold.toWorld(rest + Vector3{ 0.0f, swing * swing / limb.shape.getLength() + std::max(swing, 0.0f) * 0.4f, swing });
    }

    void Creature::doJob(Limb& limb, float dt)
    {
        const Frame hold = getHold(limb);
        const Vector3 rest = limb.design.joints.back() - limb.design.joints.front();
        limb.seconds += dt;
        limb.hasStruck = false;
        limb.strength = std::clamp(limb.strength + (limb.job == Job::NONE ? -dt : dt) / mBeat, 0.0f, 1.0f);
        CORE_ASSERT(mBeat > 0.0f);
        if (limb.job == Job::STRIKE)
        {
            const float back = DRAWING_BACK * mBeat;
            const float hit = back + HITTING * mBeat;
            const Vector3 drawn = hold.position + (limb.target - hold.position) * 0.35f + mPlace.getUp() * (limb.shape.getLength() * 0.3f);
            if (limb.seconds < back)
            {
                limb.from += mVelocity * dt;
                limb.tip = engine::lerp(limb.from, drawn, ease(limb.seconds / back));
                return;
            }
            const float part = std::min((limb.seconds - back) / (hit - back), 1.0f);
            const float past = std::max(limb.seconds - hit, 0.0f) / (hit - back);
            // Fastest in the middle, still moving as it hits, and then giving way
            const float through = (1.0f - std::exp(-4.0f * past)) / 4.0f;
            limb.tip = drawn + (limb.target - drawn) * (part * part * (2.0f - part) + through);
            limb.hasStruck = limb.seconds >= hit && limb.seconds - dt < hit;
            if (limb.seconds < hit + COMING_BACK * mBeat * 0.5f)
            {
                return;
            }
            if (limb.jobAfter == Job::NONE)
            {
                release((int)(&limb - mLimbs.data()));
                return;
            }
            limb.job = limb.jobAfter;
            return;
        }
        const Vector3 wanted = limb.job == Job::REACH ? limb.place : limb.job == Job::CARRY ? hold.toWorld(rest + limb.place) : getIdleTip(limb);
        limb.tip += limb.job == Job::REACH ? Vector3{} : mVelocity * dt;
        limb.tip = engine::lerp(limb.tip, wanted, catchUp(3.0f / mBeat, dt));
        CORE_ASSERT(std::isfinite(dot(limb.tip, limb.tip)));
    }

    void Creature::bendTo(Limb& limb, Vector3 tip)
    {
        const Frame hold = getHold(limb);
        const std::span<Vector3> joints(&mJoints[(std::size_t)limb.firstJoint], limb.shape.getJointCount());
        const std::span<Quaternion> turns(&mTurns[(std::size_t)limb.firstBone], joints.size() - 1);
        CORE_ASSERT(std::isfinite(dot(tip, tip)));
        // Out of reach it gets as near as it can
        limb.isStretched = !limb.shape.solve(hold.position, hold.turn, tip, joints, turns);
    }

    void Creature::placeLeg(Limb& limb, Foot& foot, float dt)
    {
        CORE_ASSERT(limb.foot >= 0);
        CORE_ASSERT(limb.design.kind == LimbKind::LEG);
        const bool isBusy = limb.job != Job::NONE;
        if (mpMoves != nullptr)
        {
            poseLeg(limb, isBusy ? limb.tip : findAnkle(foot));
            steadyKnee(limb, dt);
        }
        else
        {
            bendTo(limb, isBusy ? limb.tip : findAnkle(foot));
        }
        dodgeLeg(limb, dt);
        if (isBusy)
        {
            const Frame& body = mSpine[(std::size_t)limb.design.spinePoint].now;
            foot.place = { findTip(limb) - body.getUp() * foot.ankle, body.turn };
        }
        if (limb.design.foot.x > 0.0f)
        {
            const std::size_t bone = (std::size_t)limb.firstBone + limb.design.joints.size() - 1;
            mTurns[bone] = engine::normalize(foot.place.turn * engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, foot.heel));
        }
    }

    void Creature::placeArm(Limb& limb)
    {
        CORE_ASSERT(limb.strength >= 0.0f && limb.strength <= 1.0f);
        bendTo(limb, engine::lerp(getIdleTip(limb), limb.tip, ease(limb.strength)));
    }

    void Creature::turnHead(Vector3 head, Quaternion ahead, float dt)
    {
        Vector3 wanted{};
        const bool isBiting = mStriker >= 0 && mPerformance.getSeconds() < mpMoves->get(mBite).getEvent("hit", 0.0f);
        const Vector3 way = (isBiting ? mLimbs[(std::size_t)mStriker].target : mLookAt) - head;
        CORE_ASSERT(std::isfinite(dot(way, way)));
        if ((mIsLooking || isBiting) && length(way) > mHeight * 0.05f)
        {
            const Vector3 facing = rotate({ 0.0f, 0.0f, 1.0f }, ahead);
            const Vector3 towards = normalize(way);
            const float angle = std::acos(std::clamp(dot(facing, towards), -1.0f, 1.0f));
            const Vector3 axis = cross(facing, towards);
            wanted = length(axis) > 1e-4f ? normalize(axis) * std::min(angle, MOST_LOOK) : Vector3{};
        }
        mLooking.update(wanted, LOOK_CATCH_UP / mBeat, dt);
        const float turned = length(mLooking.now);
        mLook = turned > 1e-5f ? engine::fromAxisAngle(mLooking.now / turned, turned) : engine::identity();
        // Waiting for the body, and then thrown forward again
        const float part = mSteps.getPhase() * 2.0f - std::floor(mSteps.getPhase() * 2.0f);
        const float hold = part < BIRD_HOLD ? 0.5f - part / BIRD_HOLD : ease((part - BIRD_HOLD) / (1.0f - BIRD_HOLD)) - 0.5f;
        const float travelled = length(mVelocity) * (mSteps.getGroundSeconds() + mSteps.getAirSeconds()) / 2.0f * BIRD_HOLD;
        mHeadBob = hold * std::min(travelled, mHeight * 0.35f) * mDesign.style.headBob * mSteps.getLiveliness();
        CORE_ASSERT(std::isfinite(mHeadBob));
    }

    void Creature::placeNeck(Limb& limb, float dt)
    {
        const LimbDesign& design = limb.design;
        const SpineState& point = mSpine[(std::size_t)design.spinePoint];
        const std::size_t skull = limb.shape.getJointCount() - 1;
        const float steady = mDesign.style.isLong ? 0.0f : mDesign.style.steadyHead;
        const Frame hold = getHold(limb);
        const Quaternion level = point.base.turn * engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mTurning) * engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, -mSlopeForward * 0.6f);
        const Quaternion still = slerp(hold.turn, level, mDesign.style.steadyHead * (1.0f - std::min(limb.lift * 3.0f, 1.0f)));
        CORE_ASSERT(skull + 1 <= design.joints.size());
        turnHead(mJoints[(std::size_t)limb.firstJoint + skull], still, dt);
        if (skull + 1 < design.joints.size())
        {
            const Vector3 rest = design.joints[skull] - design.joints.front();
            const Vector3 carried = hold.toWorld(rest);
            const Vector3 moved = mPlace.getUp() * (mRise + mBounce - mDrop.now.y) + rotate(mShift, mPlace.turn);
            const Vector3 steadied = toBase(design.spinePoint, design.joints[skull]) + moved;
            Vector3 wanted = engine::lerp(carried, steadied, steady * (1.0f - std::min(limb.lift * 3.0f, 1.0f))) + mPlace.getForward() * mHeadBob;
            wanted = hold.position + rotate(wanted - hold.position, slerp(engine::identity(), mLook, 0.35f));
            bendTo(limb, limb.strength > 0.0f ? engine::lerp(wanted, limb.tip, ease(limb.strength)) : wanted);
        }
        else
        {
            mJoints[(std::size_t)limb.firstJoint] = hold.position;
        }
        // The head itself, which is the last length
        const std::size_t last = design.joints.size() - 1;
        const std::size_t head = (std::size_t)limb.firstBone + last - 1;
        mTurns[head] = engine::normalize(mLook * still);
        mJoints[(std::size_t)limb.firstJoint + last] = mJoints[(std::size_t)limb.firstJoint + last - 1] + rotate(design.joints[last] - design.joints[last - 1], mTurns[head]);
        dodgeHead(limb, dt);
        if (design.hasTipBone())
        {
            mTurns[head + 1] = mTurns[head];
        }
        CORE_ASSERT(std::isfinite(dot(findTip(limb), findTip(limb))));
    }

    void Creature::swingChain(Limb& limb, float dt)
    {
        const LimbDesign& design = limb.design;
        const bool isFeeler = design.kind == LimbKind::FEELER;
        const Frame hold = getHold(limb);
        const Frame& base = mSpine[(std::size_t)design.spinePoint].base;
        const float lowest = mSpine[(std::size_t)design.spinePoint].rise;
        const std::size_t first = (std::size_t)limb.firstJoint;
        const float rate = std::min((isFeeler ? 6.0f : 2.4f) * mDesign.style.tailStiffness / mBeat, 0.5f / dt);
        const float wiggle = isFeeler ? 0.15f * std::sin(mSeconds * WHOLE_TURN * 0.7f + (float)limb.firstJoint) : 0.0f;
        CORE_ASSERT(dt <= SWING_STEP * 1.01f);
        mJoints[first] = hold.position;
        const float most = MOST_CURL / (float)(design.joints.size() - 1);
        Quaternion turn = hold.turn * engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, wiggle);
        for (std::size_t i = 1; i < design.joints.size(); i++)
        {
            const Vector3 rest = design.joints[i] - design.joints[i - 1];
            const Vector3 start = mJoints[first + i - 1];
            const Vector3 before = mJoints[first + i];
            turn = mpMoves != nullptr ? engine::normalize(turn * mPerformance.getTurn(limb.firstBone + (int)i - 1)) : turn;
            const Vector3 wanted = start + rotate(rest, turn);
            Vector3 speed = mSpeeds[first + i] + (wanted - before) * (rate * rate * dt);
            speed = engine::lerp(speed, mVelocity, catchUp(2.0f * DAMPING * rate, dt));
            Vector3 place = before + speed * dt;
            const float depth = design.radii[i] + lowest - dot(place - base.position, base.getUp());
            place += base.getUp() * (mDesign.style.isLong || isFeeler ? 0.0f : std::max(depth, 0.0f));
            const Vector3 straight = rotate(rest, turn);
            const Vector3 core = isFeeler ? mSpine[mSpine.size() / 2].now.position : start; // The head may be in something itself
            const Quaternion bend = length(place - start) > 1e-6f ? engine::fromTo(straight, place - start) : engine::identity();
            const float angle = 2.0f * std::acos(std::clamp(std::abs(bend.w), 0.0f, 1.0f));
            place = start + rotate(straight, slerp(engine::identity(), bend, angle > most ? most / angle : 1.0f));
            if (mIsNear)
            {
                for (int time = 0; time < 3; time++)
                {
                    // As long as it was, which can take it back in a little
                    const Vector3 moved = place + keepOut(mFeelers[(std::size_t)limb.firstJoint + i], core, place, design.radii[i]) - start;
                    place = length(moved) > length(rest) * 0.01f ? start + normalize(moved) * length(rest) : place;
                }
            }
            mJoints[first + i] = place;
            mSpeeds[first + i] = (place - before) / dt;
            turn = engine::normalize(engine::fromTo(rotate(rest, turn), place - start) * turn);
            mTurns[(std::size_t)limb.firstBone + i - 1] = turn;
        }
        CORE_ASSERT(std::isfinite(dot(mJoints[first + 1], mJoints[first + 1])));
    }

    void Creature::updateLimbs(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(!mJoints.empty() || mLimbs.empty());
        for (Limb& limb : mLimbs)
        {
            const bool isWorking = limb.job != Job::NONE || limb.strength > 0.0f;
            limb.hasStruck = mStriker == (int)(&limb - mLimbs.data()) && limb.hasStruck;
            if (isWorking)
            {
                doJob(limb, dt);
            }
            switch (limb.design.kind)
            {
                case LimbKind::LEG:
                    placeLeg(limb, mFeet[(std::size_t)limb.foot], dt);
                    break;
                case LimbKind::ARM:
                    placeArm(limb);
                    break;
                case LimbKind::NECK:
                    if (mpMoves != nullptr && limb.strength <= 0.0f)
                    {
                        poseNeck(limb, dt);
                        break;
                    }
                    placeNeck(limb, dt);
                    break;
                case LimbKind::TAIL:
                case LimbKind::FEELER:
                    if (limb.strength > 0.0f)
                    {
                        bendTo(limb, limb.tip);
                        break;
                    }
                    const int steps = std::clamp((int)std::ceil(dt / SWING_STEP), 1, 6);
                    for (int i = 0; i < steps; i++)
                    {
                        swingChain(limb, dt / (float)steps);
                    }
                    break;
            }
        }
    }
}
