#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "Color.h"
#include "ComputeBuffer.h"
#include "ComputeShader.h"
#include "Shader.h"
#include "View.h"

namespace engine
{
    class Frustum;
    class Lighting;
    class WaterSurface;

    // How a WaterSurface is drawn: the water itself in squares, and the sea past its edges out to the horizon. Where there are no
    // compute shaders, and while nothing flows, it's a flat sheet.
    class WaterSheet
    {
    public:
        struct Look
        {
            Vector3 middle{}; // Where it is in the world
            Color color = { 30, 104, 128, 255 }; // Of deep water
            float clearness = 0.9f; // Metres down until about a third is left of what's under it
        };

        WaterSheet() = default;
        ~WaterSheet() { unload(); }
        WaterSheet(const WaterSheet&) = delete;
        WaterSheet& operator=(const WaterSheet&) = delete;

        // Once a frame before anything is drawn. False when it can't, so that it has to be drawn flat.
        [[nodiscard]] bool prepare(const WaterSurface& water);
        // After everything solid
        void draw(const View& view, const WaterSurface& water, const Look& look, const Lighting& lighting, const Frustum* pSeen) const;
        // With the settings' size, and on to the horizon when it's a sea
        void drawFlat(const View& view, float size, bool isSea, const Look& look, const Lighting& lighting);

    private:
        static constexpr int SIDE = 128; // Cells of a square, whose corners small indices can count
        static constexpr int RINGS = 60; // Of the sea past the edges, which has as many corners along those as the water
        static constexpr float FURTHEST = 4000.0f; // Metres

        void unload();
        void unloadSquares();
        [[nodiscard]] bool load();
        [[nodiscard]] bool fit(int across);
        // Corners in a buffer from some place on, with triangles over them
        static unsigned int connect(unsigned int buffer, std::size_t first, unsigned int indices);
        static unsigned int makeIndices(int across, int down);
        void begin(const View& view, const Look& look, const Lighting& lighting) const;
        // Turns its shader on, once its values are set
        void use(const Look& look, bool isOnlyNearness) const;
        static void end();
        void drawAll(const WaterSurface& water, Vector3 above, const Frustum* pSeen) const;
        static void drawGrid(unsigned int array, int across, int down);

        mutable Shader mDraw; // As it's told each time what to draw with
        ComputeShader mEven;
        ComputeShader mEvenMore;
        ComputeShader mShape;
        ComputeShader mShapeFar;
        ComputeBuffer mRows;
        ComputeBuffer mShown;
        ComputeBuffer mCorners;
        ComputeBuffer mFarCorners;
        std::vector<unsigned int> mSquares; // Vertex arrays
        std::array<unsigned int, 4> mFar{};
        unsigned int mSquareIndices = 0;
        unsigned int mFarIndices = 0;
        unsigned int mFlat = 0; // One quad
        unsigned int mFlatCorners = 0;
        unsigned int mFlatIndices = 0;
        float mFlatSize = 0.0f;
        int mAcross = 0; // Cells each way
        int mAcrossSquares = 0;
    };
}
