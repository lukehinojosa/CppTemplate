#include "Shape.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <engine/PathGizmos.h>

#include "core/Assert.h"

using engine::Color;
using engine::Vector3;

namespace
{
    constexpr float PI = std::numbers::pi_v<float>;

    Color blend(Color from, Color to, float share)
    {
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        const auto part = [share](unsigned char a, unsigned char b) { return (unsigned char)((float)a + ((float)b - (float)a) * share); };
        return { part(from.r, to.r), part(from.g, to.g), part(from.b, to.b), 255 };
    }
}

void Shape::addTriangle(Vector3 a, Vector3 b, Vector3 c, Color color)
{
    const Vector3 across = cross(b - a, c - a);
    CORE_ASSERT(length(across) > 0.0f);
    const Vector3 normal = normalize(across);
    for (const Vector3& corner : { a, b, c })
    {
        mMesh.positions.push_back(corner);
        mMesh.normals.push_back(normal);
        mMesh.colors.push_back(color);
    }
    mTriangles.push_back({ engine::toAi(a), engine::toAi(b), engine::toAi(c) });
    CORE_ASSERT(mMesh.positions.size() == mTriangles.size() * 3);
}

void Shape::addQuad(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color color)
{
    addTriangle(a, b, c, color);
    addTriangle(a, c, d, color);
}

void Shape::addBox(Vector3 middle, Vector3 size, Color color, engine::Quaternion turn)
{
    CORE_ASSERT(size.x > 0.0f && size.y > 0.0f && size.z > 0.0f);
    const auto corner = [&middle, &size, &turn](float x, float y, float z)
    { return middle + rotate({ x * size.x / 2.0f, y * size.y / 2.0f, z * size.z / 2.0f }, turn); };
    const Vector3 a = corner(-1, -1, -1);
    const Vector3 b = corner(1, -1, -1);
    const Vector3 c = corner(1, 1, -1);
    const Vector3 d = corner(-1, 1, -1);
    const Vector3 e = corner(-1, -1, 1);
    const Vector3 f = corner(1, -1, 1);
    const Vector3 g = corner(1, 1, 1);
    const Vector3 h = corner(-1, 1, 1);
    addQuad(d, h, g, c, color);
    addQuad(a, b, f, e, color);
    addQuad(e, f, g, h, color);
    addQuad(b, a, d, c, color);
    addQuad(f, b, c, g, color);
    addQuad(a, e, h, d, color);
    CORE_ASSERT(mMesh.positions.size() == mTriangles.size() * 3);
}

void Shape::addStairs(Vector3 foot, float width, float height, int steps, float depth, Color color, float angle)
{
    CORE_ASSERT(steps > 0);
    CORE_ASSERT(width > 0.0f && height > 0.0f && depth > 0.0f);
    const engine::Quaternion turn = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, angle);
    const float rise = height / (float)steps;
    for (int i = 0; i < steps; i++)
    {
        const float top = rise * (float)(i + 1);
        addBox(foot + rotate({ 0.0f, top / 2.0f, depth * ((float)i + 0.5f) }, turn), { width, top, depth }, color, turn);
    }
}

void Shape::addRing(float innerRadius, float outerRadius, float width, int sides, Color floor, Color hull)
{
    CORE_ASSERT(innerRadius > 0.0f && outerRadius > innerRadius);
    CORE_ASSERT(sides > 2);
    const float half = width / 2.0f;
    for (int i = 0; i < sides; i++)
    {
        const float from = 2.0f * PI * (float)i / (float)sides;
        const float to = 2.0f * PI * (float)(i + 1) / (float)sides;
        const Vector3 a = { 0.0f, std::cos(from), std::sin(from) };
        const Vector3 b = { 0.0f, std::cos(to), std::sin(to) };
        const Vector3 side = { half, 0.0f, 0.0f };
        const Color shade = i % 2 == 0 ? floor : engine::Color{ (unsigned char)(floor.r - 10), (unsigned char)(floor.g - 10), (unsigned char)(floor.b - 10), 255 };
        addQuad(a * innerRadius - side, a * innerRadius + side, b * innerRadius + side, b * innerRadius - side, shade);
        addQuad(a * outerRadius + side, a * outerRadius - side, b * outerRadius - side, b * outerRadius + side, hull);
        addQuad(a * innerRadius + side, a * outerRadius + side, b * outerRadius + side, b * innerRadius + side, hull);
        addQuad(a * outerRadius - side, a * innerRadius - side, b * innerRadius - side, b * outerRadius - side, hull);
    }
}

float getPlanetHeight(Vector3 way, float radius, float hills)
{
    CORE_ASSERT(radius > hills);
    const float broad = std::sin(way.x * 3.1f + 0.7f) * std::cos(way.y * 2.6f - 0.4f) * std::sin(way.z * 2.9f + 1.3f);
    const float fine = std::sin(way.x * 7.0f + way.y * 5.0f) * std::cos(way.z * 8.0f - way.y * 3.0f);
    return radius + hills * (broad * 1.3f + fine * 0.25f);
}

void Shape::addPlanet(float radius, float hills, int rings, Color low, Color high)
{
    CORE_ASSERT(rings > 1);
    const int sides = rings * 2;
    const auto place = [radius, hills, rings, sides](int ring, int side)
    {
        const float down = PI * (float)ring / (float)rings;
        const float round = 2.0f * PI * (float)(side % sides) / (float)sides;
        const Vector3 way = { std::sin(down) * std::cos(round), std::cos(down), std::sin(down) * std::sin(round) };
        return way * getPlanetHeight(way, radius, hills);
    };
    for (int ring = 0; ring < rings; ring++)
    {
        for (int side = 0; side < sides; side++)
        {
            const Vector3 a = place(ring, side);
            const Vector3 b = place(ring + 1, side);
            const Vector3 c = place(ring + 1, side + 1);
            const Vector3 d = place(ring, side + 1);
            const float share = std::clamp((length(a) - radius + hills) / (hills * 2.0f), 0.0f, 1.0f);
            const Color color = blend(low, high, share);
            // At the poles two corners are the same one
            if (ring > 0)
            {
                addTriangle(d, b, a, color);
            }
            if (ring < rings - 1)
            {
                addTriangle(d, c, b, color);
            }
        }
    }
    CORE_ASSERT(!mTriangles.empty());
}
