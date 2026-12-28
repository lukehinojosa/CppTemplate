#include "engine/RockShapes.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>
#include <utility>
#include <vector>

#include <core/Assert.h>

#include "engine/GroundPictures.h"

namespace engine
{
    namespace
    {
        constexpr int CUTS = 24; // Flat sides, before some are cut away by others
        constexpr int ACROSS = 24; // Squares each way on each of the six sides of the cube it's made from
        constexpr float SHARPNESS = 26.0f; // Of its edges
        constexpr float REPEATS = 1.5f; // Of the pictures, across each of those sides

        // From 0 to just under 1
        float pick(std::uint32_t a, std::uint32_t b, std::uint32_t seed)
        {
            std::uint32_t mixed = a * 73856093u ^ b * 19349663u ^ (seed + 1u) * 83492791u;
            mixed = (mixed ^ (mixed >> 15u)) * 2246822519u;
            mixed = (mixed ^ (mixed >> 13u)) * 3266489917u;
            return (float)((mixed ^ (mixed >> 16u)) >> 8u) / 16777216.0f;
        }

        struct Cut
        {
            Vector3 normal{};
            float away = 1.0f; // From where it's all measured
        };

        struct Rock
        {
            std::array<Cut, CUTS> cuts{};
            Vector3 middle{}; // Of its weight
            float scale = 1.0f; // To be a metre across
            std::uint32_t seed = 0;
        };

        // Evenly all around, each a bit off
        std::array<Cut, CUTS> makeCuts(std::uint32_t seed)
        {
            constexpr float OFF = 0.45f;
            std::array<Cut, CUTS> cuts{};
            const Vector3 wide = { 1.0f, 0.68f + 0.24f * pick(1, 90, seed), 0.76f + 0.24f * pick(2, 90, seed) };
            for (std::uint32_t i = 0; i < CUTS; i++)
            {
                const float up = 1.0f - 2.0f * ((float)i + 0.5f) / (float)CUTS;
                const float round = std::sqrt(1.0f - up * up);
                const float turn = (float)i * 2.3999632f;
                const Vector3 off = Vector3{ pick(i, 1, seed) - 0.5f, pick(i, 2, seed) - 0.5f, pick(i, 3, seed) - 0.5f } * OFF;
                const Vector3 normal = normalize(Vector3{ std::cos(turn) * round, up, std::sin(turn) * round } + off);
                cuts[i] = { normal, (0.78f + 0.22f * pick(i, 4, seed)) * length(multiply(normal, wide)) };
            }
            CORE_ASSERT(cuts.front().away > 0.0f);
            return cuts;
        }

        // Where three of the cuts meet, unless they're nearly the same way
        [[nodiscard]] bool findMeeting(const Cut& a, const Cut& b, const Cut& c, Vector3& place)
        {
            const Vector3 across = cross(b.normal, c.normal);
            const float volume = dot(a.normal, across);
            CORE_ASSERT(std::isfinite(volume));
            if (std::abs(volume) < 0.0001f)
            {
                return false;
            }
            place = (across * a.away + cross(c.normal, a.normal) * b.away + cross(a.normal, b.normal) * c.away) / volume;
            return true;
        }

        std::vector<int> findOutline(const Cut& cut, const std::vector<Vector3>& corners)
        {
            constexpr float ON_IT = 0.0005f;
            std::vector<int> outline;
            Vector3 middle{};
            for (std::size_t i = 0; i < corners.size(); i++)
            {
                if (std::abs(dot(cut.normal, corners[i]) - cut.away) < ON_IT)
                {
                    outline.push_back((int)i);
                    middle += corners[i];
                }
            }
            if (outline.size() < 3)
            {
                return {};
            }
            middle = middle / (float)outline.size();
            const Vector3 right = normalize(corners[(std::size_t)outline.front()] - middle);
            const Vector3 up = cross(cut.normal, right);
            const auto findAngle = [&corners, middle, right, up](int corner)
            {
                const Vector3 out = corners[(std::size_t)corner] - middle;
                return std::atan2(dot(out, up), dot(out, right));
            };
            std::sort(outline.begin(), outline.end(), [&findAngle](int a, int b) { return findAngle(a) < findAngle(b); });
            CORE_ASSERT(outline.size() >= 3);
            return outline;
        }

        RockSides findSides(const std::array<Cut, CUTS>& cuts)
        {
            constexpr float SAME = 0.0002f;
            RockSides found;
            for (int i = 0; i < CUTS * CUTS * CUTS; i++)
            {
                const int a = i % CUTS;
                const int b = i / CUTS % CUTS;
                const int c = i / (CUTS * CUTS);
                Vector3 place{};
                if (a >= b || b >= c || !findMeeting(cuts[(std::size_t)a], cuts[(std::size_t)b], cuts[(std::size_t)c], place))
                {
                    continue;
                }
                const bool isIn = std::all_of(cuts.begin(), cuts.end(), [place](const Cut& cut) { return dot(cut.normal, place) <= cut.away + SAME; });
                const bool isNew = std::none_of(found.corners.begin(), found.corners.end(), [place](Vector3 corner) { return distance(corner, place) < SAME; });
                if (isIn && isNew)
                {
                    found.corners.push_back(place);
                }
            }
            for (const Cut& cut : cuts)
            {
                std::vector<int> outline = findOutline(cut, found.corners);
                outline.empty() ? void() : found.sides.push_back(std::move(outline));
            }
            CORE_ASSERT(found.corners.size() >= 4);
            CORE_ASSERT(found.sides.size() >= 4);
            return found;
        }

        Vector3 findMiddle(const RockSides& sides)
        {
            Vector3 sum{};
            float volume = 0.0f;
            for (const std::vector<int>& side : sides.sides)
            {
                for (std::size_t i = 1; i + 1 < side.size(); i++)
                {
                    const Vector3 a = sides.corners[(std::size_t)side.front()];
                    const Vector3 b = sides.corners[(std::size_t)side[i]];
                    const Vector3 c = sides.corners[(std::size_t)side[i + 1]];
                    const float part = dot(a, cross(b, c));
                    sum += (a + b + c) * (part * 0.25f);
                    volume += part;
                }
            }
            CORE_ASSERT(volume > 0.0f);
            return sum / volume;
        }

        // Whether every edge has a side on either hand, and none is so short that rounding could lose it
        [[nodiscard]] bool isWhole(const RockSides& rock)
        {
            constexpr float SHORTEST = 0.002f;
            std::vector<std::pair<int, int>> edges;
            CORE_ASSERT(!rock.sides.empty());
            for (const std::vector<int>& side : rock.sides)
            {
                for (std::size_t i = 0; i < side.size(); i++)
                {
                    edges.emplace_back(side[i], side[(i + 1) % side.size()]);
                }
            }
            std::sort(edges.begin(), edges.end());
            const bool isTwice = std::adjacent_find(edges.begin(), edges.end()) != edges.end();
            return !isTwice && std::all_of(edges.begin(), edges.end(), [&edges, &rock](const std::pair<int, int>& edge)
            {
                const bool isLong = distance(rock.corners[(std::size_t)edge.first], rock.corners[(std::size_t)edge.second]) > SHORTEST;
                return isLong && std::binary_search(edges.begin(), edges.end(), std::pair<int, int>(edge.second, edge.first));
            });
        }

        Rock planRock(std::uint32_t seed, RockSides& sides)
        {
            constexpr int MOST_TRIES = 64;
            Rock rock = { .cuts = makeCuts(seed), .seed = seed };
            sides = findSides(rock.cuts);
            for (int i = 1; i < MOST_TRIES && !isWhole(sides); i++)
            {
                rock.cuts = makeCuts(seed + (std::uint32_t)i * 1000003u);
                sides = findSides(rock.cuts);
            }
            CORE_ASSERT(isWhole(sides));
            rock.middle = findMiddle(sides);
            float furthest = 0.0f;
            for (const Vector3 corner : sides.corners)
            {
                const Vector3 out = corner - rock.middle;
                furthest = std::max({ furthest, std::abs(out.x), std::abs(out.y), std::abs(out.z) });
            }
            CORE_ASSERT(furthest > 0.0f);
            rock.scale = 0.5f / furthest;
            return rock;
        }

        float findLumps(Vector3 place, std::uint32_t seed)
        {
            const Vector3 low = { std::floor(place.x), std::floor(place.y), std::floor(place.z) };
            const Vector3 in = place - low;
            const auto ease = [](float amount) { return amount * amount * (3.0f - 2.0f * amount); };
            const Vector3 share = { ease(in.x), ease(in.y), ease(in.z) };
            float sum = 0.0f;
            for (int i = 0; i < 8; i++)
            {
                const int x = i & 1;
                const int y = (i >> 1) & 1;
                const int z = i >> 2;
                const float part = (x == 1 ? share.x : 1.0f - share.x) * (y == 1 ? share.y : 1.0f - share.y) * (z == 1 ? share.z : 1.0f - share.z);
                const std::uint32_t row = (std::uint32_t)((int)low.y + y) * 7919u + (std::uint32_t)((int)low.z + z) * 104729u;
                sum += pick((std::uint32_t)((int)low.x + x), row, seed) * part;
            }
            CORE_ASSERT(sum >= 0.0f && sum <= 1.001f);
            return sum;
        }

        // Its surface that way from the middle, a metre across
        Vector3 findSurface(const Rock& rock, Vector3 way)
        {
            float sum = 0.0f;
            for (const Cut& cut : rock.cuts)
            {
                sum += std::pow(std::max(dot(way, cut.normal), 0.0f) / (cut.away - dot(rock.middle, cut.normal)), SHARPNESS);
            }
            CORE_ASSERT(sum > 0.0f);
            const float far = std::pow(sum, -1.0f / SHARPNESS);
            const Vector3 at = way * far;
            float crack = 0.0f;
            float counts = 0.6f;
            float size = 2.1f;
            for (std::uint32_t i = 0; i < 3; i++)
            {
                const float ridge = 1.0f - std::abs(findLumps(at * size, rock.seed + 11u + i) * 2.0f - 1.0f);
                crack += ridge * ridge * ridge * counts;
                counts *= 0.5f;
                size *= 2.2f;
            }
            const float pit = std::max(findLumps(at * 11.0f, rock.seed + 31u) - 0.72f, 0.0f) / 0.28f;
            return at * ((1.0f - 0.05f * crack - 0.012f * pit) * rock.scale);
        }

        // A place on a side of a cube, from -1 to 1 each way, with every square as large once it's pushed out to a ball
        Vector3 findWay(int side, float across, float up)
        {
            constexpr float BEND = std::numbers::pi_v<float> * 0.25f;
            const float x = std::tan(across * BEND);
            const float y = std::tan(up * BEND);
            const std::array<Vector3, 6> ways = { { { x, y, 1.0f }, { -x, y, -1.0f }, { 1.0f, y, -x }, { -1.0f, y, x }, { x, 1.0f, -y }, { x, -1.0f, y } } };
            CORE_ASSERT(side >= 0 && side < (int)ways.size());
            return normalize(ways[(std::size_t)side]);
        }
    }

    RockSides makeRockSides(std::uint32_t seed)
    {
        RockSides sides;
        const Rock rock = planRock(seed, sides);
        std::for_each(sides.corners.begin(), sides.corners.end(), [&rock](Vector3& corner) { corner = (corner - rock.middle) * rock.scale; });
        CORE_ASSERT(!sides.sides.empty());
        return sides;
    }

    MeshData makeRock(std::uint32_t seed)
    {
        constexpr int POINTS = ACROSS + 1;
        constexpr float NEAR = 0.02f;
        RockSides sides;
        const Rock rock = planRock(seed, sides);
        MeshData data;
        data.positions.reserve((std::size_t)6 * POINTS * POINTS);
        data.normals.reserve((std::size_t)6 * POINTS * POINTS);
        data.texturePlaces.reserve((std::size_t)6 * POINTS * POINTS);
        data.indices.reserve((std::size_t)36 * ACROSS * ACROSS);
        for (int i = 0; i < 6 * POINTS * POINTS; i++)
        {
            const int column = i % POINTS;
            const int row = i / POINTS % POINTS;
            const int side = i / (POINTS * POINTS);
            const Vector2 on = { (float)column / (float)ACROSS, (float)row / (float)ACROSS };
            const Vector3 way = findWay(side, on.x * 2.0f - 1.0f, on.y * 2.0f - 1.0f);
            const Vector3 right = normalize(cross(std::abs(way.y) < 0.9f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 1.0f, 0.0f, 0.0f }, way));
            const Vector3 up = cross(way, right);
            const Vector3 along = findSurface(rock, normalize(way + right * NEAR)) - findSurface(rock, normalize(way - right * NEAR));
            const Vector3 upward = findSurface(rock, normalize(way + up * NEAR)) - findSurface(rock, normalize(way - up * NEAR));
            data.positions.push_back(findSurface(rock, way));
            data.normals.push_back(normalize(cross(along, upward)));
            data.texturePlaces.push_back(Vector2{ on.x + (float)side * 0.37f, 1.0f - on.y + (float)side * 0.21f } * REPEATS);
            if (column < ACROSS && row < ACROSS)
            {
                const std::array<int, 6> corners = { i, i + 1, i + POINTS, i + POINTS, i + 1, i + POINTS + 1 };
                std::for_each(corners.begin(), corners.end(), [&data](int corner) { data.indices.push_back((unsigned short)corner); });
            }
        }
        CORE_ASSERT(data.positions.size() < std::numeric_limits<unsigned short>::max());
        CORE_ASSERT(data.indices.size() == (std::size_t)36 * ACROSS * ACROSS);
        return data;
    }

    RockPictures::RockPictures()
    {
        const Image ground = GroundPictures::make(GroundSurface::ROCK, SIZE);
        Image color(SIZE, SIZE, WHITE);
        Image bumps(SIZE, SIZE, WHITE);
        for (std::size_t i = 0; i < ground.getPixels().size(); i++)
        {
            const Color from = ground.getPixels()[i];
            const std::uint32_t spot = (std::uint32_t)i;
            const float chance = pick(spot % SIZE / 2u, spot / SIZE / 2u, 5u);
            const float speckle = chance > 0.975f ? 1.28f : chance < 0.05f ? 0.72f : 0.94f + 0.12f * pick(spot, 7u, 9u);
            const unsigned char light = (unsigned char)std::clamp((40.0f + (float)from.b * 0.95f) * speckle, 0.0f, 255.0f);
            color.getPixels()[i] = { light, light, light, 255 };
            const Vector3 normal = normalize(Vector3{ 1.0f - (float)from.r / 127.5f, (float)from.g / 127.5f - 1.0f, 0.75f });
            const auto toByte = [](float value) { return (unsigned char)std::clamp(value * 127.5f + 127.5f, 0.0f, 255.0f); };
            bumps.getPixels()[i] = { toByte(normal.x), toByte(normal.y), toByte(normal.z), 255 };
        }
        mColor = Texture(color);
        mBumps = Texture(bumps);
        for (Texture* pTexture : { &mColor, &mBumps })
        {
            pTexture->setSmoothing(Smoothing::MIPMAPS);
            pTexture->setRepeating(true);
        }
        CORE_ASSERT(isLoaded());
    }

    void RockPictures::dress(Material& material) const
    {
        CORE_ASSERT(isLoaded());
        material.textures[0] = mColor.getHandle();
        material.surface.bumpMap = mBumps.getHandle();
    }
}
