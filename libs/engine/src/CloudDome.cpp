#include "CloudDome.h"

#include <algorithm>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float EDGE = 1.0078125f; // The same number as in cloud_faces.hlsli
        constexpr int TURNS = 4; // Times round it takes to bring every place up to date

        // How many pixels one takes
        float getPixels(const CloudPuffs::Puff& puff)
        {
            constexpr float ACROSS = (float)CloudDome::SIZE * 0.5f;
            const Vector3 wide = puff.corners[2].offset - puff.corners[1].offset;
            const Vector3 tall = puff.corners[0].offset - puff.corners[1].offset;
            const Vector3 way = normalize(puff.corners[0].offset + puff.corners[2].offset);
            CORE_ASSERT(puff.away > 0.0f);
            const float share = ACROSS / puff.away;
            const float seen = std::abs(dot(cross(wide, tall), way)) * share * share; // Those lying flat look thinner
            CORE_ASSERT(seen >= 0.0f);
            return std::min(seen, CloudDome::LEAST_ROOM);
        }
    }

    Matrix CloudDome::getToClip(int face)
    {
        CORE_ASSERT(face >= 0 && face < FACES);
        const int axis = face % FACES_ACROSS;
        std::array<float, 3> right{};
        std::array<float, 3> up{};
        std::array<float, 3> ahead{};
        right[(std::size_t)((axis + 1) % 3)] = 1.0f / EDGE;
        up[(std::size_t)((axis + 2) % 3)] = 1.0f / EDGE;
        ahead[(std::size_t)axis] = face < FACES_ACROSS ? 1.0f : -1.0f;
        Matrix toClip{};
        toClip.m0 = right[0];
        toClip.m4 = right[1];
        toClip.m8 = right[2];
        toClip.m1 = up[0];
        toClip.m5 = up[1];
        toClip.m9 = up[2];
        toClip.m3 = ahead[0];
        toClip.m7 = ahead[1];
        toClip.m11 = ahead[2];
        CORE_ASSERT(toClip.m15 == 0.0f);
        return toClip;
    }

    Rectangle CloudDome::getPart(int face)
    {
        CORE_ASSERT(face >= 0 && face < FACES);
        const int row = face / FACES_ACROSS;
        return { (float)(face % FACES_ACROSS * SIZE), (float)(row * SIZE), (float)SIZE, (float)SIZE };
    }

    void CloudDome::setNoise(std::span<const std::uint8_t> picture)
    {
        for (CloudPuffs& puffs : mPuffs)
        {
            puffs.setNoise(picture);
        }
        CORE_ASSERT(mPuffs[0].hasNoise());
    }

    void CloudDome::restart()
    {
        mFace = 0;
        mIsStarted = false;
        mIsOpen = false;
        CORE_ASSERT(mFace == 0);
    }

    void CloudDome::start(const Clouds& clouds, std::size_t layers, Vector3 eye, Vector3 sun, bool isLowestFirst)
    {
        CORE_ASSERT(!mIsStarted);
        CORE_ASSERT(layers <= std::min(clouds.layers.size(), mPuffs.size()));
        mLayers = layers;
        mIsLowestFirst = isLowestFirst;
        mFace = 0;
        mFinding = 0;
        mFresh = 0;
        mStep = 0;
        const CloudPuffs* pFront = nullptr;
        for (std::size_t i = 0; i < layers; i++)
        {
            const std::size_t layer = isLowestFirst ? layers - 1 - i : i;
            mPuffs[layer].begin(clouds, layer, eye, sun, TURNS, pFront);
            pFront = &mPuffs[layer];
        }
        mIsStarted = true;
    }

    bool CloudDome::find()
    {
        CORE_ASSERT(mIsStarted);
        CORE_ASSERT(mFresh <= getSteps() && mStep <= getSteps());
        if (mFinding == FACES)
        {
            return false;
        }
        const bool isFresh = mFresh == getSteps();
        if (isFresh && isFound())
        {
            return false;
        }
        std::size_t& step = isFresh ? mStep : mFresh;
        const std::size_t level = step / PARTS;
        CloudPuffs& puffs = mPuffs[level / CloudPuffs::LEVELS];
        if (isFresh)
        {
            puffs.addLevel(level % CloudPuffs::LEVELS, getToClip(mFinding), (int)(step % PARTS), (int)PARTS);
        }
        else
        {
            puffs.refresh(level % CloudPuffs::LEVELS, (int)(step % PARTS), (int)PARTS);
        }
        step++;
        return true;
    }

    bool CloudDome::open()
    {
        CORE_ASSERT(mIsStarted);
        CORE_ASSERT(mStep <= getSteps());
        if (mIsOpen || mFresh < getSteps() || !isFound())
        {
            return false;
        }
        for (std::size_t i = 0; i < mLayers; i++)
        {
            mFound[i] = mPuffs[i].finish();
        }
        mNext = 0;
        mDrawn = 0;
        mStep = 0;
        mFinding = mFace + 1;
        mIsOpen = true;
        return true;
    }

    CloudDome::Work CloudDome::take(float& room)
    {
        CORE_ASSERT(mIsOpen);
        CORE_ASSERT(mNext <= mLayers);
        if (mNext == mLayers)
        {
            return {};
        }
        const std::size_t layer = mIsLowestFirst ? mNext : mLayers - 1 - mNext;
        const std::span<const CloudPuffs::Puff> left = mFound[layer].subspan(mDrawn);
        std::size_t count = 0;
        for (const CloudPuffs::Puff& puff : left)
        {
            const float pixels = getPixels(puff);
            if (pixels > room)
            {
                room = 0.0f;
                break;
            }
            room -= pixels;
            count++;
        }
        mDrawn += count;
        if (mDrawn == mFound[layer].size())
        {
            mNext++;
            mDrawn = 0;
        }
        return { layer, left.first(count) };
    }

    bool CloudDome::close()
    {
        CORE_ASSERT(mIsOpen);
        CORE_ASSERT(mNext == mLayers);
        mIsOpen = false;
        mFace = (mFace + 1) % FACES;
        mIsStarted = mFace != 0;
        return mFace == 0;
    }
}
