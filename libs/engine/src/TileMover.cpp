#include "engine/TileMover.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "engine/Tilemap.h"

namespace engine
{
    namespace
    {
        constexpr float TOUCHING = 0.01f; // Pixels, so being beside something isn't being inside it
        constexpr int MOST_PIECES = 64;
    }

    void TileMover::move(const Tilemap& map, float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(size.x > 0.0f && size.y > 0.0f))
        {
            return;
        }
        mWasOnGround = mIsOnGround;
        mIsOnGround = false;
        mHasHitHead = false;
        mWall = 0;
        // In pieces of less than half a tile, so nothing is jumped over
        const Vector2 way = velocity * dt;
        const float half = (float)std::min(map.getTileWidth(), map.getTileHeight()) * 0.49f;
        const int pieces = std::clamp((int)std::ceil(std::max(std::abs(way.x), std::abs(way.y)) / half), 1, MOST_PIECES);
        for (int i = 0; i < pieces; i++)
        {
            if (velocity.x != 0.0f)
            {
                moveAcross(map, way.x / (float)pieces);
            }
            moveUpDown(map, velocity.y != 0.0f ? way.y / (float)pieces : 0.0f);
        }
    }

    void TileMover::moveAcross(const Tilemap& map, float step)
    {
        position.x += step;
        const int side = step < 0.0f ? -1 : 1;
        const float edge = position.x + (float)side * size.x / 2.0f;
        const ai::GridPoint top = map.getCell({ edge - (float)side * TOUCHING, position.y - size.y + TOUCHING });
        const ai::GridPoint bottom = map.getCell({ edge - (float)side * TOUCHING, position.y - TOUCHING });
        // On a slope their feet can be lower than the blocks it leads up to or down from
        const float allowance = mIsOnSlope ? size.x / 2.0f + 1.0f : 0.0f;
        CORE_ASSERT(top.y <= bottom.y);
        for (int y = top.y; y <= bottom.y; y++)
        {
            const Rectangle cell = map.getCellArea(bottom.x, y);
            if (map.getShape(bottom.x, y).isBlock() && cell.y < position.y - allowance - TOUCHING)
            {
                position.x = side > 0 ? cell.x - size.x / 2.0f : cell.x + cell.width + size.x / 2.0f;
                velocity.x = 0.0f;
                mWall = side;
                return;
            }
        }
        CORE_ASSERT(std::isfinite(position.x));
    }

    bool TileMover::standOnSlope(const Tilemap& map, float reach)
    {
        CORE_ASSERT(reach >= 0.0f);
        const ai::GridPoint feet = map.getCell({ position.x, position.y - TOUCHING });
        // The one above too, as it may have gone under a steep one
        for (int y = feet.y - 1; y <= feet.y + 1; y++)
        {
            const TileShape shape = map.getShape(feet.x, y);
            if (!shape.isSlope())
            {
                continue;
            }
            const Rectangle cell = map.getCellArea(feet.x, y);
            const float across = std::clamp((position.x - cell.x) / cell.width, 0.0f, 1.0f);
            const float ground = cell.y + cell.height * (1.0f - lerp(shape.left, shape.right, across));
            const float under = position.y - ground;
            CORE_ASSERT(std::isfinite(ground));
            if (under >= -reach && under <= cell.height)
            {
                position.y = ground;
                velocity.y = 0.0f;
                mIsOnGround = true;
                return true;
            }
        }
        return false;
    }

    void TileMover::moveUpDown(const Tilemap& map, float step)
    {
        const float before = position.y;
        position.y += step;
        const float left = position.x - size.x / 2.0f + TOUCHING;
        const float right = position.x + size.x / 2.0f - TOUCHING;
        CORE_ASSERT(right > left);
        if (step < 0.0f)
        {
            mIsOnSlope = false;
            const float head = position.y - size.y;
            for (int x = map.getCell({ left, head }).x; x <= map.getCell({ right, head }).x; x++)
            {
                const ai::GridPoint cell = map.getCell({ left, head });
                if (map.getShape(x, cell.y).isBlock())
                {
                    position.y = map.getCellArea(x, cell.y).y + (float)map.getTileHeight() + size.y;
                    velocity.y = 0.0f;
                    mHasHitHead = true;
                }
            }
            return;
        }
        // Sticks to the ground on the way down a slope, but not when it has just walked off a ledge
        const bool isFollowing = (mIsOnSlope || mWasOnGround) && velocity.y >= 0.0f;
        const float below = isFollowing && mIsOnSlope ? (float)map.getTileHeight() * 0.5f : TOUCHING;
        mIsOnSlope = standOnSlope(map, isFollowing ? (float)map.getTileHeight() * 0.5f : 0.0f);
        if (mIsOnSlope)
        {
            return;
        }
        const ai::GridPoint first = map.getCell({ left, position.y + below });
        for (int x = first.x; x <= map.getCell({ right, position.y }).x; x++)
        {
            const TileShape shape = map.getShape(x, first.y);
            const float ground = map.getCellArea(x, first.y).y;
            const bool isLanding = shape.isPlatform && !isDroppingThrough && before <= ground + TOUCHING;
            if ((shape.isBlock() || isLanding) && position.y >= ground - below)
            {
                position.y = ground;
                velocity.y = 0.0f;
                mIsOnGround = true;
                break;
            }
        }
        CORE_ASSERT(std::isfinite(position.y));
    }
}
