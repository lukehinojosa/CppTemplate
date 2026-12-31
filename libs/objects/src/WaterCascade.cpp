#include "WaterCascade.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/View.h>

#include "WaterRiver.h"
#include "objects/Water.h"

namespace objects
{
    using engine::Vector2;
    using engine::Vector3;
    using engine::WaterFall;

    namespace
    {
        constexpr float GRAVITY = 9.81f;
        constexpr float STIRS_EVERY = 0.05f; // Seconds
    }

    void WaterCascade::clear()
    {
        mIsNew = true;
        mDrops = 0.0f;
        mSinceStirred = 0.0f;
        CORE_ASSERT(mIsNew);
    }

    engine::FallingNoise WaterCascade::findNoise() const
    {
        CORE_ASSERT(mShape.down >= 0.0f);
        return mIsNew ? engine::FallingNoise{} : engine::FallingNoise{ .at = WaterFall::findLanding(mShape, 0.0f), .speed = WaterFall::findLandingSpeed(mShape), .amount = WaterFall::findAmount(mShape) };
    }

    float WaterCascade::pick()
    {
        mTurn = mTurn * 1664525u + 1013904223u;
        const float share = (float)(mTurn >> 8u) / 16777216.0f;
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        return share;
    }

    void WaterCascade::follow(const Water& river, const Water* pOnto, float passed)
    {
        constexpr float FOLLOWS = 0.4f; // Seconds
        const WaterRiver::Fall& fall = river.getRiver().getFall();
        const engine::WaterSurface& flowing = river.getFlowing();
        const float seen = river.getRiver().makeMouth(0.0f).seen;
        const Vector3 from = fall.lip - river.findMiddle();
        const engine::WaterSurface::Spot spot = flowing.isStarted() ? flowing.readAt(Vector2{ from.x, from.z }) : engine::WaterSurface::Spot{};
        const float speed = std::clamp(dot(spot.flow, fall.way), fall.speed, 1.6f * fall.speed);
        const float deep = std::clamp(spot.depth, 0.02f, 2.0f * fall.deep);
        const float follows = mIsNew ? 1.0f : 1.0f - std::exp(-passed / FOLLOWS);
        CORE_ASSERT(fall.down > 0.0f && follows >= 0.0f);
        mShape.lip = fall.lip;
        mShape.way = fall.way;
        mShape.half = fall.half * 0.92f; // Its banks are above the water
        mShape.seen = seen;
        mShape.speed = spot.depth > 0.01f ? std::lerp(mIsNew ? fall.speed : mShape.speed, speed, follows) : fall.speed;
        mShape.deep = spot.depth > 0.01f ? std::lerp(mIsNew ? fall.deep : mShape.deep, deep, follows) : fall.deep;
        mShape.lip.y += mShape.deep - fall.deep;
        // What it lands in may stand higher or lower by now
        const float was = std::max(fall.down + mShape.deep - fall.deep, 0.05f);
        const bool isMeasured = !mIsNew && pOnto != nullptr && pOnto->isCounted() && pOnto->isFlowing();
        const float down = isMeasured ? std::max(mShape.lip.y - pOnto->getSurface(WaterFall::findLanding(mShape, 0.0f)), 0.05f) : was;
        mShape.down = mIsNew ? was : std::lerp(mShape.down, down, follows);
        mShape.sprays = std::clamp(0.35f + 0.12f * river.flow, 0.0f, 1.0f) * std::clamp(mShape.down / 3.0f, 0.0f, 1.0f) * std::min(river.foam, 1.0f);
        mIsNew = false;
        CORE_ASSERT(mShape.speed > 0.0f);
    }

    void WaterCascade::land(const Water& river, Water& onto, float passed)
    {
        constexpr float DROPS = 5200.0f; // A second, for each cubic metre in one that comes down fast
        const float fast = GRAVITY * WaterFall::findSeconds(mShape);
        const float hard = std::clamp((fast - 1.5f) / 6.0f, 0.0f, 1.0f);
        const float wide = 0.35f + 0.25f * std::sqrt(mShape.half);
        CORE_ASSERT(passed >= 0.0f);
        onto.isCounted() ? onto.pour(WaterFall::findLanding(mShape, 0.0f), std::min(river.flow, 200.0f) * passed, wide) : void();
        // White where it goes in, in another place of it each time so that it never looks round
        for (int i = 0; i < 2; i++)
        {
            const Vector3 at = WaterFall::findLanding(mShape, pick() * 1.8f - 0.9f);
            const Vector2 off = Vector2{ mShape.way.x, mShape.way.y } * (0.7f * wide * pick());
            const float white = pick();
            onto.churn(at + Vector3{ off.x, 0.0f, off.y }, std::min(hard * river.foam * white * white, 1.0f), wide * (0.5f + 0.9f * pick()));
        }
        mSinceStirred += passed;
        if (mSinceStirred >= STIRS_EVERY)
        {
            // Pushed down in one place and up in another, so a pond stays as full as it is
            const float amount = std::min(0.012f * river.flow * hard, 0.05f) * (0.5f + pick());
            const Vector3 down = WaterFall::findLanding(mShape, pick() * 1.8f - 0.9f);
            const Vector3 up = WaterFall::findLanding(mShape, pick() * 1.8f - 0.9f) + Vector3{ mShape.way.x, 0.0f, mShape.way.y } * (0.9f * wide);
            onto.pour(down, -amount, wide);
            onto.pour(up, amount, wide);
            mSinceStirred = 0.0f;
        }
        mDrops += DROPS * std::min(river.flow, 6.0f) * hard * std::min(river.foam, 2.0f) * passed;
        const float each = std::floor(mDrops);
        const Vector3 speed = { mShape.way.x * mShape.speed, -fast, mShape.way.y * mShape.speed };
        each >= 1.0f ? onto.spray(WaterFall::findLanding(mShape, pick() * 2.0f - 1.0f), 0.18f + 0.2f * pick(), speed * 0.72f, each) : void();
        mDrops -= each;
        CORE_ASSERT(mDrops >= 0.0f);
    }

    void WaterCascade::step(const Water& river, Water* pOnto, float passed)
    {
        CORE_ASSERT(river.getRiver().isFalling());
        follow(river, pOnto, passed);
        mFall.pass(passed);
        if (pOnto == nullptr || passed <= 0.0f || !pOnto->isFlowing())
        {
            return;
        }
        land(river, *pOnto, passed);
        CORE_ASSERT(mShape.down > 0.0f);
    }

    bool WaterCascade::isInFront(const engine::View& view) const
    {
        const Vector3 from = view.head - mShape.lip; // The same for both eyes of a headset
        CORE_ASSERT(std::isfinite(from.x + from.z));
        return !mIsNew && from.x * mShape.way.x + from.z * mShape.way.y > 0.0f;
    }

    void WaterCascade::draw(const engine::View& view, const Water& river, const engine::Lighting& lighting)
    {
        CORE_ASSERT(river.getRiver().isFalling());
        mIsNew ? follow(river, nullptr, 0.0f) : void();
        mFall.draw(view, mShape, river.color, lighting);
    }
}
