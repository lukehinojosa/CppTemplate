#include "engine/GroundHollow.h"

#include <algorithm>
#include <array>
#include <functional>
#include <queue>
#include <utility>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr std::size_t MOST_LOOKED_AT = 100000; // Points, which is a lake 80 metres across at 0.25 metres
        constexpr float RUNS_OFF = 0.15f; // Metres below the edge, where it's on its way down for certain
        constexpr std::array<GroundPoint, 4> BESIDE = { { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } } };

        // Which points of a ground were looked at
        class Seen
        {
        public:
            explicit Seen(const PaintedGround& land) : mArea(land.getArea()), mSeen((std::size_t)(land.getAcross() + 1) * (std::size_t)(land.getAcross() + 1), 0)
            {
                CORE_ASSERT(!mArea.isEmpty());
            }
            // False when it was already, or is past the edge
            [[nodiscard]] bool add(GroundPoint point)
            {
                if (!mArea.has(point))
                {
                    return false;
                }
                const int across = mArea.highest.x - mArea.lowest.x + 1;
                CORE_ASSERT(across > 1);
                return std::exchange(mSeen[(std::size_t)(point.z - mArea.lowest.z) * (std::size_t)across + (std::size_t)(point.x - mArea.lowest.x)], (std::uint8_t)1) == 0;
            }
            [[nodiscard]] bool isAtEdge(GroundPoint point) const { return point.x == mArea.lowest.x || point.x == mArea.highest.x || point.z == mArea.lowest.z || point.z == mArea.highest.z; }

        private:
            GroundArea mArea;
            std::vector<std::uint8_t> mSeen;
        };
    }

    float findBrim(const PaintedGround& land, GroundPoint from)
    {
        struct Next
        {
            float height = 0.0f;
            GroundPoint point{};
            bool operator>(const Next& other) const { return height > other.height; }
        };
        const float start = land.getHeight(from);
        Seen seen(land);
        std::priority_queue<Next, std::vector<Next>, std::greater<Next>> next; // The lowest comes first, as water goes there first
        seen.add(from) ? next.push({ start, from }) : void();
        float level = start;
        for (std::size_t i = 0; i < MOST_LOOKED_AT && !next.empty(); i++)
        {
            const Next here = next.top();
            next.pop();
            if (level > start && here.height < level - RUNS_OFF)
            {
                CORE_ASSERT(level >= start);
                return level;
            }
            level = std::max(level, here.height);
            if (seen.isAtEdge(here.point))
            {
                return level;
            }
            for (const GroundPoint by : BESIDE)
            {
                const GroundPoint point = { here.point.x + by.x, here.point.z + by.z };
                seen.add(point) ? next.push({ land.getHeight(point), point }) : void();
            }
        }
        CORE_ASSERT(level >= start);
        return start; // Too large to be called one
    }

    bool GroundHollow::has(GroundPoint point) const
    {
        if (!area.has(point))
        {
            return false;
        }
        const std::size_t at = (std::size_t)(point.z - area.lowest.z) * (std::size_t)(area.highest.x - area.lowest.x + 1) + (std::size_t)(point.x - area.lowest.x);
        CORE_ASSERT(at < covered.size());
        return covered[at] != 0;
    }

    GroundHollow fillHollow(const PaintedGround& land, GroundPoint from, float level)
    {
        GroundHollow hollow;
        Seen seen(land);
        std::vector<GroundPoint> all;
        land.getHeight(from) < level && seen.add(from) ? all.push_back(from) : void();
        for (std::size_t i = 0; i < all.size() && all.size() < MOST_LOOKED_AT; i++)
        {
            const GroundPoint here = all[i];
            hollow.area = hollow.area.join({ here, here });
            for (const GroundPoint by : BESIDE)
            {
                const GroundPoint point = { here.x + by.x, here.z + by.z };
                seen.add(point) && land.getHeight(point) < level ? all.push_back(point) : void();
            }
        }
        if (all.empty() || all.size() >= MOST_LOOKED_AT)
        {
            return {};
        }
        const int across = hollow.area.highest.x - hollow.area.lowest.x + 1;
        hollow.covered.assign((std::size_t)across * (std::size_t)(hollow.area.highest.z - hollow.area.lowest.z + 1), 0);
        for (const GroundPoint point : all)
        {
            hollow.covered[(std::size_t)(point.z - hollow.area.lowest.z) * (std::size_t)across + (std::size_t)(point.x - hollow.area.lowest.x)] = 1;
        }
        CORE_ASSERT(hollow.has(from));
        return hollow;
    }
}
