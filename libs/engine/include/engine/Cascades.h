#pragma once

#include <array>

#include "Camera.h"
#include "Math.h"

namespace engine
{
    // Squares of ground round one spot, each wider than the last, that the sun's shadows are drawn for. What's near gets small
    // sharp ones, and what's far gets wide coarse ones. Lighting looks after these, from shadowExtent and shadowReach.
    class Cascades
    {
    public:
        static constexpr int MOST = 4;

        struct Area
        {
            Camera3D camera{}; // Looking along the sunlight at its middle
            float extent = 0.0f; // Half its width
            Vector4 fromFirst{}; // How much narrower things look in it than in the first one, then how far over they are
        };

        // The narrowest and widest are half their widths, and size is how many texels wide the map is for each. They move in
        // whole texels, so edges of shadows don't crawl as the focus moves.
        void aim(Vector3 toSun, Vector3 focus, float narrowest, float widest, int count, int size);

        int getCount() const { return mCount; }
        const Area& getArea(int which) const;
        // How far from the camera shadows are cast from
        float getDepth() const { return mDepth; }

    private:
        std::array<Area, MOST> mAreas{};
        int mCount = 0;
        float mDepth = 0.0f;
    };
}
