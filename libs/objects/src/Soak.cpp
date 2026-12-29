#include "objects/Soak.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <core/Snapshot.h>

namespace objects
{
    using engine::Matrix;
    using engine::Vector3;

    namespace
    {
        constexpr float FADES_IN = 15.0f; // Of the seconds it takes to dry, the last ones
        constexpr float SINKS = 0.02f; // Metres a second, for what's wet above the water
        constexpr float TURNS = 0.5f; // How much of a turn is taken up in a second

        // Its own axes in the world, each a metre long
        struct Axes
        {
            Vector3 x;
            Vector3 y;
            Vector3 z;
        };

        Vector3 makeLong(Vector3 way, Vector3 otherwise)
        {
            const float size = length(way);
            CORE_ASSERT(std::isfinite(size));
            return size > 0.0001f ? way / size : otherwise;
        }

        Axes findAxes(const Matrix& place)
        {
            const Vector3 middle = transform({}, place);
            CORE_ASSERT(std::isfinite(middle.x + middle.y + middle.z));
            return { makeLong(transform({ 1.0f, 0.0f, 0.0f }, place) - middle, { 1.0f, 0.0f, 0.0f }), makeLong(transform({ 0.0f, 1.0f, 0.0f }, place) - middle, { 0.0f, 1.0f, 0.0f }),
                     makeLong(transform({ 0.0f, 0.0f, 1.0f }, place) - middle, { 0.0f, 0.0f, 1.0f }) };
        }
    }

    void Soak::reach(const Matrix& place, float height)
    {
        const Axes axes = findAxes(place);
        const Vector3 up = { axes.x.y, axes.y.y, axes.z.y };
        const float level = height - transform({}, place).y;
        CORE_ASSERT(std::isfinite(level));
        if (isDry() || level >= mLevel)
        {
            mWay = makeLong(up, mWay);
            mLevel = level;
        }
        else
        {
            mWay = makeLong(mWay + (up - mWay) * std::min(mSince * TURNS, 1.0f), up);
            mLevel = std::max(level, mLevel - mSince * SINKS);
        }
        mLeft = DRIES_IN;
        mSince = 0.0f;
    }

    void Soak::dry(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mLeft = std::max(mLeft - dt, 0.0f);
        mSince += dt;
    }

    engine::Surface::Wet Soak::find(const Matrix& place) const
    {
        if (isDry())
        {
            return {};
        }
        const Axes axes = findAxes(place);
        engine::Surface::Wet wet;
        wet.way = makeLong(axes.x * mWay.x + axes.y * mWay.y + axes.z * mWay.z, { 0.0f, 1.0f, 0.0f });
        wet.level = dot(transform({}, place), wet.way) + mLevel;
        wet.amount = std::min(mLeft / FADES_IN, 1.0f);
        CORE_ASSERT(wet.amount > 0.0f);
        return wet;
    }

    void Soak::keep(core::Snapshot& snapshot)
    {
        snapshot(mWay, mLevel, mLeft, mSince);
        CORE_ASSERT(mLeft >= 0.0f);
    }
}
