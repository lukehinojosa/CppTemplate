#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

#include <core/Assert.h>

// What the water's shaders do in a step, one cell after the other on the processor. It's what they're checked by, and what
// water does can be tested with it where there's no graphics card.
namespace model
{
    struct Cell
    {
        float depth = 0.0f;
        float u = 0.0f; // Through its side towards +x
        float w = 0.0f; // And towards +z
    };

    // A wave as water_values.hlsli has it
    struct Wave
    {
        float height = 0.0f;
        float number = 0.0f;
        float turn = 0.0f;
        float turning = 0.0f; // A second
    };

    struct Rules
    {
        float cell = 0.0625f;
        float seconds = 1.0f / 120.0f;
        float roughness = 0.02f;
        bool isSea = false;
        float wayX = 1.0f;
        float wayZ = 0.0f;
        std::array<Wave, 6> waves{};
    };

    class WaterModel
    {
    public:
        WaterModel(int across, const Rules& given) : rules(given), ground((std::size_t)across * (std::size_t)across), mAcross(across), mCells(ground.size()), mNext(ground.size()) {}

        Rules rules;
        std::vector<float> ground; // Row by row

        int getAcross() const { return mAcross; }
        std::size_t find(int x, int z) const { return (std::size_t)std::clamp(z, 0, mAcross - 1) * (std::size_t)mAcross + (std::size_t)std::clamp(x, 0, mAcross - 1); }
        Cell& at(int x, int z) { return mCells[find(x, z)]; }
        const Cell& read(int x, int z) const { return mCells[find(x, z)]; }
        float getSurface(int x, int z) const { return ground[find(x, z)] + read(x, z).depth; }

        void fillToLevel(float level = 0.0f)
        {
            for (std::size_t i = 0; i < mCells.size(); i++)
            {
                mCells[i] = { std::max(level - ground[i], 0.0f) };
            }
        }

        void step()
        {
            each([this](int x, int z) { return carry(x, z); });
            each([this](int x, int z) { return fill(x, z); });
            each([this](int x, int z) { return push(x, z); });
            std::for_each(rules.waves.begin(), rules.waves.end(), [this](Wave& wave) { wave.turn += wave.turning * rules.seconds; });
        }

        double getCubicMetres() const
        {
            double all = 0.0;
            std::for_each(mCells.begin(), mCells.end(), [&all](const Cell& cell) { all += cell.depth; });
            return all * rules.cell * rules.cell;
        }

        float getFastest() const
        {
            float fastest = 0.0f;
            std::for_each(mCells.begin(), mCells.end(), [&fastest](const Cell& cell) { fastest = std::max({ fastest, std::abs(cell.u), std::abs(cell.w) }); });
            return fastest;
        }

    private:
        static constexpr float GRAVITY = 9.81f;
        static constexpr float DRY = 1.0e-5f;
        static constexpr float LONGEST_STEP = 1.0f / 120.0f;

        using Five = std::array<float, 5>;

        template<typename Work> void each(const Work& work)
        {
            for (int i = 0; i < mAcross * mAcross; i++)
            {
                mNext[(std::size_t)i] = work(i % mAcross, i / mAcross);
            }
            mCells.swap(mNext);
        }

        float getMostSpeed() const { return 0.5f * rules.cell / LONGEST_STEP; }
        float getMostDepth() const
        {
            const float fastest = 0.6f * rules.cell / LONGEST_STEP;
            return fastest * fastest / GRAVITY;
        }

        float sideU(int x, int z) const { return x < 0 || x >= mAcross - 1 ? 0.0f : read(x, z).u; }
        float sideW(int x, int z) const { return z < 0 || z >= mAcross - 1 ? 0.0f : read(x, z).w; }

        static float limit(float behind, float here, float ahead)
        {
            const float one = here - behind;
            const float other = ahead - here;
            return one * other <= 0.0f ? 0.0f : one * other / (one + other);
        }

        static float bring(const Five& speeds, float before, float after)
        {
            const float middle = speeds[2];
            const float left = before > 0.0f ? speeds[1] + limit(speeds[0], speeds[1], middle) : middle - limit(speeds[1], middle, speeds[3]);
            const float right = after > 0.0f ? middle + limit(speeds[1], middle, speeds[3]) : speeds[3] - limit(middle, speeds[3], speeds[4]);
            return before * (left - middle) - after * (right - middle);
        }

        float turn(float speed, float gains, float here, float there) const
        {
            const float deep = 0.5f * (std::min(here, getMostDepth()) + std::min(there, getMostDepth()));
            return deep > DRY ? speed + std::clamp(gains * rules.seconds / (rules.cell * deep), -getMostSpeed(), getMostSpeed()) : speed;
        }

        Cell carry(int x, int z) const
        {
            Cell cell = read(x, z);
            if (x < mAcross - 1)
            {
                const Five along = { sideU(x - 2, z), sideU(x - 1, z), cell.u, sideU(x + 1, z), sideU(x + 2, z) };
                const Five aside = { sideU(x, z - 2), sideU(x, z - 1), cell.u, sideU(x, z + 1), sideU(x, z + 2) };
                const float gains = bring(along, 0.5f * (flowU(x - 1, z) + flowU(x, z)), 0.5f * (flowU(x, z) + flowU(x + 1, z))) +
                                    bring(aside, 0.5f * (flowW(x, z - 1) + flowW(x + 1, z - 1)), 0.5f * (flowW(x, z) + flowW(x + 1, z)));
                cell.u = turn(cell.u, gains, cell.depth, read(x + 1, z).depth);
            }
            if (z < mAcross - 1)
            {
                const Five along = { sideW(x, z - 2), sideW(x, z - 1), cell.w, sideW(x, z + 1), sideW(x, z + 2) };
                const Five aside = { sideW(x - 2, z), sideW(x - 1, z), cell.w, sideW(x + 1, z), sideW(x + 2, z) };
                const float gains = bring(along, 0.5f * (flowW(x, z - 1) + flowW(x, z)), 0.5f * (flowW(x, z) + flowW(x, z + 1))) +
                                    bring(aside, 0.5f * (flowU(x - 1, z) + flowU(x - 1, z + 1)), 0.5f * (flowU(x, z) + flowU(x, z + 1)));
                cell.w = turn(cell.w, gains, cell.depth, read(x, z + 1).depth);
            }
            return cell;
        }

        float pass(float speed, float here, float there) const { return speed * std::min(speed > 0.0f ? here : there, getMostDepth()); }

        float findSwell(float x, float z) const
        {
            const float middle = 0.5f * (float)(mAcross - 1);
            constexpr std::array<float, 6> SLANTS = { 0.06f, -0.35f, 0.5f, -0.8f, 0.3f, 0.9f };
            const float along = ((x - middle) * rules.wayX + (z - middle) * rules.wayZ) * rules.cell;
            const float aside = ((z - middle) * rules.wayX - (x - middle) * rules.wayZ) * rules.cell;
            float sum = 0.0f;
            for (std::size_t i = 0; i < SLANTS.size(); i++)
            {
                sum += rules.waves[i].height * std::cos(rules.waves[i].number * (along + SLANTS[i] * aside) - rules.waves[i].turn);
            }
            return sum;
        }

        float leaveBy(int x, int z, float outX, float outZ) const
        {
            const float facing = rules.wayX * outX + rules.wayZ * outZ;
            if (!rules.isSea || std::abs(facing) < 0.5f)
            {
                return 0.0f;
            }
            const float low = ground[find(x, z)];
            const float depth = read(x, z).depth;
            const float swell = facing < 0.0f ? findSwell((float)x + outX * 0.5f, (float)z + outZ * 0.5f) : 0.0f;
            const float outside = std::max(swell - low, 0.0f);
            const float rate = std::sqrt(GRAVITY / std::clamp(-low, 0.05f, getMostDepth()));
            const float speed = std::clamp(swell * rate * facing + rate * (depth - outside), -getMostSpeed(), getMostSpeed());
            return low < 0.0f || depth > 0.0f ? pass(speed, depth, outside) : 0.0f;
        }

        float flowU(int x, int z) const
        {
            if (z < 0 || z >= mAcross || x < -1 || x >= mAcross)
            {
                return 0.0f;
            }
            return x == -1 ? -leaveBy(0, z, -1.0f, 0.0f) : x == mAcross - 1 ? leaveBy(x, z, 1.0f, 0.0f) : pass(read(x, z).u, read(x, z).depth, read(x + 1, z).depth);
        }
        float flowW(int x, int z) const
        {
            if (x < 0 || x >= mAcross || z < -1 || z >= mAcross)
            {
                return 0.0f;
            }
            return z == -1 ? -leaveBy(x, 0, 0.0f, -1.0f) : z == mAcross - 1 ? leaveBy(x, z, 0.0f, 1.0f) : pass(read(x, z).w, read(x, z).depth, read(x, z + 1).depth);
        }

        // How much of what would leave a cell can
        float findShare(int x, int z) const
        {
            if (x < 0 || z < 0 || x >= mAcross || z >= mAcross)
            {
                return 1.0f;
            }
            const float leaves = std::max(flowU(x, z), 0.0f) + std::max(-flowU(x - 1, z), 0.0f) + std::max(flowW(x, z), 0.0f) + std::max(-flowW(x, z - 1), 0.0f);
            const float has = read(x, z).depth * rules.cell / rules.seconds;
            return leaves > has ? has / leaves : 1.0f;
        }

        Cell fill(int x, int z) const
        {
            const auto cutU = [this](int i, int j) { return flowU(i, j) * (flowU(i, j) > 0.0f ? findShare(i, j) : findShare(i + 1, j)); };
            const auto cutW = [this](int i, int j) { return flowW(i, j) * (flowW(i, j) > 0.0f ? findShare(i, j) : findShare(i, j + 1)); };
            Cell cell = read(x, z);
            cell.depth = std::max(cell.depth - rules.seconds / rules.cell * (cutU(x, z) - cutU(x - 1, z) + cutW(x, z) - cutW(x, z - 1)), 0.0f);
            return cell;
        }

        float pushBetween(float speed, float aside, std::size_t here, std::size_t there) const
        {
            constexpr float STICKS = 3.0e-6f;
            const float high = ground[here] + mCells[here].depth;
            const float highThere = ground[there] + mCells[there].depth;
            if ((mCells[here].depth <= DRY && ground[here] >= highThere) || (mCells[there].depth <= DRY && ground[there] >= high))
            {
                return 0.0f;
            }
            const float pushed = speed - GRAVITY * rules.seconds / rules.cell * (highThere - high);
            const float deep = std::max(std::max(high, highThere) - std::max(ground[here], ground[there]), 1.0e-4f);
            const float drag = GRAVITY * rules.roughness * rules.roughness * std::hypot(pushed, aside) / std::pow(deep, 4.0f / 3.0f) + STICKS / (deep * deep);
            const float settles = 0.3f * std::max(1.0f - std::abs(pushed) / 0.03f, 0.0f);
            return std::clamp(pushed / (1.0f + rules.seconds * (drag + settles)), -getMostSpeed(), getMostSpeed());
        }

        float eddy(int x, int z) const
        {
            if (x < 0 || z < 0 || x >= mAcross - 1 || z >= mAcross - 1)
            {
                return 0.0f;
            }
            const float turns = sideW(x + 1, z) - read(x, z).w - sideU(x, z + 1) + read(x, z).u;
            const bool isDeep = std::min({ read(x, z).depth, read(x + 1, z).depth, read(x, z + 1).depth, read(x + 1, z + 1).depth }) > 0.02f;
            return isDeep ? turns * std::min(0.25f * rules.seconds / rules.cell * std::abs(turns), 0.2f) : 0.0f;
        }

        float squeeze(int x, int z) const
        {
            if (std::min(x, z) <= 0 || std::max(x, z) >= mAcross - 1)
            {
                return 0.0f;
            }
            const float closing = std::max(sideU(x - 1, z) - sideU(x, z) + sideW(x, z - 1) - sideW(x, z), 0.0f);
            return read(x, z).depth > 0.02f ? closing * std::min(1.5f * rules.seconds / rules.cell * closing, 0.2f) : 0.0f;
        }

        Cell push(int x, int z) const
        {
            Cell cell = read(x, z);
            const float down = 0.25f * (sideW(x, z) + sideW(x + 1, z) + sideW(x, z - 1) + sideW(x + 1, z - 1));
            const float aside = 0.25f * (sideU(x, z) + sideU(x, z + 1) + sideU(x - 1, z) + sideU(x - 1, z + 1));
            cell.u = x < mAcross - 1 ? pushBetween(cell.u - eddy(x, z) + eddy(x, z - 1) + squeeze(x, z) - squeeze(x + 1, z), down, find(x, z), find(x + 1, z)) : 0.0f;
            cell.w = z < mAcross - 1 ? pushBetween(cell.w + eddy(x, z) - eddy(x - 1, z) + squeeze(x, z) - squeeze(x, z + 1), aside, find(x, z), find(x, z + 1)) : 0.0f;
            return cell;
        }

        int mAcross;
        std::vector<Cell> mCells;
        std::vector<Cell> mNext;
    };
}
