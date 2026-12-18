#include "Ground.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <engine/Conversions.h>
#include <engine/PathGizmos.h>
#include <engine/Tools.h>

#include "core/Assert.h"

using engine::Color;
using engine::Vector3;

namespace
{
    constexpr float PI = std::numbers::pi_v<float>;
    constexpr Color GRASS = { 112, 142, 84, 255 };
    constexpr Color DRY_GRASS = { 168, 158, 102, 255 };
    constexpr Color STONE = { 150, 146, 140, 255 };
    constexpr Color DARK_STONE = { 112, 110, 112, 255 };
    constexpr Color SAND = { 204, 186, 148, 255 };
    constexpr Color BRICK = { 176, 104, 82, 255 };
    constexpr Color TEAL = { 78, 132, 138, 255 };
    constexpr float RADIUS = 9.0f;

    Color blend(Color from, Color to, float share)
    {
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        const auto part = [share](unsigned char a, unsigned char b) { return (unsigned char)((float)a + ((float)b - (float)a) * share); };
        return { part(from.r, to.r), part(from.g, to.g), part(from.b, to.b), 255 };
    }

    // Flat where the stairs and the gap are
    float getHeight(float x, float z)
    {
        const float hills = 0.9f * std::sin(x * 0.21f + 0.6f) * std::cos(z * 0.18f) + 0.35f * std::sin(x * 0.55f) * std::sin(z * 0.47f + 1.0f) + 0.07f * std::sin(x * 1.9f + z * 0.7f) * std::cos(z * 1.7f);
        const float far = std::max(std::abs(x + 11.0f) - 4.0f, std::abs(z + 4.0f) - 9.0f);
        CORE_ASSERT(std::isfinite(hills));
        return hills * std::clamp(far / 3.0f, 0.0f, 1.0f);
    }

    float getPlanetHeight(Vector3 way)
    {
        const float broad = std::sin(way.x * 3.1f + 0.7f) * std::cos(way.y * 2.6f - 0.4f) * std::sin(way.z * 2.9f + 1.3f);
        CORE_ASSERT(std::isfinite(broad));
        return RADIUS + 0.7f * broad + 0.12f * std::sin(way.x * 11.0f + way.y * 8.0f) * std::cos(way.z * 12.0f);
    }

    // Between -1 and 1
    float pickShare()
    {
        return (float)engine::randomInt(-1000, 1000) / 1000.0f;
    }
}

void Ground::addTriangle(Vector3 a, Vector3 b, Vector3 c, Color color)
{
    const Vector3 across = cross(b - a, c - a);
    CORE_ASSERT(length(across) > 0.0f);
    const Vector3 normal = normalize(across);
    for (const Vector3& corner : { a, b, c })
    {
        mShape.positions.push_back(corner);
        mShape.normals.push_back(normal);
        mShape.colors.push_back(color);
    }
    mTriangles.push_back({ engine::toAi(a), engine::toAi(b), engine::toAi(c) });
    CORE_ASSERT(mShape.positions.size() == mTriangles.size() * 3);
}

void Ground::addQuad(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color color)
{
    addTriangle(a, b, c, color);
    addTriangle(a, c, d, color);
}

void Ground::addBox(Vector3 middle, Vector3 size, Color color, engine::Quaternion turn)
{
    CORE_ASSERT(size.x > 0.0f && size.y > 0.0f && size.z > 0.0f);
    const auto corner = [&middle, &size, &turn](float x, float y, float z) { return middle + rotate({ x * size.x / 2.0f, y * size.y / 2.0f, z * size.z / 2.0f }, turn); };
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
    CORE_ASSERT(mShape.positions.size() == mTriangles.size() * 3);
}

void Ground::addHills()
{
    constexpr int CELLS = 80;
    constexpr float CELL = 0.75f;
    const auto corner = [](int x, int z)
    {
        const float alongX = ((float)x - (float)CELLS / 2.0f) * CELL;
        const float alongZ = ((float)z - (float)CELLS / 2.0f) * CELL;
        return Vector3{ alongX, getHeight(alongX, alongZ), alongZ };
    };
    for (int x = 0; x < CELLS; x++)
    {
        for (int z = 0; z < CELLS; z++)
        {
            const Vector3 a = corner(x, z);
            const Vector3 c = corner(x + 1, z + 1);
            addQuad(a, corner(x, z + 1), c, corner(x + 1, z), blend(GRASS, DRY_GRASS, std::clamp(0.5f + (a.y + c.y) * 0.35f, 0.0f, 1.0f)));
        }
    }
    CORE_ASSERT(!mTriangles.empty());
}

void Ground::makeHills()
{
    addHills();
    // Up the stairs, over a gap and down a ramp
    constexpr int STEPS = 8;
    for (int i = 0; i < STEPS; i++)
    {
        const float top = 0.11f * (float)(i + 1);
        addBox({ -11.0f, top / 2.0f, 2.0f - 0.34f * (float)i }, { 3.0f, top, 0.34f }, SAND);
    }
    addBox({ -11.0f, 0.44f, -2.6f }, { 3.0f, 0.88f, 3.76f }, STONE);
    addBox({ -11.0f, 0.44f, -8.0f }, { 3.0f, 0.88f, 3.4f }, STONE);
    addBox({ -11.0f, 0.31f, -11.3f }, { 3.0f, 0.12f, 3.5f }, SAND, engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, -0.25f));
    constexpr int ROCKS = 60;
    for (int i = 0; i < ROCKS; i++)
    {
        const float round = (float)i * 2.399963f;
        const float out = 5.0f + 2.7f * std::sqrt((float)i * 1.2f);
        const Vector3 place = { out * std::cos(round), 0.0f, out * std::sin(round) };
        if (std::abs(place.x + 11.0f) < 3.5f && std::abs(place.z + 4.0f) < 10.0f)
        {
            continue;
        }
        const float size = 0.5f + 0.35f * std::sin((float)i * 1.7f);
        const engine::Quaternion turn = engine::fromEuler(0.12f * std::sin((float)i), (float)i, 0.1f * std::cos((float)i * 1.3f));
        const float high = i % 6 == 0 ? 1.6f : 0.18f + 0.22f * size;
        addBox({ place.x, getHeight(place.x, place.z) + high * 0.3f, place.z }, { 0.6f + size, high, 0.5f + size * 0.8f }, i % 3 == 0 ? DARK_STONE : STONE, turn);
    }
    CORE_ASSERT(!mTriangles.empty());
}

void Ground::makeWalls()
{
    mSize = 12.0f;
    addBox({ 0.0f, -0.25f, 0.0f }, { 27.0f, 0.5f, 27.0f }, SAND);
    addBox({ -6.0f, 2.2f, -5.0f }, { 1.4f, 5.4f, 7.0f }, BRICK);
    addBox({ 4.0f, 2.2f, -5.0f }, { 1.4f, 5.4f, 7.0f }, BRICK);
    addBox({ -1.0f, 5.3f, -5.0f }, { 12.4f, 0.9f, 7.6f }, TEAL);
    addBox({ 7.5f, 0.8f, 6.0f }, { 4.0f, 2.2f, 4.0f }, STONE, engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, 0.5f));
    addBox({ -7.0f, 1.0f, 6.5f }, { 5.0f, 0.5f, 5.0f }, TEAL, engine::fromEuler(0.45f, 0.3f, 0.0f));
    addBox({ -1.5f, 0.15f, 8.0f }, { 2.5f, 0.5f, 2.5f }, DARK_STONE);
    CORE_ASSERT(mSize > 0.0f);
    CORE_ASSERT(!mTriangles.empty());
}

void Ground::addBall(float radius)
{
    constexpr int RINGS = 56;
    constexpr int SIDES = RINGS * 2;
    CORE_ASSERT(radius > 0.0f);
    const auto place = [](int ring, int side)
    {
        const float down = PI * (float)ring / (float)RINGS;
        const float round = 2.0f * PI * (float)(side % SIDES) / (float)SIDES;
        const Vector3 way = { std::sin(down) * std::cos(round), std::cos(down), std::sin(down) * std::sin(round) };
        return way * getPlanetHeight(way);
    };
    for (int ring = 0; ring < RINGS; ring++)
    {
        for (int side = 0; side < SIDES; side++)
        {
            const Vector3 a = place(ring, side);
            const Vector3 b = place(ring + 1, side);
            const Vector3 c = place(ring + 1, side + 1);
            const Vector3 d = place(ring, side + 1);
            const Color color = blend({ 92, 120, 110, 255 }, { 204, 184, 150, 255 }, std::clamp((length(a) - radius + 0.6f) / 1.2f, 0.0f, 1.0f));
            // At the poles two corners are the same one
            if (ring > 0)
            {
                addTriangle(d, b, a, color);
            }
            if (ring < RINGS - 1)
            {
                addTriangle(d, c, b, color);
            }
        }
    }
    CORE_ASSERT(!mTriangles.empty());
}

void Ground::makePlanet()
{
    mIsPlanet = true;
    mSize = RADIUS;
    addBall(RADIUS);
    constexpr int ROCKS = 34;
    for (int i = 0; i < ROCKS; i++)
    {
        const float y = 1.0f - 2.0f * ((float)i + 0.5f) / (float)ROCKS;
        const float round = (float)i * 2.399963f + 1.0f;
        const float out = std::sqrt(1.0f - y * y);
        const Vector3 way = { out * std::cos(round), y, out * std::sin(round) };
        const engine::Quaternion turn = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, (float)i) * engine::fromTo({ 0.0f, 1.0f, 0.0f }, way);
        const float size = 0.6f + 0.4f * std::sin((float)i * 1.7f);
        const Vector3 rock = { 0.5f + size, i % 5 == 0 ? 2.0f : 0.35f + 0.3f * size, 0.6f + size * 0.5f };
        addBox(way * (getPlanetHeight(way) + rock.y * 0.2f), rock, i % 3 == 0 ? DARK_STONE : BRICK, turn);
    }
    mStart = { 0.0f, RADIUS, 0.0f };
    CORE_ASSERT(mSize > 0.0f);
}

Ground Ground::make(int place)
{
    CORE_ASSERT(place >= 0 && place < PLACES);
    Ground ground;
    switch (place)
    {
    case 0:
        ground.makeHills();
        break;
    case 1:
        ground.makeWalls();
        break;
    default:
        ground.makePlanet();
        break;
    }
    ground.mTree = ai::TriangleTree(ground.mTriangles);
    ground.mMesh = engine::Mesh(ground.mShape);
    std::vector<cyclone::Vector3> corners;
    std::vector<int> indices;
    for (const Vector3& corner : ground.mShape.positions)
    {
        indices.push_back((int)corners.size());
        corners.push_back(engine::toCyclone(corner));
    }
    ground.mpSolid = std::make_unique<cyclone::MeshCollider>();
    ground.mpSolid->setTriangles(corners, indices);
    ground.mStart = ground.findFloor(ground.mStart);
    CORE_ASSERT(ground.mMesh.isLoaded());
    return ground;
}

void Ground::draw(const engine::Shader& shader) const
{
    if (mMesh.isLoaded())
    {
        engine::drawMesh(mMesh, engine::makeIdentity(), { &shader, engine::WHITE });
    }
}

engine::RayHit Ground::cast(Vector3 from, Vector3 to) const
{
    const ai::TriangleTree::Hit hit = mTree.cast(engine::toAi(from), engine::toAi(to));
    if (hit.triangle < 0)
    {
        return {};
    }
    const Vector3 normal = engine::toEngine(mTree.getTriangles()[(std::size_t)hit.triangle].getNormal());
    const Vector3 place = engine::toEngine(hit.place);
    CORE_ASSERT(std::isfinite(dot(place, place)));
    return { true, distance(from, place), place, dot(normal, to - from) > 0.0f ? -normal : normal, mGrip };
}

Vector3 Ground::getUp(Vector3 place) const
{
    const float far = length(place);
    CORE_ASSERT(std::isfinite(far));
    return mIsPlanet && far > 0.001f ? place / far : Vector3{ 0.0f, 1.0f, 0.0f };
}

Vector3 Ground::findFloor(Vector3 place) const
{
    const Vector3 up = getUp(place);
    const engine::RayHit hit = cast(place + up * 2.0f, place - up * 8.0f);
    CORE_ASSERT(length(up) > 0.5f);
    return hit.isHit ? hit.point : place;
}

Vector3 Ground::pickPlace(Vector3 from, float reach) const
{
    CORE_ASSERT(reach > 0.0f);
    Vector3 place = from + Vector3{ pickShare(), mIsPlanet ? pickShare() : 0.0f, pickShare() } * reach;
    if (mIsPlanet)
    {
        place = length(place) > 0.1f ? normalize(place) * RADIUS : mStart;
        return findFloor(place);
    }
    const float most = mSize - 2.0f;
    place = { std::clamp(place.x, -most, most), 0.0f, std::clamp(place.z, -most, most) };
    CORE_ASSERT(most > 0.0f);
    return findFloor(place);
}
