#include "Glade.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <random>

#include "core/Assert.h"

using engine::Color;
using engine::Matrix;
using engine::Vector3;

namespace
{
    constexpr float TURN = 2.0f * std::numbers::pi_v<float>;
    constexpr float SIZE = 260.0f;
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
    constexpr Vector3 WOODS = { 0.0f, 0.0f, -38.0f };
    constexpr Vector3 BARN = { -42.0f, 0.0f, 20.0f }; // Its middle
    constexpr Vector3 BARN_SIZE = { 9.0f, 5.0f, 14.0f };
    constexpr Vector3 POND = { 0.0f, 0.0f, 48.0f };
    constexpr Vector3 SEARCHLIGHT = { -20.0f, 8.0f, 76.0f };
    constexpr float LANE = 42.0f; // Along z, this far east
    constexpr float LAMP_HEIGHT = 4.6f;
    constexpr float LAMPS_APART = 15.0f;

    // From 1 at a place to 0 so far away
    float isNear(float x, float z, Vector3 place, float reach)
    {
        const float part = std::clamp(1.0f - std::hypot(x - place.x, z - place.z) / reach, 0.0f, 1.0f);
        return part * part * (3.0f - 2.0f * part);
    }

    engine::MeshData makeGround()
    {
        constexpr int SQUARES = 130;
        constexpr float APART = SIZE / SQUARES;
        engine::MeshData data;
        for (int row = 0; row <= SQUARES; row++)
        {
            for (int column = 0; column <= SQUARES; column++)
            {
                const float x = (float)column * APART - SIZE * 0.5f;
                const float z = (float)row * APART - SIZE * 0.5f;
                const float east = Glade::getHeight(x + 0.5f, z) - Glade::getHeight(x - 0.5f, z);
                const float south = Glade::getHeight(x, z + 0.5f) - Glade::getHeight(x, z - 0.5f);
                const float shade = 0.9f + 0.1f * std::sin(x * 0.9f + 2.0f * std::sin(z * 0.37f));
                const float path = std::clamp(2.2f - std::abs(x - LANE), 0.0f, 1.0f);
                const auto mix = [shade, path](float grass, float gravel) { return (unsigned char)((grass + (gravel - grass) * path) * shade); };
                data.positions.push_back({ x, Glade::getHeight(x, z), z });
                data.normals.push_back(normalize(Vector3{ -east, 1.0f, -south }));
                data.colors.push_back({ mix(92.0f, 138.0f), mix(108.0f, 128.0f), mix(62.0f, 112.0f), 255 });
                if (row < SQUARES && column < SQUARES)
                {
                    const int here = row * (SQUARES + 1) + column;
                    const int under = here + SQUARES + 1;
                    for (const int corner : { here, under, here + 1, here + 1, under, under + 1 })
                    {
                        data.indices.push_back((unsigned short)corner);
                    }
                }
            }
        }
        CORE_ASSERT(data.positions.size() < 65536);
        CORE_ASSERT(data.indices.size() == (std::size_t)(SQUARES * SQUARES * 6));
        return data;
    }
}

float Glade::getHeight(float x, float z)
{
    const float rolling = 1.3f * std::sin(x * 0.043f + 0.6f) * std::sin(z * 0.051f) + 0.5f * std::sin(x * 0.09f - z * 0.07f);
    const float level = std::max(isNear(x, z, BARN, 26.0f), std::clamp(2.0f - std::abs(x - LANE) / 8.0f, 0.0f, 1.0f));
    CORE_ASSERT(level >= 0.0f && level <= 1.0f);
    const float height = rolling * (1.0f - level) - 3.4f * isNear(x, z, POND, 34.0f);
    CORE_ASSERT(std::isfinite(height));
    return height;
}

void Glade::build(const engine::Lighting& lighting)
{
    CORE_ASSERT(lighting.getShader().isLoaded());
    mGround = engine::Mesh(makeGround());
    mWater = engine::Mesh::makePlane({ 44.0f, 44.0f }, 1, 1);
    mBox = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
    mBulb = engine::Mesh::makeSphere(0.16f, 10, 14);
    plant(lighting);
    CORE_ASSERT(mGround.isLoaded());
}

void Glade::unload()
{
    mTrunks.unload();
    mLeaves.unload();
    for (engine::Mesh* pMesh : { &mGround, &mWater, &mBox, &mBulb })
    {
        *pMesh = engine::Mesh();
    }
    CORE_ASSERT(!mGround.isLoaded());
}

void Glade::plant(const engine::Lighting& lighting)
{
    constexpr int TRIES = 900;
    constexpr float REACH = 42.0f;
    constexpr float APART = 4.2f;
    std::minstd_rand random(7);
    std::uniform_real_distribution<float> any(0.0f, 1.0f);
    std::vector<engine::InstancedMesh::Copy> trunks;
    std::vector<engine::InstancedMesh::Copy> leaves;
    std::vector<Vector3> feet;
    for (int i = 0; i < TRIES; i++)
    {
        const float angle = any(random) * TURN;
        const float away = std::sqrt(any(random)) * REACH;
        const float x = WOODS.x + std::cos(angle) * away;
        const float z = WOODS.z + std::sin(angle) * away * 0.8f;
        const Vector3 foot = { x, getHeight(x, z), z };
        const bool isOnPath = std::abs(x - 3.0f * std::sin(z * 0.11f)) < 2.2f;
        const bool isTaken = std::any_of(feet.begin(), feet.end(), [foot](Vector3 other) { return distance(foot, other) < APART; });
        if (isOnPath || isTaken)
        {
            continue;
        }
        feet.push_back(foot);
        const float tall = 13.0f + 7.0f * any(random);
        const float wide = 0.2f + 0.16f * any(random);
        const unsigned char tint = (unsigned char)(200.0f + 55.0f * any(random));
        trunks.push_back({ engine::makeScale({ wide, tall, wide }) * engine::makeTranslation(foot - UP * 0.3f), { tint, tint, tint, 255 } });
        const int clumps = 5 + (int)(any(random) * 3.0f);
        for (int j = 0; j < clumps; j++)
        {
            const float turned = any(random) * TURN;
            const float out = any(random) * 2.2f;
            const float size = 1.0f + 1.1f * any(random);
            const Vector3 place = foot + Vector3{ std::cos(turned) * out, tall * (0.6f + 0.42f * any(random)), std::sin(turned) * out };
            leaves.push_back({ engine::makeScale({ size, size * 0.6f, size }) * engine::makeTranslation(place), { tint, 255, tint, 255 } });
        }
    }
    mTrunks.load(engine::Mesh::makeCylinder(1.0f, 1.0f, 10), lighting);
    mTrunks.setSurface({ .roughness = 0.9f });
    for (engine::InstancedMesh::Copy& copy : trunks)
    {
        copy.color = { (unsigned char)(copy.color.r * 0.42f), (unsigned char)(copy.color.g * 0.33f), (unsigned char)(copy.color.b * 0.26f), 255 };
    }
    mTrunks.setCopies(trunks);
    for (engine::InstancedMesh::Copy& copy : leaves)
    {
        copy.color = { (unsigned char)(copy.color.r * 0.36f), (unsigned char)(copy.color.g * 0.42f), (unsigned char)(copy.color.b * 0.18f), 255 };
    }
    mLeaves.load(engine::Mesh::makeSphere(1.0f, 7, 10), lighting);
    mLeaves.setSurface({ .roughness = 0.8f });
    mLeaves.setCopies(leaves);
    CORE_ASSERT(mTrunks.getCount() > 0);
    CORE_ASSERT(mLeaves.getCount() > mTrunks.getCount());
}

std::vector<engine::Light> Glade::makeLights(bool areOn, float time)
{
    std::vector<engine::Light> lights;
    for (std::size_t i = 0; i < LAMPS; i++)
    {
        engine::Light lamp;
        lamp.kind = engine::LightKind::SPOT;
        lamp.position = { LANE - 2.2f, LAMP_HEIGHT - 0.15f, 4.0f + (float)i * LAMPS_APART };
        lamp.color = { 255, 190, 112, 255 };
        lamp.intensity = areOn ? 16.0f : 0.0f;
        lamp.range = 17.0f;
        lamp.innerAngle = 34.0f;
        lamp.outerAngle = 62.0f;
        lamp.size = 0.12f;
        lamp.castsShadows = true;
        lights.push_back(lamp);
    }
    for (const float side : { -0.7f, 0.7f })
    {
        engine::Light lamp;
        lamp.kind = engine::LightKind::SPOT;
        lamp.position = { LANE + side, 0.75f, -32.0f };
        lamp.direction = { 0.0f, -0.03f, 1.0f };
        lamp.color = { 225, 235, 255, 255 };
        lamp.intensity = areOn ? 45.0f : 0.0f;
        lamp.range = 48.0f;
        lamp.innerAngle = 7.0f;
        lamp.outerAngle = 17.0f;
        lamp.castsShadows = true;
        lights.push_back(lamp);
    }
    constexpr float TURNING = 0.5f; // Radians a second
    engine::Light search;
    search.kind = engine::LightKind::SPOT;
    search.position = SEARCHLIGHT;
    search.direction = normalize(Vector3{ std::cos(time * TURNING), -0.16f, std::sin(time * TURNING) });
    search.color = { 235, 240, 255, 255 };
    search.intensity = areOn ? 1400.0f : 0.0f;
    search.range = 75.0f;
    search.innerAngle = 3.0f;
    search.outerAngle = 8.0f;
    search.castsShadows = true;
    lights.push_back(search);
    CORE_ASSERT(lights.size() > LAMPS);
    return lights;
}

std::vector<engine::MistBank> Glade::makeBanks()
{
    const Vector3 pond = { POND.x, getHeight(POND.x, POND.z) + 1.0f, POND.z };
    CORE_ASSERT(std::isfinite(pond.y));
    return { { pond, { 27.0f, 2.2f, 24.0f }, 16.0f },
             { { BARN.x, 1.6f, BARN.z }, { 7.0f, 5.5f, 10.0f }, 30.0f } };
}

void Glade::drawBox(const engine::Lighting& lighting, Vector3 middle, Vector3 size, Color color) const
{
    CORE_ASSERT(mBox.isLoaded());
    const engine::Material material{ &lighting.getShader(), color, {}, { .roughness = 0.85f } };
    engine::drawMesh(mBox, engine::makeScale(size) * engine::makeTranslation(middle), material);
}

// Upright boards with gaps between them, some of them missing
void Glade::drawBarn(const engine::Lighting& lighting) const
{
    constexpr float BOARD = 0.5f;
    constexpr float GAP = 0.1f;
    constexpr float THICK = 0.08f;
    constexpr Color WOOD = { 120, 92, 68, 255 };
    const Vector3 half = BARN_SIZE * 0.5f;
    CORE_ASSERT(half.x > 0.0f);
    const int along = (int)(BARN_SIZE.z / BOARD);
    const int across = (int)(BARN_SIZE.x / BOARD);
    for (int i = 0; i < along; i++)
    {
        const float z = BARN.z - half.z + ((float)i + 0.5f) * BOARD;
        const bool isWindow = i >= 8 && i < 11;
        for (const float side : { -1.0f, 1.0f })
        {
            const float bottom = isWindow ? 3.1f : 0.0f;
            drawBox(lighting, { BARN.x + side * half.x, (BARN_SIZE.y + bottom) * 0.5f, z }, { THICK, BARN_SIZE.y - bottom, BOARD - GAP }, WOOD);
            if (isWindow)
            {
                drawBox(lighting, { BARN.x + side * half.x, 0.6f, z }, { THICK, 1.2f, BOARD - GAP }, WOOD);
            }
            // The roof's boards, which slope up to the middle
            if (i % 9 != 4 || side < 0.0f)
            {
                const Matrix tilt = makeRotation(engine::fromAxisAngle({ 0.0f, 0.0f, 1.0f }, -side * 0.55f));
                const Matrix place = engine::makeScale({ half.x * 1.25f, THICK, BOARD - 0.02f }) * tilt * engine::makeTranslation({ BARN.x + side * half.x * 0.52f, BARN_SIZE.y + 1.3f, z });
                engine::drawMesh(mBox, place, { &lighting.getShader(), { 96, 84, 76, 255 }, {}, { .roughness = 0.9f } });
            }
        }
    }
    for (int i = 0; i < across; i++)
    {
        const float x = BARN.x - half.x + ((float)i + 0.5f) * BOARD;
        const bool isDoor = std::abs(x - BARN.x) < 1.6f;
        const float top = BARN_SIZE.y + 2.5f * (1.0f - std::abs(x - BARN.x) / half.x);
        drawBox(lighting, { x, top * 0.5f, BARN.z - half.z }, { BOARD - GAP, top, THICK }, WOOD);
        const float bottom = isDoor ? 3.0f : 0.0f;
        drawBox(lighting, { x, (top + bottom) * 0.5f, BARN.z + half.z }, { BOARD - GAP, top - bottom, THICK }, WOOD);
    }
    for (const float z : { -4.0f, 0.5f, 5.0f })
    {
        drawBox(lighting, { BARN.x, BARN_SIZE.y - 0.1f, BARN.z + z }, { BARN_SIZE.x, 0.24f, 0.2f }, { 92, 70, 52, 255 });
        drawBox(lighting, { BARN.x + 2.4f, BARN_SIZE.y * 0.5f, BARN.z + z }, { 0.22f, BARN_SIZE.y, 0.22f }, { 92, 70, 52, 255 });
    }
    drawBox(lighting, { BARN.x - 2.6f, 0.5f, BARN.z - 4.5f }, { 1.4f, 1.0f, 1.1f }, { 176, 150, 92, 255 });
    drawBox(lighting, { BARN.x - 2.2f, 0.45f, BARN.z - 2.9f }, { 1.3f, 0.9f, 1.2f }, { 186, 158, 98, 255 });
}

void Glade::drawLane(const engine::Lighting& lighting) const
{
    constexpr Color IRON = { 52, 56, 60, 255 };
    constexpr Color PAINT = { 168, 160, 146, 255 };
    const bool isLit = !lighting.lights.empty() && lighting.lights.front().intensity > 0.0f;
    engine::Surface glow;
    glow.glow = isLit ? Color{ 255, 190, 112, 255 } : engine::BLACK;
    glow.glowStrength = 9.0f;
    glow.isLamp = true;
    CORE_ASSERT(mBulb.isLoaded());
    for (std::size_t i = 0; i < LAMPS; i++)
    {
        const float z = 4.0f + (float)i * LAMPS_APART;
        drawBox(lighting, { LANE - 3.2f, LAMP_HEIGHT * 0.5f, z }, { 0.12f, LAMP_HEIGHT, 0.12f }, IRON);
        drawBox(lighting, { LANE - 2.6f, LAMP_HEIGHT + 0.05f, z }, { 1.3f, 0.08f, 0.1f }, IRON);
        if (!lighting.isCasting())
        {
            engine::drawMesh(mBulb, engine::makeTranslation({ LANE - 2.2f, LAMP_HEIGHT - 0.1f, z }), { &lighting.getShader(), engine::WHITE, {}, glow });
        }
    }
    constexpr int POSTS = 22;
    for (int i = 0; i < POSTS; i++)
    {
        const float z = -14.0f + (float)i * 3.0f;
        drawBox(lighting, { LANE + 3.4f, 0.5f, z }, { 0.12f, 1.1f, 0.12f }, PAINT);
        drawBox(lighting, { LANE + 3.4f, 0.85f, z + 1.5f }, { 0.05f, 0.12f, 3.0f }, PAINT);
        drawBox(lighting, { LANE + 3.4f, 0.45f, z + 1.5f }, { 0.05f, 0.12f, 3.0f }, PAINT);
    }
    drawBox(lighting, { SEARCHLIGHT.x, SEARCHLIGHT.y * 0.5f - 0.4f, SEARCHLIGHT.z }, { 0.25f, SEARCHLIGHT.y, 0.25f }, IRON);
    // What has the headlights
    drawBox(lighting, { LANE, 0.75f, -34.3f }, { 1.9f, 0.8f, 4.0f }, { 120, 34, 30, 255 });
    drawBox(lighting, { LANE, 1.45f, -34.7f }, { 1.6f, 0.7f, 2.0f }, { 60, 66, 74, 255 });
    // Someone stands in front of them
    drawBox(lighting, { LANE + 0.9f, 0.85f, -14.0f }, { 0.5f, 1.7f, 0.3f }, { 70, 74, 96, 255 });
}

void Glade::draw(const engine::Lighting& lighting) const
{
    CORE_ASSERT(mGround.isLoaded());
    engine::drawMesh(mGround, engine::makeIdentity(), { &lighting.getShader(), engine::WHITE, {}, { .roughness = 0.95f } });
    if (!lighting.isCasting())
    {
        const float level = getHeight(POND.x, POND.z) + 1.0f;
        engine::drawMesh(mWater, engine::makeTranslation({ POND.x, level, POND.z }), { &lighting.getShader(), { 40, 52, 54, 255 }, {}, { .roughness = 0.1f } });
    }
    drawBarn(lighting);
    drawLane(lighting);
    mTrunks.draw();
    mLeaves.draw();
    CORE_ASSERT(lighting.getShader().isLoaded());
}
