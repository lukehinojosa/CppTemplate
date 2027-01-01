#pragma once

#include "ComputeShader.h"
#include "Math.h"
#include "Mesh.h"
#include "Texture.h"

namespace engine
{
    class WaterSurface;

    // What SandMap shows, and how wet water leaves the sand on top of that. It takes that one's place for drawing, and
    // the next water's goes on top of this one's.
    class WetSand
    {
    public:
        // Before the ground is drawn, once a frame. With what it would be drawn with otherwise, whose places are from the ground's
        // middle, as are the water's middle and the eye. How far apart the sand's points are is what its pixels are.
        void follow(const PaintedSurfaces::Sand& sand, const WaterSurface& water, Vector2 waterMiddle, float apart, Vector3 eye);
        // Whether anything as far off as that is in it at all
        [[nodiscard]] static bool reaches(float away, float apart) { return away < apart * (float)SIDE * 0.5f; }
        void forget() { mIsDone = false; }
        [[nodiscard]] bool isReady() const { return mPicture.isLoaded() && mIsDone; }
        void addTo(PaintedSurfaces::Sand& sand) const;

    private:
        static constexpr int SIDE = 2048; // Pixels each way
        static constexpr int TURNS = 4; // Frames until all of it is done again, where waves run up or sand moves
        static constexpr int CALM_TURNS = 8;
        static constexpr int ASLEEP_TURNS = 16;

        // How many it takes for now, when the eye has gone so many pixels since the last
        int chooseTurns(const WaterSurface& water, int changes, float went);

        ComputeShader mMix;
        ComputePicture mPicture;
        Texture mNothing;
        Vector2 mMiddle{}; // Of what it shows, in pixels
        float mPixel = 0.0f;
        bool mIsDone = false; // All of it, once
        int mRow = 0; // The next to be done
        int mChanges = 0; // Of what's under it, when last seen
        int mQuick = 0; // Frames that it still goes fast for, after those
    };
}
