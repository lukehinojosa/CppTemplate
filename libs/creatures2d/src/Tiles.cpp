#include "creatures2d/Tiles.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "creatures2d/Points.h"

namespace creatures2d
{
    using engine::Rectangle;
    using engine::TileShape;
    using engine::Tilemap;
    using engine::Vector2;

    namespace
    {
        constexpr int MOST_SAMPLES = 512; // Along one line
        constexpr int MOST_CELLS = 48; // Across, looked through for a pole
        constexpr float PLATFORM_DEPTH = 0.3f; // Of a tile, how far down a platform's top can be met

        struct Push
        {
            Vector2 out{};
            float depth = 0.0f;
        };

        // How high the top of a slope is there
        float findSlopeTop(const TileShape& shape, Rectangle cell, float x)
        {
            const float along = std::clamp((x - cell.x) / cell.width, 0.0f, 1.0f);
            return cell.y + cell.height - (shape.left + (shape.right - shape.left) * along) * cell.height;
        }

        Vector2 findSlopeOut(const TileShape& shape, Rectangle cell)
        {
            const Vector2 along = { cell.width, (shape.left - shape.right) * cell.height };
            return engine::normalize(Vector2{ along.y, -along.x });
        }

        [[nodiscard]] bool isBlockAt(const Tilemap& map, int x, int y)
        {
            return map.getShape(x, y).isBlock();
        }

        // Out through a side that has nothing solid beyond it, so a row of blocks is as smooth as one long one
        Push pushFromBlock(const Tilemap& map, int x, int y, Vector2 at, float radius)
        {
            const Rectangle cell = map.getCellArea(x, y);
            const bool open[4] = { !isBlockAt(map, x - 1, y), !isBlockAt(map, x + 1, y), !isBlockAt(map, x, y - 1), !isBlockAt(map, x, y + 1) };
            const Vector2 nearest = { std::clamp(at.x, cell.x, cell.x + cell.width), std::clamp(at.y, cell.y, cell.y + cell.height) };
            const bool isBesideX = at.x < cell.x || at.x > cell.x + cell.width;
            const bool isBesideY = at.y < cell.y || at.y > cell.y + cell.height;
            const int sideX = at.x < cell.x + cell.width / 2.0f ? 0 : 1;
            const int sideY = at.y < cell.y + cell.height / 2.0f ? 2 : 3;
            const float depthX = sideX == 0 ? at.x - cell.x + radius : cell.x + cell.width - at.x + radius;
            const float depthY = sideY == 2 ? at.y - cell.y + radius : cell.y + cell.height - at.y + radius;
            const Vector2 outX = { sideX == 0 ? -1.0f : 1.0f, 0.0f };
            const Vector2 outY = { 0.0f, sideY == 2 ? -1.0f : 1.0f };
            CORE_ASSERT(cell.width > 0.0f && cell.height > 0.0f);
            if (!isBesideX && !isBesideY)
            {
                const bool useX = open[sideX] && (!open[sideY] || depthX < depthY);
                return useX ? Push{ outX, depthX } : open[sideY] ? Push{ outY, depthY } : Push{};
            }
            const Vector2 away = at - nearest;
            const float far = engine::length(away);
            if (far >= radius)
            {
                return {};
            }
            if (isBesideX && isBesideY && open[sideX] && open[sideY])
            {
                return { far > 1e-6f ? away / far : outY, radius - far };
            }
            const bool useX = isBesideX && open[sideX];
            const bool useY = isBesideY && open[sideY];
            CORE_ASSERT(far >= 0.0f);
            return useX ? Push{ outX, radius - std::abs(away.x) } : useY ? Push{ outY, radius - std::abs(away.y) } : Push{};
        }

        Push pushFromSlope(const TileShape& shape, Rectangle cell, Vector2 at, float radius)
        {
            CORE_ASSERT(radius >= 0.0f);
            if (at.x < cell.x || at.x > cell.x + cell.width || at.y > cell.y + cell.height + radius)
            {
                return {};
            }
            const Vector2 out = findSlopeOut(shape, cell);
            const Vector2 corner = { cell.x, cell.y + cell.height - shape.left * cell.height };
            const float above = engine::dot(at - corner, out);
            CORE_ASSERT(out.y < 0.0f);
            return above < radius ? Push{ out, radius - above } : Push{};
        }

        Push pushFromPlatform(const Point& point, Rectangle cell)
        {
            const float top = cell.y;
            const bool wasAbove = point.before.y + point.radius <= top + 1.0f;
            const bool isOver = point.at.x >= cell.x - point.radius * 0.3f && point.at.x <= cell.x + cell.width + point.radius * 0.3f;
            const float depth = point.at.y + point.radius - top;
            return point.canStand && wasAbove && isOver && depth > 0.0f ? Push{ { 0.0f, -1.0f }, depth } : Push{};
        }

        // Losing all of its speed into what it met, and some of it along that
        void applyPush(Point& point, const Push& push, float grip)
        {
            CORE_ASSERT(push.depth >= 0.0f);
            point.at += push.out * push.depth;
            Vector2 speed = point.at - point.before;
            const float into = engine::dot(speed, push.out);
            speed = (speed - push.out * into) * grip + push.out * std::max(into, 0.0f);
            point.before = point.at - speed;
            point.touching = engine::normalize(point.touching + push.out);
            CORE_ASSERT(std::isfinite(point.at.x) && std::isfinite(point.at.y));
        }

        Vector2 findOut(const Tilemap& map, Vector2 inside, Vector2 outside)
        {
            CORE_ASSERT(map.getTileWidth() > 0);
            const ai::GridPoint at = map.getCell(inside);
            const TileShape shape = map.getShape(at.x, at.y);
            const Rectangle cell = map.getCellArea(at.x, at.y);
            if (shape.isSlope() && outside.y < findSlopeTop(shape, cell, outside.x) + 1.0f)
            {
                return findSlopeOut(shape, cell);
            }
            if (!shape.isSolid)
            {
                return { 0.0f, -1.0f }; // A platform's top
            }
            const float pastX = std::max(cell.x - outside.x, outside.x - cell.x - cell.width);
            const float pastY = std::max(cell.y - outside.y, outside.y - cell.y - cell.height);
            CORE_ASSERT(cell.width > 0.0f);
            if (pastX > pastY)
            {
                return { outside.x < cell.x ? -1.0f : 1.0f, 0.0f };
            }
            return { 0.0f, outside.y < cell.y ? -1.0f : 1.0f };
        }
    }

    bool isSolidAt(const Tilemap& map, Vector2 at, Platforms platforms)
    {
        CORE_ASSERT(map.getTileWidth() > 0 && map.getTileHeight() > 0);
        const ai::GridPoint where = map.getCell(at);
        const TileShape shape = map.getShape(where.x, where.y);
        const Rectangle cell = map.getCellArea(where.x, where.y);
        if (shape.isBlock())
        {
            return true;
        }
        if (shape.isSlope())
        {
            return at.y >= findSlopeTop(shape, cell, at.x);
        }
        CORE_ASSERT(cell.height > 0.0f);
        return shape.isPlatform && platforms == Platforms::STAND && at.y >= cell.y && at.y <= cell.y + cell.height * PLATFORM_DEPTH;
    }

    bool castLine(const Tilemap& map, Vector2 from, Vector2 to, Platforms platforms, Hold& hit)
    {
        const float apart = engine::distance(from, to);
        const float stride = (float)std::min(map.getTileWidth(), map.getTileHeight()) * 0.25f;
        const int samples = std::clamp((int)std::ceil(apart / stride), 1, MOST_SAMPLES);
        CORE_ASSERT(stride > 0.0f);
        Vector2 free = from;
        for (int i = 1; i <= samples; i++)
        {
            const Vector2 at = engine::lerp(from, to, (float)i / (float)samples);
            if (!isSolidAt(map, at, platforms))
            {
                free = at;
                continue;
            }
            Vector2 inside = at;
            for (int half = 0; half < 8; half++)
            {
                const Vector2 middle = engine::lerp(free, inside, 0.5f);
                (isSolidAt(map, middle, platforms) ? inside : free) = middle;
            }
            hit = { free, findOut(map, inside, free), engine::Pole::NONE };
            return true;
        }
        CORE_ASSERT(samples >= 1);
        return false;
    }

    bool findPole(const Tilemap& map, Vector2 near, float reach, Hold& hit)
    {
        const int across = std::min((int)std::ceil(reach / (float)map.getTileWidth()), MOST_CELLS);
        const int down = std::min((int)std::ceil(reach / (float)map.getTileHeight()), MOST_CELLS);
        const ai::GridPoint middle = map.getCell(near);
        float best = reach;
        bool isFound = false;
        CORE_ASSERT(reach >= 0.0f);
        for (int y = middle.y - down; y <= middle.y + down; y++)
        {
            for (int x = middle.x - across; x <= middle.x + across; x++)
            {
                const engine::Pole pole = map.getShape(x, y).pole;
                if (pole == engine::Pole::NONE)
                {
                    continue;
                }
                const Rectangle cell = map.getCellArea(x, y);
                const bool isUp = pole == engine::Pole::UP;
                const Vector2 on = isUp ? Vector2{ cell.x + cell.width / 2.0f, std::clamp(near.y, cell.y, cell.y + cell.height) }
                                        : Vector2{ std::clamp(near.x, cell.x, cell.x + cell.width), cell.y + cell.height / 2.0f };
                const float far = engine::distance(on, near);
                if (far < best)
                {
                    best = far;
                    hit = { on, isUp ? Vector2{ 0.0f, -1.0f } : Vector2{ 1.0f, 0.0f }, pole };
                    isFound = true;
                }
            }
        }
        CORE_ASSERT(best <= reach);
        return isFound;
    }

    void touchTiles(const Tilemap& map, Point& point, float grip)
    {
        const ai::GridPoint low = map.getCell(point.at - Vector2{ point.radius, point.radius });
        const ai::GridPoint high = map.getCell(point.at + Vector2{ point.radius, point.radius });
        CORE_ASSERT(high.x - low.x < MOST_CELLS && high.y - low.y < MOST_CELLS);
        CORE_ASSERT(grip >= 0.0f && grip <= 1.0f);
        for (int y = low.y; y <= high.y; y++)
        {
            for (int x = low.x; x <= high.x; x++)
            {
                const TileShape shape = map.getShape(x, y);
                Push push;
                if (shape.isBlock())
                {
                    push = pushFromBlock(map, x, y, point.at, point.radius);
                }
                else if (shape.isSlope())
                {
                    push = pushFromSlope(shape, map.getCellArea(x, y), point.at, point.radius);
                }
                else if (shape.isPlatform)
                {
                    push = pushFromPlatform(point, map.getCellArea(x, y));
                }
                if (push.depth > 0.0f)
                {
                    applyPush(point, push, grip);
                }
            }
        }
    }

    void stopTunnelling(const Tilemap& map, Point& point)
    {
        const Vector2 way = point.at - point.before;
        const float stride = (float)std::min(map.getTileWidth(), map.getTileHeight()) * 0.3f;
        const float far = engine::length(way);
        CORE_ASSERT(stride > 0.0f);
        if (far < std::max(point.radius, stride))
        {
            return;
        }
        const int samples = std::min((int)std::ceil(far / stride), MOST_SAMPLES);
        const bool isFalling = way.y > 0.0f && point.canStand;
        for (int i = 1; i <= samples; i++)
        {
            const Vector2 at = engine::lerp(point.before, point.at, (float)i / (float)samples);
            const bool isStopped = isSolidAt(map, at) || (isFalling && isSolidAt(map, at + Vector2{ 0.0f, point.radius }, Platforms::STAND));
            if (isStopped)
            {
                point.at = engine::lerp(point.before, point.at, (float)(i - 1) / (float)samples);
                return;
            }
        }
        CORE_ASSERT(samples >= 1);
    }
}
