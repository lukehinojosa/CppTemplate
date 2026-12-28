#include "engine/Fog.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "engine/ComputeShader.h"
#include "engine/Shader.h"

namespace engine
{
    namespace
    {
        constexpr float ALL_BUT_GONE = 3.912f; // Where 2% is left, which is how visibility is measured
        constexpr float HIDDEN = 6.9f; // Where a thousandth is left, less than a step between two shades on a screen
        constexpr float LOWEST = -4.0f; // Below its floor it stops getting much thicker, the same number as in fog.hlsli

        // How thick it is on average between two heights
        float getAverage(const Fog& fog, float fromHeight, float toHeight)
        {
            CORE_ASSERT(fog.height > 0.0f);
            const float from = std::max((fromHeight - fog.floor) / fog.height, LOWEST);
            const float to = std::max((toHeight - fog.floor) / fog.height, LOWEST);
            const float climb = to - from;
            const float average = std::abs(climb) > 0.001f ? (std::exp(-from) - std::exp(-to)) / climb : std::exp(-from);
            CORE_ASSERT(average >= 0.0f);
            return average;
        }
    }

    float Fog::getThickness() const
    {
        CORE_ASSERT(visibility >= 0.0f);
        return visibility > 0.0f ? ALL_BUT_GONE / visibility : 0.0f;
    }

    float Fog::getClearness(Vector3 eye, Vector3 place) const
    {
        if (visibility <= 0.0f || !CORE_ASSERT(height > 0.0f))
        {
            return 1.0f;
        }
        const float clearness = std::exp(-getThickness() * distance(eye, place) * getAverage(*this, eye.y, place.y));
        CORE_ASSERT(clearness >= 0.0f && clearness <= 1.0f);
        return clearness;
    }

    bool Fog::hides(Vector3 eye, Vector3 center, float radius) const
    {
        CORE_ASSERT(radius >= 0.0f);
        const float nearest = distance(eye, center) - radius;
        if (visibility <= 0.0f || nearest <= 0.0f || !CORE_ASSERT(height > 0.0f))
        {
            return false;
        }
        // Its top is where the least is in the way
        return getThickness() * nearest * getAverage(*this, eye.y, center.y + radius) > HIDDEN;
    }

    void Fog::upload(Shader& shader) const
    {
        tell(shader);
    }

    void Fog::upload(ComputeShader& shader) const
    {
        tell(shader);
    }

    template<typename T> void Fog::tell(T& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(height > 0.0f);
        shader.set("fogThickness", getThickness());
        shader.set("fogThinning", 1.0f / std::max(height, 0.01f));
        shader.set("fogFloor", floor);
        shader.set("fogColor", color);
        shader.set("fogSunColor", sunColor);
        shader.set("fogGlow", glow);
        shader.set("airHides", air.hides);
        shader.set("airThinning", 1.0f / std::max(air.height, 0.01f));
        shader.set("airFloor", air.floor);
        shader.set("airEven", air.even);
        shader.set("airForward", air.ahead);
        shader.set("airAhead", air.forwards);
        shader.set("airAround", air.around);
    }

    Vector3 Fog::getColor(Vector3 eye, Vector3 place, Vector3 sunDirection) const
    {
        const Vector3 way = place - eye;
        const Vector3 sun = length(sunDirection) > 0.0f ? normalize(sunDirection) : Vector3{ 0.0f, 1.0f, 0.0f };
        const float level = std::sqrt(dot(way, way) * (sun.x * sun.x + sun.z * sun.z));
        const float facing = level > 0.0001f ? std::clamp((way.x * sun.x + way.z * sun.z) / level, 0.0f, 1.0f) : 0.0f;
        const float nearSun = length(way) > 0.0f ? std::max(dot(normalize(way), sun), 0.0f) : 0.0f;
        CORE_ASSERT(std::isfinite(facing));
        return lerp(color, sunColor, facing) + glow * std::pow(nearSun, 12.0f);
    }
}
