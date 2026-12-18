#include "creatures/Steps.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <engine/Math.h>

#include "core/Assert.h"

namespace creatures
{
    namespace
    {
        constexpr float STANDING = 0.02f; // Relative speed under which it's standing still
        constexpr float SETTING_OFF = 0.03f;
        constexpr float SHORTEST_STEP = 0.2f; // As a share of how high the hips are
        constexpr float LONGEST_WAIT = 4.0f; // Seconds
        constexpr float PULL = 3.0f;
        constexpr float QUICKEST = 0.6f; // The least time in the air, as a share of the usual
        constexpr float SLOWEST = 0.6f; // How far a leg's own time may stray from the usual
        constexpr float FASTEST = 1.7f;
        constexpr float WALKING = 0.5f; // Above this share on the ground, some feet are always down
        constexpr float CHANGE_SPEED = 6.0f; // Each second, of what's left
        constexpr float MOST_PART = 0.5f; // Of its way through the air that's behind a leg as it lands from a jump
        constexpr float LIGHT_HEIGHT = 2.0f; // Legs longer than this belong to something too heavy to leap along
        constexpr float HEAVY_HEIGHT = 4.0f;
        constexpr float BACK_SHARE = 0.72f; // Of the pushing that the hind legs do, going by real dogs
        constexpr float HURT_PUSH = 0.8f; // Of its push that a leg loses when it's as hurt as can be
        constexpr float SPRINGY = 0.44f; // Shares of a step on the ground, where the body starts to fly between steps
        constexpr float STIFF = 0.54f;
        constexpr float MOST_RISE = 0.2f; // Hip heights

        float wrap(float share)
        {
            CORE_ASSERT(std::isfinite(share));
            return share - std::floor(share);
        }

        // Between -0.5 and 0.5
        float findShortWay(float from, float to)
        {
            return wrap(to - from + 0.5f) - 0.5f;
        }

        // How high a push that comes round once in every step keeps something, where gravity and the step both last 1
        float findPushed(float part, float share)
        {
            CORE_ASSERT(part >= 0.0f && part <= 1.0f);
            CORE_ASSERT(share > 0.0f && share < 1.0f);
            constexpr float PI = std::numbers::pi_v<float>;
            const float first = (share - 1.0f) / 2.0f;
            const float middle = share * share * (0.25f - 1.0f / (PI * PI)) + (1.0f - share * share) / 2.0f - share * (1.0f - share) / 2.0f - 1.0f / 6.0f + first / 2.0f;
            const float pushed = part < share ? part / 2.0f - share * std::sin(PI * part / share) / (2.0f * PI) : part - share / 2.0f;
            return pushed - part * part / 2.0f + first * part - middle;
        }

        float findTime(const Gait& gait, int pair, int side)
        {
            CORE_ASSERT(pair >= 0);
            CORE_ASSERT(side >= -1 && side <= 1);
            const int swapped = gait.isCrossed && pair % 2 == 1 ? -side : side;
            const float across = swapped == 0 ? 0.5f : swapped > 0 ? 0.0f : 1.0f;
            return wrap(gait.along * (float)pair + gait.across * across);
        }
    }

    Steps::Steps(const Style& style, std::vector<Leg> legs, float hipHeight, float gravity)
        : mStyle(style), mLegs(std::move(legs)), mHeight(hipHeight), mGravity(gravity)
    {
        CORE_ASSERT(hipHeight > 0.0f && gravity > 0.0f);
        if (!CORE_ASSERT(!mStyle.gaits.empty()))
        {
            mStyle.gaits.resize(1);
        }
        for (const Leg& leg : mLegs)
        {
            mPairs = std::max(mPairs, leg.pair + 1);
        }
        const float heavy = std::clamp((hipHeight - LIGHT_HEIGHT) / (HEAVY_HEIGHT - LIGHT_HEIGHT), 0.0f, 1.0f);
        mStyle.leastGround = std::max(mStyle.leastGround, engine::lerp(mStyle.leastGround, WALKING, heavy));
        mStyle.mostGround = std::max(mStyle.mostGround, mStyle.leastGround);
        mNow = mStyle.gaits.front();
        placeStarts();
        pickTimes(0.0f, hipHeight);
    }

    int Steps::countWalking() const
    {
        return (int)std::count_if(mLegs.begin(), mLegs.end(), [](const Leg& leg) { return leg.isWalking; });
    }

    void Steps::pickTimes(float speed, float longestStep)
    {
        CORE_ASSERT(speed >= 0.0f);
        CORE_ASSERT(longestStep > 0.0f);
        mAirSeconds = mStyle.swing * std::sqrt(mHeight / mGravity);
        float share = mStyle.getGroundShare(mRelativeSpeed);
        const int walking = countWalking();
        const int all = (int)mLegs.size();
        if (walking > 1 && walking < all && share > WALKING)
        {
            // Fewer legs have to be down for longer each, or it would fall over
            const float shared = std::max(share * (float)all / (float)walking, 3.0f / (float)walking);
            share = std::clamp(shared, WALKING, 0.88f);
        }
        const float shortest = mHeight * SHORTEST_STEP;
        mGroundSeconds = mAirSeconds * share / (1.0f - share);
        if (speed > 0.0f)
        {
            mGroundSeconds = std::max(mGroundSeconds, std::min(shortest / speed, LONGEST_WAIT));
            mGroundSeconds = std::min(mGroundSeconds, longestStep / speed);
            // Legs that can't step far have to step sooner
            mAirSeconds = std::clamp(mGroundSeconds * (1.0f - share) / share, mAirSeconds * QUICKEST, mAirSeconds);
        }
        CORE_ASSERT(mGroundSeconds > 0.0f && mAirSeconds > 0.0f);
    }

    void Steps::placeStarts()
    {
        CORE_ASSERT(mGait >= 0 && mGait < (int)mStyle.gaits.size());
        Gait gait = mStyle.gaits[(std::size_t)mGait];
        if (mPairs > 1 && mStyle.pairs == 1)
        {
            gait.along = 0.5f; // Made for two legs, which says nothing of those behind them
        }
        if (mPairs == 1)
        {
            gait.across = 0.5f;
        }
        for (Leg& leg : mLegs)
        {
            leg.start = findTime(gait, leg.pair, leg.side);
        }
        const int walking = countWalking();
        const bool isSlow = mStyle.getGroundShare(gait.from) > WALKING;
        if (walking == (int)mLegs.size() || walking < 2 || !isSlow)
        {
            return;
        }
        // Those left take turns in the same order, evenly
        for (Leg& leg : mLegs)
        {
            const float start = findTime(gait, leg.pair, leg.side);
            const auto isBefore = [&gait, &leg, start, this](const Leg& other)
            {
                const float time = findTime(gait, other.pair, other.side);
                return other.isWalking && (time < start || (time == start && &other < &leg && !mLegs.empty()));
            };
            const std::size_t before = (std::size_t)std::count_if(mLegs.begin(), mLegs.end(), isBefore);
            leg.start = (float)before / (float)walking;
        }
        CORE_ASSERT(walking <= (int)mLegs.size());
    }

    void Steps::setWalking(int leg, bool isWalking)
    {
        if (!CORE_ASSERT(leg >= 0 && leg < (int)mLegs.size()))
        {
            return;
        }
        Leg& chosen = mLegs[(std::size_t)leg];
        if (chosen.isWalking != isWalking)
        {
            chosen.isWalking = isWalking;
            chosen.isUp = isWalking; // On its way back to the ground
            chosen.part = 0.0f;
            placeStarts();
        }
        CORE_ASSERT(countWalking() <= (int)mLegs.size());
    }

    void Steps::setHurt(int leg, float hurt)
    {
        if (CORE_ASSERT(leg >= 0 && leg < (int)mLegs.size()) && CORE_ASSERT(std::isfinite(hurt)))
        {
            mLegs[(std::size_t)leg].hurt = std::clamp(hurt, 0.0f, 1.0f);
        }
    }

    float Steps::getGroundSeconds(int leg) const
    {
        const bool isLeg = CORE_ASSERT(leg >= 0 && leg < (int)mLegs.size());
        return isLeg ? (mGroundSeconds + mAirSeconds) * getGroundShare(mLegs[(std::size_t)leg]) : mGroundSeconds;
    }

    float Steps::getAirSeconds(int leg) const
    {
        return mGroundSeconds + mAirSeconds - getGroundSeconds(leg);
    }

    void Steps::lift(int leg)
    {
        if (!CORE_ASSERT(leg >= 0 && leg < (int)mLegs.size()) || mLegs[(std::size_t)leg].isUp)
        {
            return;
        }
        mLegs[(std::size_t)leg].isUp = true;
        mLegs[(std::size_t)leg].part = 0.0f;
    }

    void Steps::land(int leg)
    {
        if (CORE_ASSERT(leg >= 0 && leg < (int)mLegs.size()) && mLegs[(std::size_t)leg].isUp)
        {
            mLegs[(std::size_t)leg].isUp = false;
            mLegs[(std::size_t)leg].part = 0.0f;
        }
    }

    void Steps::landAll()
    {
        for (Leg& leg : mLegs)
        {
            leg.isUp = false;
            leg.part = 0.5f;
        }
        mIsMoving = false; // So it picks a foot to set off with
        CORE_ASSERT(mAirSeconds > 0.0f);
    }

    void Steps::landRunning()
    {
        const float usual = getGroundShare();
        const auto isBefore = [](const Leg& a, const Leg& b) { return a.pair != b.pair ? a.pair > b.pair : a.start < b.start; };
        const auto itFirst = std::min_element(mLegs.begin(), mLegs.end(), isBefore);
        CORE_ASSERT(usual > 0.0f && usual < 1.0f);
        if (itFirst == mLegs.end())
        {
            return;
        }
        mPhase = itFirst->start;
        mIsMoving = true;
        for (Leg& leg : mLegs)
        {
            const float share = getGroundShare(leg);
            const float now = findWanted(leg, mPhase);
            leg.isUp = &leg != &*itFirst;
            leg.part = leg.isUp ? std::clamp((now - share) / (1.0f - share), 0.0f, MOST_PART) : 0.0f;
        }
        CORE_ASSERT(mPhase >= 0.0f && mPhase <= 1.0f);
    }

    float Steps::findWanted(const Leg& leg, float phase) const
    {
        CORE_ASSERT(phase >= 0.0f && phase <= 1.0f);
        // A leg that's down for less of the time still comes through the middle when the others expect it to
        return wrap(phase - leg.start - (getGroundShare() - getGroundShare(leg)) * 0.5f);
    }

    void Steps::setOff()
    {
        const float share = getGroundShare();
        float best = 0.0f;
        float least = 1.0e9f;
        for (const Leg& first : mLegs)
        {
            // With this one about to lift, how far into their time in the air the others should already be
            const float phase = wrap(first.start + share - 0.001f);
            float late = 0.0f;
            for (const Leg& leg : mLegs)
            {
                late += leg.isWalking ? std::max(findWanted(leg, phase) - getGroundShare(leg), 0.0f) : 0.0f;
            }
            if (first.isWalking && late < least - 1e-4f)
            {
                least = late;
                best = phase;
            }
        }
        mPhase = best;
        for (Leg& leg : mLegs)
        {
            if (!leg.isUp)
            {
                leg.part = std::clamp(findWanted(leg, mPhase) / getGroundShare(leg), 0.0f, 1.0f);
            }
        }
        CORE_ASSERT(share > 0.0f && share < 1.0f);
        CORE_ASSERT(mPhase >= 0.0f && mPhase <= 1.0f);
    }

    void Steps::blendGait(float dt)
    {
        const Gait& wanted = mStyle.gaits[(std::size_t)mGait];
        const float share = 1.0f - std::exp(-CHANGE_SPEED * dt);
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        if (mNow.name != wanted.name)
        {
            mNow.name = wanted.name;
        }
        mNow.from = wanted.from;
        mNow.isCrossed = wanted.isCrossed;
        mNow.along += findShortWay(mNow.along, wanted.along) * share;
        mNow.across = engine::lerp(mNow.across, wanted.across, share);
        mNow.bob = engine::lerp(mNow.bob, wanted.bob, share);
        mNow.pitch = engine::lerp(mNow.pitch, wanted.pitch, share);
        mNow.flex = engine::lerp(mNow.flex, wanted.flex, share);
        mNow.lift = engine::lerp(mNow.lift, wanted.lift, share);
        CORE_ASSERT(std::isfinite(mNow.lift));
    }

    float Steps::getSpring() const
    {
        CORE_ASSERT(mGroundSeconds > 0.0f);
        const float share = std::clamp((STIFF - getGroundShare()) / (STIFF - SPRINGY), 0.0f, 1.0f);
        CORE_ASSERT(std::isfinite(share));
        return share * share * (3.0f - 2.0f * share);
    }

    float Steps::findRise() const
    {
        const float share = getGroundShare();
        const float whole = mGroundSeconds + mAirSeconds;
        float rise = 0.0f;
        float strength = 0.0f;
        CORE_ASSERT(share > 0.0f && share < 1.0f);
        for (const Leg& leg : mLegs)
        {
            const float usual = !leg.isWalking ? 0.0f : mPairs != 2 ? 1.0f : leg.pair == 0 ? BACK_SHARE : 1.0f - BACK_SHARE;
            const float push = usual * (1.0f - HURT_PUSH * leg.hurt);
            rise += push * findPushed(findWanted(leg, mPhase), getGroundShare(leg));
            strength += push;
        }
        const float most = mHeight * MOST_RISE;
        CORE_ASSERT(std::isfinite(rise));
        return strength > 0.0f ? std::clamp(rise / strength * mGravity * whole * whole, -most, most) : 0.0f;
    }

    void Steps::updateRise(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mRiseLeft *= std::exp(-CHANGE_SPEED * dt);
        mRise = findRise() + mRiseLeft;
        CORE_ASSERT(std::isfinite(mRise));
    }

    void Steps::advance(Leg& leg, float dt) const
    {
        CORE_ASSERT(std::isfinite(mPhase));
        const float share = getGroundShare(leg);
        const float whole = mGroundSeconds + mAirSeconds;
        float rate = 1.0f;
        if (mIsMoving)
        {
            const float now = leg.isUp ? share + leg.part * (1.0f - share) : leg.part * share;
            rate = std::clamp(1.0f + PULL * findShortWay(now, findWanted(leg, mPhase)), SLOWEST, FASTEST);
        }
        if (!leg.isUp && !mIsMoving)
        {
            return;
        }
        leg.part += dt * rate / (whole * (leg.isUp ? 1.0f - share : share));
        if (leg.part >= 1.0f)
        {
            const float left = (leg.part - 1.0f) * (leg.isUp ? (1.0f - share) / share : share / (1.0f - share));
            leg.isUp = !leg.isUp;
            leg.part = std::clamp(left, 0.0f, 0.5f);
        }
        CORE_ASSERT(leg.part >= 0.0f && leg.part <= 1.0f);
    }

    void Steps::update(float speed, float longestStep, float dt)
    {
        if (!CORE_ASSERT(std::isfinite(speed) && speed >= 0.0f) || !CORE_ASSERT(longestStep > 0.0f && dt >= 0.0f))
        {
            return;
        }
        mRelativeSpeed = speed / std::sqrt(mGravity * mHeight);
        const int gait = mStyle.findGait(mRelativeSpeed, mGait);
        if (gait != mGait)
        {
            const float before = findRise();
            mGait = gait;
            placeStarts();
            mRiseLeft += before - findRise();
        }
        blendGait(dt);
        pickTimes(speed, longestStep);
        const bool wasMoving = mIsMoving;
        mIsMoving = mRelativeSpeed > (wasMoving ? STANDING : SETTING_OFF);
        if (mIsMoving && !wasMoving)
        {
            setOff();
        }
        mLiveliness += ((mIsMoving ? 1.0f : 0.0f) - mLiveliness) * (1.0f - std::exp(-CHANGE_SPEED * dt));
        mPhase = mIsMoving ? wrap(mPhase + dt / (mGroundSeconds + mAirSeconds)) : mPhase;
        for (Leg& leg : mLegs)
        {
            if (leg.isWalking)
            {
                advance(leg, dt);
            }
        }
        updateRise(dt);
        CORE_ASSERT(mPhase >= 0.0f && mPhase <= 1.0f);
    }
}
