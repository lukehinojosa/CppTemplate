#include "Plants.h"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <numbers>
#include <random>

#include "core/Assert.h"

using engine::Color;
using engine::MeshData;
using engine::Vector3;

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
    void addLeaves(MeshData& data, Vector3 middle, float radius, float seed)
    {
        constexpr int RINGS = 9;
        constexpr int SIDES = 13;
        constexpr Color LEAVES = { 98, 128, 54, 255 };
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
                addCorner(data, middle + Vector3{ out.x, out.y * 0.8f, out.z } * (radius * (1.0f + 0.3f * lump)), out, shade(LEAVES, light));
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
            const float thick = 0.017f * (1.0f - up * 0.9f);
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
}

MeshData makePine()
{
    MeshData data;
    addTrunk(data, { { -0.5f, 0.24f, 0.0f }, { 0.4f, 0.17f, 0.0f }, { 4.0f, 0.1f, 0.0f }, { 7.6f, 0.02f, 0.0f } });
    constexpr int LAYERS = 9;
    for (int i = 0; i < LAYERS; i++)
    {
        const float part = (float)i / (LAYERS - 1);
        const float height = 1.5f + part * 5.9f;
        const float radius = 1.9f * std::pow(1.0f - part, 0.8f) + 0.28f;
        addBranches(data, Facing::UP, height, radius, (float)i * 1.7f, 0.8f + 0.35f * part);
        addBranches(data, Facing::DOWN, height, radius, (float)i * 1.7f, 0.8f + 0.35f * part);
    }
    CORE_ASSERT(data.positions.size() < MOST_CORNERS);
    CORE_ASSERT(data.colors.size() == data.positions.size());
    return data;
}

MeshData makeBroadleaf()
{
    MeshData data;
    addTrunk(data, { { -0.5f, 0.34f, 0.0f }, { 0.4f, 0.22f, 0.0f }, { 2.2f, 0.17f, 0.05f }, { 4.4f, 0.08f, 0.12f } });
    addLeaves(data, { 0.1f, 4.6f, 0.0f }, 1.75f, 1.0f);
    addLeaves(data, { 1.25f, 3.8f, 0.4f }, 1.2f, 2.3f);
    addLeaves(data, { -1.15f, 3.9f, 0.55f }, 1.25f, 3.1f);
    addLeaves(data, { 0.1f, 3.7f, -1.2f }, 1.2f, 4.7f);
    addLeaves(data, { -0.3f, 5.6f, 0.2f }, 1.2f, 5.9f);
    CORE_ASSERT(data.positions.size() < MOST_CORNERS);
    CORE_ASSERT(data.colors.size() == data.positions.size());
    return data;
}

MeshData makeReeds()
{
    constexpr int STALKS = 26;
    MeshData data;
    std::minstd_rand random(5);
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
        stalk.tall = 0.9f + 0.8f * any(random);
        stalk.color = { (unsigned char)(190.0f + 40.0f * any(random)), 206, 128, 255 };
        addStalk(data, stalk);
    }
    CORE_ASSERT(data.positions.size() < MOST_CORNERS);
    CORE_ASSERT(data.colors.size() == data.positions.size());
    return data;
}
