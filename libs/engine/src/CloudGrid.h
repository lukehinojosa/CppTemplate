#pragma once

#include <cstddef>
#include <span>
#include <vector>

#include <raylib.h>

namespace engine
{
    // Which parts of a grid round the eye to draw each frame, where the grid holds how much cloud is in the way of the sun, and
    // how much of the sky each place can see. It
    // stays put over the clouds, and the side the eye comes from turns into the side it goes to, so only new places and old
    // ones need drawing. Heights are four to a pixel, in tiles one over another, which share one so that one look is enough.
    class CloudGrid
    {
    public:
        static constexpr int ACROSS = 512; // Places each way. The same numbers as in cloud_grid.hlsli.
        static constexpr int TILES = 12; // The last ones for the sky
        static constexpr int ROOM = ACROSS + 2; // Rows in a tile, which has an edge of what's across from it, so that it blends
        static constexpr int ROWS = ROOM * TILES;

        // Forgets it all, for when the clouds are suddenly different
        void restart() { mIsStarted = false; }
        // Goes over it all again soon, for when their light is
        void hurry() { mHurried = ROWS; }
        // Where the eye is now, in places, and what to draw for it. That lasts until the next call.
        std::span<const Rectangle> follow(double x, double z, float dt);
        // Where the eye is in the grid, in places
        Vector2 getPlace() const { return mPlace; }

    private:
        void addColumns(long long first, long long count);
        void addRows(long long first, long long count);
        void addOld(float dt);

        std::vector<Rectangle> mParts;
        Vector2 mPlace{};
        long long mX = 0;
        long long mZ = 0;
        int mRow = 0; // The next old one
        int mHurried = 0; // How many more rows to hurry for
        float mRowsDue = 0.0f;
        bool mIsStarted = false;
    };
}
