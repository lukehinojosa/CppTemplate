#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "Vec3.h"

namespace ai
{
    // Finds the few places near a point among very many, without allocating
    class PlaceGrid
    {
    public:
        PlaceGrid() = default;
        PlaceGrid(std::span<const Vec3> places, float cellSize);

        // Calls visit(place number) for all within the distance, and some a little further
        template<typename Visit> void visitNear(Vec3 point, float distance, Visit visit) const
        {
            if (mBuckets.empty())
            {
                return;
            }
            const Cell low = findCell(point - Vec3{ distance, distance, distance });
            const Cell high = findCell(point + Vec3{ distance, distance, distance });
            for (int x = low.x; x <= high.x; x++)
            {
                for (int y = low.y; y <= high.y; y++)
                {
                    for (int z = low.z; z <= high.z; z++)
                    {
                        visitCell({ x, y, z }, visit);
                    }
                }
            }
        }

    private:
        struct Cell
        {
            int x = 0;
            int y = 0;
            int z = 0;

            bool operator==(const Cell& o) const = default;
        };

        template<typename Visit> void visitCell(const Cell& cell, Visit& visit) const
        {
            for (int i = mBuckets[getBucket(cell)]; i >= 0; i = mNext[(std::size_t)i])
            {
                if (mCells[(std::size_t)i] == cell) // Others can share its bucket
                {
                    visit(i);
                }
            }
        }

        Cell findCell(const Vec3& point) const
        {
            return { (int)std::floor(point.x / mCellSize), (int)std::floor(point.y / mCellSize), (int)std::floor(point.z / mCellSize) };
        }

        std::size_t getBucket(const Cell& cell) const
        {
            const std::uint32_t mixed = (std::uint32_t)cell.x * 73856093u ^ (std::uint32_t)cell.y * 19349663u ^ (std::uint32_t)cell.z * 83492791u;
            return (std::size_t)mixed & (mBuckets.size() - 1);
        }

        float mCellSize = 1.0f;
        std::vector<int> mBuckets; // The first place in each, or -1
        std::vector<int> mNext; // After each place, in the same bucket
        std::vector<Cell> mCells; // Of each place
    };
}
