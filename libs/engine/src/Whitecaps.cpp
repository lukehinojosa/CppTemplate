#include "engine/Whitecaps.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "engine/Shader.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        // The same numbers as in whitecaps.hlsli
        constexpr float CALM_SLOPE = 0.0006f; // Slopes squared, on average, as Cox and Munk had it from the sun's glitter
        constexpr float WINDY_SLOPE = 0.00512f; // For each metre a second
        constexpr float REPEATS = 1024.0f; // Seconds until they're the same again
        constexpr float FURTHEST = 8192.0f; // Metres until what's carried along starts over, which takes hours

        float wrap(float value, float at)
        {
            CORE_ASSERT(std::isfinite(value) && at > 0.0f);
            return value - at * std::floor(value / at);
        }
    }

    float Whitecaps::findSteepness(float speed)
    {
        CORE_ASSERT(speed >= 0.0f);
        return std::sqrt((CALM_SLOPE + WINDY_SLOPE * speed) / (CALM_SLOPE + WINDY_SLOPE * USUAL));
    }

    float Whitecaps::findCover(float speed)
    {
        CORE_ASSERT(speed >= 0.0f);
        return std::min(3.84e-6f * std::pow(speed, 3.41f), 0.22f); // After Monahan
    }

    void Whitecaps::update(const Wind* pWind, float height, float seconds)
    {
        constexpr float CARRIED = 0.03f; // The share of the wind's speed that the water's surface takes on
        const Vector3 steady = pWind != nullptr ? pWind->getSteady(height) : Vector3{};
        CORE_ASSERT(seconds >= 0.0f);
        mDrift = { wrap(mDrift.x + steady.x * CARRIED * seconds, FURTHEST), wrap(mDrift.y + steady.z * CARRIED * seconds, FURTHEST) };
        mTime = wrap(mTime + seconds, REPEATS);
        CORE_ASSERT(mTime >= 0.0f);
    }

    void Whitecaps::tell(Shader& shader, const Wind* pWind, float readily, float height) const
    {
        CORE_ASSERT(readily >= 0.0f);
        CORE_ASSERT(shader.isLoaded());
        const Vector3 steady = pWind != nullptr ? pWind->getSteady(height) : Vector3{};
        const float speed = length(steady);
        shader.set("capLines", speed > 0.0f ? Vector2{ steady.x / speed, steady.z / speed } : Vector2{ 1.0f, 0.0f });
        shader.set("capMoves", Vector4{ mDrift.x, mDrift.y, mTime, readily });
        shader.set("capCover", findCover(speed));
        shader.set("capWind", pWind != nullptr ? 1.0f / findSteepness(speed) : 0.0f);
        pWind != nullptr ? pWind->upload(shader) : void();
    }
}
