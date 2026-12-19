#include "CloudFronts.h"

#include <cmath>
#include <numbers>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr double TURN = 2.0 * std::numbers::pi;
        constexpr double KILOMETRE = 1000.0;

        // Kilometres from one crest to the next, and which way it faces in degrees. The last four are bent by the first.
        struct Wave
        {
            double length = 1.0;
            double facing = 0.0;
        };
        constexpr std::array<Wave, CloudFronts::WAVES> LIST = { Wave{ 733.0, 17.0 }, Wave{ 461.0, 101.0 }, Wave{ 307.0, 59.0 }, Wave{ 211.0, 148.0 },
                                                                Wave{ 149.0, 83.0 }, Wave{ 103.0, 5.0 },   Wave{ 73.0, 127.0 }, Wave{ 53.0, 41.0 } };
        // The same numbers as in clouds.hlsli
        constexpr float LARGE = 0.3f;
        constexpr float SMALL = 0.3f;
        constexpr float BENT = 1.1f;

        Vector2 getWay(std::size_t wave)
        {
            CORE_ASSERT(wave < CloudFronts::WAVES);
            const double facing = LIST[wave].facing / 360.0 * TURN;
            const double turns = TURN / LIST[wave].length;
            CORE_ASSERT(turns > 0.0);
            return { (float)(std::cos(facing) * turns), (float)(std::sin(facing) * turns) };
        }

        float getPart(const Vector4& values, std::size_t which)
        {
            CORE_ASSERT(which < 4);
            return which == 0 ? values.x : which == 1 ? values.y : which == 2 ? values.z : values.w;
        }
    }

    // How unusual the weather is round a place
    float CloudFronts::findOff(double x, double z) const
    {
        constexpr double AROUND = 22.0 * KILOMETRE;
        constexpr std::array<double, 3> SIDES = { -1.0, 0.0, 1.0 };
        const float middle = getAt(x, z);
        float total = 0.0f;
        for (const double across : SIDES)
        {
            for (const double along : SIDES)
            {
                total += getAt(x + across * AROUND, z + along * AROUND);
            }
        }
        CORE_ASSERT(std::isfinite(total));
        CORE_ASSERT(std::abs(middle) <= MOST + 0.001f);
        return std::abs(middle) + std::abs(total / 9.0f);
    }

    void CloudFronts::start(std::uint32_t seed)
    {
        constexpr int TRIES = 400;
        constexpr double STEP = 9973.0 * KILOMETRE; // Far enough that each try is somewhere else
        float best = MOST * 2.0f;
        const double first = (double)(seed % 4096u) * 1777.0 * KILOMETRE;
        mX = 0.0;
        mZ = 0.0;
        double found = first;
        for (int i = 0; i < TRIES; i++)
        {
            const double x = first + (double)i * STEP;
            const float off = findOff(x, -0.37 * x);
            if (off < best)
            {
                best = off;
                found = x;
            }
        }
        mX = found;
        mZ = -0.37 * found;
        CORE_ASSERT(best < MOST * 2.0f);
        CORE_ASSERT(std::isfinite(mX + mZ));
    }

    CloudFronts::Values CloudFronts::describe(double x, double z) const
    {
        Values values;
        CORE_ASSERT(std::isfinite(x + z));
        for (std::size_t i = 0; i < WAVES; i += 4)
        {
            std::array<Vector2, 4> ways{};
            std::array<float, 4> places{};
            for (std::size_t j = 0; j < 4; j++)
            {
                ways[j] = getWay(i + j);
                const double facing = LIST[i + j].facing / 360.0 * TURN;
                const double turns = ((x + mX) * std::cos(facing) + (z + mZ) * std::sin(facing)) / (LIST[i + j].length * KILOMETRE);
                places[j] = (float)((turns - std::floor(turns)) * TURN);
            }
            const std::size_t row = i / 4 * 3;
            values[row] = { ways[0].x, ways[1].x, ways[2].x, ways[3].x };
            values[row + 1] = { ways[0].y, ways[1].y, ways[2].y, ways[3].y };
            values[row + 2] = { places[0], places[1], places[2], places[3] };
        }
        CORE_ASSERT(std::isfinite(values[2].x));
        return values;
    }

    float CloudFronts::getAt(double x, double z) const
    {
        const Values values = describe(x, z);
        std::array<float, 4> large{};
        float total = 0.0f;
        for (std::size_t i = 0; i < 4; i++)
        {
            large[i] = std::sin(getPart(values[2], i));
            total += large[i] * LARGE;
        }
        for (std::size_t i = 0; i < 4; i++)
        {
            total += std::sin(getPart(values[5], i) + large[(i + 1) % 4] * BENT) * SMALL;
        }
        CORE_ASSERT(std::abs(total) <= MOST + 0.001f);
        return total;
    }
}
