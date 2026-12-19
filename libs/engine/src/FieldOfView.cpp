#include "engine/FieldOfView.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "engine/Math.h"

namespace engine
{
    float FieldOfView::update(float chosen, float dt)
    {
        constexpr float NARROWEST = 1.0f; // Degrees
        constexpr float WIDEST = 150.0f;
        constexpr float MOST_OF_IT = 3.0f; // So that it has gone nearly all the way by then
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(chosen > 0.0f && chosen < 180.0f))
        {
            return WIDEST;
        }
        const float part = topSpeed > 0.0f ? std::clamp(speed / topSpeed, 0.0f, 1.0f) : 0.0f;
        const float wanted = std::max(multiplier, 0.001f) * std::max(lerp(1.0f, atTopSpeed, part), 0.001f);
        const bool isInstant = mIsFresh || seconds <= 0.0f;
        mMultiplier = isInstant ? wanted : lerp(mMultiplier, wanted, 1.0f - std::exp(-dt * MOST_OF_IT / seconds));
        mIsFresh = false;
        // The screen shows twice as much when its edge is twice as far out, which isn't twice the angle
        const float edge = std::tan(toRadians(chosen) * 0.5f) * mMultiplier;
        return std::clamp(toDegrees(std::atan(edge)) * 2.0f, NARROWEST, WIDEST);
    }
}
