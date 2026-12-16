#include "ai/PlaceGrid.h"

#include <bit>

#include "core/Assert.h"

namespace ai
{
    PlaceGrid::PlaceGrid(std::span<const Vec3> places, float cellSize) : mCellSize(cellSize)
    {
        if (!CORE_ASSERT(cellSize > 0.0f) || places.empty())
        {
            return;
        }
        mBuckets.assign(std::bit_ceil(places.size()), -1);
        mNext.reserve(places.size());
        mCells.reserve(places.size());
        for (std::size_t i = 0; i < places.size(); i++)
        {
            mCells.push_back(findCell(places[i]));
            int& first = mBuckets[getBucket(mCells.back())];
            mNext.push_back(first);
            first = (int)i;
        }
        CORE_ASSERT(mNext.size() == places.size());
    }
}
