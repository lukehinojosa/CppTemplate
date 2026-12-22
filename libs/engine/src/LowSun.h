#pragma once

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "engine/Lighting.h"

namespace engine
{
    // How much of the sky's light grass catches for how high the sun is. Low light comes in between its blades, where flat
    // ground would hardly be lit. onHorizon is how much with the sun there, and high up it's 1.
    inline float getLowSunLight(const Lighting& lighting, float onHorizon)
    {
        constexpr float LOW = 0.5f; // As a share of straight up
        CORE_ASSERT(onHorizon >= 0.0f);
        const float up = std::clamp(normalize(lighting.sun.direction).y / LOW, 0.0f, 1.0f);
        CORE_ASSERT(up >= 0.0f);
        return std::lerp(onHorizon, 1.0f, up * up * (3.0f - 2.0f * up));
    }
}
