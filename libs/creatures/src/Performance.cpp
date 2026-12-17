#include "creatures/Performance.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "core/Assert.h"
#include "creatures/Frame.h"

using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float FADE_IN = 0.16f; // Seconds, for the size the moves were made for
        constexpr float FADE_OUT = 0.3f;
        constexpr float STEPPING = 9.0f; // Each second, of what's left
        constexpr float CHANGING = 11.0f;
        constexpr float LEAST_STRIDE = 0.35f;
        constexpr float MOST_STRIDE = 1.2f;
        constexpr float SAME_PLACE = 0.02f; // The share of a step a leg can be off by without it showing
        constexpr float MOST_HURRY = 3.0f; // Times as fast as usual that a leg goes through its step

        Vector3 flip(Vector3 bend)
        {
            return { bend.x, -bend.y, -bend.z };
        }

        std::string findOther(const std::string& name)
        {
            const bool isLeft = name.ends_with(".L");
            CORE_ASSERT(!name.empty());
            return isLeft || name.ends_with(".R") ? name.substr(0, name.size() - 1) + (isLeft ? "R" : "L") : name;
        }
    }

    Performance::Performance(const Moves& moves, const engine::Skeleton& skeleton, std::span<const Leg> legs, float hipHeight, float beat, float gravity)
        : mpMoves(&moves), mIdle(moves.find("idle")), mPace(std::sqrt(moves.getHeight() / gravity) / beat), mBeat(beat), mHeight(hipHeight)
    {
        CORE_ASSERT(hipHeight > 0.0f);
        CORE_ASSERT(beat > 0.0f);
        CORE_ASSERT(gravity > 0.0f);
        const std::size_t count = (std::size_t)skeleton.getBoneCount();
        mSources.resize(count);
        mBends.resize(count);
        mLeft.resize(count);
        mLeftSpeeds.resize(count);
        mBases.resize(count);
        mBaseSpeeds.resize(count);
        mStepping.resize(legs.size());
        mParts.resize(legs.size());
        mIsBroken.resize(legs.size());
        for (std::size_t i = 0; i < count; i++)
        {
            const std::string& name = skeleton.getBoneName((int)i);
            mSources[i] = { moves.findBone(name), moves.findBone(findOther(name)), -1 };
        }
        for (std::size_t i = 0; i < legs.size(); i++)
        {
            mPaws.push_back({ moves.findPaw(legs[i].paw), moves.findPaw(legs[i].otherPaw), (int)i });
            const int last = legs[i].firstBone + legs[i].bones;
            for (int bone = legs[i].firstBone; bone < last; bone++)
            {
                mSources[(std::size_t)bone].leg = (int)i;
            }
        }
    }

    void Performance::pickGait(const Steps& steps)
    {
        const std::string& name = steps.getGait().name;
        if (mGait < 0 || mpMoves->get(mGait).name != name)
        {
            const int found = mpMoves->find(name);
            mGait = found >= 0 ? found : mGait >= 0 ? mGait : std::max(mpMoves->find("walk"), 0);
        }
        const Moves::Move& gait = mpMoves->get(mGait);
        const float travel = gait.speed * gait.seconds / (mBeat * mPace);
        const float now = steps.getRelativeSpeed() * (steps.getGroundSeconds() + steps.getAirSeconds()) / mBeat;
        mStride = travel > 0.0f ? std::clamp(now / travel, LEAST_STRIDE, MOST_STRIDE) : 1.0f;
        CORE_ASSERT(std::isfinite(mStride));
        CORE_ASSERT(mGait >= 0);
    }

    bool Performance::act(int move, bool isMirrored)
    {
        if (!CORE_ASSERT(mpMoves != nullptr) || !CORE_ASSERT(move >= 0 && move < mpMoves->getCount()))
        {
            return false;
        }
        if (mAct >= 0)
        {
            // What's left of the last one fades away under the new one
            for (std::size_t i = 0; i < mBends.size(); i++)
            {
                mLeft[i] += mBends[i] - mBases[i];
            }
            mLeftPlace += mPlace - mBasePlace;
        }
        mAct = move;
        mIsMirrored = isMirrored;
        mIsLettingGo = false;
        mIsFading = false;
        mSeconds = 0.0f;
        mBefore = -1.0f;
        mWeight = 0.0f;
        return true;
    }

    void Performance::setSeconds(float seconds)
    {
        CORE_ASSERT(std::isfinite(seconds));
        CORE_ASSERT(mAct >= 0);
        mBefore = mSeconds;
        mSeconds = seconds;
        mIsTimed = true;
    }

    void Performance::advance(float dt)
    {
        if (mAct < 0)
        {
            return;
        }
        const Moves::Move& act = mpMoves->get(mAct);
        if (!mIsTimed)
        {
            mBefore = mSeconds;
            mSeconds += dt * mPace;
            const float held = act.getEvent("held", -1.0f);
            const float end = act.getEvent("let go", -1.0f);
            if (held >= 0.0f && end > held && !mIsLettingGo && mSeconds >= end)
            {
                mSeconds = held + std::fmod(mSeconds - held, end - held);
            }
        }
        mIsTimed = false;
        // What's at the end of an act is how it stands, so it goes out over the last of it
        const float left = (act.seconds - mSeconds) / mPace;
        mIsFading = mIsFading || left < FADE_OUT * 0.6f / mPace;
        const float change = dt * mPace / (mIsFading ? -FADE_OUT : FADE_IN);
        mWeight = std::clamp(mWeight + change, 0.0f, 1.0f);
        if (mIsFading && mWeight <= 0.0f)
        {
            mAct = -1;
        }
        CORE_ASSERT(std::isfinite(mSeconds));
        CORE_ASSERT(mWeight >= 0.0f && mWeight <= 1.0f);
    }

    float Performance::findStepPart(int leg, bool isUp, float part) const
    {
        const int paw = findPaw(leg);
        CORE_ASSERT(part >= 0.0f && part <= 1.0f);
        if (!CORE_ASSERT(mGait >= 0) || paw < 0)
        {
            return 0.0f;
        }
        const Moves::Down& down = mpMoves->get(mGait).down[(std::size_t)paw];
        return down.start + (isUp ? down.share + part * (1.0f - down.share) : part * down.share);
    }

    void Performance::findBreaks(const Steps& steps, float dt)
    {
        const float usual = dt / (steps.getGroundSeconds() + steps.getAirSeconds());
        CORE_ASSERT(std::isfinite(usual));
        CORE_ASSERT(mParts.size() == mPaws.size());
        for (std::size_t i = 0; i < mParts.size(); i++)
        {
            const Steps::Leg& leg = steps.getLegs()[i];
            const float now = findStepPart((int)i, leg.isUp, leg.part);
            const float gone = now - mParts[i] - std::round(now - mParts[i]);
            mIsBroken[i] = gone < -SAME_PLACE || gone > usual * MOST_HURRY + SAME_PLACE;
            mParts[i] = now;
        }
    }

    Vector3 Performance::findBase(std::size_t bone, const Steps& steps) const
    {
        const Source& source = mSources[bone];
        const Moves::Move& gait = mpMoves->get(mGait);
        CORE_ASSERT(source.bone >= 0);
        const Vector3 still = mIdle >= 0 ? mpMoves->getBend(mpMoves->get(mIdle), source.bone, mIdleSeconds / mpMoves->get(mIdle).seconds) : Vector3{};
        if (source.leg >= 0)
        {
            const Steps::Leg& leg = steps.getLegs()[(std::size_t)source.leg];
            const float stepping = mStepping[(std::size_t)source.leg];
            return engine::lerp(still, mpMoves->getBend(gait, source.bone, findStepPart(source.leg, leg.isUp, leg.part)), stepping);
        }
        // Small steps move the body less
        const Vector3 usual = gait.usual[(std::size_t)source.bone];
        const Vector3 moving = usual + (mpMoves->getBend(gait, source.bone, steps.getPhase()) - usual) * mStride;
        CORE_ASSERT(std::isfinite(mLively));
        return engine::lerp(still, moving, ease(mLively));
    }

    Vector3 Performance::findAct(std::size_t bone, float seconds) const
    {
        const Moves::Move& act = mpMoves->get(mAct);
        const Source& source = mSources[bone];
        CORE_ASSERT(mAct >= 0);
        CORE_ASSERT(act.seconds > 0.0f);
        const int from = mIsMirrored ? source.other : source.bone;
        const Vector3 bend = from >= 0 ? mpMoves->getBend(act, from, seconds / act.seconds) : Vector3{};
        return mIsMirrored ? flip(bend) : bend;
    }

    Vector3 Performance::mixAct(std::size_t bone, float share) const
    {
        const Source& source = mSources[bone];
        const bool isOnTop = mpMoves->get(mAct).isOnTop;
        CORE_ASSERT(mAct >= 0);
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        if (isOnTop && source.leg >= 0)
        {
            return mBases[bone]; // They carry on with what they were doing
        }
        return isOnTop ? mBases[bone] + (findAct(bone, mSeconds) - findAct(bone, 0.0f)) * share : engine::lerp(mBases[bone], findAct(bone, mSeconds), share);
    }

    void Performance::update(const Steps& steps, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        const int before = mGait;
        pickGait(steps);
        advance(dt);
        mIdleSeconds += dt * mPace;
        mLively = steps.getLiveliness();
        findBreaks(steps, dt);
        for (std::size_t i = 0; i < mStepping.size(); i++)
        {
            const Steps::Leg& leg = steps.getLegs()[i];
            const bool isStepping = leg.isUp || steps.isMoving();
            mStepping[i] = engine::lerp(mStepping[i], isStepping ? 1.0f : 0.0f, catchUp(STEPPING * mPace, dt));
        }
        const float share = mAct >= 0 ? ease(mWeight) : 0.0f;
        const float rate = CHANGING * mPace;
        const float fade = std::exp(-rate * dt);
        for (std::size_t i = 0; i < mBends.size(); i++)
        {
            if (mSources[i].bone < 0)
            {
                continue;
            }
            const Vector3 base = findBase(i, steps);
            const int leg = mSources[i].leg;
            const bool isBroken = leg >= 0 && mIsBroken[(std::size_t)leg];
            if ((before != mGait || isBroken) && before >= 0)
            {
                // Carries on from how it was, and lets that go
                mLeft[i] = mBases[i] - base;
                mLeftSpeeds[i] = isBroken ? mBaseSpeeds[i] : mLeftSpeeds[i];
            }
            const Vector3 pull = mLeftSpeeds[i] + mLeft[i] * rate;
            mLeft[i] = (mLeft[i] + pull * dt) * fade;
            mLeftSpeeds[i] = (mLeftSpeeds[i] - pull * (rate * dt)) * fade;
            const Vector3 was = mBases[i];
            mBases[i] = base + mLeft[i];
            mBaseSpeeds[i] = (mBases[i] - was) / dt;
            mBends[i] = share > 0.0f ? mixAct(i, share) : mBases[i];
        }
        const Moves::Move& gait = mpMoves->get(mGait);
        const Vector3 still = mIdle >= 0 ? mpMoves->getPlace(mpMoves->get(mIdle), mIdleSeconds / mpMoves->get(mIdle).seconds) : Vector3{};
        Vector3 moving = gait.usualPlace + (mpMoves->getPlace(gait, steps.getPhase()) - gait.usualPlace) * mStride;
        moving.y = engine::lerp(moving.y, gait.usualPlace.y + steps.getRise() / mHeight, steps.getSpring());
        const Vector3 place = engine::lerp(still, moving, ease(mLively));
        mLeftPlace = before != mGait && before >= 0 ? mBasePlace - place : mLeftPlace * (1.0f - catchUp(rate * 0.6f, dt));
        mBasePlace = place + mLeftPlace;
        Vector3 acted = mAct >= 0 ? mpMoves->getPlace(mpMoves->get(mAct), mSeconds / mpMoves->get(mAct).seconds) : Vector3{};
        acted.x = mIsMirrored ? -acted.x : acted.x;
        mPlace = mAct >= 0 && mpMoves->get(mAct).isOnTop ? mBasePlace + acted * share : engine::lerp(mBasePlace, acted, share);
        CORE_ASSERT(std::isfinite(dot(mPlace, mPlace)));
    }

    engine::Quaternion Performance::getTurn(int bone) const
    {
        CORE_ASSERT(bone >= 0 && bone < (int)mBends.size());
        const Vector3 bend = mBends[(std::size_t)bone];
        const float angle = length(bend);
        CORE_ASSERT(std::isfinite(angle));
        return angle > 1e-6f ? engine::fromAxisAngle(bend / angle, angle) : engine::identity();
    }

    bool Performance::isPawActing(int leg) const
    {
        CORE_ASSERT(leg >= 0 && leg < (int)mPaws.size());
        const int paw = mIsMirrored ? mPaws[(std::size_t)leg].other : mPaws[(std::size_t)leg].bone;
        return mAct >= 0 && !mIsFading && paw >= 0 && mpMoves->get(mAct).isPawBusy[(std::size_t)paw];
    }

    PawPlace Performance::getActPaw(int leg, float seconds) const
    {
        CORE_ASSERT(mAct >= 0);
        const int paw = mIsMirrored ? mPaws[(std::size_t)leg].other : mPaws[(std::size_t)leg].bone;
        const Moves::Move& act = mpMoves->get(std::max(mAct, 0));
        CORE_ASSERT(act.seconds > 0.0f);
        return paw >= 0 ? mpMoves->getPaw(act, paw, seconds / act.seconds) : PawPlace{};
    }

    float Performance::getAlong(int leg, float part) const
    {
        const int paw = findPaw(leg);
        if (paw < 0)
        {
            return ease(part);
        }
        const Moves::Move& gait = mpMoves->get(mGait);
        const Moves::Down& down = gait.down[(std::size_t)paw];
        const float front = mpMoves->getPaw(gait, paw, down.start).offset.z;
        const float back = mpMoves->getPaw(gait, paw, down.start + down.share).offset.z;
        // Over the ground, which is going by underneath
        const float passing = (front - back) / down.share * (1.0f - down.share);
        const float whole = front - back + passing;
        CORE_ASSERT(std::isfinite(whole));
        CORE_ASSERT(part >= 0.0f && part <= 1.0f);
        const float now = mpMoves->getPaw(gait, paw, findStepPart(leg, true, part)).offset.z;
        return whole > 0.01f ? (now - back + passing * part) / whole : ease(part);
    }

    float Performance::getLift(int leg, float part) const
    {
        const int paw = findPaw(leg);
        CORE_ASSERT(mGait >= 0);
        CORE_ASSERT(part >= 0.0f && part <= 1.0f);
        return paw >= 0 ? mpMoves->getPaw(mpMoves->get(mGait), paw, findStepPart(leg, true, part)).offset.y : 0.0f;
    }

    float Performance::getMiddle(int leg) const
    {
        const int paw = findPaw(leg);
        CORE_ASSERT(leg >= 0);
        CORE_ASSERT(std::isfinite(mStride));
        if (paw < 0)
        {
            return 0.0f;
        }
        const Moves::Move& gait = mpMoves->get(mGait);
        const Moves::Down& down = gait.down[(std::size_t)paw];
        return (mpMoves->getPaw(gait, paw, down.start).offset.z + mpMoves->getPaw(gait, paw, down.start + down.share).offset.z) / 2.0f * mStride;
    }

    float Performance::getHighest(int leg) const
    {
        float highest = 0.0f;
        CORE_ASSERT(leg >= 0);
        for (int i = 1; i < 12; i++)
        {
            highest = std::max(highest, getLift(leg, (float)i / 12.0f));
        }
        CORE_ASSERT(std::isfinite(highest));
        return highest;
    }

    float Performance::getHeel(int leg, bool isUp, float part) const
    {
        const int paw = findPaw(leg);
        CORE_ASSERT(leg >= 0);
        CORE_ASSERT(mGait >= 0);
        return paw >= 0 ? mpMoves->getPaw(mpMoves->get(mGait), paw, findStepPart(leg, isUp, part)).heel : 0.0f;
    }
}
