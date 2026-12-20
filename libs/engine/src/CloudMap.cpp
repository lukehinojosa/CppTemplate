#include "CloudMap.h"

#include <algorithm>
#include <cmath>

#include "Halves.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int STEPS_BEFORE = 90; // Enough for the first scattering of water to be forgotten
        constexpr float NEIGHBOURS = 8.0f;

        // Air rising and sinking
        constexpr float LIFT_KEPT = 0.94f;
        constexpr float LIFT_SPREADS = 0.5f;
        constexpr float KICK = 0.22f;

        // Water in it
        constexpr float DAMP_SPREADS = 0.35f;
        constexpr float DAMP_COMES = 0.015f;
        constexpr float DAMP_USED = 0.03f;
        constexpr float LIFT_CARRIES = 0.05f;

        // What makes a place turn to cloud
        constexpr float LIFT_COUNTS = 0.5f;
        constexpr float NEIGHBOURS_COUNT = 0.25f; // Most with three quarters of them
        constexpr float CROWDED = 1.5f;
        constexpr float STAYS = 0.12f;
        constexpr float WISH_MOVES = 0.12f;

        constexpr float EDGE = 0.18f; // Over how much of the wish a cloud goes from nothing to thick
        constexpr float PUSHED = 1.6f; // How far larger weather moves places, in the same measure
        constexpr float ENDS_FROM = 0.25f; // Less than this from no cover or full, weather has less to change
        constexpr int WRAP = CloudMap::SIZE - 1;

        std::size_t toPlace(int x, int y)
        {
            return (std::size_t)(y & WRAP) * (std::size_t)CloudMap::SIZE + (std::size_t)(x & WRAP);
        }
    }

    float CloudMap::getChance()
    {
        // Our own, so that a seed gives the same sky on every computer
        mSeed ^= mSeed << 13;
        mSeed ^= mSeed >> 17;
        mSeed ^= mSeed << 5;
        return (float)(mSeed >> 8) / 16777216.0f;
    }

    void CloudMap::addAround(const Grid& from)
    {
        CORE_ASSERT(from.size() == PLACES);
        CORE_ASSERT(&from != &mAround && &from != &mSpare);
        for (int y = 0; y < SIZE; y++)
        {
            for (int x = 0; x < SIZE; x++)
            {
                mSpare[toPlace(x, y)] = from[toPlace(x - 1, y)] + from[toPlace(x, y)] + from[toPlace(x + 1, y)];
            }
        }
        for (int y = 0; y < SIZE; y++)
        {
            for (int x = 0; x < SIZE; x++)
            {
                const std::size_t place = toPlace(x, y);
                mAround[place] = mSpare[toPlace(x, y - 1)] + mSpare[place] + mSpare[toPlace(x, y + 1)] - from[place];
            }
        }
    }

    void CloudMap::make(std::uint32_t seed, const Cover& cover)
    {
        CORE_ASSERT(cover.amount >= 0.0f && cover.amount <= 1.0f);
        mSeed = seed * 2654435761u + 1u;
        mSeed = mSeed == 0 ? 1u : mSeed;
        mDamp.resize(PLACES);
        for (float& damp : mDamp)
        {
            damp = getChance();
        }
        for (Grid* pGrid : { &mLift, &mCloud, &mWish, &mAround, &mSpare, &mShown[0], &mShown[1] })
        {
            pGrid->assign(PLACES, 0.0f);
        }
        constexpr double APART = 7919.0; // Metres, which takes them across all of it
        CloudFronts fronts;
        mWeathers.resize(PLACES);
        for (std::size_t i = 0; i < PLACES; i++)
        {
            mWeathers[i] = fronts.getAt((double)i * APART, (double)((i * 5003) % PLACES) * APART);
        }
        for (int i = 0; i < STEPS_BEFORE; i++)
        {
            step(cover);
        }
        CORE_ASSERT(isMade());
    }

    void CloudMap::blow()
    {
        CORE_ASSERT(mLift.size() == PLACES);
        addAround(mLift);
        for (std::size_t i = 0; i < PLACES; i++)
        {
            mLift[i] = LIFT_KEPT * (mLift[i] + LIFT_SPREADS * (mAround[i] / NEIGHBOURS - mLift[i])) + (getChance() - 0.5f) * KICK;
        }
        addAround(mDamp);
        for (std::size_t i = 0; i < PLACES; i++)
        {
            const float damp = mDamp[i] + DAMP_SPREADS * (mAround[i] / NEIGHBOURS - mDamp[i]);
            mDamp[i] = std::clamp(damp + DAMP_COMES * (1.0f - damp) - DAMP_USED * mCloud[i] * damp + LIFT_CARRIES * mLift[i], 0.0f, 1.0f);
        }
        CORE_ASSERT(std::isfinite(mDamp[0] + mLift[0]));
    }

    float CloudMap::findLine(const Grid& wish, float cover, float push)
    {
        CORE_ASSERT(wish.size() == PLACES);
        CORE_ASSERT(cover >= 0.0f && cover <= 1.0f);
        for (std::size_t i = 0; i < PLACES; i++)
        {
            mSpare[i] = wish[i] + mWeathers[i] * push * EDGE;
        }
        const std::size_t place = std::min((std::size_t)((1.0f - cover) * (float)PLACES), PLACES - 1);
        std::nth_element(mSpare.begin(), mSpare.begin() + (std::ptrdiff_t)place, mSpare.end());
        // A clear sky has none at all, and a full one no gaps
        constexpr float ENDS = 0.04f;
        const float clear = std::max(ENDS - cover, 0.0f) / ENDS;
        const float full = std::max(cover - 1.0f + ENDS, 0.0f) / ENDS;
        return mSpare[place] + (clear - full) * EDGE;
    }

    void CloudMap::grow(float cover)
    {
        CORE_ASSERT(mCloud.size() == PLACES);
        addAround(mCloud);
        // The shape the next clouds grow from is kept in mShown until it's smoothed
        Grid& score = mShown[1];
        for (std::size_t i = 0; i < PLACES; i++)
        {
            const float near = mAround[i] / NEIGHBOURS;
            score[i] = mDamp[i] + LIFT_COUNTS * mLift[i] + NEIGHBOURS_COUNT * near * (CROWDED - near) + STAYS * mCloud[i];
            mWish[i] += WISH_MOVES * (score[i] - mWish[i]);
        }
        const float line = findLine(score, std::clamp(cover, 0.05f, 0.95f), 0.0f); // So there's always something to grow from
        for (std::size_t i = 0; i < PLACES; i++)
        {
            mCloud[i] = score[i] > line ? 1.0f : 0.0f;
        }
        CORE_ASSERT(std::isfinite(line));
    }

    void CloudMap::step(const Cover& cover)
    {
        CORE_ASSERT(isMade());
        CORE_ASSERT(cover.amount >= 0.0f && cover.amount <= 1.0f);
        std::swap(mShown[0], mShown[1]);
        blow();
        grow(cover.amount);
        addAround(mWish);
        for (std::size_t i = 0; i < PLACES; i++)
        {
            mShown[1][i] = (mAround[i] + 2.0f * mWish[i]) / (NEIGHBOURS + 2.0f);
        }
        setCover(cover);
    }

    void CloudMap::setCover(const Cover& cover)
    {
        CORE_ASSERT(isMade());
        const float amount = std::clamp(cover.amount, 0.0f, 1.0f);
        mPush = PUSHED * std::max(cover.patches, 0.0f) * std::min(std::min(amount, 1.0f - amount) / ENDS_FROM, 1.0f);
        for (std::size_t i = 0; i < mShown.size(); i++)
        {
            mLines[i] = findLine(mShown[i], amount, mPush);
        }
        CORE_ASSERT(std::isfinite(mLines[0] + mLines[1]));
    }

    float CloudMap::getAmount(std::size_t place, float part) const
    {
        const float last = 0.5f + (mShown[0][place] - mLines[0]) / EDGE;
        const float now = 0.5f + (mShown[1][place] - mLines[1]) / EDGE;
        return last + (now - last) * part;
    }

    void CloudMap::write(std::span<std::uint16_t> halves, std::size_t stride, float part) const
    {
        if (!CORE_ASSERT(isMade()) || !CORE_ASSERT(halves.size() >= (PLACES - 1) * stride + 1))
        {
            return;
        }
        for (std::size_t i = 0; i < PLACES; i++)
        {
            halves[i * stride] = toHalf(getAmount(i, part) - LEAST);
        }
    }

    Vector2 CloudMap::measure(float part) const
    {
        constexpr std::size_t APART = 13; // A few of them are enough
        constexpr std::size_t COUNT = PLACES / APART;
        constexpr float TENTH_TO_EDGE = 0.6f; // How far out those are in the shader's smooth step
        std::array<float, COUNT> amounts{};
        CORE_ASSERT(isMade());
        for (std::size_t i = 0; i < COUNT; i++)
        {
            amounts[i] = getAmount(i * APART, part);
        }
        // A few far from the rest mustn't count for much, so it goes by the lowest and highest tenth
        const auto getShare = [&amounts](std::size_t which)
        {
            std::nth_element(amounts.begin(), amounts.begin() + (std::ptrdiff_t)which, amounts.end());
            return amounts[which];
        };
        const float low = getShare(COUNT / 10);
        const float high = getShare(COUNT - COUNT / 10);
        CORE_ASSERT(high >= low);
        return { (low + high) * 0.5f, (high - low) * 0.5f / TENTH_TO_EDGE };
    }

    float CloudMap::getAt(float x, float y, float part) const
    {
        CORE_ASSERT(isMade());
        CORE_ASSERT(std::isfinite(x + y));
        const float left = (x - std::floor(x)) * (float)SIZE - 0.5f;
        const float low = (y - std::floor(y)) * (float)SIZE - 0.5f;
        const int column = (int)std::floor(left);
        const int row = (int)std::floor(low);
        const float across = left - (float)column;
        const float up = low - (float)row;
        const float first = std::lerp(getAmount(toPlace(column, row), part), getAmount(toPlace(column + 1, row), part), across);
        const float second = std::lerp(getAmount(toPlace(column, row + 1), part), getAmount(toPlace(column + 1, row + 1), part), across);
        return std::lerp(first, second, up);
    }
}
