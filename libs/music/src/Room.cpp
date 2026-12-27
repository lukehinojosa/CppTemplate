#include "Room.h"

#include <cmath>

#include <core/Assert.h>

namespace music
{
    Room::Room()
    {
        constexpr std::array<std::size_t, COMBS> LENGTHS = { 1557, 1617, 1491, 1422, 1277, 1356, 1188, 1116 };
        constexpr std::array<std::size_t, SPREADERS> SPREADS = { 556, 341, 225 };
        constexpr std::size_t WIDER = 37;
        for (std::size_t side = 0; side < mSides.size(); side++)
        {
            for (std::size_t i = 0; i < COMBS; i++)
            {
                mSides[side].combs[i].line.assign(LENGTHS[i] * 5 / 4 + side * WIDER, 0.0f);
            }
            for (std::size_t i = 0; i < SPREADERS; i++)
            {
                mSides[side].spreaders[i].line.assign(SPREADS[i] + side * WIDER, 0.0f);
            }
        }
        CORE_ASSERT(!mSides[1].combs[COMBS - 1].line.empty());
        CORE_ASSERT(!mSides[1].spreaders[SPREADERS - 1].line.empty());
    }

    float Room::step(Side& side, float in)
    {
        float out = 0.0f;
        for (Echo& comb : side.combs)
        {
            const float held = comb.line[comb.at];
            comb.dull = held + (comb.dull - held) * 0.35f + 1e-18f;
            comb.line[comb.at] = in + comb.dull * 0.86f;
            comb.at = comb.at + 1 < comb.line.size() ? comb.at + 1 : 0;
            out += held;
        }
        for (Echo& spreader : side.spreaders)
        {
            const float held = spreader.line[spreader.at];
            spreader.line[spreader.at] = out + held * 0.5f;
            spreader.at = spreader.at + 1 < spreader.line.size() ? spreader.at + 1 : 0;
            out = held - out * 0.5f;
        }
        CORE_ASSERT(out > -1000.0f && out < 1000.0f);
        return out;
    }

    void Room::make(std::span<const float> sent, std::span<float> left, std::span<float> right)
    {
        CORE_ASSERT(sent.size() <= left.size());
        CORE_ASSERT(left.size() == right.size());
        for (std::size_t i = 0; i < sent.size(); i++)
        {
            mLow += (sent[i] - mLow) * 0.026f; // The low end stays out of it, so it doesn't turn to mud
            const float in = (sent[i] - mLow) * 0.055f;
            left[i] += step(mSides[0], in);
            right[i] += step(mSides[1], in);
        }
    }
}
