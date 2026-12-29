#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "ComputeBuffer.h"
#include "ComputeShader.h"
#include "Math.h"
#include "Shader.h"
#include "View.h"

namespace engine
{
    class FoamPicture;
    class Lighting;
    class WaterSurface;

    // Water in the air: drops and spray, from waves that break and things that hit a WaterSurface. The graphics card moves them.
    class WaterDrops
    {
    public:
        // Something that goes through the surface. Places are from the water's middle.
        struct Splash
        {
            Vector3 place{};
            float radius = 0.3f; // Metres
            Vector3 speed{}; // Metres a second
            float drops = 100.0f; // How many
        };

        WaterDrops() = default;
        ~WaterDrops() { unload(); }
        WaterDrops(const WaterDrops&) = delete;
        WaterDrops& operator=(const WaterDrops&) = delete;

        static std::size_t getMost();

        // With the next update. More than a few at once are left out.
        void splash(const Splash& splash);
        // Once a frame, after the water. How readily waves throw some up is 0 for never.
        void update(const WaterSurface& water, float throws, float seconds);
        void clear();
        // How many there are, at once, which holds up the game. For tests.
        std::size_t countAll();
        // After the water, around its middle in the world
        void draw(const View& view, Vector3 middle, const FoamPicture& foam, const Lighting& lighting);

    private:
        void unload();
        [[nodiscard]] bool load();
        void begin();
        unsigned int connect(const ComputeBuffer& drops) const;
        void tell(Shader& shader, const View& view, Vector3 middle, const Lighting& lighting) const;

        ComputeShader mFly;
        ComputeShader mThrow;
        ComputeShader mSplash;
        Shader mDraw;
        Shader mDrawFull;
        std::array<ComputeBuffer, 2> mDrops; // As they are, and as they were
        std::array<ComputeBuffer, 2> mCounts;
        std::array<unsigned int, 2> mArrays{}; // Vertex arrays
        std::size_t mNow = 0;
        std::vector<Splash> mSplashes;
        int mTurn = 0;
        bool mHasFailed = false;
        bool mIsEmpty = true; // As nothing has thrown any yet
    };
}
