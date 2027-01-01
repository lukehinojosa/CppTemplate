#include "WaterTurns.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "engine/WaterSurface.h"

namespace engine
{
    void WaterTurns::start(int blocks)
    {
        CORE_ASSERT(blocks > 0);
        const std::size_t count = (std::size_t)blocks * (std::size_t)blocks;
        mBlocks = blocks;
        mLeft.assign(count, HOLDS);
        mIsAwake.assign(count, 1);
        mWasAwake.assign(count, 1);
        mResting.clear();
        gather();
        CORE_ASSERT(mAwake.size() == count);
    }

    void WaterTurns::wakeAll()
    {
        CORE_ASSERT(mBlocks > 0);
        start(mBlocks);
    }

    void WaterTurns::wake(int block)
    {
        CORE_ASSERT(block >= 0 && (std::size_t)block < mLeft.size());
        mLeft[(std::size_t)block] = HOLDS;
    }

    void WaterTurns::wakeAround(Vector2 cell, float reach)
    {
        const auto find = [this](float at) { return std::clamp((int)std::floor(at / (float)WaterSurface::BLOCK), -1, mBlocks); };
        CORE_ASSERT(std::isfinite(cell.x + cell.y) && reach >= 0.0f);
        for (int z = std::max(find(cell.y - reach), 0); z <= std::min(find(cell.y + reach), mBlocks - 1); z++)
        {
            for (int x = std::max(find(cell.x - reach), 0); x <= std::min(find(cell.x + reach), mBlocks - 1); x++)
            {
                wake(z * mBlocks + x);
            }
        }
    }

    void WaterTurns::wakeEdges()
    {
        CORE_ASSERT(mBlocks > 0);
        for (int i = 0; i < mBlocks; i++)
        {
            wake(i);
            wake((mBlocks - 1) * mBlocks + i);
            wake(i * mBlocks);
            wake(i * mBlocks + mBlocks - 1);
        }
    }

    void WaterTurns::pass(float seconds)
    {
        CORE_ASSERT(mBlocks > 0 && seconds >= 0.0f);
        mWasAwake.swap(mIsAwake);
        std::fill(mIsAwake.begin(), mIsAwake.end(), (std::uint8_t)0);
        for (int i = 0; i < mBlocks * mBlocks; i++)
        {
            float& left = mLeft[(std::size_t)i];
            for (int j = 0; j < 9 && left > 0.0f; j++)
            {
                const int x = i % mBlocks + j % 3 - 1;
                const int z = i / mBlocks + j / 3 - 1;
                if (x >= 0 && z >= 0 && x < mBlocks && z < mBlocks)
                {
                    mIsAwake[(std::size_t)z * (std::size_t)mBlocks + (std::size_t)x] = 1;
                }
            }
            left = std::max(left - seconds, 0.0f);
        }
        mResting.clear();
        if (mIsAwake != mWasAwake)
        {
            gather();
        }
        CORE_ASSERT(mAwake.size() <= mIsAwake.size());
    }

    void WaterTurns::gather()
    {
        mAwake.clear();
        for (std::size_t i = 0; i < mIsAwake.size(); i++)
        {
            mIsAwake[i] != 0 ? mAwake.push_back((int)i) : void();
            mIsAwake[i] == 0 && mWasAwake[i] != 0 ? mResting.push_back((int)i) : void();
        }
        mVersion++;
        CORE_ASSERT(mAwake.size() + mResting.size() <= mIsAwake.size());
    }

    std::vector<int> WaterTurns::list() const
    {
        std::vector<int> all(mIsAwake.begin(), mIsAwake.end());
        CORE_ASSERT(all.size() == mLeft.size());
        all.insert(all.end(), mAwake.begin(), mAwake.end());
        CORE_ASSERT(all.size() <= mLeft.size() * 2);
        return all;
    }
}
