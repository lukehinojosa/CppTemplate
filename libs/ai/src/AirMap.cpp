#include "ai/AirMap.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "core/Assert.h"

namespace ai
{
    namespace
    {
        constexpr int WAYS = 27; // Every mix of -1, 0 and 1 in three directions. The middle one is staying put.
        constexpr int MOST_PLACES = 1 << 24;

        int countCells(float size, float spacing)
        {
            CORE_ASSERT(spacing > 0.0f);
            return std::clamp((int)std::ceil(size / spacing - 0.001f), 1, 4096);
        }
    }

    AirMap::AirMap(std::vector<Triangle> triangles, Vec3 lowest, Vec3 highest, float radius, float spacing)
        : mTree(std::move(triangles)), mLowest(lowest)
    {
        const Vec3 size = highest - lowest;
        if (!CORE_ASSERT(spacing > 0.0f && radius > 0.0f) || !CORE_ASSERT(size.x > 0.0f && size.y > 0.0f && size.z > 0.0f))
        {
            return;
        }
        mSpacing = spacing;
        mRadius = radius;
        mHeight = 0.0f;
        mCounts = { countCells(size.x, spacing), countCells(size.y, spacing), countCells(size.z, spacing) };
        const double cells = (double)mCounts.x * (double)mCounts.y * (double)mCounts.z;
        if (!CORE_ASSERT(cells <= (double)MOST_PLACES))
        {
            return;
        }
        mLinksAt.assign((std::size_t)cells, 0);
        std::vector<bool> hasSpace(mLinksAt.size());
        for (int i = 0; i < getPlaceCount(); i++)
        {
            hasSpace[(std::size_t)i] = hasRoom({ getPlace(i), {}, true });
        }
        for (int i = 0; i < getPlaceCount(); i++)
        {
            linkPlace(i, hasSpace);
        }
        startAreas();
    }

    AirMap::Cell AirMap::getCell(int place) const
    {
        CORE_ASSERT(place >= 0 && place < getPlaceCount());
        return { place % mCounts.x, place / mCounts.x / mCounts.z, place / mCounts.x % mCounts.z };
    }

    Vec3 AirMap::getPlace(int place) const
    {
        const Cell cell = getCell(place);
        return mLowest + Vec3{ (float)cell.x + 0.5f, (float)cell.y + 0.5f, (float)cell.z + 0.5f } * mSpacing;
    }

    AirMap::Cell AirMap::findCell(Vec3 point) const
    {
        const Vec3 place = (point - mLowest) / mSpacing;
        return { (int)std::floor(place.x), (int)std::floor(place.y), (int)std::floor(place.z) };
    }

    bool AirMap::isInside(const Cell& cell) const
    {
        return cell.x >= 0 && cell.y >= 0 && cell.z >= 0 && cell.x < mCounts.x && cell.y < mCounts.y && cell.z < mCounts.z;
    }

    void AirMap::linkPlace(int place, const std::vector<bool>& hasSpace)
    {
        CORE_ASSERT(hasSpace.size() == mLinksAt.size());
        if (!hasSpace[(std::size_t)place])
        {
            return;
        }
        // The other half of the ways are the same ones from the other end
        for (int way = WAYS / 2 + 1; way < WAYS; way++)
        {
            const Cell cell = getCell(place);
            const Cell next = { cell.x + way % 3 - 1, cell.y + way / 9 - 1, cell.z + way / 3 % 3 - 1 };
            if (!isInside(next) || !hasSpace[(std::size_t)getNumber(next)] || mTree.isTouched(getPlace(place), getPlace(getNumber(next)), mRadius))
            {
                continue;
            }
            mLinksAt[(std::size_t)place] |= 1u << way;
            mLinksAt[(std::size_t)getNumber(next)] |= 1u << (WAYS - 1 - way);
        }
    }

    void AirMap::listLinks(int place, std::vector<NavLink>& links) const
    {
        const Cell cell = getCell(place);
        const std::uint32_t ways = mLinksAt[(std::size_t)place];
        for (int way = 0; way < WAYS; way++)
        {
            if ((ways >> way & 1u) == 0)
            {
                continue;
            }
            const Cell step = { way % 3 - 1, way / 9 - 1, way / 3 % 3 - 1 };
            const Cell next = { cell.x + step.x, cell.y + step.y, cell.z + step.z };
            CORE_ASSERT(isInside(next));
            const float length = std::sqrt((float)(step.x * step.x + step.y * step.y + step.z * step.z)) * mSpacing;
            CORE_ASSERT(length > 0.0f);
            links.push_back({ getNumber(next), length, -1 });
        }
    }

    void AirMap::visitNear(Vec3 point, float distance, const std::function<void(int)>& visit) const
    {
        CORE_ASSERT(distance >= 0.0f);
        const Vec3 around = { distance, distance, distance };
        const Cell low = findCell(point - around);
        const Cell high = findCell(point + around);
        for (int y = std::max(low.y, 0); y <= std::min(high.y, mCounts.y - 1); y++)
        {
            for (int z = std::max(low.z, 0); z <= std::min(high.z, mCounts.z - 1); z++)
            {
                for (int x = std::max(low.x, 0); x <= std::min(high.x, mCounts.x - 1); x++)
                {
                    visit(getNumber({ x, y, z }));
                }
            }
        }
        CORE_ASSERT(low.x <= high.x);
    }

    int AirMap::findPlace(Vec3 point, float reach) const
    {
        int nearest = -1;
        float least = reach * reach;
        const auto look = [this, point, &nearest, &least](int place)
        {
            const float away = (getPlace(place) - point).lengthSquared();
            if (isOpen(place) && away <= least)
            {
                nearest = place;
                least = away;
            }
        };
        visitNear(point, reach, std::cref(look));
        CORE_ASSERT(nearest < getPlaceCount());
        return nearest;
    }
}
