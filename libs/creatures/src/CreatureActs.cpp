#include <algorithm>
#include <cmath>
#include <string>

#include "core/Assert.h"
#include "creatures/Creature.h"

using engine::Quaternion;
using engine::Vector3;

// How a Creature goes by its Moves, and fits them to where it is
namespace creatures
{
    namespace
    {
        constexpr float TOUCHING = 0.004f; // In hip heights, how high a paw is in a movement when it's as good as down
        constexpr float FALLING_PART = 0.55f; // How far through the air part of a jump it holds when it falls
        constexpr float LATE = 1.02f; // How far past its reach a leg is left behind
        constexpr float LATE_STANDING = 1.15f; // The same when the body can go after it
        constexpr float STRAIGHT = 0.985f; // The share of its length that a leg is kept within
        constexpr float MOST_REACHING = 0.3f; // Hip heights
        constexpr float REACHING = 8.0f; // In each beat that suits its size
        constexpr int REACHES = 4;
        constexpr float DEEP = 0.5f; // Hip heights down that it won't put a paw
        constexpr float MOST_WARP = 0.4f; // Hip heights
        constexpr float MOST_SWING = 0.9f; // Radians that the neck turns to bite at something
        constexpr float SETTLING = 1.2f; // In each beat that suits its size
        constexpr float GROUND_CATCH_UP = 18.0f;
        constexpr float SETTLED = 0.012f; // Hip heights from where it should be when it comes down
        constexpr float SETTLED_SLIDING = 0.15f;
        constexpr float LONGEST_WAIT = 3.0f; // Seconds for it to stand still before an act is given up
        constexpr float EASY_REACH = 0.12f; // The share of a leg over which a paw in an act comes to full stretch
        constexpr float KNEE_SPEED = 3.0f; // Radians in each beat that a knee goes round at the most
        constexpr float KNEE_LAG = 1.0f; // Radians a knee can fall behind, or it would come round the other way all at once
        constexpr float CLOSE = 0.5f; // And under which it's kept from folding right up
        constexpr float WOUND_UP = 0.55f; // How far through the way to a hit it starts making for its target
        constexpr float SOON = 0.25f; // Seconds
        constexpr float JOINING = 5.0f; // In each beat that suits its size
        constexpr float GATHERING = 2.0f; // The same for paws that slide to where an act has them
        constexpr float BRACE_START = 0.25f; // How fast it slides before it leans back against it, for its size
        constexpr float BRACE_END = 0.45f;

        std::string getPawName(const LimbDesign& design, int side)
        {
            CORE_ASSERT(side == 1 || side == -1);
            return design.isMirrored ? design.name + (side > 0 ? ".L" : ".R") : design.name;
        }
    }

    void Creature::setMoves(const Moves& moves)
    {
        std::vector<Performance::Leg> legs;
        for (const Foot& foot : mFeet)
        {
            const Limb& limb = mLimbs[(std::size_t)foot.limb];
            const int side = limb.design.joints.back().x > 0.0f ? 1 : -1;
            const int bones = (int)limb.design.countBones();
            legs.push_back({ getPawName(limb.design, side), getPawName(limb.design, -side), limb.firstBone, bones });
        }
        mpMoves = &moves;
        mPerformance = Performance(moves, mSkeleton, legs, mHeight, mBeat, mGravity);
        mJump = moves.find("jump");
        mRunningJump = moves.find("running jump");
        mJumping = mJump;
        mBite = moves.find("bite");
        mSkidding = moves.find("skid");
        CORE_ASSERT(legs.size() == mFeet.size());
        CORE_ASSERT(!mDesign.style.isLong); // Those follow a trail, which movements know nothing of
    }

    void Creature::startAct(int move, bool isMirrored)
    {
        if (!mPerformance.act(move, isMirrored))
        {
            return;
        }
        for (Foot& foot : mFeet)
        {
            const bool isTaken = mPerformance.isPawActing(foot.step) && mLimbs[(std::size_t)foot.limb].job == Job::NONE;
            if (!isTaken)
            {
                continue;
            }
            foot.isActing = true;
            foot.isLate = false;
            foot.ground = 0.0f;
            foot.share = 1.0f;
            foot.place.position += foot.isUp ? foot.dodge.now : Vector3{};
            foot.dodge = {};
            foot.wanted = findActPlace(foot, mPerformance.getActPaw(foot.step, 0.0f));
            foot.place.position += foot.isUp ? foot.slip.now : Vector3{};
            foot.slip = foot.isUp ? Glide{} : foot.slip;
            foot.joining = { {}, (foot.place.position - foot.before) / mLastPiece };
            foot.isJoining = true;
            mSteps.setWalking(foot.step, false);
        }
        CORE_ASSERT(mPerformance.isActing(move));
    }

    bool Creature::act(std::string_view name, bool isMirrored)
    {
        const int move = mpMoves != nullptr && !mIsFlying ? mpMoves->find(name) : -1;
        if (move < 0 || !mIsPlaced || mPerformance.isActing(mJumping))
        {
            return false;
        }
        CORE_ASSERT(move < mpMoves->getCount());
        mNext = move;
        mIsNextMirrored = isMirrored;
        mWaited = 0.0f;
        return true;
    }

    void Creature::stopActing()
    {
        mNext = -1;
        mPerformance.letGo();
        CORE_ASSERT(mNext < 0);
    }

    void Creature::startNext(float dt)
    {
        const auto isUp = [](const Foot& foot) { return foot.isUp; };
        const auto isAway = [this](const Foot& foot) { return length(flatten(getHome(foot) - foot.place.position, mPlace.getUp())) > mHeight * READY * 1.15f; };
        const bool isSliding = isBracing() || length(mSkid) > mHeight / mBeat * 0.05f;
        const bool isStill = !isSliding && !mSteps.isMoving() && std::none_of(mFeet.begin(), mFeet.end(), isUp) && (mCare == Care::LITTLE || std::none_of(mFeet.begin(), mFeet.end(), isAway) || mWaited > LONGEST_WAIT * 0.6f);
        mWaited += isSliding ? 0.0f : dt;
        CORE_ASSERT(mNext >= 0);
        CORE_ASSERT(dt > 0.0f);
        if (isStill || (mPerformance.isActing() && !isSliding))
        {
            startAct(mNext, mIsNextMirrored);
            mNext = -1;
        }
        mNext = mWaited > LONGEST_WAIT ? -1 : mNext;
    }

    void Creature::performJump(const Motion& motion)
    {
        if (!mIsFlying && motion.untilLeap > 0.0f)
        {
            mJumping = motion.isRunning && mRunningJump >= 0 ? mRunningJump : mJump;
        }
        const Moves::Move& jump = mpMoves->get(mJumping);
        const float off = jump.getEvent("off", jump.seconds * 0.4f);
        const float land = jump.getEvent("land", jump.seconds * 0.6f);
        const float leap = jump.getEvent("leap", off * 0.6f);
        const bool isJumping = mPerformance.isActing(mJumping) && !mPerformance.isFading();
        CORE_ASSERT(off > 0.0f && land > off);
        mPushing = 0.0f;
        if (motion.untilLeap > 0.0f)
        {
            if (!isJumping || mPerformance.getSeconds() >= off)
            {
                startAct(mJumping, false);
                mWindUp = std::max(motion.untilLeap, 0.01f);
            }
            mPushSeconds = std::clamp(motion.pushing, 0.02f, mWindUp);
            mLaunch = rotate(motion.launch, inverse(motion.place.turn));
            const bool isPushing = motion.untilLeap < mPushSeconds;
            mPushing = isPushing ? 1.0f - motion.untilLeap / mPushSeconds : 0.0f;
            const float gathered = std::clamp((mWindUp - motion.untilLeap) / std::max(mWindUp - mPushSeconds, 0.01f), 0.0f, 1.0f);
            mPerformance.setSeconds(isPushing ? engine::lerp(leap, off, mPushing) : leap * gathered);
            return;
        }
        if (motion.isInAir)
        {
            if (!mIsFlying || !isJumping)
            {
                mFlight = std::max(motion.secondsLeft, 0.01f);
            }
            if (!isJumping)
            {
                mJumping = mJump;
                startAct(mJumping, false); // Fell off something
                mPerformance.setSeconds(off + (land - off) * FALLING_PART);
            }
            const float left = motion.secondsLeft * mPerformance.getPace();
            const float now = mPerformance.getSeconds();
            const float part = off + (land - off) * std::clamp(1.0f - motion.secondsLeft / mFlight, 0.0f, 1.0f);
            // Held out for the ground only once it's near
            const float last = land - std::min(left, land - off);
            mPerformance.setSeconds(std::max(now, std::min(part, std::max(last, off + (land - off) * FALLING_PART))));
        }
        else if (mIsFlying && isJumping)
        {
            mPerformance.setSeconds(land);
            if (mJumping == mRunningJump)
            {
                runOn();
            }
        }
        CORE_ASSERT(std::isfinite(mPerformance.getSeconds()));
    }

    void Creature::runOn()
    {
        mPerformance.fadeOut();
        for (const Foot& foot : mFeet)
        {
            mSteps.setWalking(foot.step, mLimbs[(std::size_t)foot.limb].job == Job::NONE);
        }
        mSteps.landRunning();
        for (Foot& foot : mFeet)
        {
            if (!foot.isActing)
            {
                continue;
            }
            foot.isActing = false;
            foot.isLate = false;
            foot.joining = {};
            foot.isFlying = true;
            if (!mSteps.getLegs()[(std::size_t)foot.step].isUp)
            {
                touchDown(foot);
            }
            foot.isJoining = foot.isUp;
            foot.isUp = false; // So that the others set off from here
            foot.isFlying = false;
        }
        CORE_ASSERT(mSteps.isMoving());
        CORE_ASSERT(mPerformance.isFading());
    }

    Vector3 Creature::findMouth(const Limb& limb) const
    {
        const std::size_t last = limb.design.joints.size() - 1;
        CORE_ASSERT(limb.design.kind == LimbKind::NECK);
        CORE_ASSERT(last >= 1);
        const Vector3 ahead = mSnoutRadius > 0.0f ? mSnout - limb.design.joints[last] : Vector3{};
        return mJoints[(std::size_t)limb.firstJoint + last] + rotate(ahead, mTurns[(std::size_t)limb.firstBone + last - 1]);
    }

    void Creature::aimBite(Limb& limb)
    {
        const float hit = mpMoves->get(mBite).getEvent("hit", mpMoves->get(mBite).seconds / 2.0f);
        const float now = mPerformance.getSeconds();
        const std::size_t first = (std::size_t)limb.firstJoint;
        const std::size_t bones = (std::size_t)limb.firstBone;
        const std::size_t count = limb.design.joints.size() - 1;
        const Vector3 base = mJoints[first];
        CORE_ASSERT(hit > 0.0f);
        CORE_ASSERT(limb.design.kind == LimbKind::NECK);
        if (now <= hit)
        {
            const Quaternion turn = engine::fromTo(findMouth(limb) - base, limb.target - base);
            const Quaternion local = engine::normalize(inverse(mPlace.turn) * turn * mPlace.turn);
            const float angle = 2.0f * std::acos(std::clamp(std::abs(local.w), 0.0f, 1.0f));
            mBiteTurn = slerp(engine::identity(), local, angle > MOST_SWING ? MOST_SWING / angle : 1.0f);
        }
        // All of it as it bites, and then less as the rest of the movement fades, or its head would drop
        const float after = std::max(mpMoves->get(mBite).seconds - hit, 0.01f);
        const float share = now <= hit ? ease(now / hit) : 1.0f - ease(std::min((now - hit) / after, 1.0f));
        const Quaternion turn = engine::normalize(mPlace.turn * slerp(engine::identity(), mBiteTurn, share) * inverse(mPlace.turn));
        for (std::size_t i = 0; i < count; i++)
        {
            mJoints[first + i + 1] = base + rotate(mJoints[first + i + 1] - base, turn);
            mTurns[bones + i] = engine::normalize(turn * mTurns[bones + i]);
        }
    }

    void Creature::performBite(float dt)
    {
        Limb& limb = mLimbs[(std::size_t)mStriker];
        const float hit = mpMoves->get(mBite).getEvent("hit", mpMoves->get(mBite).seconds / 2.0f);
        const float now = mPerformance.getSeconds();
        const float left = (hit - now) / mPerformance.getPace();
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(hit > 0.0f);
        const bool isHitting = mPerformance.hasReached(hit);
        if ((left > 0.0f || isHitting) && now > hit * WOUND_UP)
        {
            // The whole body goes the rest of the way, apart from what it would run by then anyway
            const Vector3 off = mPlace.toLocal(limb.target) - mPlace.toLocal(findMouth(limb) + mVelocity * (std::max(left, 0.0f) + dt));
            mWarp += Vector3{ off.x, 0.0f, off.z } * std::min(dt / std::max(left, dt), 0.7f);
            const float far = length(mWarp);
            mWarp = far > MOST_WARP * mHeight ? mWarp * (MOST_WARP * mHeight / far) : mWarp;
        }
        else if (left <= 0.0f)
        {
            mWarp = mWarp * (1.0f - catchUp(SETTLING / mBeat, dt));
        }
        limb.hasStruck = isHitting;
        CORE_ASSERT(std::isfinite(dot(mWarp, mWarp)));
    }

    void Creature::brace(const Motion& motion)
    {
        const float unit = mHeight / mBeat;
        const Vector3 going = flatten(mVelocity, mPlace.getUp());
        const float speed = length(going);
        const float trying = length(flatten(getStriding(), mPlace.getUp()));
        CORE_ASSERT(unit > 0.0f);
        CORE_ASSERT(std::isfinite(trying));
        const float asked = length(flatten(motion.wanted, mPlace.getUp()));
        if (mSkidding < 0 || motion.isInAir || motion.untilLeap > 0.0f)
        {
            return;
        }
        if (isBracing())
        {
            if (std::max(trying, asked) > std::max(speed * 0.8f, unit * 0.3f))
            {
                mPerformance.fadeOut(); // It's off again
            }
            else if (speed < unit * BRACE_END)
            {
                mPerformance.letGo();
            }
            return;
        }
        const bool isAhead = dot(going, mPlace.getForward()) > speed * 0.7f;
        if (isAhead && speed > unit * BRACE_END * 1.3f && length(mSkid) > unit * BRACE_START && trying < speed * 0.85f && asked < speed * 0.6f && !mPerformance.isActing())
        {
            startAct(mSkidding, false);
        }
    }

    void Creature::perform(const Motion& motion, float dt)
    {
        CORE_ASSERT(mpMoves != nullptr);
        if (mJump >= 0)
        {
            performJump(motion);
        }
        if (mNext >= 0)
        {
            startNext(dt);
        }
        brace(motion);
        if (isOnTheSpot() && mSteps.isMoving() && mSteps.getRelativeSpeed() > 0.08f)
        {
            mPerformance.fadeOut(); // It has somewhere to go
        }
        mPerformance.update(mSteps, dt);
        if (mStriker >= 0 && !mPerformance.isActing(mBite))
        {
            mStriker = -1;
            mWarp = {};
        }
        if (mStriker >= 0)
        {
            performBite(dt);
        }
        CORE_ASSERT(mStriker < (int)mLimbs.size());
    }

    bool Creature::isOnTheSpot() const
    {
        CORE_ASSERT(mHeight > 0.0f);
        return mPerformance.getAct() != nullptr && !mPerformance.isFading() && !isBracing() && !mPerformance.isActing(mJumping) && !mPerformance.isActing(mBite);
    }

    void Creature::reachOut(float dt)
    {
        Vector3 shift{};
        CORE_ASSERT(dt > 0.0f);
        for (int i = 0; i < REACHES && isOnTheSpot(); i++)
        {
            for (const Foot& foot : mFeet)
            {
                const Limb& limb = mLimbs[(std::size_t)foot.limb];
                const SpineState& point = mSpine[(std::size_t)limb.design.spinePoint];
                const Vector3 way = findAnkle(foot) - point.now.toWorld(limb.design.joints.front() - point.rest) - shift;
                const float far = length(way);
                const float over = foot.isUp ? 0.0f : far - limb.shape.getLength() * STRAIGHT;
                shift += over > 0.0f ? way * (over / far) : Vector3{};
            }
        }
        const float far = length(shift);
        const float most = mHeight * MOST_REACHING;
        mReaching.update(far > most ? shift * (most / far) : shift, REACHING / mBeat, dt);
        CORE_ASSERT(std::isfinite(dot(mReaching.now, mReaching.now)));
        for (SpineState& point : mSpine)
        {
            point.now.position += mReaching.now;
        }
    }

    bool Creature::findActGround(Foot& foot, Vector3& spot, engine::RayHit& hit, float dt) const
    {
        const Vector3 up = mPlace.getUp();
        const Vector3 home = getHome(foot);
        const Vector3 out = flatten(spot - home, up);
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(foot.share >= 0.0f);
        float found = 0.0f;
        for (const float share : { 1.0f, 0.75f, 0.5f, 0.25f })
        {
            const bool isGood = probe(spot + out * (share - 1.0f), up, foot, hit) && dot(hit.point - mPlace.position, up) > mHeight * -DEEP;
            found = isGood ? share : found;
            if (isGood)
            {
                break;
            }
        }
        foot.share = engine::lerp(foot.share, found, catchUp(GROUND_CATCH_UP / mBeat * 0.23f, dt));
        spot += out * (foot.share - 1.0f);
        return probe(spot, up, foot, hit);
    }

    Vector3 Creature::findActPlace(const Foot& foot, const PawPlace& paw) const
    {
        const float side = foot.rest.x < 0.0f ? -1.0f : 1.0f;
        CORE_ASSERT(std::isfinite(paw.heel));
        CORE_ASSERT(mHeight > 0.0f);
        return mPlace.toWorld(foot.rest + Vector3{ paw.offset.x * side, paw.offset.y, paw.offset.z } * mHeight);
    }

    void Creature::leaveAct(Foot& foot)
    {
        CORE_ASSERT(foot.isActing);
        foot.isActing = false;
        foot.isJoining = false;
        foot.isLate = false;
        mSteps.setWalking(foot.step, true);
        const bool isHome = !foot.isUp && length(flatten(getHome(foot) - foot.place.position, mPlace.getUp())) < mHeight * (mSteps.isMoving() ? 0.1f : COMFORTABLE);
        if (isHome)
        {
            mSteps.land(foot.step);
        }
        else if (foot.isUp)
        {
            foot.isUp = false; // So that it sets off from here
        }
        CORE_ASSERT(foot.step >= 0);
    }

    float Creature::findGroundAhead(const Foot& foot, const Motion& motion, Vector3 below) const
    {
        const Vector3 up = mPlace.getUp();
        const float seconds = std::max(motion.secondsLeft, 0.0f);
        const float rise = dot(mVelocity, up) * seconds - mGravity * seconds * seconds / 2.0f;
        engine::RayHit hit;
        CORE_ASSERT(motion.isInAir);
        CORE_ASSERT(std::isfinite(rise));
        const bool hasGround = mCare != Care::LITTLE && probe(below + flatten(mVelocity, up) * seconds + up * rise, up, foot, hit);
        return hasGround ? std::clamp(dot(hit.point - mPlace.position, up) - rise, mHeight * -0.4f, mHeight * 0.4f) : 0.0f;
    }

    Vector3 Creature::findActGoal(Foot& foot, const PawPlace& paw, const Motion& motion, bool isDown, float dt)
    {
        const Limb& limb = mLimbs[(std::size_t)foot.limb];
        const Vector3 up = mPlace.getUp();
        const Vector3 hip = findHip(limb, dt);
        CORE_ASSERT(dt > 0.0f);
        Vector3 wanted = findActPlace(foot, paw);
        if (motion.isInAir && motion.secondsLeft < SOON)
        {
            foot.ground = engine::lerp(foot.ground, findGroundAhead(foot, motion, wanted - up * (paw.offset.y * mHeight)), catchUp(GROUND_CATCH_UP, dt));
            wanted += up * foot.ground;
        }
        if (!motion.isInAir)
        {
            // Where it's about to be put down, rather than under it now
            const Vector3 later = isDown ? Vector3{} : flatten(mVelocity, up) * (0.12f / mPerformance.getPace());
            engine::RayHit hit;
            Vector3 spot = wanted + later - up * paw.offset.y * mHeight;
            const bool hasGround = mCare != Care::LITTLE && findActGround(foot, spot, hit, dt);
            wanted = spot - later + up * paw.offset.y * mHeight;
            const float height = hasGround ? dot(hit.point - mPlace.position, up) : 0.0f;
            foot.ground = engine::lerp(foot.ground, height, catchUp(GROUND_CATCH_UP / mBeat * 0.23f, dt));
            foot.to.turn = engine::normalize(engine::fromTo(up, hasGround ? hit.normal : up) * mPlace.turn);
            wanted += up * foot.ground;
        }
        if (paw.offset.y > TOUCHING || motion.isInAir)
        {
            // Never quite straight, as the joints snap when it gets there
            const Vector3 way = wanted - hip;
            const float far = std::max(length(way), 1e-4f);
            const float nearest = limb.shape.getLength() * CLOSE;
            const float out = far < nearest ? nearest / 2.0f + far * far / (nearest * 2.0f) : far;
            wanted = hip + way * (engine::easeReach(out, limb.shape.getLength() * 0.97f, EASY_REACH) / far);
        }
        CORE_ASSERT(std::isfinite(dot(wanted, wanted)));
        return wanted;
    }

    void Creature::landAct(Foot& foot)
    {
        const Vector3 up = mPlace.getUp();
        CORE_ASSERT(foot.isActing);
        CORE_ASSERT(foot.isUp);
        const Vector3 before = foot.place.position;
        engine::RayHit hit;
        const bool hasGround = mCare != Care::LITTLE && probe(before, up, foot, hit);
        foot.ground = hasGround ? dot(hit.point - mPlace.position, up) : foot.ground;
        foot.place.position += up * (dot(mPlace.position - foot.place.position, up) + foot.ground);
        foot.to = { foot.place.position, foot.to.turn };
        foot.aim = foot.to.position;
        foot.hasGround = true;
        foot.slip.now = before - foot.place.position;
        plant(foot, mPerformance.isActing(mJumping) ? 1.0f : 0.5f);
    }

    void Creature::actFoot(Foot& foot, const Motion& motion, float dt)
    {
        const Limb& limb = mLimbs[(std::size_t)foot.limb];
        const PawPlace paw = mPerformance.isActing() ? mPerformance.getActPaw(foot.step, mPerformance.getSeconds()) : PawPlace{};
        // While it slides, a paw can come down before it's quite there
        const float settled = mHeight * (isBracing() ? SETTLED_SLIDING : SETTLED);
        const bool isDown = paw.offset.y < TOUCHING && !motion.isInAir && (!foot.isUp || (!foot.isJoining && length(foot.joining.now) < settled && dot(foot.joining.now, mPlace.getUp()) < mHeight * SETTLED));
        const Vector3 up = mPlace.getUp();
        const Vector3 hip = findHip(limb, dt);
        const bool isStretched = !foot.isUp && distance(findAnkle(foot), hip) > limb.shape.getLength() * (isOnTheSpot() ? LATE_STANDING : LATE);
        CORE_ASSERT(foot.isActing);
        if (!motion.isInAir && motion.untilLeap <= 0.0f && (!mPerformance.isPawActing(foot.step) || isStretched))
        {
            leaveAct(foot);
            return;
        }
        const Vector3 wanted = findActGoal(foot, paw, motion, isDown, dt);
        const Vector3 wantedSpeed = motion.isInAir || foot.isJoining ? mVelocity : (wanted - foot.wanted) / dt;
        foot.wanted = wanted;
        if (isDown && !foot.isUp)
        {
            foot.slip.update({}, 10.0f / mBeat, dt);
            foot.heel = engine::lerp(foot.heel, paw.heel, catchUp(30.0f, dt));
            const bool isLoose = length(mSkid) > mHeight / mBeat * 0.05f;
            slideFoot(foot, isLoose ? mSkid * dt + flatten(wanted - foot.place.position, up) * catchUp(GATHERING / mBeat, dt) : mSkid * dt);
            return;
        }
        if (!foot.isUp)
        {
            foot.isUp = true;
            foot.place.position += foot.slip.now;
            foot.slip = {};
            foot.joining = { {}, mSkid };
            foot.isJoining = true;
        }
        // Into the movement from wherever it was and however fast it was going
        if (foot.isJoining)
        {
            foot.joining = { foot.place.position + foot.joining.speed * dt - wanted, foot.joining.speed - wantedSpeed };
            foot.isJoining = false;
        }
        else
        {
            foot.joining.update({}, JOINING / mBeat, dt);
        }
        foot.place.position = wanted + foot.joining.now;
        const float under = motion.isInAir ? 0.0f : dot(mPlace.position - foot.place.position, up) + foot.ground;
        foot.place.position += up * std::max(under, 0.0f); // Never through the ground on the way
        foot.place.turn = slerp(foot.place.turn, motion.isInAir ? mPlace.turn : foot.to.turn, catchUp(3.0f / mBeat, dt));
        foot.heel = engine::lerp(foot.heel, paw.heel, catchUp(30.0f, dt));
        foot.isFlying = motion.isInAir;
        if (isDown)
        {
            landAct(foot);
        }
        CORE_ASSERT(std::isfinite(dot(foot.place.position, foot.place.position)));
    }

    Vector3 Creature::findPush() const
    {
        // From its lowest to leaving the ground at the speed it needs, without a jolt
        const Moves::Move& jump = mpMoves->get(mJumping);
        const float off = jump.getEvent("off", 0.5f);
        const float leap = jump.getEvent("leap", 0.3f);
        const Vector3 low = mpMoves->getPlace(jump, leap / jump.seconds) * mHeight;
        const Vector3 high = mpMoves->getPlace(jump, off / jump.seconds) * mHeight;
        const float s = mPushing;
        const float speed = mLaunch.y * mPushSeconds;
        CORE_ASSERT(s >= 0.0f && s <= 1.0f);
        CORE_ASSERT(std::isfinite(speed));
        Vector3 place = engine::lerp(low, high, ease(s));
        place.y = engine::lerp(low.y, high.y, ease(s)) + (s * s * s - s * s) * speed;
        return place;
    }

    void Creature::poseSpine(const Frame& body)
    {
        const std::size_t middle = mSpine.size() / 2;
        const std::size_t last = mSpine.size() - 2;
        const Vector3 place = mPushing > 0.0f ? findPush() : mPerformance.getPlace() * mHeight + mWarp;
        CORE_ASSERT(mSpine.size() >= 2);
        for (std::size_t i = 0; i < mSpine.size(); i++)
        {
            const Quaternion round = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mTurning * (mSpine[i].along * 2.0f - 1.0f));
            mSpine[i].now.turn = engine::normalize(body.turn * round * mPerformance.getTurn((int)std::min(i, last)));
        }
        mSpine[middle].now.position = body.toWorld(mSpine[middle].rest) + rotate(place, mPlace.turn);
        for (std::size_t i = middle + 1; i < mSpine.size(); i++)
        {
            mSpine[i].now.position = mSpine[i - 1].now.position + rotate(mSpine[i].rest - mSpine[i - 1].rest, mSpine[i - 1].now.turn);
        }
        for (std::size_t i = middle; i > 0; i--)
        {
            mSpine[i - 1].now.position = mSpine[i].now.position - rotate(mSpine[i].rest - mSpine[i - 1].rest, mSpine[i - 1].now.turn);
        }
        CORE_ASSERT(std::isfinite(dot(place, place)));
    }

    void Creature::poseLeg(Limb& limb, Vector3 tip)
    {
        const Frame hold = getHold(limb);
        const std::span<Vector3> joints(&mJoints[(std::size_t)limb.firstJoint], limb.shape.getJointCount());
        const std::span<Quaternion> turns(&mTurns[(std::size_t)limb.firstBone], joints.size() - 1);
        Quaternion turn = hold.turn;
        CORE_ASSERT(std::isfinite(dot(tip, tip)));
        CORE_ASSERT(joints.size() >= 2);
        for (std::size_t i = 0; i < turns.size(); i++)
        {
            turn = engine::normalize(turn * mPerformance.getTurn(limb.firstBone + (int)i));
            turns[i] = turn;
        }
        limb.shape.steady(hold.position, hold.turn, tip, turns);
        limb.isStretched = !limb.shape.fit(hold.position, tip, joints, turns);
    }

    void Creature::steadyKnee(Limb& limb, float dt)
    {
        const std::size_t first = (std::size_t)limb.firstJoint;
        const std::size_t count = limb.shape.getJointCount();
        const Quaternion body = mSpine[(std::size_t)limb.design.spinePoint].now.turn;
        const Vector3 hip = mJoints[first];
        const Vector3 line = mJoints[first + count - 1] - hip;
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(count >= 2);
        const Vector3 axis = length(line) > 1e-5f ? normalize(line) : mPlace.getUp();
        // All the joints in between, as a short first bone such as a shoulder blade can lie right along the line
        Vector3 out{};
        for (std::size_t i = 1; i + 1 < count; i++)
        {
            out += flatten(mJoints[first + i] - hip, axis);
        }
        const Vector3 before = flatten(rotate(limb.knee, body), axis);
        if (length(out) < mHeight * 0.02f)
        {
            return; // As good as straight, and there's nothing to see
        }
        const Vector3 wanted = normalize(out);
        if (length(before) < 0.1f)
        {
            limb.knee = rotate(wanted, inverse(body));
            return;
        }
        const Vector3 from = normalize(before);
        const float angle = std::atan2(dot(cross(from, wanted), axis), dot(from, wanted));
        const float most = KNEE_SPEED * dt / mBeat;
        const float over = std::clamp(angle - std::clamp(angle, -most, most), -KNEE_LAG, KNEE_LAG);
        const Quaternion turn = engine::fromAxisAngle(axis, -over);
        limb.knee = rotate(rotate(wanted, turn), inverse(body));
        for (std::size_t i = 0; i + 1 < count && over != 0.0f; i++)
        {
            mJoints[first + i] = hip + rotate(mJoints[first + i] - hip, turn);
            Quaternion& bone = mTurns[(std::size_t)limb.firstBone + i];
            bone = engine::normalize(turn * bone);
        }
        CORE_ASSERT(std::isfinite(over));
    }

    void Creature::poseNeck(Limb& limb, float dt)
    {
        const LimbDesign& design = limb.design;
        const SpineState& point = mSpine[(std::size_t)design.spinePoint];
        const std::size_t count = design.joints.size() - 1;
        const std::size_t first = (std::size_t)limb.firstJoint;
        const Frame hold = getHold(limb);
        // What the ground and the turn have done to the body, which the head mostly undoes
        const Quaternion body = engine::normalize(point.now.turn * inverse(mPerformance.getTurn((int)std::min((std::size_t)design.spinePoint, mSpine.size() - 2))));
        const Quaternion level = point.base.turn * engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mTurning * 1.5f) * engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, -mSlopeForward * 0.5f);
        const Quaternion steady = slerp(engine::identity(), engine::normalize(level * inverse(body)), mDesign.style.steadyHead);
        Quaternion turn = hold.turn;
        turnHead(mJoints[first + count - 1], engine::normalize(inverse(mLook) * mTurns[(std::size_t)limb.firstBone + count - 1]), dt);
        mJoints[first] = hold.position;
        CORE_ASSERT(count >= 1);
        for (std::size_t i = 0; i < count; i++)
        {
            turn = engine::normalize(turn * mPerformance.getTurn(limb.firstBone + (int)i));
            const float share = (float)(i + 1) / (float)count;
            const Quaternion settled = slerp(engine::identity(), steady, share) * turn;
            const Quaternion looking = slerp(engine::identity(), mLook, share * share);
            mTurns[(std::size_t)limb.firstBone + i] = engine::normalize(looking * settled);
            mJoints[first + i + 1] = mJoints[first + i] + rotate(design.joints[i + 1] - design.joints[i], mTurns[(std::size_t)limb.firstBone + i]);
        }
        if (mStriker >= 0)
        {
            aimBite(limb);
        }
        dodgeHead(limb, dt);
        if (design.hasTipBone())
        {
            const std::size_t jaw = (std::size_t)limb.firstBone + count;
            mTurns[jaw] = engine::normalize(mTurns[jaw - 1] * mPerformance.getTurn((int)jaw));
        }
        CORE_ASSERT(std::isfinite(dot(findTip(limb), findTip(limb))));
    }
}
