#include "engine/WaterLight.h"

#include "shaders/water_light.comp.h"
#include "shaders/water_pattern.comp.h"
#include "shaders/water_pattern_clear.comp.h"
#include "shaders/water_pattern_send.comp.h"
#include "shaders/water_ripples.comp.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "engine/FrameCosts.h"
#include "engine/Graphics.h"
#include "engine/Lighting.h"
#include "engine/WaterSurface.h"

namespace engine
{
    namespace
    {
        constexpr float TURN = 6.2831853f;
        constexpr float LONGEST = 1.4f; // Metres from one small wave to the next
        constexpr float SHORTEST = 0.09f;
        constexpr float STEEP = 0.045f; // Of all of them together
        constexpr float GRAVITY = 9.81f;
        constexpr float TENSION = 0.000074f; // Which makes the smallest ones faster again

        // From 0 to 1, spread evenly over all of them, and another way for each kind
        float pick(std::size_t wave, float kind)
        {
            const float at = ((float)wave + 1.0f) * kind;
            CORE_ASSERT(kind > 0.0f);
            return at - std::floor(at);
        }
    }

    bool WaterLight::load()
    {
        CORE_ASSERT(SIDE > 0);
        if (mHasFailed || mRipple.isLoaded())
        {
            return !mHasFailed;
        }
        mRipple = ComputeShader(shaders::WATER_RIPPLES_COMP);
        mClear = ComputeShader(shaders::WATER_PATTERN_CLEAR_COMP);
        mSend = ComputeShader(shaders::WATER_PATTERN_SEND_COMP);
        mGather = ComputeShader(shaders::WATER_PATTERN_COMP);
        mFind = ComputeShader(shaders::WATER_LIGHT_COMP);
        mArrived = ComputeBuffer((std::size_t)SIDE * SIDE * 4, sizeof(unsigned int));
        mRipples = ComputePicture(SIDE, SIDE, true);
        mPattern = ComputePicture(SIDE, SIDE, true);
        mRipples.setRepeating(true);
        mPattern.setRepeating(true);
        Image still(1, 1, { 255, 0, 255, 255 }); // As much light as there is, as high as the level, and all of it counts
        mStill = Texture(still);
        mHasFailed = !mRipple.isLoaded() || !mClear.isLoaded() || !mSend.isLoaded() || !mGather.isLoaded() || !mFind.isLoaded() || !mArrived.isLoaded() || !mRipples.isLoaded() ||
                     !mPattern.isLoaded();
        CORE_ASSERT(!mHasFailed);
        return !mHasFailed;
    }

    Vector2 WaterLight::findTurns(std::size_t wave, Vector2 way)
    {
        CORE_ASSERT(wave < RIPPLES);
        // From long to short in even steps of how many times as short, most of them the way the wind goes
        const float along = ((float)wave + pick(wave, 0.7548777f)) / (float)RIPPLES;
        const float repeats = WIDE / (LONGEST * std::pow(SHORTEST / LONGEST, along));
        const float aside = pick(wave, 0.3247180f) * 2.0f - 1.0f;
        const float angle = std::atan2(way.y, way.x) + aside * (0.6f + 0.4f * std::abs(aside)) * 2.0f;
        const Vector2 turns = { std::round(std::cos(angle) * repeats), std::round(std::sin(angle) * repeats) };
        CORE_ASSERT(std::isfinite(turns.x + turns.y));
        return turns.x == 0.0f && turns.y == 0.0f ? Vector2{ 1.0f, 0.0f } : turns;
    }

    void WaterLight::arrange(Vector2 way)
    {
        CORE_ASSERT(std::isfinite(way.x + way.y));
        for (std::size_t i = 0; i < RIPPLES; i++)
        {
            const Vector2 turns = findTurns(i, way);
            mWaves[i] = { turns.x, turns.y, 0.0f, 0.0f };
            mPhases[i] = pick(i, 0.4142136f) * TURN;
        }
        mShares.fill(1.0f);
        mWay = way;
        CORE_ASSERT(mShares[0] > 0.0f);
    }

    void WaterLight::turn(Vector2 way, float seconds)
    {
        constexpr float FADES = 0.6f; // Seconds
        constexpr int AT_ONCE = 6;
        int turning = 0;
        CORE_ASSERT(seconds >= 0.0f);
        for (std::size_t i = 0; i < RIPPLES; i++)
        {
            const Vector2 turns = findTurns(i, way);
            const bool isRight = turns.x == mWaves[i].x && turns.y == mWaves[i].y;
            turning += isRight ? 0 : 1;
            const float change = !isRight && turning <= AT_ONCE ? -seconds : seconds;
            mShares[i] = std::clamp(mShares[i] + change / FADES, 0.0f, 1.0f);
            if (!isRight && mShares[i] <= 0.0f)
            {
                mWaves[i].x = turns.x;
                mWaves[i].y = turns.y;
            }
        }
        mWay = way;
        CORE_ASSERT(turning >= 0);
    }

    bool WaterLight::prepare(Vector2 way, float strength, float seconds)
    {
        CORE_ASSERT(strength >= 0.0f && seconds >= 0.0f);
        mIsReady = ComputeShader::isPossible() && load();
        const bool isSameWay = mStrength >= 0.0f && std::hypot(way.x - mWay.x, way.y - mWay.y) < 0.001f;
        if (!mIsReady || (seconds <= 0.0f && mStrength == strength && isSameWay))
        {
            return mIsReady;
        }
        const CostPart part("Small waves");
        const bool isNew = mStrength < 0.0f || (!isSameWay && seconds <= 0.0f);
        isNew ? arrange(way) : turn(way, seconds);
        mStrength = strength;
        const float steep = STEEP * std::sqrt(2.0f / (float)RIPPLES);
        mSeconds += seconds;
        for (std::size_t i = 0; i < RIPPLES; i++)
        {
            const float number = TURN * std::hypot(mWaves[i].x, mWaves[i].y) / WIDE;
            mPhases[i] = std::fmod(mPhases[i] - seconds * std::sqrt(GRAVITY * number + TENSION * number * number * number), TURN);
            mWaves[i].z = steep * (1.3f - 0.7f * ((float)i + pick(i, 0.7548777f)) / (float)RIPPLES) * mShares[i];
            mWaves[i].w = mPhases[i];
        }
        mRipple.set("side", SIDE);
        mRipple.set("count", (int)RIPPLES);
        mRipple.set("ripples", std::span<const Vector4>(mWaves));
        mRipple.set("result", mRipples);
        mRipple.run(SIDE, SIDE);
        mClear.set("count", SIDE * SIDE * 4);
        mClear.set("arrived", mArrived);
        mClear.run(SIDE * SIDE * 4);
        mSend.set("side", SIDE);
        mSend.set("strength", strength);
        mSend.set("slopes", mRipples.getHandle());
        mSend.set("arrived", mArrived);
        mSend.run(SIDE, SIDE);
        mGather.set("side", SIDE);
        mGather.set("arrived", mArrived);
        mGather.set("result", mPattern);
        mGather.run(SIDE, SIDE);
        graphics::smoothWhenShrunk(mRipples.getHandle().id);
        graphics::smoothWhenShrunk(mPattern.getHandle().id);
        return true;
    }

    void WaterLight::follow(const WaterSurface& water, const ComputeBuffer& shown)
    {
        CORE_ASSERT(water.isStarted());
        mIsFlowing = false;
        if (!mIsReady)
        {
            return;
        }
        const CostPart part("Light under water");
        const int across = water.getAcross();
        if (mAcross != across)
        {
            mLight = ComputePicture(across, across, true);
            mAcross = across;
        }
        if (!mLight.isLoaded())
        {
            return;
        }
        water.tell(mFind);
        mFind.set("shown", shown);
        mFind.set("result", mLight);
        mFind.run(across, across);
        mWide = (float)across * water.getCell();
        mIsFlowing = true;
        CORE_ASSERT(mWide > 0.0f);
    }

    void WaterLight::addTo(WaterShade& shade, Vector3 middle, float size) const
    {
        CORE_ASSERT(mIsReady);
        CORE_ASSERT(size > 0.0f);
        const float wide = mIsFlowing ? mWide : size;
        if (shade.count >= WaterShade::MOST)
        {
            return;
        }
        WaterShade::One& one = shade.all[(std::size_t)shade.count];
        shade.count++;
        one.light = mIsFlowing ? mLight.getHandle() : mStill.getHandle();
        shade.pattern = shade.count == 1 ? mPattern.getHandle() : shade.pattern;
        one.place = { middle.x - 0.5f * wide, middle.z - 0.5f * wide, 1.0f / wide, middle.y };
    }
}
