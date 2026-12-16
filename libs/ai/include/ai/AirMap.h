#pragma once

#include <cstdint>
#include <vector>

#include "NavMap.h"
#include "TriangleTree.h"

namespace ai
{
    // Everywhere with room for something round that flies or swims, inside a box. Like a SurfaceMap it's best made while
    // loading.
    class AirMap : public NavMap
    {
    public:
        AirMap() = default;
        // The cells are cubes this wide. It can fit through gaps about a cell wider than itself.
        AirMap(std::vector<Triangle> triangles, Vec3 lowest, Vec3 highest, float radius, float spacing);

        int getPlaceCount() const override { return (int)mLinksAt.size(); }
        Vec3 getPlace(int place) const override;
        Vec3 getUp(int) const override { return { 0.0f, 1.0f, 0.0f }; }
        void listLinks(int place, std::vector<NavLink>& links) const override;
        int findPlace(Vec3 point, float reach) const override;
        Footing findFooting(Vec3 point, Vec3 up) const override { return { point, up, true }; }
        Vec3 keepToGround(Vec3 way, Vec3) const override { return way; }
        bool hasRoom(const Footing& footing) const override { return !mTree.isTouched(footing.place, footing.place, mRadius); }

        // Whether there's room at a place. Those without aren't part of any path.
        [[nodiscard]] bool isOpen(int place) const { return mLinksAt[(std::size_t)place] != 0; }

    private:
        struct Cell
        {
            int x = 0;
            int y = 0;
            int z = 0;
        };

        void visitNear(Vec3 point, float distance, const std::function<void(int)>& visit) const override;
        Cell findCell(Vec3 point) const;
        [[nodiscard]] bool isInside(const Cell& cell) const;
        int getNumber(const Cell& cell) const { return (cell.y * mCounts.z + cell.z) * mCounts.x + cell.x; }
        Cell getCell(int place) const;
        void linkPlace(int place, const std::vector<bool>& hasSpace);

        TriangleTree mTree;
        Vec3 mLowest;
        Cell mCounts;
        std::vector<std::uint32_t> mLinksAt; // A bit for each of the 26 ways out of a cell
    };
}
