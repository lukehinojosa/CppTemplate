#include "engine/Frustum.h"

#include <cmath>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // Flat sides become distances once their direction has a length of 1
        Vector4 makeSide(Vector4 last, Vector4 row, float sign)
        {
            Vector4 side = { last.x + row.x * sign, last.y + row.y * sign, last.z + row.z * sign, last.w + row.w * sign };
            const float length = std::sqrt(side.x * side.x + side.y * side.y + side.z * side.z);
            CORE_ASSERT(std::isfinite(length));
            if (length <= 0.0f)
            {
                return { 0.0f, 0.0f, 0.0f, 1.0f }; // Never in the way
            }
            return { side.x / length, side.y / length, side.z / length, side.w / length };
        }
    }

    Frustum::Frustum(const Matrix& viewProjection)
    {
        const Matrix& m = viewProjection;
        CORE_ASSERT(std::isfinite(m.m0) && std::isfinite(m.m15));
        const Vector4 last = { m.m3, m.m7, m.m11, m.m15 };
        const std::array<Vector4, 3> rows = {
            { { m.m0, m.m4, m.m8, m.m12 }, { m.m1, m.m5, m.m9, m.m13 }, { m.m2, m.m6, m.m10, m.m14 } }
        };
        for (std::size_t i = 0; i < rows.size(); i++)
        {
            mSides[i * 2] = makeSide(last, rows[i], 1.0f);
            mSides[i * 2 + 1] = makeSide(last, rows[i], -1.0f);
        }
    }

    bool Frustum::canSee(Vector3 center, float radius) const
    {
        CORE_ASSERT(radius >= 0.0f);
        CORE_ASSERT(std::isfinite(center.x) && std::isfinite(center.y) && std::isfinite(center.z));
        for (const Vector4& side : mSides)
        {
            if (side.x * center.x + side.y * center.y + side.z * center.z + side.w < -radius)
            {
                return false;
            }
        }
        return true;
    }
}
