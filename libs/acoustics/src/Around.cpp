#include "acoustics/Around.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <numeric>

#include "core/Assert.h"

namespace acoustics
{
    Vec3 getWay(std::size_t number)
    {
        constexpr float CORNER = std::numbers::inv_sqrt3_v<float>;
        CORE_ASSERT(number < WAYS);
        return { (number & 1) != 0 ? CORNER : -CORNER, (number & 2) != 0 ? CORNER : -CORNER, (number & 4) != 0 ? CORNER : -CORNER };
    }

    Around toShares(const Around& amounts)
    {
        const float all = std::accumulate(amounts.begin(), amounts.end(), 0.0f);
        CORE_ASSERT(std::isfinite(all) && all >= 0.0f);
        if (all < 1e-12f)
        {
            return EVENLY;
        }
        Around shares{};
        std::transform(amounts.begin(), amounts.end(), shares.begin(), [all](float amount) { return amount / all; });
        return shares;
    }

    Around shareOut(Vec3 direction)
    {
        CORE_ASSERT(std::abs(direction.lengthSquared() - 1.0f) < 0.01f);
        Around near{};
        for (std::size_t i = 0; i < WAYS; i++)
        {
            const float facing = std::max(dot(direction, getWay(i)), 0.0f);
            near[i] = facing * facing;
        }
        return toShares(near);
    }
}
