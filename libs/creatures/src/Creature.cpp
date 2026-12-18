#include "creatures/Creature.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <string>

#include "core/Assert.h"

using engine::Quaternion;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float LONGEST_PIECE = 1.0f / 30.0f; // Seconds. Longer frames are worked through in pieces no longer than this.
        constexpr float LONGEST_PIECE_FAR = 0.11f;
        constexpr float SPEED_CATCH_UP = 15.0f; // Each second, of what's left
        constexpr float PUSH_CATCH_UP = 6.0f;
        constexpr float SINKING = 0.9f;
        constexpr float WHOLE_TURN = 2.0f * std::numbers::pi_v<float>;
        constexpr float MIDDLE = 0.12f; // Feet closer to the middle than this share of the hip height are on neither side

        // How far one turn is from another, as an axis times an angle
        Vector3 findTurn(Quaternion from, Quaternion to)
        {
            Quaternion between = engine::normalize(to * inverse(from));
            if (between.w < 0.0f)
            {
                between = { -between.x, -between.y, -between.z, -between.w };
            }
            const Vector3 axis = { between.x, between.y, between.z };
            const float sine = length(axis);
            CORE_ASSERT(std::isfinite(sine));
            return sine > 1e-6f ? axis / sine * (2.0f * std::atan2(sine, between.w)) : Vector3{};
        }

        int findSide(const LimbDesign& limb, float hipHeight)
        {
            const float aside = limb.joints.back().x + limb.joints.front().x;
            CORE_ASSERT(std::isfinite(aside));
            return std::abs(aside) < hipHeight * MIDDLE ? 0 : aside > 0.0f ? 1 : -1;
        }
    }

    Creature::Creature(const Design& design, float gravity) : mDesign(design), mGravity(gravity), mHeight(design.getHipHeight())
    {
        CORE_ASSERT(gravity > 0.0f);
        if (!CORE_ASSERT(design.check().isOk()))
        {
            mDesign = {};
            mDesign.spine = { {}, { { 0.0f, 0.0f, 1.0f } } };
            mDesign.style = getStyle("dog");
        }
        mBeat = std::sqrt(mHeight / mGravity);
        mBodyLength = std::max(distance(mDesign.spine.front().place, mDesign.spine.back().place), 0.01f);
        for (const SpinePoint& point : mDesign.spine)
        {
            SpineState state;
            state.rest = point.place;
            state.along = std::clamp(distance(point.place, mDesign.spine.front().place) / mBodyLength, 0.0f, 1.0f);
            mSpine.push_back(state);
        }
        mSpineTurns.resize(mSpine.size() - 1, engine::identity());
        addLimbs();
        addFeet();
        addBones();
        mFeelers.resize(mJoints.size() + mSpine.size());
        const Detail* pNose = findSnout(mDesign);
        if (pNose != nullptr)
        {
            mSnout = pNose->place;
            mSnoutRadius = std::min({ pNose->size.x, pNose->size.y, pNose->size.z }) / 2.0f;
        }
        if (mDesign.style.isLong)
        {
            mTrail.resize(Trail::POINTS);
            mSpacing = std::max(std::abs(mDesign.spine.front().place.z), mBodyLength) * Trail::SPARE / (float)Trail::POINTS;
        }
        placeAtRest();
    }

    void Creature::addLimbs()
    {
        int joints = 0;
        for (LimbDesign& design : mDesign.getAllLimbs())
        {
            Limb limb;
            limb.design = std::move(design);
            const bool hasHead = limb.design.kind == LimbKind::NECK && limb.design.joints.size() > 2;
            const std::span<const Vector3> bending(limb.design.joints.data(), limb.design.joints.size() - (hasHead ? 1 : 0));
            limb.shape = LimbShape(bending, limb.design.hip, limb.design.mostBend);
            limb.firstJoint = joints;
            joints += (int)limb.design.joints.size();
            mLimbs.push_back(std::move(limb));
        }
        mJoints.resize((std::size_t)joints);
        mSpeeds.resize((std::size_t)joints);
        CORE_ASSERT(mLimbs.size() <= Design::MOST_LIMBS);
        CORE_ASSERT(mJoints.size() >= mLimbs.size() * 2);
    }

    void Creature::addBones()
    {
        for (std::size_t i = 0; i + 1 < mSpine.size(); i++)
        {
            const int bone = mSkeleton.addBone("spine" + std::to_string(i + 1), (int)i - 1, { mSpine[i].rest });
            CORE_ASSERT(bone == (int)i);
        }
        const int lastSpine = (int)mSpine.size() - 2;
        for (Limb& limb : mLimbs)
        {
            const LimbDesign& design = limb.design;
            const std::string side = !design.isMirrored ? "" : design.joints.back().x > 0.0f ? ".L" : ".R";
            const std::size_t bones = design.countBones();
            int parent = std::min(design.spinePoint, lastSpine);
            limb.firstBone = mSkeleton.getBoneCount();
            for (std::size_t i = 0; i < bones; i++)
            {
                parent = mSkeleton.addBone(design.name + std::to_string(i + 1) + side, parent, { design.joints[i] });
            }
            CORE_ASSERT(parent >= limb.firstBone);
        }
        const std::size_t count = (std::size_t)mSkeleton.getBoneCount();
        mTurns.resize(count, engine::identity());
        mPlaces.resize(count);
        CORE_ASSERT(count >= mLimbs.size());
    }

    std::vector<Steps::Leg> Creature::pairLegs() const
    {
        struct Found
        {
            std::size_t foot = 0;
            float along = 0.0f;
        };
        std::vector<Found> left;
        std::vector<Found> right;
        std::vector<Steps::Leg> legs(mFeet.size());
        for (std::size_t i = 0; i < mFeet.size(); i++)
        {
            const LimbDesign& design = mLimbs[(std::size_t)mFeet[i].limb].design;
            legs[i].side = findSide(design, mHeight);
            (legs[i].side >= 0 ? left : right).push_back({ i, design.joints.front().z + design.joints.back().z * 0.01f });
        }
        const auto isBehind = [](const Found& a, const Found& b) { return a.along < b.along; };
        std::stable_sort(left.begin(), left.end(), isBehind);
        std::stable_sort(right.begin(), right.end(), isBehind);
        const std::vector<Found>& more = left.size() >= right.size() ? left : right;
        const std::vector<Found>& fewer = left.size() >= right.size() ? right : left;
        for (std::size_t i = 0; i < more.size(); i++)
        {
            legs[more[i].foot].pair = (int)i;
        }
        // Each of the others goes with the nearest one across from it that's still free
        std::size_t next = 0;
        for (std::size_t i = 0; i < fewer.size(); i++)
        {
            const std::size_t last = more.size() - (fewer.size() - i);
            std::size_t best = next;
            for (std::size_t j = next; j <= last; j++)
            {
                best = std::abs(more[j].along - fewer[i].along) < std::abs(more[best].along - fewer[i].along) ? j : best;
            }
            legs[fewer[i].foot].pair = (int)best;
            next = best + 1;
        }
        CORE_ASSERT(legs.size() == mFeet.size());
        CORE_ASSERT(next <= more.size());
        return legs;
    }

    void Creature::addFeet()
    {
        for (std::size_t i = 0; i < mLimbs.size(); i++)
        {
            if (mLimbs[i].design.kind != LimbKind::LEG)
            {
                continue;
            }
            const Vector3 tip = mLimbs[i].design.joints.back();
            Foot foot;
            foot.limb = (int)i;
            foot.step = (int)mFeet.size();
            foot.ankle = tip.y;
            foot.rest = { tip.x, 0.0f, tip.z };
            foot.sinceLook = (float)(i % 5) * 0.01f; // So they don't all look at once
            mLimbs[i].foot = (int)mFeet.size();
            mFeet.push_back(foot);
            mMiddle += mLimbs[i].design.joints.front();
            mHalfWidth = std::max(mHalfWidth, std::abs(tip.x));
        }
        mMiddle = mFeet.empty() ? mSpine[mSpine.size() / 2].rest : mMiddle / (float)mFeet.size();
        mFootfalls.reserve(mFeet.size() + 1);
        mSteps = Steps(mDesign.style, pairLegs(), mHeight, mGravity);
        measureStep();
        CORE_ASSERT(mFeet.size() <= mLimbs.size());
        CORE_ASSERT(mHalfWidth >= 0.0f);
    }

    void Creature::measureStep()
    {
        mLongestStep = mFeet.empty() ? mHeight : 1.0e9f;
        const Style& style = mDesign.style;
        // A long body's waves carry its hips from side to side
        const float waving = style.isLong && style.waves != 0.0f ? engine::toRadians(style.wave) * mBodyLength / std::abs(WHOLE_TURN * style.waves) : 0.0f;
        for (const Foot& foot : mFeet)
        {
            const LimbDesign& design = mLimbs[(std::size_t)foot.limb].design;
            const Vector3 way = design.joints.back() - design.joints.front();
            const float reach = mLimbs[(std::size_t)foot.limb].shape.getEasyReach();
            // Hips sink a little at the ends of a long step
            const float height = way.y * SINKING;
            const bool isSideways = style.isSideways;
            const float across = isSideways ? way.z : std::abs(way.x) + waving;
            const float along = std::abs(isSideways ? way.x : way.z);
            const float room = std::sqrt(std::max(reach * reach - height * height - across * across, 0.0f)) - along;
            // Legs that point the way it's going can't come in under the body either
            const float inward = isSideways ? along * 0.55f : room;
            // Tipping onto its toes takes it a bit further
            mLongestStep = std::min(mLongestStep, 1.8f * std::min(room, inward) + design.foot.x * 0.6f);
            if (isSideways)
            {
                continue;
            }
            for (const Foot& other : mFeet)
            {
                const float apart = std::abs(other.rest.z - foot.rest.z);
                const bool isNext = &other != &foot && other.rest.x * foot.rest.x > 0.0f && apart > mHeight * 0.05f;
                mLongestStep = isNext ? std::min(mLongestStep, apart * 2.2f) : mLongestStep;
            }
        }
        mLongestStep = std::max(mLongestStep, mHeight * 0.25f);
        CORE_ASSERT(mLongestStep > 0.0f);
        CORE_ASSERT(mLongestStep < 1.0e8f);
    }

    void Creature::calm()
    {
        CORE_ASSERT(!mSpine.empty());
        mPerformance.stop();
        mStriker = -1;
        mPushing = 0.0f;
        for (Foot& foot : mFeet)
        {
            mSteps.setWalking(foot.step, !foot.isActing && mLimbs[(std::size_t)foot.limb].job != Job::NONE ? false : true);
            foot.isActing = false;
            foot.ground = 0.0f;
        }
        mVelocity = {};
        mSpin = {};
        mPush = {};
        mShift = {};
        mStance = {};
        mReaching = {};
        mFitting = 0.0f;
        mLean = engine::identity();
        mLook = engine::identity();
        mLooking = {};
        mIsFlying = false;
        mFall = 0.0f;
        mBounce = 0.0f;
        mBounceSpeed = 0.0f;
        mDrop = {};
        mHeldDrop = 0.0f;
        mRise = 0.0f;
        mPitch = 0.0f;
        mBelly = {};
        mDuck = 0.0f;
        mSlopeForward = 0.0f;
        mSlopeAside = 0.0f;
    }

    void Creature::placeAtRest()
    {
        calm();
        if (mDesign.style.isLong)
        {
            startTrail();
        }
        for (std::size_t i = 0; i < mSpine.size(); i++)
        {
            SpineState& point = mSpine[i];
            point.base = mDesign.style.isLong ? findOnTrail(-point.rest.z) : mPlace;
            point.now = { toBase((int)i, point.rest), point.base.turn };
            point.rise = 0.0f;
        }
        for (const Limb& limb : mLimbs)
        {
            for (std::size_t i = 0; i < limb.design.joints.size(); i++)
            {
                mJoints[(std::size_t)limb.firstJoint + i] = toBase(limb.design.spinePoint, limb.design.joints[i]);
                mSpeeds[(std::size_t)limb.firstJoint + i] = {};
            }
        }
        mSteps.landAll();
        for (Foot& foot : mFeet)
        {
            foot.place = { getHome(foot), mSpine[(std::size_t)mLimbs[(std::size_t)foot.limb].design.spinePoint].base.turn };
            foot.slip = {};
            foot.heel = 0.0f;
            foot.isUp = false;
            foot.isFlying = false;
            foot.aim = foot.place.position;
            foot.to = foot.place;
            if (mpGround != nullptr)
            {
                aim(foot, 0.0f, 0.0f);
                foot.place = foot.to;
            }
        }
        CORE_ASSERT(!mSpine.empty());
        CORE_ASSERT(mJoints.size() == mSpeeds.size());
    }

    void Creature::measure(const Motion& motion, float dt)
    {
        const Vector3 moved = motion.place.position - mAsked.position;
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(std::isfinite(dot(moved, moved)));
        const Vector3 velocity = moved / dt;
        const Vector3 spin = findTurn(mAsked.turn, motion.place.turn) / dt;
        const Vector3 before = mVelocity;
        const float share = catchUp(SPEED_CATCH_UP, dt);
        if (mIsFlying && !motion.isInAir)
        {
            mFall = std::max(-dot(mVelocity, mPlace.getUp()), 0.0f);
            mVelocity = flatten(mVelocity, motion.place.getUp());
        }
        mVelocity = engine::lerp(mVelocity, velocity, motion.isInAir ? 1.0f : share);
        mSkid = motion.isInAir ? Vector3{} : motion.skid;
        mStriding = motion.isInAir ? mVelocity : engine::lerp(mStriding, velocity - mSkid, share);
        mSpin = engine::lerp(mSpin, spin, share);
        // Seen from the body, so that it goes round with it. Turning is dealt with on its own.
        const Vector3 sped = (mVelocity - before) / dt - cross(mSpin, mVelocity);
        const Vector3 push = motion.isInAir || mIsFlying ? Vector3{} : rotate(sped, inverse(motion.place.turn));
        mPush = engine::lerp(mPush, push, catchUp(PUSH_CATCH_UP, dt));
        mAsked = motion.place;
        settle(motion, dt);
        mPlace = { mAsked.toWorld({ mStance.now.x, 0.0f, mStance.now.z }), engine::normalize(mAsked.turn * engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mStance.now.y)) };
        if (mDesign.style.isLong)
        {
            follow(dot(moved, mPlace.getForward()));
        }
        for (SpineState& point : mSpine)
        {
            point.base = mDesign.style.isLong ? findOnTrail(-point.rest.z) : mPlace;
        }
    }

    void Creature::update(const Motion& motion, const FindGround& findGround, float dt)
    {
        mFootfalls.clear();
        for (Limb& limb : mLimbs)
        {
            limb.hasStruckInFrame = false;
        }
        if (!CORE_ASSERT(std::isfinite(dt) && dt >= 0.0f) || !CORE_ASSERT(findGround != nullptr) || dt <= 0.0f)
        {
            return;
        }
        mpGround = &findGround;
        if (!mIsPlaced || distance(motion.place.position, mAsked.position) > mHeight * FARTHEST_FRAME + length(mVelocity) * dt * 2.0f)
        {
            mAsked = motion.place;
            mPlace = motion.place;
            placeAtRest();
            mIsPlaced = true;
        }
        const Frame from = mAsked;
        const int pieces = countPieces(dt, mCare == Care::FULL ? LONGEST_PIECE : LONGEST_PIECE_FAR);
        const float step = dt / (float)pieces;
        for (int i = 1; i <= pieces; i++)
        {
            // As it was on the way there
            const float left = dt - step * (float)i;
            const float share = (float)i / (float)pieces;
            Motion now = motion;
            now.place = { engine::lerp(from.position, motion.place.position, share), slerp(from.turn, motion.place.turn, share) };
            now.secondsLeft = motion.secondsLeft + left;
            now.untilLeap = motion.untilLeap > 0.0f ? motion.untilLeap + left : motion.untilLeap;
            advance(now, step);
        }
        writePlaces();
        mpGround = nullptr;
        CORE_ASSERT(mPlaces.size() == mTurns.size());
    }

    void Creature::advance(const Motion& motion, float dt)
    {
        CORE_ASSERT(mpGround != nullptr);
        CORE_ASSERT(dt > 0.0f);
        mSeconds += dt;
        measure(motion, dt);
        updateFeet(motion, dt);
        updateBody(motion, dt);
        updateLimbs(dt);
        for (Limb& limb : mLimbs)
        {
            limb.hasStruckInFrame = limb.hasStruckInFrame || limb.hasStruck;
        }
        mIsFlying = motion.isInAir;
        mLastPiece = dt;
    }

    Vector3 Creature::toBase(int spinePoint, Vector3 rest) const
    {
        const SpineState& point = mSpine[(std::size_t)spinePoint];
        CORE_ASSERT(std::isfinite(rest.z));
        return point.base.toWorld(mDesign.style.isLong ? rest - Vector3{ 0.0f, 0.0f, point.rest.z } : rest);
    }

    Vector3 Creature::getSpeedAt(int spinePoint, Vector3 place) const
    {
        CORE_ASSERT(spinePoint >= 0 && spinePoint < (int)mSpine.size());
        if (mDesign.style.isLong)
        {
            return mSpine[(std::size_t)spinePoint].base.getForward() * dot(mVelocity, mPlace.getForward());
        }
        return mVelocity + cross(mSpin, place - mPlace.position);
    }

    int Creature::findLimb(std::string_view name, int side) const
    {
        CORE_ASSERT(side == 1 || side == -1);
        for (std::size_t i = 0; i < mLimbs.size(); i++)
        {
            const LimbDesign& design = mLimbs[i].design;
            const bool isThisSide = !design.isMirrored || (design.joints.back().x > 0.0f) == (side > 0);
            if (design.name == name && isThisSide)
            {
                return (int)i;
            }
        }
        return -1;
    }

    int Creature::getFirstBone(int limb) const
    {
        return CORE_ASSERT(isLimb(limb)) ? mLimbs[(std::size_t)limb].firstBone : 0;
    }

    void Creature::setPlace(const Frame& place)
    {
        CORE_ASSERT(std::isfinite(dot(place.position, place.position)));
        mPlace = place;
        mIsPlaced = false;
    }

    engine::Matrix Creature::getTransform() const
    {
        return engine::makeRotation(mPlace.turn) * engine::makeTranslation(mPlace.position);
    }

    void Creature::writePlaces()
    {
        const Quaternion back = inverse(mPlace.turn);
        for (std::size_t i = 0; i < mSpineTurns.size(); i++)
        {
            mPlaces[i] = { mPlace.toLocal(mSpine[i].now.position), engine::normalize(back * mSpineTurns[i]) };
        }
        for (std::size_t i = 0; i < mLimbs.size(); i++)
        {
            const Limb& limb = mLimbs[i];
            const std::size_t first = (std::size_t)limb.firstBone;
            const std::size_t end = i + 1 < mLimbs.size() ? (std::size_t)mLimbs[i + 1].firstBone : mPlaces.size();
            for (std::size_t bone = first; bone < end; bone++)
            {
                const Vector3 joint = mJoints[(std::size_t)limb.firstJoint + bone - first];
                mPlaces[bone] = { mPlace.toLocal(joint), engine::normalize(back * mTurns[bone]) };
            }
        }
        CORE_ASSERT(mPlaces.size() == mTurns.size());
        CORE_ASSERT(mSpineTurns.size() + 1 == mSpine.size());
    }
}
