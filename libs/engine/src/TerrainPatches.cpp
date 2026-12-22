#include "engine/TerrainPatches.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int SQUARES_PER_SIDE = 16; // Smaller patches skip more, but take more calls to draw
        constexpr float ALMOST_AWAY = 0.001f; // Rounding could turn these either way
        constexpr float NEVER = std::numeric_limits<float>::infinity();

        struct Span
        {
            float start = 0.0f;
            float end = NEVER;
        };

        // When something moving at this speed overlaps another that starts this far off, both of them one wide
        Span findOverlap(float offset, float speed)
        {
            CORE_ASSERT(std::isfinite(offset) && std::isfinite(speed));
            if (std::fabs(speed) < 1e-6f)
            {
                return std::fabs(offset) <= 1.0f ? Span{} : Span{ NEVER, 0.0f };
            }
            const float one = (offset - 1.0f) / speed;
            const float other = (offset + 1.0f) / speed;
            return { std::max(std::min(one, other), 0.0f), std::max(one, other) };
        }
    }

    void TerrainPatches::clear()
    {
        mPatches.clear();
        mIndices.clear();
        mSlopes.clear();
        mPerSide = 0;
        mPatchesPerSide = 0;
    }

    void TerrainPatches::addSquare(std::span<const float> heights, int x, int z)
    {
        CORE_ASSERT(x >= 0 && x < mPerSide - 1);
        CORE_ASSERT(z >= 0 && z < mPerSide - 1);
        const std::size_t topLeft = (std::size_t)z * (std::size_t)mPerSide + (std::size_t)x;
        const std::size_t topRight = topLeft + 1;
        const std::size_t bottomLeft = topLeft + (std::size_t)mPerSide;
        const std::size_t bottomRight = bottomLeft + 1;
        for (const std::size_t index : { topLeft, bottomLeft, topRight, topRight, bottomLeft, bottomRight })
        {
            mIndices.push_back((unsigned short)index);
        }
        const float a = heights[topLeft];
        const float b = heights[topRight];
        const float c = heights[bottomLeft];
        const float d = heights[bottomRight];
        mSlopes.push_back({ (b - a) / mStep, (c - a) / mStep, std::min({ a, b, c }) });
        mSlopes.push_back({ (d - c) / mStep, (d - b) / mStep, std::min({ b, c, d }) });
    }

    TerrainPatches::Patch TerrainPatches::makePatch(std::span<const float> heights, int column, int row)
    {
        const int left = column * SQUARES_PER_SIDE;
        const int top = row * SQUARES_PER_SIDE;
        const int right = std::min(left + SQUARES_PER_SIDE, mPerSide - 1);
        const int bottom = std::min(top + SQUARES_PER_SIDE, mPerSide - 1);
        CORE_ASSERT(left < right && top < bottom);
        CORE_ASSERT(heights.size() == (std::size_t)mPerSide * (std::size_t)mPerSide);

        Patch patch;
        patch.firstIndex = (int)mIndices.size();
        float lowest = NEVER;
        float highest = -NEVER;
        for (int z = top; z <= bottom; z++)
        {
            for (int x = left; x <= right; x++)
            {
                const float height = heights[(std::size_t)z * (std::size_t)mPerSide + (std::size_t)x];
                lowest = std::min(lowest, height);
                highest = std::max(highest, height);
                if (x < right && z < bottom)
                {
                    addSquare(heights, x, z);
                }
            }
        }
        patch.indexCount = (int)mIndices.size() - patch.firstIndex;
        patch.highest = highest;

        const float middle = (float)(mPerSide - 1) * 0.5f;
        const Vector3 halfSize = { (float)(right - left) * mStep * 0.5f, (highest - lowest) * 0.5f, (float)(bottom - top) * mStep * 0.5f };
        patch.center = { ((float)(left + right) * 0.5f - middle) * mStep, (lowest + highest) * 0.5f,
                         ((float)(top + bottom) * 0.5f - middle) * mStep };
        patch.radius = length(halfSize);
        patch.box = { patch.center - halfSize, patch.center + halfSize };
        return patch;
    }

    void TerrainPatches::make(std::span<const float> heights, int perSide, float size)
    {
        clear();
        // 256 per side is the most that 16-bit mesh indices can address
        if (!CORE_ASSERT(perSide >= 2 && perSide <= 256) || !CORE_ASSERT(size > 0.0f) ||
            !CORE_ASSERT(heights.size() == (std::size_t)perSide * (std::size_t)perSide))
        {
            return;
        }
        mPerSide = perSide;
        mStep = size / (float)(perSide - 1);
        mPatchesPerSide = (perSide - 1 + SQUARES_PER_SIDE - 1) / SQUARES_PER_SIDE;
        const std::size_t triangles = (std::size_t)(perSide - 1) * (std::size_t)(perSide - 1) * 2;
        mIndices.reserve(triangles * 3);
        mSlopes.reserve(triangles);
        for (int row = 0; row < mPatchesPerSide; row++)
        {
            for (int column = 0; column < mPatchesPerSide; column++)
            {
                mPatches.push_back(makePatch(heights, column, row));
            }
        }
        CORE_ASSERT(mSlopes.size() == triangles && mIndices.size() == triangles * 3);
    }

    float TerrainPatches::findLowestFacingAway(std::size_t patch, Vector3 toSun) const
    {
        CORE_ASSERT(patch < mPatches.size());
        const std::size_t first = (std::size_t)mPatches[patch].firstIndex / 3;
        const std::size_t count = (std::size_t)mPatches[patch].indexCount / 3;
        CORE_ASSERT(first + count <= mSlopes.size());
        float lowest = NEVER;
        for (const Slope& slope : std::span(mSlopes).subspan(first, count))
        {
            if (toSun.y - slope.alongX * toSun.x - slope.alongZ * toSun.z < ALMOST_AWAY)
            {
                lowest = std::min(lowest, slope.lowest);
            }
        }
        return lowest;
    }

    void TerrainPatches::markTowardsSun(std::size_t patch, float lowest, Vector3 toSun, std::vector<bool>& casters) const
    {
        CORE_ASSERT(casters.size() == mPatches.size());
        CORE_ASSERT(patch < mPatches.size() && std::isfinite(lowest));
        const float patchSize = mStep * (float)SQUARES_PER_SIDE;
        const int fromColumn = (int)patch % mPatchesPerSide;
        const int fromRow = (int)patch / mPatchesPerSide;
        for (std::size_t i = 0; i < mPatches.size(); i++)
        {
            const int columnsAway = (int)i % mPatchesPerSide - fromColumn;
            const int rowsAway = (int)i / mPatchesPerSide - fromRow;
            const Span alongX = findOverlap((float)columnsAway, toSun.x / patchSize);
            const Span alongZ = findOverlap((float)rowsAway, toSun.z / patchSize);
            const float start = std::max(alongX.start, alongZ.start);
            // Past the top of a patch, a line to the sun can't meet it any more
            if (start <= std::min(alongX.end, alongZ.end) && lowest + start * toSun.y <= mPatches[i].highest)
            {
                casters[i] = true;
            }
        }
    }

    std::vector<bool> TerrainPatches::findCasters(Vector3 toSun) const
    {
        CORE_ASSERT(std::isfinite(toSun.x) && std::isfinite(toSun.y) && std::isfinite(toSun.z));
        CORE_ASSERT(std::fabs(length(toSun) - 1.0f) < 0.01f);
        if (toSun.y <= 0.0f)
        {
            return std::vector<bool>(mPatches.size(), true);
        }
        std::vector<bool> casters(mPatches.size(), false);
        for (std::size_t i = 0; i < mPatches.size(); i++)
        {
            const float lowest = findLowestFacingAway(i, toSun);
            if (std::isfinite(lowest))
            {
                markTowardsSun(i, lowest, toSun, casters);
            }
        }
        return casters;
    }
}
