#include "WaterGrid.h"

#include <algorithm>
#include <cmath>
#include <numeric>

#include <core/Assert.h>

#include "Halves.h"
#include "WaterNumbers.h"
#include "engine/Parallel.h"

namespace engine
{
    namespace
    {
        // As the shaders have them
        constexpr float GRAVITY = 9.81f;
        constexpr float DRY = 1.0e-5f;
        constexpr float MOST_FOAM = 1.15f;
        constexpr float RISES_AGAIN = 0.75f;
        constexpr float STICKS = 3.0e-6f;
        constexpr float SETTLES = 0.3f;
        constexpr float SLOW = 0.03f; // Metres a second
        constexpr float WHOLE_FROM = 0.5f;
        constexpr float FILM = 0.003f;
        constexpr float FILM_LASTS = 6.0f;
        constexpr float DAMP_LASTS = 90.0f;
        constexpr float SEEPS = 0.12f;
        constexpr int ROWS_AT_ONCE = 16;
        constexpr float LEAST = 0.001f; // Metres of water that matter

        float findSwell(const WaterGrid::Rules& rules, float x, float z)
        {
            const float middle = 0.5f * (float)(rules.across - 1);
            CORE_ASSERT(std::isfinite(x + z));
            return WaterSurface::findSwell(rules.waves, rules.bigWave, rules.way, { (x - middle) * rules.cell, (z - middle) * rules.cell });
        }

        // How much a speed changes over half a cell, where those around it bend no other way
        float limitSlope(float behind, float here, float ahead)
        {
            const float one = here - behind;
            const float other = ahead - here;
            return one * other <= 0.0f ? 0.0f : one * other / (one + other);
        }

        // By how much speeds change as those around flow in, five in a row
        float bring(const float* pHere, std::ptrdiff_t apart, float before, float after)
        {
            const float here = pHere[0];
            const float left = before > 0.0f ? pHere[-apart] + limitSlope(pHere[-2 * apart], pHere[-apart], here) : here - limitSlope(pHere[-apart], here, pHere[apart]);
            const float right = after > 0.0f ? here + limitSlope(pHere[-apart], here, pHere[apart]) : pHere[apart] - limitSlope(here, pHere[apart], pHere[2 * apart]);
            return before * (left - here) - after * (right - here);
        }

        float carryFoam(float speed, const float* pHere, std::ptrdiff_t apart)
        {
            return speed * (speed > 0.0f ? pHere[0] + limitSlope(pHere[-apart], pHere[0], pHere[apart]) : pHere[apart] - limitSlope(pHere[0], pHere[apart], pHere[2 * apart]));
        }
    }

    template<typename Work> void WaterGrid::eachRow(const Work& work) const
    {
        CORE_ASSERT(mAcross > 0);
        parallelFor(mAcross, [&work](int first, int end)
        {
            for (int z = first; z < end; z++)
            {
                work(z);
            }
        }, ROWS_AT_ONCE);
    }

    template<typename Work> void WaterGrid::eachStretch(const Work& work) const
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        CORE_ASSERT(mAcross > 0);
        parallelFor((int)mStretches.size() * BLOCK, [this, &work](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                const Stretch& stretch = mStretches[(std::size_t)(i / BLOCK)];
                work({ stretch.first, stretch.end, stretch.z + i % BLOCK });
            }
        }, ROWS_AT_ONCE);
    }

    void WaterGrid::setTurns(std::span<const int> awake)
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        const int blocks = mAcross / BLOCK;
        CORE_ASSERT(blocks > 0);
        mIsAwake.assign((std::size_t)blocks * (std::size_t)blocks, 0);
        mStretches.clear();
        for (const int block : awake)
        {
            const Stretch own = { block % blocks * BLOCK, (block % blocks + 1) * BLOCK, block / blocks * BLOCK };
            const bool isNext = !mStretches.empty() && mStretches.back().z == own.z && mStretches.back().end == own.first;
            isNext ? void(mStretches.back().end = own.end) : mStretches.push_back(own);
            mIsAwake[(std::size_t)block] = 1;
        }
        CORE_ASSERT(mStretches.size() <= awake.size());
    }

    bool WaterGrid::isAwake(int x, int z) const
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        CORE_ASSERT(x >= 0 && z >= 0 && x < mAcross && z < mAcross);
        return mIsAwake[(std::size_t)(z / BLOCK) * (std::size_t)(mAcross / BLOCK) + (std::size_t)(x / BLOCK)] != 0;
    }

    void WaterGrid::rest(std::span<const int> resting)
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        CORE_ASSERT(mAcross > 0);
        for (std::size_t i = 0; i < resting.size() * BLOCK * BLOCK; i++)
        {
            const int block = resting[i / (std::size_t)(BLOCK * BLOCK)];
            const int inside = (int)(i % (std::size_t)(BLOCK * BLOCK));
            const int x = block % (mAcross / BLOCK) * BLOCK + inside % BLOCK;
            const int z = block / (mAcross / BLOCK) * BLOCK + inside / BLOCK;
            for (Cells* pCells : { &mAcrossSpeed, &mDownSpeed, &mFoam, &mAcrossFlow, &mDownFlow, &mNextAcross, &mNextDown, &mNextFoam })
            {
                (*pCells)[find(x, z)] = 0.0f;
            }
            mShare[find(x, z)] = 1.0f;
            mDrift[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] = {};
            mNextDrift[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] = {};
        }
        resting.empty() ? void() : closeAll();
    }

    void WaterGrid::widen(Cells& cells) const
    {
        CORE_ASSERT(cells.size() == (std::size_t)mWide * (std::size_t)mWide);
        for (int z = 0; z < mAcross; z++)
        {
            std::fill_n(cells.begin() + (std::ptrdiff_t)find(-EDGE, z), EDGE, cells[find(0, z)]);
            std::fill_n(cells.begin() + (std::ptrdiff_t)find(mAcross, z), EDGE, cells[find(mAcross - 1, z)]);
        }
        for (int i = 1; i <= EDGE; i++)
        {
            std::copy_n(cells.begin() + (std::ptrdiff_t)find(-EDGE, 0), mWide, cells.begin() + (std::ptrdiff_t)find(-EDGE, -i));
            std::copy_n(cells.begin() + (std::ptrdiff_t)find(-EDGE, mAcross - 1), mWide, cells.begin() + (std::ptrdiff_t)find(-EDGE, mAcross - 1 + i));
        }
    }

    void WaterGrid::closeAcross(Cells& cells) const
    {
        CORE_ASSERT(cells.size() == (std::size_t)mWide * (std::size_t)mWide);
        widen(cells);
        for (int z = -EDGE; z < mAcross + EDGE; z++)
        {
            std::fill_n(cells.begin() + (std::ptrdiff_t)find(-EDGE, z), EDGE, 0.0f);
            std::fill_n(cells.begin() + (std::ptrdiff_t)find(mAcross - 1, z), EDGE + 1, 0.0f);
        }
    }

    void WaterGrid::closeDown(Cells& cells) const
    {
        CORE_ASSERT(cells.size() == (std::size_t)mWide * (std::size_t)mWide);
        widen(cells);
        std::fill_n(cells.begin(), EDGE * mWide, 0.0f);
        std::fill(cells.begin() + (std::ptrdiff_t)find(-EDGE, mAcross - 1), cells.end(), 0.0f);
    }

    void WaterGrid::closeAll()
    {
        widen(mDepth);
        widen(mFoam);
        closeAcross(mAcrossSpeed);
        closeDown(mDownSpeed);
        CORE_ASSERT(mDepth.size() == mAcrossSpeed.size());
    }

    void WaterGrid::start(const Rules& rules, std::span<const float> ground, std::span<const WaterSurface::Soil> soil)
    {
        CORE_ASSERT(rules.across > 0 && rules.cell > 0.0f);
        mAcross = rules.across;
        mWide = mAcross + 2 * EDGE;
        const std::size_t inside = (std::size_t)mAcross * (std::size_t)mAcross;
        CORE_ASSERT(ground.size() == inside);
        for (Cells* pCells : { &mGround, &mDepth, &mAcrossSpeed, &mDownSpeed, &mFoam, &mAcrossFlow, &mDownFlow, &mNextAcross, &mNextDown, &mNextFoam })
        {
            pCells->assign((std::size_t)mWide * (std::size_t)mWide, 0.0f);
        }
        mShare.assign((std::size_t)mWide * (std::size_t)mWide, 1.0f);
        soil.empty() ? mSoil.assign(inside, {}) : mSoil.assign(soil.begin(), soil.end());
        CORE_ASSERT(mSoil.size() == inside);
        mWet.assign(inside, {});
        mIsChanging.assign(inside, 0);
        mDrift.assign(inside, {});
        mNextDrift.assign(inside, {});
        std::vector<int> all(inside / (std::size_t)(WaterSurface::BLOCK * WaterSurface::BLOCK));
        std::iota(all.begin(), all.end(), 0);
        setTurns(all);
        for (int z = 0; z < mAcross; z++)
        {
            std::copy_n(ground.begin() + (std::ptrdiff_t)z * mAcross, mAcross, mGround.begin() + (std::ptrdiff_t)find(0, z));
        }
        widen(mGround);
        const auto show = [&rules](float low) { return rules.isSea ? std::clamp(-low / WHOLE_FROM, 0.0f, 1.0f) : 0.0f; };
        const auto findSpeed = [this, &rules, show](int x, int z, int right, int down)
        {
            const float low = 0.5f * (getGround(x, z) + getGround(x + right, z + down));
            const float facing = rules.way.x * (float)right + rules.way.y * (float)down;
            const float swell = findSwell(rules, (float)x + 0.5f * (float)right, (float)z + 0.5f * (float)down) * show(low);
            return low < 0.0f ? swell * std::sqrt(GRAVITY / std::clamp(-low, 0.05f, rules.mostDepth)) * facing : 0.0f;
        };
        eachRow([this, &rules, show, findSpeed](int z)
        {
            for (int x = 0; x < mAcross; x++)
            {
                const std::size_t at = find(x, z);
                const float low = mGround[at];
                const float shown = show(low);
                mDepth[at] = low < 0.0f ? std::max((shown > 0.0f ? findSwell(rules, (float)x, (float)z) * shown : 0.0f) - low, 0.0f) : 0.0f;
                mAcrossSpeed[at] = shown > 0.0f ? findSpeed(x, z, 1, 0) : 0.0f;
                mDownSpeed[at] = shown > 0.0f ? findSpeed(x, z, 0, 1) : 0.0f;
                mWet[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] = { low < 0.0f ? 1.0f : 0.0f, 0.0f };
            }
        });
        closeAll();
    }

    void WaterGrid::moveAside(GroundPoint block, const WaterSurface::Block& heights)
    {
        constexpr float JUMPS = 0.1f; // Metres, as water_aside.comp.hlsl has them all
        constexpr float SHALLOW = 0.05f; // Metres deep
        constexpr float THIN = 0.0005f;
        constexpr int BLOCK = WaterSurface::BLOCK;
        const auto findCell = [this, block](std::size_t i) { return find(block.x * BLOCK + (int)i % BLOCK, block.z * BLOCK + (int)i / BLOCK); };
        float leaves = 0.0f;
        int wet = 0;
        int dry = 0;
        for (std::size_t i = 0; i < heights.size(); i++)
        {
            const std::size_t at = findCell(i);
            const bool isJumping = heights[i] - mGround[at] > JUMPS;
            leaves += isJumping && mDepth[at] < SHALLOW ? mDepth[at] : 0.0f;
            wet += !isJumping && mDepth[at] > THIN ? 1 : 0;
            dry += !isJumping && mDepth[at] <= THIN ? 1 : 0;
        }
        CORE_ASSERT(leaves >= 0.0f);
        CORE_ASSERT(wet + dry <= (int)heights.size());
        if (leaves <= 0.0f || wet + dry == 0)
        {
            return;
        }
        const float share = leaves / (float)(wet > 0 ? wet : dry);
        for (std::size_t i = 0; i < heights.size(); i++)
        {
            float& depth = mDepth[findCell(i)];
            const bool isJumping = heights[i] - mGround[findCell(i)] > JUMPS;
            const bool isLeaving = isJumping && depth < SHALLOW;
            const bool takes = !isJumping && (wet == 0 || depth > THIN);
            depth = isLeaving ? 0.0f : depth + (takes ? share : 0.0f);
        }
    }

    void WaterGrid::setGround(GroundPoint block, const WaterSurface::Block& heights)
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        CORE_ASSERT(block.x >= 0 && block.z >= 0 && (block.x + 1) * BLOCK <= mAcross && (block.z + 1) * BLOCK <= mAcross);
        moveAside(block, heights);
        for (int row = 0; row < BLOCK; row++)
        {
            std::copy_n(heights.begin() + (std::ptrdiff_t)row * BLOCK, BLOCK, mGround.begin() + (std::ptrdiff_t)find(block.x * BLOCK, block.z * BLOCK + row));
        }
        widen(mGround);
    }

    void WaterGrid::setSoil(GroundPoint block, const WaterSurface::SoilBlock& soil)
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        CORE_ASSERT(block.x >= 0 && block.z >= 0 && (block.x + 1) * BLOCK <= mAcross && (block.z + 1) * BLOCK <= mAcross);
        for (int row = 0; row < BLOCK; row++)
        {
            std::copy_n(soil.begin() + (std::ptrdiff_t)row * BLOCK, BLOCK, mSoil.begin() + (std::ptrdiff_t)(block.z * BLOCK + row) * mAcross + (std::ptrdiff_t)block.x * BLOCK);
        }
    }

    void WaterGrid::stir(std::span<const WaterSurface::Stir> stirs, const Rules& rules)
    {
        for (const WaterSurface::Stir& stir : stirs)
        {
            if (!CORE_ASSERT(stir.at >= 0 && stir.at < mAcross * mAcross))
            {
                continue;
            }
            const std::size_t at = find(stir.at % mAcross, stir.at / mAcross);
            mDepth[at] = std::max(mDepth[at] + stir.rises, 0.0f);
            mAcrossSpeed[at] = std::clamp(std::lerp(mAcrossSpeed[at], stir.speed.x, stir.share), -rules.mostSpeed, rules.mostSpeed);
            mDownSpeed[at] = std::clamp(std::lerp(mDownSpeed[at], stir.speed.y, stir.share), -rules.mostSpeed, rules.mostSpeed);
        }
        stirs.empty() ? void() : closeAll();
        CORE_ASSERT(rules.mostSpeed > 0.0f);
    }

    float WaterGrid::leaveBy(const Rules& rules, int x, int z, Vector2 outwards) const
    {
        const float facing = dot(rules.way, outwards);
        if (!rules.isSea || std::abs(facing) < 0.5f)
        {
            return 0.0f;
        }
        const float low = getGround(x, z);
        const float depth = getDepth(x, z);
        const float swell = facing < 0.0f ? findSwell(rules, (float)x + outwards.x * 0.5f, (float)z + outwards.y * 0.5f) : 0.0f;
        const float outside = std::max(swell - low, 0.0f);
        const float rate = std::sqrt(GRAVITY / std::clamp(-low, 0.05f, rules.mostDepth));
        const float speed = std::clamp(swell * rate * facing + rate * (depth - outside), -rules.mostSpeed, rules.mostSpeed);
        CORE_ASSERT(std::isfinite(speed));
        return low < 0.0f || depth > 0.0f ? speed * std::min(speed > 0.0f ? depth : outside, rules.mostDepth) : 0.0f;
    }

    void WaterGrid::findFlows(const Rules& rules)
    {
        CORE_ASSERT(rules.across == mAcross);
        eachStretch([this, &rules](Stretch on)
        {
            const int z = on.z;
            const std::size_t from = find(0, z);
            for (std::size_t at = from + (std::size_t)on.first; at < from + (std::size_t)on.end; at++)
            {
                const float here = mDepth[at];
                const float across = mAcrossSpeed[at];
                const float down = mDownSpeed[at];
                mAcrossFlow[at] = across * std::min(across > 0.0f ? here : mDepth[at + 1], rules.mostDepth);
                mDownFlow[at] = down * std::min(down > 0.0f ? here : mDepth[at + (std::size_t)mWide], rules.mostDepth);
            }
            mAcrossFlow[from - 1] = on.first == 0 ? -leaveBy(rules, 0, z, { -1.0f, 0.0f }) : mAcrossFlow[from - 1];
            const std::size_t last = from + (std::size_t)mAcross - 1;
            mAcrossFlow[last] = on.end == mAcross ? leaveBy(rules, mAcross - 1, z, { 1.0f, 0.0f }) : mAcrossFlow[last];
        });
        for (int x = 0; x < mAcross; x++)
        {
            mDownFlow[find(x, -1)] = isAwake(x, 0) ? -leaveBy(rules, x, 0, { 0.0f, -1.0f }) : 0.0f;
            mDownFlow[find(x, mAcross - 1)] = isAwake(x, mAcross - 1) ? leaveBy(rules, x, mAcross - 1, { 0.0f, 1.0f }) : 0.0f;
        }
    }

    bool WaterGrid::isShut(int x, int z, int right, int down) const
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        CORE_ASSERT(right + down == 1);
        const bool isLast = right != 0 ? x % BLOCK == BLOCK - 1 && x + 1 < mAcross : z % BLOCK == BLOCK - 1 && z + 1 < mAcross;
        return isLast && !isAwake(x + right, z + down);
    }

    void WaterGrid::carryRow(const Rules& rules, Stretch on)
    {
        const int z = on.z;
        const std::ptrdiff_t down = mWide;
        const float gives = rules.seconds / rules.cell;
        CORE_ASSERT(z >= 0 && z < mAcross);
        const auto turn = [&rules, gives](float speed, float gains, float here, float there)
        {
            const float deep = 0.5f * (std::min(here, rules.mostDepth) + std::min(there, rules.mostDepth));
            return deep > DRY ? speed + std::clamp(gains * gives / deep, -rules.mostSpeed, rules.mostSpeed) : speed;
        };
        for (int x = on.first; x < on.end; x++)
        {
            const std::size_t at = find(x, z);
            const float* pU = mAcrossSpeed.data() + at;
            const float* pW = mDownSpeed.data() + at;
            const float* pDepth = mDepth.data() + at;
            const float* pFoam = mFoam.data() + at;
            const float* pRight = mAcrossFlow.data() + at;
            const float* pDown = mDownFlow.data() + at;
            const bool isShutAcross = isShut(x, z, 1, 0);
            const bool isShutDown = isShut(x, z, 0, 1);
            mNextAcross[at] = isShutAcross ? 0.0f : pU[0];
            mNextDown[at] = isShutDown ? 0.0f : pW[0];
            const float spreads = std::max(pU[0] - pU[-1] + pW[0] - pW[-down], 0.0f);
            const float goes = carryFoam(pU[0], pFoam, 1) - carryFoam(pU[-1], pFoam - 1, 1) + carryFoam(pW[0], pFoam, down) - carryFoam(pW[-down], pFoam - down, down);
            mNextFoam[at] = std::clamp(pFoam[0] - gives * (goes - spreads * pFoam[0] * RISES_AGAIN), 0.0f, MOST_FOAM);
            if (x < mAcross - 1 && std::max(pDepth[0], pDepth[1]) > DRY && !isShutAcross)
            {
                const float gains = bring(pU, 1, 0.5f * (pRight[-1] + pRight[0]), 0.5f * (pRight[0] + pRight[1])) +
                                    bring(pU, down, 0.5f * (pDown[-down] + pDown[1 - down]), 0.5f * (pDown[0] + pDown[1]));
                mNextAcross[at] = turn(pU[0], gains, pDepth[0], pDepth[1]);
            }
            if (z < mAcross - 1 && std::max(pDepth[0], pDepth[down]) > DRY && !isShutDown)
            {
                const float gains = bring(pW, down, 0.5f * (pDown[-down] + pDown[0]), 0.5f * (pDown[0] + pDown[down])) +
                                    bring(pW, 1, 0.5f * (pRight[-1] + pRight[down - 1]), 0.5f * (pRight[0] + pRight[down]));
                mNextDown[at] = turn(pW[0], gains, pDepth[0], pDepth[down]);
            }
        }
    }

    void WaterGrid::carry(const Rules& rules)
    {
        findFlows(rules);
        eachStretch([this, &rules](Stretch on) { carryRow(rules, on); });
        mAcrossSpeed.swap(mNextAcross);
        mDownSpeed.swap(mNextDown);
        mFoam.swap(mNextFoam);
        closeAll();
        CORE_ASSERT(rules.seconds > 0.0f);
    }

    void WaterGrid::pourRow(const Rules& rules, const Changes& changes, Stretch on)
    {
        const int z = on.z;
        CORE_ASSERT(z >= 0 && z < mAcross);
        const float middle = 0.5f * (float)(mAcross - 1);
        for (int x = on.first; x < on.end; x++)
        {
            const std::size_t at = find(x, z);
            const Vector2 place = { ((float)x - middle) * rules.cell, ((float)z - middle) * rules.cell };
            const auto findNear = [place](const Vector4& each)
            {
                const Vector2 off = (place - Vector2{ each.x, each.y }) / each.z;
                return dot(off, off);
            };
            for (const Vector4& pour : changes.pours)
            {
                const float near = std::clamp(1.0f - findNear(pour), 0.0f, 1.0f);
                mDepth[at] = std::max(mDepth[at] + pour.w * near * near, 0.0f);
            }
            for (const Vector4& foamed : changes.foams)
            {
                mFoam[at] = mDepth[at] > DRY ? std::max(mFoam[at], foamed.w * std::clamp(1.3f - 1.3f * findNear(foamed), 0.0f, 1.0f)) : mFoam[at];
            }
            for (std::size_t i = 0; i < changes.currents.size(); i++)
            {
                const float near = std::clamp(1.0f - findNear(changes.currents[i]), 0.0f, 1.0f);
                const float share = changes.currents[i].w * near * near;
                mAcrossSpeed[at] = std::lerp(mAcrossSpeed[at], changes.currentSpeeds[i].x, share);
                mDownSpeed[at] = std::lerp(mDownSpeed[at], changes.currentSpeeds[i].y, share);
            }
        }
    }

    void WaterGrid::fillRow(const Rules& rules, const Changes& changes, Stretch on)
    {
        const int z = on.z;
        const float gives = rules.seconds / rules.cell;
        const auto cut = [this](float flow, std::size_t from, std::size_t to) { return flow * mShare[flow > 0.0f ? from : to]; };
        CORE_ASSERT(gives > 0.0f);
        for (int x = on.first; x < on.end; x++)
        {
            const std::size_t at = find(x, z);
            const std::size_t above = at - (std::size_t)mWide;
            const std::size_t below = at + (std::size_t)mWide;
            const float leaves = cut(mAcrossFlow[at], at, at + 1) - cut(mAcrossFlow[at - 1], at - 1, at) + cut(mDownFlow[at], at, below) - cut(mDownFlow[above], above, at);
            mDepth[at] = std::max(mDepth[at] - gives * leaves, 0.0f);
        }
        !changes.pours.empty() || !changes.foams.empty() || !changes.currents.empty() ? pourRow(rules, changes, on) : void();
        soakRow(rules, changes, on);
        rules.mouth.z > 0.0f ? holdRow(rules, on) : void();
    }

    void WaterGrid::soakRow(const Rules& rules, const Changes& changes, Stretch on)
    {
        const int z = on.z;
        CORE_ASSERT(changes.rises >= 0.0f && changes.soaks >= 0.0f);
        for (int x = on.first; x < on.end; x++)
        {
            const std::size_t at = find(x, z);
            const std::size_t cell = (std::size_t)z * (std::size_t)mAcross + (std::size_t)x;
            const WaterSurface::Soil& soil = mSoil[cell];
            const float low = mGround[at];
            if (mDepth[at] > 0.0f && soil.drinks < 0.0f)
            {
                mDepth[at] *= std::exp(soil.drinks * rules.seconds);
                mFoam[at] = 0.0f;
            }
            else if (mDepth[at] > 0.0f)
            {
                const float fast = mAcrossSpeed[at] * mAcrossSpeed[at] + mDownSpeed[at] * mDownSpeed[at];
                const float drinks = soil.drinks * std::lerp(1.0f, 1.0f / (1.0f + fast * WaterNumbers::CALMS), soil.calms) * std::lerp(WaterNumbers::DRY_DRINKS, 1.0f, mWet[cell].x);
                mDepth[at] = std::max(mDepth[at] - (changes.soaks * drinks - (low < 0.0f ? changes.evens : 0.0f)) * rules.seconds, 0.0f);
            }
            const float missing = -low - mDepth[at];
            mDepth[at] += missing > 0.0f && low < 0.0f ? std::min(changes.rises * rules.seconds, missing) : 0.0f;
        }
    }

    void WaterGrid::holdRow(const Rules& rules, Stretch on)
    {
        const int z = on.z;
        const float middle = 0.5f * (float)(mAcross - 1);
        CORE_ASSERT(rules.mouth.z > 0.0f);
        for (int x = on.first; x < on.end; x++)
        {
            const Vector2 off = Vector2{ ((float)x - middle) * rules.cell - rules.mouth.x, ((float)z - middle) * rules.cell - rules.mouth.y };
            const float ahead = length(off) < rules.mouth.z * 1.1f + 2.0f * rules.cell ? std::clamp(dot(off, rules.mouthWay) / (0.15f * rules.mouth.z), 0.0f, 1.0f) : 0.0f;
            const float share = std::max(std::clamp(2.0f - 2.0f * length(off) / rules.mouth.z, 0.0f, 1.0f), ahead); // Or it would run up onto what's past it
            const std::size_t at = find(x, z);
            mDepth[at] = std::lerp(mDepth[at], std::max(rules.mouth.w - mGround[at], 0.0f), share);
            mAcrossSpeed[at] = std::lerp(mAcrossSpeed[at], rules.mouthSpeed.x, share);
            mDownSpeed[at] = std::lerp(mDownSpeed[at], rules.mouthSpeed.y, share);
            mFoam[at] *= 1.0f - share;
        }
    }

    void WaterGrid::fill(const Rules& rules, const Changes& changes)
    {
        findFlows(rules);
        eachStretch([this, &rules](Stretch on)
        {
            const int z = on.z;
            for (int x = on.first; x < on.end; x++)
            {
                const std::size_t at = find(x, z);
                const float leaves = std::max(mAcrossFlow[at], 0.0f) + std::max(-mAcrossFlow[at - 1], 0.0f) + std::max(mDownFlow[at], 0.0f) + std::max(-mDownFlow[at - (std::size_t)mWide], 0.0f);
                const float has = mDepth[at] * rules.cell / rules.seconds;
                mShare[at] = leaves > has ? has / leaves : 1.0f;
            }
        });
        eachStretch([this, &rules, &changes](Stretch on) { fillRow(rules, changes, on); });
        widen(mDepth);
        widen(mFoam);
        CORE_ASSERT(changes.soaks >= 0.0f && changes.rises >= 0.0f);
    }

    float WaterGrid::foam(const Rules& rules, float foaming, std::size_t at) const
    {
        // Where cells are wide, speeds change less from one to the next
        const float finer = std::max(rules.cell / 0.0625f, 1.0f);
        const float calmest = 1.8f / std::sqrt(finer);
        const std::size_t down = (std::size_t)mWide;
        const float u = mAcrossSpeed[at];
        const float w = mDownSpeed[at];
        const float depth = mDepth[at];
        CORE_ASSERT(rules.cell > 0.0f);
        const float closing = -(u - mAcrossSpeed[at - 1] + w - mDownSpeed[at - down]) / rules.cell;
        const float turning = std::abs(mDownSpeed[at + 1] - w - mAcrossSpeed[at + down] + u) / rules.cell;
        const float calm = std::max(calmest, 0.1f * std::sqrt(GRAVITY * depth) / rules.cell);
        const float rough = std::max(closing + turning * 0.35f - calm, 0.0f) * finer * std::clamp((depth - 0.004f) / 0.03f, 0.0f, 1.0f);
        const float quick = rough > 0.0f ? std::clamp(std::sqrt(u * u + w * w) * 1.4f - 0.25f, 0.0f, 1.0f) : 0.0f;
        const float here = mFoam[at];
        const float made = foaming * rough * (0.3f + quick) * 0.7f * std::clamp(1.1f - here, 0.0f, 1.0f);
        return std::max(here + rules.seconds * (made - here * (0.05f + here * 0.75f) - 0.035f), 0.0f);
    }

    float WaterGrid::eddy(const Rules& rules, int x, int z) const
    {
        constexpr float EDDIES = 0.25f;
        constexpr float MOST = 0.2f;
        constexpr float DEEP = 0.02f; // Metres
        if (x < 0 || z < 0 || x >= mAcross - 1 || z >= mAcross - 1)
        {
            return 0.0f;
        }
        const std::size_t at = find(x, z);
        const std::size_t below = at + (std::size_t)mWide;
        const float turns = mDownSpeed[at + 1] - mDownSpeed[at] - mAcrossSpeed[below] + mAcrossSpeed[at];
        const bool isDeep = std::min({ mDepth[at], mDepth[at + 1], mDepth[below], mDepth[below + 1] }) > DEEP;
        CORE_ASSERT(rules.cell > 0.0f);
        return isDeep ? turns * std::min(EDDIES * rules.seconds / rules.cell * std::abs(turns), MOST) : 0.0f;
    }

    float WaterGrid::squeeze(const Rules& rules, int x, int z) const
    {
        constexpr float SQUEEZES = 1.5f;
        constexpr float MOST = 0.2f;
        constexpr float DEEP = 0.02f; // Metres
        if (std::min(x, z) <= 0 || std::max(x, z) >= mAcross - 1)
        {
            return 0.0f;
        }
        const std::size_t at = find(x, z);
        CORE_ASSERT(rules.cell > 0.0f);
        const float closing = std::max(mAcrossSpeed[at - 1] - mAcrossSpeed[at] + mDownSpeed[at - (std::size_t)mWide] - mDownSpeed[at], 0.0f);
        return mDepth[at] > DEEP ? closing * std::min(SQUEEZES * rules.seconds / rules.cell * closing, MOST) : 0.0f;
    }

    void WaterGrid::pushRow(const Rules& rules, const Changes& changes, Stretch on)
    {
        const int z = on.z;
        const std::ptrdiff_t down = mWide;
        const float falls = GRAVITY * rules.seconds / rules.cell;
        const float rough = GRAVITY * changes.roughness * changes.roughness;
        const auto pushed = [this, &rules, falls, rough](float speed, float aside, std::size_t at, std::size_t to)
        {
            const float here = mDepth[at];
            const float there = mDepth[to];
            const float high = mGround[at] + here;
            const float highThere = mGround[to] + there;
            if ((here <= DRY && mGround[at] >= highThere) || (there <= DRY && mGround[to] >= high))
            {
                return 0.0f;
            }
            const float faster = speed - falls * (highThere - high);
            const float deep = std::max(std::max(high, highThere) - std::max(mGround[at], mGround[to]), 1.0e-4f);
            const float drag = rough * std::sqrt(faster * faster + aside * aside) / (deep * std::cbrt(deep)) + STICKS / (deep * deep);
            const float settles = SETTLES * std::max(1.0f - std::abs(faster) / SLOW, 0.0f);
            return std::clamp(faster / (1.0f + rules.seconds * (drag + settles)), -rules.mostSpeed, rules.mostSpeed);
        };
        CORE_ASSERT(z >= 0 && z < mAcross);
        float before = eddy(rules, on.first - 1, z);
        float squeezed = squeeze(rules, on.first, z);
        for (int x = on.first; x < on.end; x++)
        {
            const std::size_t at = find(x, z);
            const float turns = eddy(rules, x, z);
            const float next = squeeze(rules, x + 1, z);
            const float below = squeeze(rules, x, z + 1);
            const float* pU = mAcrossSpeed.data() + at;
            const float* pW = mDownSpeed.data() + at;
            const float beside = 0.25f * (pW[0] + pW[1] + pW[-down] + pW[1 - down]);
            const float aside = 0.25f * (pU[0] + pU[down] + pU[-1] + pU[down - 1]);
            mNextFoam[at] = foam(rules, changes.foaming, at);
            mNextAcross[at] = x < mAcross - 1 && !isShut(x, z, 1, 0) ? pushed(pU[0] - turns + eddy(rules, x, z - 1) + squeezed - next, beside, at, at + 1) : 0.0f;
            mNextDown[at] = z < mAcross - 1 && !isShut(x, z, 0, 1) ? pushed(pW[0] + turns - before + squeezed - below, aside, at, at + (std::size_t)mWide) : 0.0f;
            before = turns;
            squeezed = next;
        }
    }

    void WaterGrid::push(const Rules& rules, const Changes& changes)
    {
        eachStretch([this, &rules, &changes](Stretch on) { pushRow(rules, changes, on); });
        mAcrossSpeed.swap(mNextAcross);
        mDownSpeed.swap(mNextDown);
        mFoam.swap(mNextFoam);
        closeAll();
        CORE_ASSERT(changes.roughness >= 0.0f);
    }

    void WaterGrid::step(const Rules& rules, const Changes& changes)
    {
        CORE_ASSERT(rules.across == mAcross && mAcross > 0);
        CORE_ASSERT(rules.seconds > 0.0f);
        carry(rules);
        fill(rules, changes);
        push(rules, changes);
    }

    void WaterGrid::soak(const Rules& rules)
    {
        CORE_ASSERT(rules.seconds >= 0.0f);
        eachStretch([this, &rules](Stretch on)
        {
            const int z = on.z;
            for (int x = on.first; x < on.end; x++)
            {
                const std::size_t at = find(x, z);
                Vector2& wet = mWet[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x];
                const Vector2 before = wet;
                wet.y = std::max(std::clamp(mDepth[at] / FILM, 0.0f, 1.0f), wet.y - rules.seconds / FILM_LASTS);
                const float least = rules.seeps ? std::clamp(1.0f - mGround[at] / SEEPS, 0.0f, 1.0f) : 0.0f;
                wet.x = mDepth[at] > 0.001f ? std::min(wet.x + rules.seconds * 4.0f, 1.0f) : std::max(wet.x - rules.seconds / DAMP_LASTS, least);
                mIsChanging[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] = std::max(std::abs(wet.x - before.x), std::abs(wet.y - before.y)) > 1.0e-6f ? 1 : 0;
            }
        });
    }

    void WaterGrid::drift(const Rules& rules, bool startsFirst, bool startsSecond)
    {
        CORE_ASSERT(rules.cell > 0.0f);
        const float last = (float)(mAcross - 1) - 0.001f;
        eachStretch([this, &rules, last, startsFirst, startsSecond](Stretch on)
        {
            const int z = on.z;
            for (int x = on.first; x < on.end; x++)
            {
                const std::size_t at = find(x, z);
                const Vector2 speed = mDepth[at] > 0.0f ? Vector2{ mAcrossSpeed[at] + mAcrossSpeed[at - 1], mDownSpeed[at] + mDownSpeed[at - (std::size_t)mWide] } * 0.5f : Vector2{};
                const Vector2 way = speed * rules.seconds;
                const float fromX = std::clamp((float)x - way.x / rules.cell, 0.0f, last);
                const float fromZ = std::clamp((float)z - way.y / rules.cell, 0.0f, last);
                const std::size_t low = (std::size_t)fromZ * (std::size_t)mAcross + (std::size_t)fromX;
                const float right = fromX - std::floor(fromX);
                const float down = fromZ - std::floor(fromZ);
                const auto mix = [](const Vector4& one, const Vector4& other, float share) { return Vector4{ std::lerp(one.x, other.x, share), std::lerp(one.y, other.y, share), std::lerp(one.z, other.z, share), std::lerp(one.w, other.w, share) }; };
                const Vector4 now = mix(mix(mDrift[low], mDrift[low + 1], right), mix(mDrift[low + (std::size_t)mAcross], mDrift[low + (std::size_t)mAcross + 1], right), down);
                mNextDrift[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] = { startsFirst ? 0.0f : now.x + way.x, startsFirst ? 0.0f : now.y + way.y, startsSecond ? 0.0f : now.z + way.x,
                                                                                      startsSecond ? 0.0f : now.w + way.y };
            }
        });
        mDrift.swap(mNextDrift);
        CORE_ASSERT(mDrift.size() == mNextDrift.size());
    }

    // As isGoing() in water_wet.comp.hlsl
    bool WaterGrid::isGoing(const Rules& rules, const Changes& changes, std::size_t cell, std::size_t at) const
    {
        CORE_ASSERT(cell < mSoil.size() && at < mDepth.size());
        const float drinks = mSoil[cell].drinks * (mSoil[cell].drinks > 0.0f ? changes.soaks : 1.0f);
        const bool isMadeUpFor = rules.keepsLevel && mGround[at] < 0.0f && drinks > 0.0f;
        return (mDepth[at] > LEAST && drinks != 0.0f && !isMadeUpFor) || (changes.rises > 0.0f && -mGround[at] - mDepth[at] > LEAST);
    }

    // As isLeaning() there
    bool WaterGrid::isLeaning(int x, int z) const
    {
        constexpr float STEP = 0.0015f;
        constexpr std::array<GroundPoint, 4> BESIDE = { { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } } };
        const std::size_t here = find(x, z);
        CORE_ASSERT(here < mDepth.size());
        return std::any_of(BESIDE.begin(), BESIDE.end(), [this, x, z, here](GroundPoint off)
        {
            const GroundPoint to = { x + off.x, z + off.z };
            if (to.x < 0 || to.z < 0 || to.x >= mAcross || to.z >= mAcross || isAwake(to.x, to.z))
            {
                return false;
            }
            const std::size_t there = find(to.x, to.z);
            const float over = mGround[here] + mDepth[here] - mGround[there] - mDepth[there];
            return (over > STEP && mDepth[here] > LEAST) || (over < -STEP && mDepth[there] > LEAST);
        });
    }

    void WaterGrid::tell(const Rules& rules, const Changes& changes, std::span<std::uint32_t> told) const
    {
        constexpr float STILL = 0.006f; // Metres a second
        constexpr std::uint32_t RESTLESS = 0x8000u;
        CORE_ASSERT(told.size() == mWet.size() * 2);
        eachStretch([this, &rules, &changes, told](Stretch on)
        {
            const auto toByte = [](float share) { return (std::uint32_t)std::lround(std::clamp(share, 0.0f, 1.0f) * 255.0f); };
            for (int x = on.first; x < on.end; x++)
            {
                const std::size_t at = find(x, on.z);
                const std::size_t to = (std::size_t)on.z * (std::size_t)mAcross + (std::size_t)x;
                const float u = 0.5f * (mAcrossSpeed[at] + mAcrossSpeed[at - 1]);
                const float w = 0.5f * (mDownSpeed[at] + mDownSpeed[at - (std::size_t)mWide]);
                const bool isMoving = std::max(std::abs(mAcrossSpeed[at]), std::abs(mDownSpeed[at])) > STILL || mFoam[at] > 0.01f || mIsChanging[to] != 0;
                const bool isRestless = isMoving || isGoing(rules, changes, to, at) || isLeaning(x, on.z);
                told[to * 2] = toHalf(mDepth[at]) | (isRestless ? RESTLESS : 0u) | (toByte(mWet[to].x) << 16u) | (toByte(mFoam[at]) << 24u);
                told[to * 2 + 1] = toSignedHalf(u) | ((std::uint32_t)toSignedHalf(w) << 16u);
            }
        });
    }

    void WaterGrid::putBack(std::span<const WaterSurface::Cell> cells, std::span<const Vector2> wet)
    {
        CORE_ASSERT(cells.size() == mWet.size() && wet.size() == mWet.size());
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            const std::size_t at = find((int)i % mAcross, (int)i / mAcross);
            mDepth[at] = cells[i].depth;
            mAcrossSpeed[at] = cells[i].u;
            mDownSpeed[at] = cells[i].w;
            mFoam[at] = cells[i].foam;
        }
        std::copy(wet.begin(), wet.end(), mWet.begin());
        closeAll();
    }

    void WaterGrid::readAll(std::span<WaterSurface::Cell> cells) const
    {
        CORE_ASSERT(cells.size() == mWet.size());
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            const std::size_t at = find((int)i % mAcross, (int)i / mAcross);
            cells[i] = { mDepth[at], mAcrossSpeed[at], mDownSpeed[at], mFoam[at] };
        }
    }
}
