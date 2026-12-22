#pragma once

#include <span>
#include <vector>

#include "Math.h"
#include "Mesh.h"

namespace engine
{
    // Splits a grid of heights into square patches, so Terrain only has to draw the ones that matter
    class TerrainPatches
    {
    public:
        struct Patch
        {
            int firstIndex = 0; // Its part of getIndices()
            int indexCount = 0;
            Vector3 center{}; // Of a ball around it all
            float radius = 0.0f;
            float highest = 0.0f;
            Box box{};
        };

        // Heights go row by row along z, with perSide of them in each, over a square centered on the origin
        void make(std::span<const float> heights, int perSide, float size);
        void clear();

        const std::vector<Patch>& getPatches() const { return mPatches; }
        // Three for each triangle, patch by patch
        const std::vector<unsigned short>& getIndices() const { return mIndices; }

        // Whether each patch can come between the sun and any of the ground. Only ground that faces away from the sun ends
        // a hill's shadow side, so gentle hills under a high sun need none at all.
        std::vector<bool> findCasters(Vector3 toSun) const;

    private:
        // How steeply a triangle rises along x and z, and the lowest of its corners
        struct Slope
        {
            float alongX = 0.0f;
            float alongZ = 0.0f;
            float lowest = 0.0f;
        };

        void addSquare(std::span<const float> heights, int x, int z);
        Patch makePatch(std::span<const float> heights, int column, int row);
        // The lowest place in a patch that faces away from the sun, or infinity
        float findLowestFacingAway(std::size_t patch, Vector3 toSun) const;
        // Marks the patches that a line from this one to the sun could go through
        void markTowardsSun(std::size_t patch, float lowest, Vector3 toSun, std::vector<bool>& casters) const;

        std::vector<Patch> mPatches; // Row by row along z
        std::vector<unsigned short> mIndices;
        std::vector<Slope> mSlopes; // One for each triangle, in the same order
        int mPerSide = 0;
        int mPatchesPerSide = 0;
        float mStep = 0.0f; // Between two heights
    };
}
