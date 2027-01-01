#include "WaterSand.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/FrameCosts.h>

namespace objects
{
    using engine::GroundPoint;
    using engine::LooseSand;
    using engine::Vector2;
    using engine::WaterSurface;

    namespace
    {
        constexpr float UNDER = 0.004f; // Metres, from where on it counts as under water
        constexpr float FROM = 0.35f; // Metres a second, as slower water carries nothing
        constexpr float CARRIES = 0.0015f; // Square metres a second, one metre a second faster than that
        constexpr float DEEP_ENOUGH = 0.02f; // Metres, as thinner water carries less
        constexpr float ROLLS = 2.0f; // How much a slope turns where it goes, as grains roll down
        constexpr float LONGEST = 0.5f; // Seconds at a time
    }

    void WaterSand::clear()
    {
        mNews = -1;
        mNext = 0;
        mRound = 0.0f;
        mLastRound = 0.0f;
        CORE_ASSERT(mNext == 0);
    }

    bool WaterSand::findUnder(const WaterSurface& water, const LooseSand& sand, GroundPoint tile, Vector2 middle, Under& under) const
    {
        const float half = 0.5f * (float)(water.getAcross() - 1);
        const auto find = [&water, &sand, half](int point, float from) { return (int)std::lround(std::clamp(((float)point * sand.getCell() - from) / water.getCell() + half, -2.0f, (float)water.getAcross() + 1.0f)); };
        const GroundPoint low = { find(tile.x * LooseSand::TILE, middle.x), find(tile.z * LooseSand::TILE, middle.y) };
        const GroundPoint high = { find((tile.x + 1) * LooseSand::TILE, middle.x), find((tile.z + 1) * LooseSand::TILE, middle.y) };
        CORE_ASSERT(high.x >= low.x && high.z >= low.z);
        under = {};
        if (!water.isWet(low, std::max({ high.x - low.x, high.z - low.z, 1 })))
        {
            return false;
        }
        for (int z = 0; z < LooseSand::TILE; z++)
        {
            const int row = find(tile.z * LooseSand::TILE + z, middle.y);
            int last = -10;
            bool isUnder = false;
            for (int x = 0; x < LooseSand::TILE; x++)
            {
                const int column = find(tile.x * LooseSand::TILE + x, middle.x);
                if (column != last)
                {
                    const WaterSurface::Spot spot = water.read(column, row);
                    isUnder = spot.depth > UNDER;
                    under.fastest = isUnder ? std::max(under.fastest, length(spot.flow)) : under.fastest;
                    last = column;
                }
                under.spots[LooseSand::findPlace(x, z, LooseSand::TILE)] = isUnder;
            }
        }
        return under.spots.any();
    }

    bool WaterSand::carry(const WaterSurface& water, LooseSand& sand, std::size_t which, Vector2 middle, const LooseSand::Spots& under, float seconds)
    {
        const GroundPoint tile = sand.getTile(which).place;
        const LooseSand::Grains grains = *sand.getTile(which).pGrains; // As they were, whatever comes along meanwhile
        LooseSand::Heights heights{};
        sand.readAround(which, heights);
        const float each = CARRIES * std::min(seconds, LONGEST) / sand.getCell();
        CORE_ASSERT(seconds >= 0.0f);
        CORE_ASSERT(sand.getCell() > 0.0f);
        bool isAny = false;
        for (std::size_t i = 0; i < under.size(); i++)
        {
            if (!under[i] || grains[i].moved <= LooseSand::LEAST_MOVED)
            {
                continue;
            }
            const GroundPoint point = { tile.x * LooseSand::TILE + (int)i % LooseSand::TILE, tile.z * LooseSand::TILE + (int)i / LooseSand::TILE };
            const WaterSurface::Spot spot = water.readAt({ (float)point.x * sand.getCell() - middle.x, (float)point.z * sand.getCell() - middle.y });
            const float speed = length(spot.flow);
            if (speed > FROM)
            {
                const float faster = speed - FROM;
                const float amount = each * faster * faster * std::min(spot.depth / DEEP_ENOUGH, 1.0f);
                const std::size_t at = LooseSand::findPlace((int)i % LooseSand::TILE + 1, (int)i / LooseSand::TILE + 1, LooseSand::AROUND);
                const Vector2 slope = Vector2{ heights[at + 1] - heights[at - 1], heights[at + LooseSand::AROUND] - heights[at - LooseSand::AROUND] } / (2.0f * sand.getCell());
                isAny = sand.wash(point, (spot.flow / speed - slope * ROLLS) * amount) > 0.0f || isAny;
            }
        }
        return isAny;
    }

    void WaterSand::step(const WaterSurface& water, LooseSand& sand, Vector2 middle, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mRound += dt;
        if (!water.isStarted() || water.getNews() == mNews || sand.getTileCount() == 0)
        {
            return;
        }
        const engine::CostPart part("Water on sand", engine::CostPart::Of::PROCESSOR);
        mNews = water.getNews();
        const std::size_t count = sand.getTileCount(); // As sliding may add some later
        const std::size_t most = std::min(count, std::max((std::size_t)LEAST_TILES, count / LEAST_TURNS + 1));
        int looked = 0;
        int carried = 0;
        for (std::size_t i = 0; i < most && looked < MOST_TILES && carried < MOST_CARRIED; i++)
        {
            if (mNext >= count)
            {
                mNext = 0;
                mLastRound = std::exchange(mRound, 0.0f);
            }
            Under under;
            const GroundPoint tile = sand.getTile(mNext).place;
            const bool isUnder = findUnder(water, sand, tile, middle, under);
            sand.soak(mNext, under.spots);
            if (isUnder)
            {
                carried += under.fastest > FROM && carry(water, sand, mNext, middle, under.spots, mLastRound) ? 1 : 0;
                looked++;
            }
            mNext++;
        }
        CORE_ASSERT(mNext <= count);
    }
}
