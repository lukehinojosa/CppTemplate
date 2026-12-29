#include "engine/Floating.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <cyclone/shapeQueries.h>

#include "core/Assert.h"
#include "engine/Conversions.h"

namespace engine
{
    namespace
    {
        constexpr int LEAST_LOOKS = 6; // Each way across it
        constexpr int MOST_LOOKS = 16;
        constexpr float APART = 0.0625f; // Metres
        constexpr float STEEPEST = 0.6f;

        // Moving something through water moves some water too, which is why light things don't shoot up out of it
        constexpr float TAKES_INSIDE = 0.5f; // Of what it takes the place of,
        constexpr float TAKES_FLAT = 0.25f; // or as much as a cube this large beside it
        constexpr float TAKES_FROM = 0.1f; // How far in all of that is there, next to how wide it is

        constexpr float ROUGH = 0.8f; // How badly shaped for going through water things are
        constexpr float BOBS = 0.12f; // How soon it stops bobbing, as it makes waves
        constexpr float ROLLS = 0.15f;
        constexpr float SPINS = 0.5f;
    }

    void Floating::clear()
    {
        mSunk = {};
        mTaken = 0.0f;
    }

    Floating::Push Floating::measure(const cyclone::Collider& collider, const WaterAround& water)
    {
        const Vector3 at = toEngine(collider.getAxis(3));
        const Vector3 reach = toEngine(cyclone::ShapeQueries::findSpread(collider));
        CORE_ASSERT(reach.x > 0.0f && reach.z > 0.0f);
        const auto count = [](float half) { return std::clamp((int)std::ceil(2.0f * half / APART), LEAST_LOOKS, MOST_LOOKS); };
        const int columns = count(reach.x);
        const int rows = count(reach.z);
        const Vector2 step = { 2.0f * reach.x / (float)columns, 2.0f * reach.z / (float)rows };
        const float area = step.x * step.y;
        mColumns.set(collider);
        Push push;
        float whole = 0.0f;
        std::array<float, MOST_LOOKS> alongX{}; // The deepest in each row, which is what's seen from the side
        std::array<float, MOST_LOOKS> alongZ{};
        mSunk = {};
        for (int i = 0; i < columns * rows; i++)
        {
            const int down = i / columns;
            const Vector2 away = { ((float)(i % columns) + 0.5f) * step.x - reach.x, ((float)down + 0.5f) * step.y - reach.z };
            const cyclone::ShapeColumns::Column column = mColumns.find((cyclone::real)(at.x + away.x), (cyclone::real)(at.z + away.y));
            if (!column.isHit)
            {
                continue;
            }
            const float low = (float)column.lowest;
            const float tall = (float)column.highest - low;
            const float under = std::clamp(water.level + dot(water.slope, away) - low, 0.0f, tall);
            whole += tall * area;
            mSunk.cubicMetres += under * area;
            mSunk.across += under > 0.0f ? area : 0.0f;
            push.middle += Vector3{ away.x, low + 0.5f * under - at.y, away.y } * (under * area);
            float& row = alongX[(std::size_t)(i / columns)];
            float& line = alongZ[(std::size_t)(i % columns)];
            row = std::max(row, under);
            line = std::max(line, under);
        }
        for (std::size_t i = 0; i < alongX.size(); i++)
        {
            push.facing += Vector3{ alongX[i] * step.y, 0.0f, alongZ[i] * step.x };
        }
        push.facing.y = mSunk.across;
        push.middle = at + (mSunk.cubicMetres > 0.0f ? push.middle / mSunk.cubicMetres : Vector3{});
        mSunk.share = whole > 0.0f ? mSunk.cubicMetres / whole : 0.0f;
        CORE_ASSERT(mSunk.share <= 1.001f);
        return push;
    }

    void Floating::slow(cyclone::RigidBody& body, const WaterAround& water, const Push& push, float before, float dt) const
    {
        const float mass = (float)body.getMass();
        const float all = mass + mTaken;
        CORE_ASSERT(dt > 0.0f && all > 0.0f);
        // Water that it takes along from now on was as fast as the flow until then
        const float kept = (mass + std::min(before, mTaken)) / all;
        const Vector3 flow = { water.flow.x, 0.0f, water.flow.y };
        const Vector3 past = (toEngine(body.getLinearVelocity()) - flow) * kept;
        const float drag = 0.5f * DENSITY * ROUGH * length(past) * dt / all;
        const float bobbing = mSunk.share < 0.999f ? std::sqrt(DENSITY * 9.81f * mSunk.across / all) : 0.0f;
        const Vector3 slower = { past.x / (1.0f + drag * push.facing.x), past.y / (1.0f + drag * push.facing.y + 2.0f * BOBS * bobbing * dt), past.z / (1.0f + drag * push.facing.z) };
        body.setLinearVelocity(toCyclone(slower + flow));
        const cyclone::Vector3 spin = body.getAngularVelocity();
        const float held = std::min(mTaken / all, 1.0f);
        const float turning = 1.0f + dt * held * (2.0f * ROLLS * bobbing + SPINS * (1.0f + (float)spin.magnitude()));
        body.setAngularVelocity(spin * (cyclone::real)(kept / turning));
        CORE_ASSERT(std::isfinite(length(slower)));
    }

    void Floating::lift(cyclone::RigidBody& body, const WaterAround& water, const Push& push, float dt) const
    {
        const float mass = (float)body.getMass();
        const Vector3 falls = toEngine(body.getAcceleration());
        const float weight = DENSITY * mSunk.cubicMetres * std::max(-falls.y, 0.0f);
        const Vector3 force = { -weight * water.slope.x, weight, -weight * water.slope.y };
        const Vector3 gains = (force + falls * mass) / (mass + mTaken) - falls; // As the physics adds its falling itself
        body.setLinearVelocity(body.getLinearVelocity() + toCyclone(gains * dt));
        // Turning it turns that water as well
        const float round = mTaken * mSunk.across / 12.0f;
        cyclone::Matrix3 heaviness = body.getInverseInertiaTensorWorld().inverse();
        heaviness.data[0] += (cyclone::real)round;
        heaviness.data[4] += (cyclone::real)round;
        heaviness.data[8] += (cyclone::real)round;
        const cyclone::Vector3 turn = (toCyclone(push.middle) - body.getPosition()) % toCyclone(force);
        body.setAngularVelocity(body.getAngularVelocity() + heaviness.inverse() * turn * (cyclone::real)dt);
        CORE_ASSERT(cyclone::isFinite(body.getAngularVelocity()));
    }

    const Floating::Sunk& Floating::look(const cyclone::Collider& collider, const WaterAround& water)
    {
        CORE_ASSERT(std::isfinite(water.level));
        (void)measure(collider, water);
        return mSunk;
    }

    const Floating::Sunk& Floating::step(const cyclone::Collider& collider, cyclone::RigidBody& body, const WaterAround& water, float dt)
    {
        if (!CORE_ASSERT(dt > 0.0f) || !CORE_ASSERT(body.hasFiniteMass()) || !CORE_ASSERT(cyclone::ShapeQueries::getReach(collider) > 0))
        {
            return mSunk;
        }
        const float steep = length(water.slope);
        WaterAround calmer = water;
        calmer.slope = steep > STEEPEST ? water.slope * (STEEPEST / steep) : water.slope;
        const Push push = measure(collider, calmer);
        const float before = mTaken;
        if (mSunk.cubicMetres <= 0.0f)
        {
            mTaken = 0.0f;
            return mSunk;
        }
        const float wide = std::sqrt(mSunk.across);
        const float under = mSunk.cubicMetres / mSunk.across;
        const float flat = TAKES_FLAT * wide * mSunk.across * std::min(under / (TAKES_FROM * wide), 1.0f);
        mTaken = DENSITY * std::max(TAKES_INSIDE * mSunk.cubicMetres, flat);
        slow(body, calmer, push, before, dt);
        lift(body, calmer, push, dt);
        return mSunk;
    }
}
