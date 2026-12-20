#include "engine/WorldPlace.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    Vector3 findOriginMove(const WorldPlace& place, float reach)
    {
        constexpr double STEP = 64.0f; // Metres
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        CORE_ASSERT(reach >= 0.0f);
        if (reach <= 0.0f || std::hypot(place.x, place.y, place.z) <= std::max((double)reach, STEP))
        {
            return {};
        }
        return { (float)(std::round(place.x / STEP) * STEP), (float)(std::round(place.y / STEP) * STEP), (float)(std::round(place.z / STEP) * STEP) };
    }
}
