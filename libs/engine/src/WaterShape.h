#pragma once

#include <array>
#include <span>
#include <vector>

#include "engine/Color.h"
#include "engine/Math.h"

namespace engine
{
    class WaterGrid;
    class WaterSurface;

    // The corners that WaterSheet draws water from, for a WaterSurface on the processor. Elsewhere water_shown, water_mesh and
    // water_far.comp.hlsl make the same ones.
    class WaterShape
    {
    public:
        // As water_corner.hlsli has it
        struct Corner
        {
            Vector3 place{};
            float depth = 0.0f;
            Vector3 normal{ 0.0f, 1.0f, 0.0f };
            Color look = WHITE;
            Vector4 drift{};
        };
        static_assert(sizeof(Corner) == 48);

        static constexpr int RINGS = 22; // Of the sea past the edges

        // How deep the sea is there, and how far it goes next to how far the water does
        void make(const WaterSurface& water, float deepest, float furthest);
        // One for each cell, row by row
        std::span<const Corner> getCorners() const { return mCorners; }
        // For each of the four sides, one ring after the other
        std::span<const Corner> getFarCorners() const { return mFarCorners; }

    private:
        // How far out a ring is, next to how far the water goes
        static float findWide(int ring, float cell, float reach, float furthest);
        void show(const WaterSurface& water);
        // A breaking wave falls over forwards, so what's in front of a steep one lies under its foam. How high that is.
        float findFallen(const WaterSurface& water, int x, int z, float high) const;
        Vector2 showCell(const WaterSurface& water, int x, int z) const;
        void makeRow(const WaterSurface& water, float deepest, int z);
        void makeRing(const WaterSurface& water, float deepest, float furthest, int side, int ring);
        // The water along a side, evened out over so many cells to each side
        void readEdge(int side, float evened, std::span<Vector2> along) const;
        Vector2 getShown(int x, int z) const { return mShown[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x]; }
        // Counted the way that water_far.comp.hlsl goes around
        Vector2 getOnSide(int side, int along, int inwards) const;
        // Foam at a cell, which comes down steep fronts from further up
        float tumble(const WaterGrid& grid, int x, int z, Vector2 slopes, float cell) const;
        float getFoamOnSide(const WaterSurface& water, int side, int along) const;
        Vector2 findSlopes(int x, int z, float cell) const;

        int mAcross = 0;
        std::vector<Vector2> mShown; // How high it is, and how deep
        std::vector<Corner> mCorners;
        std::vector<Corner> mFarCorners;
        std::vector<Vector2> mEdges; // Room for each ring to work in
    };
}
