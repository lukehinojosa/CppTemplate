#include "Wrap.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <span>

#include "core/Assert.h"

using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr std::size_t MOST_PLACES = 6000000; // On the grid, which is plenty for anything sensible

        struct Grid
        {
            Vector3 origin{};
            float cell = 0.01f;
            std::array<int, 3> counts{}; // Places along each axis
            std::vector<float> distances;

            std::size_t index(int x, int y, int z) const { return ((std::size_t)z * (std::size_t)counts[1] + (std::size_t)y) * (std::size_t)counts[0] + (std::size_t)x; }
            std::size_t cellIndex(int x, int y, int z) const
            {
                return ((std::size_t)z * (std::size_t)(counts[1] - 1) + (std::size_t)y) * (std::size_t)(counts[0] - 1) + (std::size_t)x;
            }
            Vector3 place(int x, int y, int z) const { return origin + Vector3{ (float)x, (float)y, (float)z } * cell; }
        };

        Grid measureGrid(const BodyField& field, float cell)
        {
            Grid grid;
            const engine::Box bounds = field.getBounds();
            const Vector3 size = bounds.highest - bounds.lowest;
            grid.cell = std::max(cell, std::cbrt(size.x * size.y * size.z / (float)MOST_PLACES));
            grid.origin = bounds.lowest;
            grid.counts = { (int)std::ceil(size.x / grid.cell) + 2, (int)std::ceil(size.y / grid.cell) + 2, (int)std::ceil(size.z / grid.cell) + 2 };
            grid.distances.resize((std::size_t)grid.counts[0] * (std::size_t)grid.counts[1] * (std::size_t)grid.counts[2]);
            CORE_ASSERT(grid.distances.size() <= MOST_PLACES * 2);
            BodyField::Nearby nearby;
            for (int z = 0; z < grid.counts[2]; z++)
            {
                for (int y = 0; y < grid.counts[1]; y++)
                {
                    const Vector3 from = grid.place(0, y, z);
                    field.findNearby(from, grid.place(grid.counts[0], y, z).x, 0.0f, nearby);
                    for (int x = 0; x < grid.counts[0]; x++)
                    {
                        grid.distances[grid.index(x, y, z)] = field.measure(grid.place(x, y, z), nearby);
                    }
                }
            }
            CORE_ASSERT(grid.cell > 0.0f);
            return grid;
        }

        // Where the surface crosses the edges of a cell, on average, or false when it doesn't go through it
        bool findMiddle(const Grid& grid, int x, int y, int z, Vector3& middle)
        {
            std::array<float, 8> corners{};
            for (int i = 0; i < 8; i++)
            {
                corners[(std::size_t)i] = grid.distances[grid.index(x + (i & 1), y + ((i >> 1) & 1), z + ((i >> 2) & 1))];
            }
            Vector3 total{};
            int crossings = 0;
            for (int i = 0; i < 8; i++)
            {
                for (int bit = 1; bit < 8; bit <<= 1)
                {
                    const int j = i | bit;
                    const float a = corners[(std::size_t)i];
                    const float b = corners[(std::size_t)j];
                    if (j == i || (a < 0.0f) == (b < 0.0f))
                    {
                        continue;
                    }
                    const float share = a / (a - b);
                    const Vector3 from = { (float)(i & 1), (float)((i >> 1) & 1), (float)((i >> 2) & 1) };
                    const Vector3 to = { (float)(j & 1), (float)((j >> 1) & 1), (float)((j >> 2) & 1) };
                    total += engine::lerp(from, to, share);
                    crossings++;
                }
            }
            CORE_ASSERT(crossings <= 12);
            middle = grid.place(x, y, z) + total * (grid.cell / (float)std::max(crossings, 1));
            return crossings > 0;
        }

        // A corner in every cell the surface goes through, put right on it
        void placeCorners(const BodyField& field, const Grid& grid, std::vector<int>& corners, Wrapped& wrapped)
        {
            corners.assign((std::size_t)(grid.counts[0] - 1) * (std::size_t)(grid.counts[1] - 1) * (std::size_t)(grid.counts[2] - 1), -1);
            BodyField::Nearby nearby;
            for (int z = 0; z + 1 < grid.counts[2]; z++)
            {
                for (int y = 0; y + 1 < grid.counts[1]; y++)
                {
                    // Corners move at most a cell, and normals look a cell and a half further
                    field.findNearby(grid.place(0, y, z), grid.place(grid.counts[0], y, z).x, grid.cell * 4.0f, nearby);
                    for (int x = 0; x + 1 < grid.counts[0]; x++)
                    {
                        Vector3 place{};
                        if (!findMiddle(grid, x, y, z, place))
                        {
                            continue;
                        }
                        const Vector3 normal = field.findNormal(place, grid.cell * 0.5f, nearby);
                        const float off = std::clamp(field.measure(place, nearby), -grid.cell, grid.cell);
                        place -= normal * off;
                        corners[grid.cellIndex(x, y, z)] = (int)wrapped.positions.size();
                        wrapped.positions.push_back(place);
                        wrapped.normals.push_back(field.findNormal(place, grid.cell * 1.5f, nearby));
                    }
                }
            }
            CORE_ASSERT(wrapped.positions.size() == wrapped.normals.size());
            CORE_ASSERT(wrapped.positions.size() < 0x7fffffff);
        }

        // Two triangles across the four cells around an edge that the surface goes through
        void addQuad(const std::array<int, 4>& quad, bool isOutward, Wrapped& wrapped)
        {
            if (std::find(quad.begin(), quad.end(), -1) != quad.end())
            {
                return;
            }
            std::array<std::uint32_t, 4> c = { (std::uint32_t)quad[0], (std::uint32_t)quad[1], (std::uint32_t)quad[2], (std::uint32_t)quad[3] };
            if (!isOutward)
            {
                std::swap(c[1], c[3]);
            }
            const std::vector<Vector3>& at = wrapped.positions;
            // Across the shorter way, which keeps the triangles from folding
            const bool isFirstShorter = distance(at[c[0]], at[c[2]]) <= distance(at[c[1]], at[c[3]]);
            const std::array<std::uint32_t, 6> corners = isFirstShorter ? std::array<std::uint32_t, 6>{ c[0], c[1], c[2], c[0], c[2], c[3] }
                                                                        : std::array<std::uint32_t, 6>{ c[0], c[1], c[3], c[1], c[2], c[3] };
            wrapped.indices.insert(wrapped.indices.end(), corners.begin(), corners.end());
            CORE_ASSERT(wrapped.indices.size() % 3 == 0);
        }

        void joinCorners(const Grid& grid, const std::vector<int>& corners, Wrapped& wrapped)
        {
            const std::array<std::array<int, 3>, 3> axes = { { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } } };
            CORE_ASSERT(!corners.empty());
            for (int z = 1; z + 1 < grid.counts[2]; z++)
            {
                for (int y = 1; y + 1 < grid.counts[1]; y++)
                {
                    for (int x = 1; x + 1 < grid.counts[0]; x++)
                    {
                        const bool isInside = grid.distances[grid.index(x, y, z)] < 0.0f;
                        for (std::size_t a = 0; a < 3; a++)
                        {
                            const std::array<int, 3>& way = axes[a];
                            if ((grid.distances[grid.index(x + way[0], y + way[1], z + way[2])] < 0.0f) == isInside)
                            {
                                continue;
                            }
                            // The four cells around that edge, anticlockwise about it
                            const std::array<int, 3>& u = axes[(a + 1) % 3];
                            const std::array<int, 3>& v = axes[(a + 2) % 3];
                            std::array<int, 4> quad{};
                            const std::array<std::array<int, 2>, 4> steps = { { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } } };
                            for (std::size_t i = 0; i < 4; i++)
                            {
                                const int du = steps[i][0] - 1;
                                const int dv = steps[i][1] - 1;
                                quad[i] = corners[grid.cellIndex(x + u[0] * du + v[0] * dv, y + u[1] * du + v[1] * dv, z + u[2] * du + v[2] * dv)];
                            }
                            addQuad(quad, isInside, wrapped);
                        }
                    }
                }
            }
            CORE_ASSERT(wrapped.indices.size() % 3 == 0);
        }
    }

    Wrapped wrap(const BodyField& field, float cell)
    {
        CORE_ASSERT(cell > 0.0f);
        const Grid grid = measureGrid(field, cell);
        std::vector<int> corners;
        Wrapped wrapped;
        placeCorners(field, grid, corners, wrapped);
        joinCorners(grid, corners, wrapped);
        CORE_ASSERT(!wrapped.indices.empty());
        return wrapped;
    }
}
