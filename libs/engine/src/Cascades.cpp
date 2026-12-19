#include "engine/Cascades.h"

#include <algorithm>
#include <cmath>
#include <cstddef>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float LEAST_DEPTH = 1000.0f;

        double measureAlong(Vector3 place, Vector3 way)
        {
            return (double)place.x * (double)way.x + (double)place.y * (double)way.y + (double)place.z * (double)way.z;
        }
    }

    const Cascades::Area& Cascades::getArea(int which) const
    {
        CORE_ASSERT(which >= 0 && which < mCount);
        return mAreas[(std::size_t)std::clamp(which, 0, MOST - 1)];
    }

    void Cascades::aim(Vector3 toSun, Vector3 focus, float narrowest, float widest, int count, int size)
    {
        CORE_ASSERT(narrowest > 0.0f && size > 0);
        CORE_ASSERT(std::fabs(length(toSun) - 1.0f) < 0.01f);
        mCount = widest > narrowest ? std::clamp(count, 1, MOST) : 1;
        const float furthest = mCount > 1 ? widest : narrowest;
        const float wider = mCount > 1 ? std::pow(furthest / narrowest, 1.0f / (float)(mCount - 1)) : 1.0f;
        const Vector3 upright = std::fabs(toSun.y) > 0.99f ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
        const Vector3 right = normalize(cross(upright, toSun));
        const Vector3 up = cross(toSun, right);
        // Each starts as far towards the sun as the widest, so what's outside a narrow one can still shade it
        const double start = measureAlong(focus, toSun) + (double)furthest * 2.0;
        mDepth = std::max(LEAST_DEPTH, furthest * 4.0f);

        double firstX = 0.0;
        double firstY = 0.0;
        for (int i = 0; i < mCount; i++)
        {
            Area& area = mAreas[(std::size_t)i];
            area.extent = narrowest * std::pow(wider, (float)i);
            const double texel = 2.0 * (double)area.extent / size;
            const double x = std::floor(measureAlong(focus, right) / texel) * texel;
            const double y = std::floor(measureAlong(focus, up) / texel) * texel;
            firstX = i == 0 ? x : firstX;
            firstY = i == 0 ? y : firstY;
            area.camera.position = right * (float)x + up * (float)y + toSun * (float)start;
            area.camera.target = area.camera.position - toSun;
            area.camera.up = upright;
            area.camera.fovy = area.extent * 2.0f;
            area.camera.projection = Projection::ORTHOGRAPHIC;
            const double across = 2.0 * (double)area.extent;
            area.fromFirst = { narrowest / area.extent, (float)((firstX - x) / across), (float)((firstY - y) / across), 0.0f };
        }
    }
}
