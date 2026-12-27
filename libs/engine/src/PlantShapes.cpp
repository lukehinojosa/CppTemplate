#include "engine/PlantShapes.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <initializer_list>
#include <numbers>
#include <random>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr float TURN = 2.0f * std::numbers::pi_v<float>;
        constexpr Color BARK = { 92, 70, 52, 255 };
        constexpr std::size_t MOST_CORNERS = 65535;

        unsigned short addCorner(MeshData& data, Vector3 place, Vector3 normal, Color color)
        {
            CORE_ASSERT(data.positions.size() < MOST_CORNERS);
            CORE_ASSERT(length(normal) > 0.0f);
            data.positions.push_back(place);
            data.normals.push_back(normalize(normal));
            data.colors.push_back(color);
            return (unsigned short)(data.positions.size() - 1);
        }

        void addTriangles(MeshData& data, std::initializer_list<int> corners)
        {
            CORE_ASSERT(corners.size() % 3 == 0);
            for (const int corner : corners)
            {
                data.indices.push_back((unsigned short)corner);
            }
        }

        Color shade(Color color, float amount)
        {
            const auto part = [amount](unsigned char value) { return (unsigned char)std::clamp((float)value * amount, 0.0f, 255.0f); };
            return { part(color.r), part(color.g), part(color.b), color.a };
        }

        // One of those that make up a trunk, from the bottom up
        struct Ring
        {
            float height = 0.0f;
            float radius = 0.0f;
            float lean = 0.0f;
        };

        void addTrunk(MeshData& data, std::initializer_list<Ring> rings)
        {
            constexpr int SIDES = 8;
            CORE_ASSERT(rings.size() >= 2);
            const int first = (int)data.positions.size();
            for (const Ring& ring : rings)
            {
                for (int i = 0; i < SIDES; i++)
                {
                    const float angle = (float)i / SIDES * TURN;
                    const Vector3 out = { std::cos(angle), 0.0f, std::sin(angle) };
                    addCorner(data, out * ring.radius + Vector3{ ring.lean, ring.height, 0.0f }, out, shade(BARK, i % 2 == 0 ? 1.0f : 0.8f));
                }
            }
            for (int row = 0; row + 1 < (int)rings.size(); row++)
            {
                for (int i = 0; i < SIDES; i++)
                {
                    const int here = first + row * SIDES + i;
                    const int next = first + row * SIDES + (i + 1) % SIDES;
                    addTriangles(data, { here, here + SIDES, next, next, here + SIDES, next + SIDES });
                }
            }
            CORE_ASSERT(data.positions.size() == data.normals.size());
        }

        enum class Facing
        {
            UP,
            DOWN
        };

        // One side of a skirt of drooping branches
        void addBranches(MeshData& data, Facing facing, float height, float radius, float turn, float light)
        {
            constexpr int POINTS = 11;
            constexpr Color NEEDLES = { 58, 92, 52, 255 };
            const bool isTop = facing == Facing::UP;
            const float up = isTop ? 1.0f : -1.0f;
            const float lit = light * (isTop ? 1.0f : 0.55f);
            CORE_ASSERT(radius > 0.0f);
            const int middle = addCorner(data, { 0.0f, height + radius * (isTop ? 0.75f : 0.2f), 0.0f }, { 0.0f, up, 0.0f }, shade(NEEDLES, lit * 0.8f));
            int last = middle;
            for (int i = 0; i <= POINTS * 2; i++)
            {
                const float angle = turn + (float)(i % (POINTS * 2)) / (POINTS * 2) * TURN;
                const bool isTip = i % 2 == 0;
                const float reach = radius * (isTip ? 1.0f + 0.12f * std::sin(angle * 3.0f + turn) : 0.66f);
                const float droop = radius * (isTip ? 0.31f : 0.1f);
                const Vector3 out = { std::cos(angle), 0.0f, std::sin(angle) };
                const int corner = addCorner(data, out * reach + Vector3{ 0.0f, height - droop, 0.0f }, out * 0.8f + Vector3{ 0.0f, up * 0.7f, 0.0f },
                                             shade(NEEDLES, lit * (isTip ? 1.2f : 0.75f)));
                if (i > 0)
                {
                    addTriangles(data, { middle, isTop ? corner : last, isTop ? last : corner });
                }
                last = corner;
            }
            CORE_ASSERT(data.positions.size() == data.normals.size());
        }

        // A lumpy ball of leaves, darker underneath
        void addLeaves(MeshData& data, Vector3 middle, float radius, float seed, Color color = { 98, 128, 54, 255 })
        {
            constexpr int RINGS = 9;
            constexpr int SIDES = 13;
            const int first = (int)data.positions.size();
            CORE_ASSERT(radius > 0.0f);
            for (int ring = 0; ring <= RINGS; ring++)
            {
                for (int i = 0; i <= SIDES; i++)
                {
                    const float down = (float)ring / RINGS * std::numbers::pi_v<float>;
                    const float angle = (float)(i % SIDES) / SIDES * TURN;
                    const Vector3 out = { std::sin(down) * std::cos(angle), std::cos(down), std::sin(down) * std::sin(angle) };
                    const float lump = std::sin(out.x * 7.0f + seed) * std::sin(out.y * 8.0f + seed * 2.0f) * std::sin(out.z * 7.0f + seed * 3.0f);
                    const float light = 0.8f + 0.28f * out.y + 0.5f * lump;
                    addCorner(data, middle + Vector3{ out.x, out.y * 0.8f, out.z } * (radius * (1.0f + 0.3f * lump)), out, shade(color, light));
                }
            }
            for (int ring = 0; ring < RINGS; ring++)
            {
                for (int i = 0; i < SIDES; i++)
                {
                    const int here = first + ring * (SIDES + 1) + i;
                    const int under = here + SIDES + 1;
                    addTriangles(data, { here, here + 1, under, here + 1, under + 1, under });
                }
            }
            CORE_ASSERT(data.positions.size() == data.normals.size());
        }

        struct Stalk
        {
            Vector3 foot{};
            Vector3 wide{}; // Which way it's flat
            Vector3 lean{};
            float tall = 1.0f;
            float thick = 0.017f; // At its foot
            Color color{};
        };

        // With three sides, so it's never too thin to see
        void addStalk(MeshData& data, const Stalk& stalk)
        {
            constexpr int PARTS = 5; // Enough to bend smoothly
            constexpr int SIDES = 3;
            const int first = (int)data.positions.size();
            const Vector3 across = { -stalk.wide.z, 0.0f, stalk.wide.x };
            CORE_ASSERT(stalk.tall > 0.0f);
            for (int part = 0; part <= PARTS; part++)
            {
                const float up = (float)part / PARTS;
                const float thick = stalk.thick * (1.0f - up * 0.9f);
                const Vector3 middle = stalk.foot + stalk.lean * (up * up) + Vector3{ 0.0f, up * stalk.tall, 0.0f };
                for (int i = 0; i < SIDES; i++)
                {
                    const float angle = (float)i / SIDES * TURN;
                    const Vector3 out = stalk.wide * std::cos(angle) + across * std::sin(angle);
                    addCorner(data, middle + out * thick, out + Vector3{ 0.0f, 0.5f, 0.0f }, shade(stalk.color, 0.45f + 0.6f * up));
                }
            }
            for (int part = 0; part < PARTS; part++)
            {
                for (int i = 0; i < SIDES; i++)
                {
                    const int here = first + part * SIDES + i;
                    const int next = first + part * SIDES + (i + 1) % SIDES;
                    addTriangles(data, { here, here + SIDES, next, next, here + SIDES, next + SIDES });
                }
            }
            CORE_ASSERT(data.positions.size() == data.normals.size());
        }

        // A shape of a kind differs from the others by these, and the first is as the kind is
        struct Turned
        {
            float tall = 1.0f;
            float wide = 1.0f;
            float turn = 0.0f;
        };
        constexpr std::array<Turned, PLANT_SHAPES> SHAPES = { { { 1.0f, 1.0f, 0.0f }, { 1.18f, 0.86f, 2.1f }, { 0.84f, 1.12f, 4.4f } } };

        MeshData makePine(const Turned& shape)
        {
            MeshData data;
            const float tall = shape.tall;
            addTrunk(data, { { -0.5f, 0.24f, 0.0f }, { 0.4f, 0.17f, 0.0f }, { 4.0f * tall, 0.1f, 0.0f }, { 7.6f * tall, 0.02f, 0.0f } });
            constexpr int LAYERS = 9;
            for (int i = 0; i < LAYERS; i++)
            {
                const float part = (float)i / (LAYERS - 1);
                const float height = (1.5f + part * 5.9f) * tall;
                const float radius = (1.9f * std::pow(1.0f - part, 0.8f) + 0.28f) * shape.wide;
                addBranches(data, Facing::UP, height, radius, (float)i * 1.7f + shape.turn, 0.8f + 0.35f * part);
                addBranches(data, Facing::DOWN, height, radius, (float)i * 1.7f + shape.turn, 0.8f + 0.35f * part);
            }
            CORE_ASSERT(data.colors.size() == data.positions.size());
            return data;
        }

        MeshData makeBroadleaf(const Turned& shape)
        {
            MeshData data;
            const float tall = shape.tall;
            const auto put = [&data, &shape, tall](Vector3 place, float radius, float seed)
            {
                addLeaves(data, { place.x * shape.wide, place.y * tall, place.z * shape.wide }, radius * shape.wide, seed + shape.turn);
            };
            addTrunk(data, { { -0.5f, 0.34f, 0.0f }, { 0.4f, 0.22f, 0.0f }, { 2.2f * tall, 0.17f, 0.05f }, { 4.4f * tall, 0.08f, 0.12f } });
            put({ 0.1f, 4.6f, 0.0f }, 1.75f, 1.0f);
            put({ 1.25f, 3.8f, 0.4f }, 1.2f, 2.3f);
            put({ -1.15f, 3.9f, 0.55f }, 1.25f, 3.1f);
            put({ 0.1f, 3.7f, -1.2f }, 1.2f, 4.7f);
            put({ -0.3f, 5.6f, 0.2f }, 1.2f, 5.9f);
            CORE_ASSERT(data.colors.size() == data.positions.size());
            return data;
        }

        MeshData makeBush(const Turned& shape)
        {
            constexpr Color LEAVES = { 78, 108, 48, 255 };
            MeshData data;
            for (int i = 0; i < 4; i++)
            {
                const float angle = shape.turn + (float)i / 3.0f * TURN;
                const float out = i == 3 ? 0.0f : 0.36f * shape.wide;
                const float radius = i == 3 ? 0.55f : 0.42f + 0.05f * (float)i;
                addLeaves(data, { std::cos(angle) * out, (i == 3 ? 0.55f : 0.28f) * shape.tall, std::sin(angle) * out }, radius, (float)i * 1.9f + shape.turn, LEAVES);
            }
            CORE_ASSERT(data.colors.size() == data.positions.size());
            return data;
        }

        // With flat faces that meet at edges, lying a little in the ground
        MeshData makeStone(const Turned& shape, int rings, int sides)
        {
            static constexpr Color STONE = { 122, 119, 112, 255 };
            MeshData data;
            const auto place = [&shape, rings, sides](int ring, int side)
            {
                const float down = (float)ring / (float)rings * std::numbers::pi_v<float>;
                const float angle = (float)(side % sides) / (float)sides * TURN;
                const Vector3 out = { std::sin(down) * std::cos(angle), std::cos(down), std::sin(down) * std::sin(angle) };
                const float lump = std::sin(out.x * 3.1f + shape.turn) + std::sin(out.y * 2.7f + shape.turn * 2.0f) + std::sin(out.z * 3.7f + shape.turn * 3.0f);
                const float far = 0.5f * (1.0f + 0.14f * lump);
                return Vector3{ out.x * far * 1.2f * shape.wide, out.y * far * 0.75f * shape.tall + 0.2f, out.z * far };
            };
            const auto addFace = [&data](Vector3 a, Vector3 b, Vector3 c)
            {
                const Vector3 normal = cross(b - a, c - a);
                if (length(normal) < 1e-6f) // At the top and bottom
                {
                    return;
                }
                const Color color = shade(STONE, 0.86f + 0.14f * normalize(normal).y);
                const int first = addCorner(data, a, normal, color);
                addCorner(data, b, normal, color);
                addCorner(data, c, normal, color);
                addTriangles(data, { first, first + 1, first + 2 });
            };
            for (int i = 0; i < rings * sides; i++)
            {
                const int ring = i / sides;
                const int side = i % sides;
                addFace(place(ring, side), place(ring, side + 1), place(ring + 1, side));
                addFace(place(ring, side + 1), place(ring + 1, side + 1), place(ring + 1, side));
            }
            CORE_ASSERT(!data.indices.empty());
            return data;
        }

        // A petal is seen from both sides
        void addPetals(MeshData& data, Vector3 middle, float radius, float turn, Color color)
        {
            constexpr int PETALS = 5;
            constexpr Color HEART = { 236, 190, 62, 255 };
            CORE_ASSERT(radius > 0.0f);
            for (int side = 0; side < 2; side++)
            {
                const float up = side == 0 ? 1.0f : -1.0f;
                const int heart = addCorner(data, middle, { 0.0f, up, 0.0f }, shade(HEART, side == 0 ? 1.0f : 0.6f));
                int last = heart;
                for (int i = 0; i <= PETALS * 2; i++)
                {
                    const float angle = turn + (float)(i % (PETALS * 2)) / (PETALS * 2) * TURN;
                    const Vector3 out = { std::cos(angle), 0.0f, std::sin(angle) };
                    const bool isTip = i % 2 == 0;
                    const int corner = addCorner(data, middle + out * (radius * (isTip ? 1.0f : 0.45f)) + Vector3{ 0.0f, isTip ? radius * 0.3f : 0.0f, 0.0f }, Vector3{ 0.0f, up, 0.0f } + out * 0.3f, shade(color, side == 0 ? 1.0f : 0.7f));
                    if (i > 0)
                    {
                        addTriangles(data, { heart, side == 0 ? corner : last, side == 0 ? last : corner });
                    }
                    last = corner;
                }
            }
            CORE_ASSERT(data.positions.size() == data.normals.size());
        }

        MeshData makeFlowers(const Turned& shape, int which)
        {
            constexpr int COUNT = 6;
            constexpr std::array<Color, PLANT_SHAPES> COLORS = { { { 240, 238, 230, 255 }, { 214, 78, 92, 255 }, { 134, 104, 206, 255 } } };
            MeshData data;
            std::minstd_rand random(7u + (unsigned int)which);
            std::uniform_real_distribution<float> any(0.0f, 1.0f);
            for (int i = 0; i < COUNT; i++)
            {
                const float angle = any(random) * TURN;
                const Vector3 out = { std::cos(angle), 0.0f, std::sin(angle) };
                Stalk stalk;
                stalk.foot = out * (0.22f * shape.wide * std::sqrt(any(random)));
                stalk.wide = { 1.0f, 0.0f, 0.0f };
                stalk.lean = out * (0.06f * any(random));
                stalk.tall = (0.18f + 0.16f * any(random)) * shape.tall;
                stalk.thick = 0.005f;
                stalk.color = { 96, 140, 58, 255 };
                addStalk(data, stalk);
                addPetals(data, stalk.foot + stalk.lean + Vector3{ 0.0f, stalk.tall, 0.0f }, 0.035f + 0.02f * any(random), any(random) * TURN, COLORS[(std::size_t)which]);
            }
            CORE_ASSERT(data.colors.size() == data.positions.size());
            return data;
        }

        MeshData makeReeds(const Turned& shape, int which)
        {
            constexpr int STALKS = 26;
            MeshData data;
            std::minstd_rand random(5u + (unsigned int)which);
            std::uniform_real_distribution<float> any(0.0f, 1.0f);
            for (int i = 0; i < STALKS; i++)
            {
                const float angle = any(random) * TURN;
                const float facing = any(random) * TURN;
                const Vector3 out = { std::cos(angle), 0.0f, std::sin(angle) };
                Stalk stalk;
                stalk.foot = out * (0.45f * std::sqrt(any(random)));
                stalk.wide = { std::cos(facing), 0.0f, std::sin(facing) };
                stalk.lean = out * (0.3f * any(random));
                stalk.tall = (0.9f + 0.8f * any(random)) * shape.tall;
                stalk.color = { (unsigned char)(190.0f + 40.0f * any(random)), 206, 128, 255 };
                addStalk(data, stalk);
            }
            CORE_ASSERT(data.colors.size() == data.positions.size());
            return data;
        }
    }

    MeshData makePlant(PlantKind kind, int shape)
    {
        const int which = std::clamp(shape, 0, PLANT_SHAPES - 1);
        const Turned& turned = SHAPES[(std::size_t)which];
        MeshData data;
        switch (kind)
        {
        case PlantKind::PINE: data = makePine(turned); break;
        case PlantKind::BROADLEAF: data = makeBroadleaf(turned); break;
        case PlantKind::BUSH: data = makeBush(turned); break;
        case PlantKind::STONE: data = makeStone(turned, 6, 9); break;
        case PlantKind::FLOWERS: data = makeFlowers(turned, which); break;
        case PlantKind::REEDS: data = makeReeds(turned, which); break;
        }
        CORE_ASSERT(!data.positions.empty() && data.positions.size() < MOST_CORNERS);
        return data;
    }

    MeshData makePlantSolid(PlantKind kind, int shape)
    {
        const Turned& turned = SHAPES[(std::size_t)std::clamp(shape, 0, PLANT_SHAPES - 1)];
        MeshData data;
        if (kind == PlantKind::STONE)
        {
            return makeStone(turned, 4, 6);
        }
        if (kind == PlantKind::PINE || kind == PlantKind::BROADLEAF)
        {
            const float radius = kind == PlantKind::PINE ? 0.2f : 0.24f;
            addTrunk(data, { { -0.5f, radius, 0.0f }, { 3.5f * turned.tall, radius * 0.7f, 0.0f } });
        }
        CORE_ASSERT(data.positions.size() == data.normals.size());
        return data;
    }

    Surface getPlantSurface(PlantKind kind)
    {
        constexpr std::array<Vector2, PLANT_KINDS> LOOKS = { { { 0.85f, 0.09f }, { 0.8f, 0.12f }, { 0.85f, 0.25f }, { 0.9f, 0.0f }, { 0.8f, 3.0f }, { 0.75f, 5.0f } } }; // How rough, and how much they sway
        CORE_ASSERT((std::size_t)kind < LOOKS.size());
        return { .roughness = LOOKS[(std::size_t)kind].x, .sway = LOOKS[(std::size_t)kind].y };
    }

    float getPlantRoom(PlantKind kind)
    {
        constexpr std::array<float, PLANT_KINDS> ROOMS = { 3.6f, 4.4f, 1.8f, 1.6f, 0.7f, 0.9f };
        CORE_ASSERT((std::size_t)kind < ROOMS.size());
        return ROOMS[(std::size_t)kind];
    }
}
