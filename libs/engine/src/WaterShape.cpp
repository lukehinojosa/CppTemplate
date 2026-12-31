#include "WaterShape.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "WaterGrid.h"
#include "engine/FrameCosts.h"
#include "engine/Parallel.h"
#include "engine/WaterSurface.h"

namespace engine
{
    namespace
    {
        // As the shaders have them
        constexpr float THIN = 0.0005f; // Metres that still count as water
        constexpr float DEEP = 0.03f; // From where on films no longer follow the ground
        constexpr float MOST_FLOW = 4.0f; // Metres a second
        constexpr float LIFTS = 0.04f; // Metres over other water where it fades into that
        constexpr float FADES = 0.3f; // Of its width from the edges, where it begins to look as deep as the sea past them
        constexpr int FINE = 9; // Rings that begin as close together as cells
        constexpr float GROWS = 1.45f; // Each of those next to the one before
        constexpr float GOES_ON = 0.4f; // How far the water at the edge does, next to how far the grid goes
        constexpr int ROWS_AT_ONCE = 16;

        float smoothen(float from, float to, float at)
        {
            const float share = std::clamp((at - from) / (to - from), 0.0f, 1.0f);
            CORE_ASSERT(to > from);
            return share * share * (3.0f - 2.0f * share);
        }

        WaterShape::Corner makeCorner(Vector3 place, float depth, Vector2 slope, float foam, Vector2 flow, const Vector4& drift, float seen = 1.0f)
        {
            const auto toByte = [](float share) { return (unsigned char)std::lround(std::clamp(share, 0.0f, 1.0f) * 255.0f); };
            CORE_ASSERT(std::isfinite(place.y));
            const float length = std::sqrt(slope.x * slope.x + 1.0f + slope.y * slope.y);
            return { .place = place, .depth = depth, .normal = { -slope.x / length, 1.0f / length, -slope.y / length },
                     .look = { toByte(1.0f - foam), toByte(flow.x / MOST_FLOW * 0.5f + 0.5f), toByte(flow.y / MOST_FLOW * 0.5f + 0.5f), toByte(seen) }, .drift = drift };
        }

        // How high the open sea is so far along its waves' way, and how steep, where corners are so far apart
        Vector2 findSea(const WaterSurface& water, float at, float apart)
        {
            const Vector4& big = water.getBigWave();
            Vector2 sea{};
            CORE_ASSERT(std::isfinite(at) && apart > 0.0f);
            for (const Vector4& wave : water.getWaves())
            {
                const float seen = wave.x * std::clamp(2.0f - apart * wave.y * 0.8f, 0.0f, 1.0f); // Or it would only flicker
                sea.x += seen > 0.0f ? seen * std::cos(wave.y * at - wave.z) : 0.0f;
                sea.y -= seen > 0.0f ? seen * wave.y * std::sin(wave.y * at - wave.z) : 0.0f;
            }
            const float steep = big.x > 0.0f ? std::exp(-std::abs(big.y * (at - big.z))) : 0.0f;
            const float hump = 2.0f * steep / (1.0f + steep * steep);
            sea.x += big.x * hump * hump;
            sea.y -= 2.0f * big.x * big.y * hump * hump * (1.0f - steep * steep) / (1.0f + steep * steep) * (at < big.z ? -1.0f : 1.0f);
            return sea;
        }

        // From one side to the other, but not up onto what's dry
        float findSlope(Vector2 before, Vector2 here, Vector2 after, float cell)
        {
            const float left = before.y > 0.0f ? here.x - before.x : 0.0f;
            const float right = after.y > 0.0f ? after.x - here.x : 0.0f;
            const float sides = (before.y > 0.0f ? 1.0f : 0.0f) + (after.y > 0.0f ? 1.0f : 0.0f);
            CORE_ASSERT(cell > 0.0f);
            return sides > 0.0f ? (left + right) / (sides * cell) : 0.0f;
        }
    }

    Vector2 WaterShape::showCell(const WaterSurface& water, int x, int z) const
    {
        const WaterGrid& grid = *water.getGrid();
        const float low = grid.getGround(x, z);
        const float depth = grid.getDepth(x, z);
        if (depth >= 4.0f * DEEP)
        {
            return { low + depth, depth }; // Nothing around it changes that
        }
        float depths = 0.0f;
        float around = 0.0f;
        int wet = 0;
        for (int i = 0; i < 9; i++)
        {
            const int offX = i % 3 - 1;
            const int offZ = i / 3 - 1;
            const float there = grid.getDepth(x + offX, z + offZ);
            depths += there * (float)((2 - std::abs(offX)) * (2 - std::abs(offZ))) / 16.0f;
            around += there > THIN ? grid.getGround(x + offX, z + offZ) + there : 0.0f;
            wet += there > THIN ? 1 : 0;
        }
        CORE_ASSERT(std::isfinite(depths));
        const bool isHole = depth <= THIN && wet > 5; // Only for a moment
        if (depth <= THIN && !isHole)
        {
            // Just under the ground where it's dry, so that the ground cuts the water off rather than the grid
            return { wet > 0 ? std::min(low - 0.004f, around / (float)wet) : low - 0.03f, 0.0f };
        }
        const float level = isHole ? around / (float)wet : low + depth;
        const float high = std::max(std::lerp(low + depths, level, std::clamp(depths / DEEP, 0.0f, 1.0f)), low + THIN);
        return { high, high - low };
    }

    void WaterShape::show(const WaterSurface& water)
    {
        CORE_ASSERT(mShown.size() == (std::size_t)mAcross * (std::size_t)mAcross);
        parallelFor(mAcross, [this, &water](int first, int end)
        {
            for (int i = first * mAcross; i < end * mAcross; i++)
            {
                mShown[(std::size_t)i] = showCell(water, i % mAcross, i / mAcross);
            }
        }, ROWS_AT_ONCE);
    }

    Vector2 WaterShape::findSlopes(int x, int z, float cell) const
    {
        const Vector2 none{}; // Dry past the edges, so that slopes there are only from what's inside
        const Vector2 here = getShown(x, z);
        CORE_ASSERT(x >= 0 && z >= 0 && x < mAcross && z < mAcross);
        return { findSlope(x > 0 ? getShown(x - 1, z) : none, here, x + 1 < mAcross ? getShown(x + 1, z) : none, cell),
                 findSlope(z > 0 ? getShown(x, z - 1) : none, here, z + 1 < mAcross ? getShown(x, z + 1) : none, cell) };
    }

    void WaterShape::makeRow(const WaterSurface& water, float deepest, int z)
    {
        const WaterGrid& grid = *water.getGrid();
        const float cell = water.getCell();
        const bool isSea = water.getSettings().isSea;
        CORE_ASSERT(z >= 0 && z < mAcross);
        for (int x = 0; x < mAcross; x++)
        {
            const Vector2 here = getShown(x, z);
            const float away = (float)std::min({ x, z, mAcross - 1 - x, mAcross - 1 - z }) * cell;
            const float past = isSea ? (1.0f - smoothen(0.0f, FADES * (float)mAcross * cell, away)) * std::clamp(here.y / 0.4f, 0.0f, 1.0f) : 0.0f;
            const float slows = 1.0f - past; // Out there no drift is known
            const Vector2 place = water.findPlace(x, z);
            const Vector4 drift = grid.getDrift(x, z);
            const float depth = std::lerp(here.y, std::max(here.y, deepest), past * past * past);
            const float gone = water.findFaded(place);
            const float covered = water.findCovered(place);
            mCorners[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] =
                makeCorner({ place.x, here.x + LIFTS * (gone * (1.0f - gone) - covered), place.y }, depth, findSlopes(x, z, cell), grid.getFoam(x, z), grid.getSpeed(x, z) * slows, { drift.x * slows, drift.y * slows, drift.z * slows, drift.w * slows }, (1.0f - gone) * (1.0f - covered));
        }
    }

    Vector2 WaterShape::getOnSide(int side, int along, int inwards) const
    {
        const int last = mAcross - 1;
        CORE_ASSERT(along >= 0 && along <= last && inwards >= 0 && inwards <= last);
        switch (side)
        {
        case 0:
            return getShown(along, inwards);
        case 1:
            return getShown(last - inwards, along);
        case 2:
            return getShown(along, last - inwards);
        default:
            return getShown(inwards, along);
        }
    }

    void WaterShape::readEdge(int side, float evened, std::span<Vector2> along) const
    {
        constexpr int LOOKS = 4;
        const int last = mAcross - 1;
        CORE_ASSERT(along.size() == (std::size_t)mAcross);
        for (int i = 0; i <= last; i++)
        {
            const float reach = std::min(evened, (float)std::min(i, last - i)); // Not past corners, where two sides meet
            Vector2 sum{};
            for (int j = -LOOKS; j <= LOOKS; j++)
            {
                const float at = (float)i + reach * (float)j / (float)LOOKS;
                const int low = std::clamp((int)at, 0, last);
                const Vector2 one = getOnSide(side, low, 0);
                const Vector2 other = getOnSide(side, std::min(low + 1, last), 0);
                const float share = at - (float)low;
                const float depth = std::lerp(one.y, other.y, share);
                const float weight = (float)(LOOKS + 1 - std::abs(j)) / (float)((LOOKS + 1) * (LOOKS + 1));
                sum += Vector2{ std::lerp(one.x, other.x, share), depth > 0.0f ? depth : -1000.0f } * weight;
            }
            along[(std::size_t)i] = sum;
        }
    }

    float WaterShape::findWide(int ring, float cell, float reach, float furthest)
    {
        const float first = 1.0f + cell / reach * (std::pow(GROWS, (float)std::min(ring, FINE)) - 1.0f) / (GROWS - 1.0f);
        const float outwards = (float)std::max(ring - FINE, 0) / (float)(RINGS - 1 - FINE);
        CORE_ASSERT(reach > 0.0f);
        return first * std::pow(std::max(furthest / first, 1.0f), outwards * outwards * 0.4f + outwards * 0.6f);
    }

    void WaterShape::makeRing(const WaterSurface& water, float deepest, float furthest, int side, int ring)
    {
        const float cell = water.getCell();
        const float last = (float)(mAcross - 1);
        const float reach = 0.5f * last * cell;
        const float wide = findWide(ring, cell, reach, furthest);
        const float apart = reach * (findWide(ring + 1, cell, reach, furthest) - wide);
        const Vector2 way = water.getSettings().way;
        const std::span<Vector2> edge = std::span<Vector2>(mEdges).subspan((std::size_t)(side * RINGS + ring) * (std::size_t)mAcross, (std::size_t)mAcross);
        readEdge(side, ring == 0 ? 0.0f : 1.5f * apart / cell, edge);
        const bool isAlongX = side % 2 == 0;
        const float outwards = side == 0 || side == 3 ? -1.0f : 1.0f;
        const float past = smoothen(0.0f, 1.0f, (wide - 1.0f) / GOES_ON);
        CORE_ASSERT(side >= 0 && side < 4);
        for (int i = 0; i < mAcross; i++)
        {
            // Sides 2 and 3 go the other way around, so that all of them face up
            const int own = side < 2 ? i : mAcross - 1 - i;
            const float along = ((float)own / last * 2.0f - 1.0f) * reach * wide;
            const Vector2 inside = isAlongX ? water.findPlace(own, side == 0 ? 0 : mAcross - 1) : water.findPlace(side == 3 ? 0 : mAcross - 1, own);
            const Vector2 place = ring == 0 ? inside : isAlongX ? Vector2{ along, outwards * reach * wide } : Vector2{ outwards * reach * wide, along };
            const float at = dot(place, way);
            const Vector2 sea = findSea(water, at, apart);
            const float to = std::clamp(along / cell + 0.5f * last, 0.0f, last);
            const int low = std::min((int)to, mAcross - 2);
            const float share = to - (float)low;
            const Vector2 one = edge[(std::size_t)low];
            const Vector2 other = edge[(std::size_t)low + 1];
            const Vector2 near = one * (1.0f - share) + other * share;
            const Vector2 behind = getOnSide(side, (int)std::lround(to), 1);
            const float slope = (other.x - one.x) / cell;
            const float slopeOut = (near.x - behind.x) / cell / (1.0f + (wide - 1.0f) * reach) * outwards;
            const bool isMet = std::min({ one.y, other.y, behind.y }) > 0.0f;
            const float open = isMet ? past : 1.0f;
            const float looksDeep = isMet ? std::max(near.y, deepest * std::clamp(near.y / 0.4f, 0.0f, 1.0f)) : deepest;
            const float height = ring == 0 ? getOnSide(side, own, 0).x : std::lerp(near.x, sea.x, open) - water.findUnder(place, apart);
            const Vector2 slopes = isAlongX ? Vector2{ slope, slopeOut } : Vector2{ slopeOut, slope };
            mFarCorners[(std::size_t)(side * RINGS + ring) * (std::size_t)mAcross + (std::size_t)i] =
                makeCorner({ place.x, height, place.y }, std::lerp(looksDeep, deepest, std::clamp((wide - 1.0f) / 0.2f, 0.0f, 1.0f)), slopes * (1.0f - open) + way * (sea.y * open), 0.0f, {}, {});
        }
    }

    void WaterShape::make(const WaterSurface& water, float deepest, float furthest)
    {
        CORE_ASSERT(water.getGrid() != nullptr);
        CORE_ASSERT(furthest > 1.0f);
        const CostPart part("Water's shape", CostPart::Of::PROCESSOR);
        mAcross = water.getAcross();
        const std::size_t cells = (std::size_t)mAcross * (std::size_t)mAcross;
        mShown.resize(cells);
        mCorners.resize(cells);
        show(water);
        parallelFor(mAcross, [this, &water, deepest](int first, int end)
        {
            for (int z = first; z < end; z++)
            {
                makeRow(water, deepest, z);
            }
        }, ROWS_AT_ONCE);
        mFarCorners.resize(water.getSettings().isSea ? (std::size_t)(4 * RINGS) * (std::size_t)mAcross : 0);
        mEdges.resize(mFarCorners.size());
        parallelFor(mFarCorners.empty() ? 0 : 4 * RINGS, [this, &water, deepest, furthest](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                makeRing(water, deepest, furthest, i / RINGS, i % RINGS);
            }
        }, 8);
    }
}
