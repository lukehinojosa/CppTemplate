#include "CloudGrid.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int wrap(long long place)
        {
            return (int)(((place % CloudGrid::ACROSS) + CloudGrid::ACROSS) % CloudGrid::ACROSS);
        }

        Rectangle toRows(int first, int count)
        {
            return { 0.0f, (float)first, (float)CloudGrid::ACROSS, (float)count };
        }
    }

    void CloudGrid::addColumns(long long first, long long count)
    {
        CORE_ASSERT(count > 0 && count < ACROSS);
        const int start = wrap(first);
        const int before = std::min((int)count, ACROSS - start); // Those before it wraps round
        CORE_ASSERT(before > 0);
        mParts.push_back({ (float)start, 0.0f, (float)before, (float)ROWS });
        if (before < (int)count)
        {
            mParts.push_back({ 0.0f, 0.0f, (float)((int)count - before), (float)ROWS });
        }
    }

    void CloudGrid::addRows(long long first, long long count)
    {
        CORE_ASSERT(count > 0 && count < ACROSS);
        const int start = wrap(first);
        const int before = std::min((int)count, ACROSS - start);
        CORE_ASSERT(before > 0);
        for (int i = 0; i < TILES; i++)
        {
            const int tile = i * ROOM;
            mParts.push_back(toRows(tile + 1 + start, before));
            if (before < (int)count)
            {
                mParts.push_back(toRows(tile + 1, (int)count - before));
            }
            // The edges are what's across from them
            if (start + before == ACROSS)
            {
                mParts.push_back(toRows(tile, 1));
            }
            if (start == 0 || before < (int)count)
            {
                mParts.push_back(toRows(tile + ROOM - 1, 1));
            }
        }
    }

    // Clouds grow and the sun moves, slowly
    void CloudGrid::addOld(float dt)
    {
        constexpr float SECONDS = 3.0f; // To go over it all
        constexpr float HURRIED_SECONDS = 0.35f;
        constexpr float MOST_ROWS = 260.0f; // In a frame
        CORE_ASSERT(dt >= 0.0f);
        CORE_ASSERT(mRow >= 0 && mRow < ROWS);
        mRowsDue = std::min(mRowsDue + (float)ROWS * dt / (mHurried > 0 ? HURRIED_SECONDS : SECONDS), MOST_ROWS);
        const int rows = std::min((int)mRowsDue, ROWS - mRow);
        if (rows <= 0)
        {
            return;
        }
        mParts.push_back(toRows(mRow, rows));
        mRowsDue -= (float)rows;
        mHurried = std::max(mHurried - rows, 0);
        mRow = (mRow + rows) % ROWS;
    }

    std::span<const Rectangle> CloudGrid::follow(double x, double z, float dt)
    {
        CORE_ASSERT(std::isfinite(x) && std::isfinite(z));
        const long long column = (long long)std::floor(x);
        const long long row = (long long)std::floor(z);
        const long long right = column - mX;
        const long long down = row - mZ;
        mParts.clear();
        mPlace = { (float)(wrap(column) + (x - std::floor(x))), (float)(wrap(row) + (z - std::floor(z))) };
        const bool isFar = std::llabs(right) >= ACROSS / 2 || std::llabs(down) >= ACROSS / 2;
        mX = column;
        mZ = row;
        if (!mIsStarted || isFar)
        {
            mIsStarted = true;
            mHurried = 0;
            mParts.push_back(toRows(0, ROWS));
            return mParts;
        }
        // It reaches from half of it before the eye to just under half after
        if (right != 0)
        {
            addColumns(right > 0 ? column + ACROSS / 2 - right : column - ACROSS / 2, std::llabs(right));
        }
        if (down != 0)
        {
            addRows(down > 0 ? row + ACROSS / 2 - down : row - ACROSS / 2, std::llabs(down));
        }
        addOld(dt);
        CORE_ASSERT(mPlace.x >= 0.0f && mPlace.x <= (float)ACROSS);
        return mParts;
    }
}
