#include "CloudNoise.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

#include "core/Assert.h"
#include "engine/Math.h"
#include "engine/Parallel.h"

namespace engine::cloudNoise
{
    namespace
    {
        constexpr std::size_t PLACES = (std::size_t)SIZE * SIZE * SIZE;

        std::uint32_t scramble(int x, int y, int z, std::uint32_t seed)
        {
            std::uint32_t hash = (std::uint32_t)x * 374761393u + (std::uint32_t)y * 668265263u + (std::uint32_t)z * 2147483647u + seed * 1274126177u;
            hash = (hash ^ (hash >> 13)) * 1274126177u;
            hash = (hash ^ (hash >> 15)) * 2246822519u;
            return hash ^ (hash >> 16);
        }

        int wrap(int value, int cells)
        {
            return ((value % cells) + cells) % cells;
        }

        float toPart(std::uint32_t bits)
        {
            return (float)(bits & 1023u) / 1023.0f;
        }

        // Round lumps, each around a random place in its cell
        float getLumps(Vector3 place, int cells)
        {
            const Vector3 at = place * (float)cells;
            const int x = (int)std::floor(at.x);
            const int y = (int)std::floor(at.y);
            const int z = (int)std::floor(at.z);
            float nearest = 4.0f;
            for (int i = 0; i < 27; i++)
            {
                const int nx = x + i % 3 - 1;
                const int ny = y + i / 3 % 3 - 1;
                const int nz = z + i / 9 - 1;
                const std::uint32_t bits = scramble(wrap(nx, cells), wrap(ny, cells), wrap(nz, cells), (std::uint32_t)cells);
                const Vector3 away = Vector3{ (float)nx + toPart(bits), (float)ny + toPart(bits >> 10), (float)nz + toPart(bits >> 20) } - at;
                nearest = std::min(nearest, dot(away, away));
            }
            CORE_ASSERT(cells > 0);
            CORE_ASSERT(nearest >= 0.0f);
            return 1.0f - std::min(std::sqrt(nearest), 1.0f);
        }

        // Smooth hills and dips
        float getWaves(Vector3 place, int cells)
        {
            const Vector3 at = place * (float)cells;
            const Vector3 cell = { std::floor(at.x), std::floor(at.y), std::floor(at.z) };
            const Vector3 in = at - cell;
            const auto ease = [](float part) { return part * part * part * (part * (part * 6.0f - 15.0f) + 10.0f); };
            float total = 0.0f;
            for (int i = 0; i < 8; i++)
            {
                const Vector3 corner = { (float)(i & 1), (float)(i >> 1 & 1), (float)(i >> 2) };
                const std::uint32_t bits = scramble(wrap((int)(cell.x + corner.x), cells), wrap((int)(cell.y + corner.y), cells),
                                                    wrap((int)(cell.z + corner.z), cells), (std::uint32_t)cells + 77u);
                const Vector3 slope = { toPart(bits) * 2.0f - 1.0f, toPart(bits >> 10) * 2.0f - 1.0f, toPart(bits >> 20) * 2.0f - 1.0f };
                const auto count = [&ease](float part, float side) { return side > 0.5f ? ease(part) : 1.0f - ease(part); };
                total += dot(slope, in - corner) * count(in.x, corner.x) * count(in.y, corner.y) * count(in.z, corner.z);
            }
            CORE_ASSERT(cells > 0);
            CORE_ASSERT(std::isfinite(total));
            return total;
        }

        float getLarge(Vector3 place)
        {
            const float waves = getWaves(place, 4) + 0.5f * getWaves(place, 8) + 0.25f * getWaves(place, 16);
            const float lumps = 0.625f * getLumps(place, 4) + 0.25f * getLumps(place, 8) + 0.125f * getLumps(place, 16);
            return waves * 0.55f + lumps;
        }

        float getSmall(Vector3 place)
        {
            return 0.625f * getLumps(place, 6) + 0.25f * getLumps(place, 12) + 0.125f * getLumps(place, 24);
        }

        // Every brightness as common as any other, so that how much of it is over a line is easy to say
        void even(std::vector<float>& values)
        {
            constexpr std::size_t STEPS = 1024;
            const auto [low, high] = std::minmax_element(values.begin(), values.end());
            const float least = *low;
            const float span = std::max(*high - least, 0.0001f);
            std::array<std::size_t, STEPS + 1> below{};
            const auto toStep = [least, span](float value) { return std::min((std::size_t)((value - least) / span * (float)STEPS), STEPS - 1); };
            for (const float value : values)
            {
                below[toStep(value) + 1]++;
            }
            for (std::size_t i = 1; i < below.size(); i++)
            {
                below[i] += below[i - 1];
            }
            for (float& value : values)
            {
                const std::size_t step = toStep(value);
                const float part = (value - least) / span * (float)STEPS - (float)step;
                value = ((float)below[step] + part * (float)(below[step + 1] - below[step])) / (float)values.size();
            }
            CORE_ASSERT(below.back() == values.size());
        }

        std::uint8_t read(const std::vector<float>& values, int x, int y, int z)
        {
            const std::size_t place = ((std::size_t)wrap(z, SIZE) * SIZE + (std::size_t)wrap(y, SIZE)) * SIZE + (std::size_t)wrap(x, SIZE);
            return (std::uint8_t)std::lround(std::clamp(values[place], 0.0f, 1.0f) * 255.0f);
        }
    }

    std::array<double, 3> tilt(double along, double across, double up)
    {
        // The turn that leaves the nearest copies the least alike. The same numbers as in clouds.hlsli.
        return { along * 0.9941954 + across * 0.0580857 - up * 0.0905622, -along * 0.1075893 + across * 0.5367493 - up * 0.8368540, across * 0.8417400 + up * 0.5398831 };
    }

    std::vector<std::uint8_t> make()
    {
        constexpr std::size_t PARTS = 4;
        std::vector<float> large(PLACES);
        std::vector<float> small(PLACES);
        parallelFor(SIZE, [&large, &small](int first, int end)
        {
            for (int i = first * SIZE * SIZE; i < end * SIZE * SIZE; i++)
            {
                const int row = i / SIZE % SIZE;
                const int slice = i / SIZE / SIZE;
                const Vector3 place = Vector3{ (float)(i % SIZE) + 0.5f, (float)row + 0.5f, (float)slice + 0.5f } / (float)SIZE;
                large[(std::size_t)i] = getLarge(place);
                small[(std::size_t)i] = getSmall(place);
            }
        });
        even(large);
        even(small);
        std::vector<std::uint8_t> picture((std::size_t)PICTURE * PICTURE * PARTS);
        for (int i = 0; i < PICTURE * PICTURE; i++)
        {
            const int x = i % PICTURE;
            const int y = i / PICTURE;
            const int slice = y / ROOM * ACROSS + x / ROOM;
            std::uint8_t* pPixel = &picture[(std::size_t)i * PARTS];
            pPixel[0] = read(large, x % ROOM - 1, y % ROOM - 1, slice);
            pPixel[1] = read(small, x % ROOM - 1, y % ROOM - 1, slice);
            pPixel[2] = read(large, x % ROOM - 1, y % ROOM - 1, slice + 1);
            pPixel[3] = read(small, x % ROOM - 1, y % ROOM - 1, slice + 1);
        }
        CORE_ASSERT(large.size() == PLACES);
        CORE_ASSERT(picture.size() == (std::size_t)PICTURE * PICTURE * PARTS);
        return picture;
    }
}
