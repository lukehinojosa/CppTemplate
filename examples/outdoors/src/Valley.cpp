#include "Valley.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <random>
#include <vector>

#include <engine/PlantShapes.h>
#include <engine/Transform.h>

#include "core/Assert.h"

using engine::Matrix;
using engine::Vector3;

namespace
{
    constexpr float TURN = 2.0f * std::numbers::pi_v<float>;
    constexpr float SIZE = 640.0f;
    constexpr float CLEARING = 34.0f; // Nothing tall grows this near the middle
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
    constexpr Vector3 MILL = { -16.0f, 0.0f, -22.0f };
    constexpr float MILL_HEIGHT = 9.0f;
    constexpr Vector3 CAMP = { 7.0f, 0.0f, 4.0f };
    constexpr float SAIL = 5.4f;
    constexpr float OUT_OF_SIGHT = 6000.0f; // Metres off

    Matrix turnBy(Vector3 axis, float angle)
    {
        return makeRotation(engine::fromAxisAngle(axis, angle));
    }
}

void Valley::build(engine::Lighting& lighting, bool isSmall)
{
    CORE_ASSERT(lighting.getShader().isLoaded());
    engine::TerrainSettings settings;
    settings.resolution = isSmall ? 129 : 256;
    settings.size = SIZE;
    settings.height = 55.0f;
    settings.frequency = 0.0032f;
    settings.gain = 0.42f;
    settings.seed = 21;
    mGround.generate(settings);
    mGround.addTo(lighting.blockers);
    plant(lighting, isSmall);
    mBox = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
    mBall = engine::Mesh::makeSphere(0.6f, 32, 48);
    mTower = engine::Mesh::makeCylinder(1.0f, 1.0f, 24);
    mRoof = engine::Mesh::makeCone(1.0f, 1.0f, 24);
    mLog = engine::Mesh::makeCylinder(0.09f, 1.1f, 10);
    CORE_ASSERT(mGround.isGenerated());
}

void Valley::unload()
{
    mPines.unload();
    mBroadleaves.unload();
    mReeds.unload();
    mGround.unload();
    for (engine::Mesh* pMesh : { &mBox, &mBall, &mTower, &mRoof, &mLog })
    {
        *pMesh = engine::Mesh();
    }
    CORE_ASSERT(!mGround.isGenerated());
}

void Valley::plant(const engine::Lighting& lighting, bool isSmall)
{
    CORE_ASSERT(mGround.isGenerated());
    std::minstd_rand random(11);
    std::uniform_real_distribution<float> any(0.0f, 1.0f);
    std::vector<engine::InstancedMesh::Copy> pines;
    std::vector<engine::InstancedMesh::Copy> broadleaves;
    std::vector<engine::InstancedMesh::Copy> reeds;
    const int tries = isSmall ? 1600 : 5200;
    for (int i = 0; i < tries; i++)
    {
        const float far = 8.0f + std::pow(any(random), 0.75f) * SIZE * 0.47f;
        const float angle = any(random) * TURN;
        const float x = std::cos(angle) * far;
        const float z = std::sin(angle) * far;
        const float height = mGround.getHeight(x, z);
        const float slope = std::abs(mGround.getHeight(x + 1.5f, z) - height) + std::abs(mGround.getHeight(x, z + 1.5f) - height);
        const float grove = std::sin(x * 0.045f + 1.0f) + std::sin(z * 0.052f) + std::sin((x + z) * 0.021f);
        const float size = 0.75f + 0.6f * any(random);
        const bool isNearMill = std::hypot(x - MILL.x, z - MILL.z) < 12.0f;
        const unsigned char tint = (unsigned char)(195.0f + 60.0f * any(random));
        const Matrix place = engine::makeScale({ size, size, size }) * turnBy(UP, any(random) * TURN) * engine::makeTranslation({ x, height, z });
        const engine::InstancedMesh::Copy copy = { place, { tint, tint, (unsigned char)((float)tint * 0.9f), 255 } };
        if (i % 4 == 0 && far < 110.0f && slope < 0.9f)
        {
            reeds.push_back(copy);
            mWindThings.push_back(engine::makeReeds({ x, height, z }, 0.45f * size, 1.3f * size));
        }
        else if (far > CLEARING && !isNearMill && slope < 2.2f && grove > -0.35f)
        {
            const bool isPine = any(random) < 0.3f + height / 45.0f;
            (isPine ? pines : broadleaves).push_back(copy);
            const Vector3 foot = { x, height, z };
            mWindThings.push_back(isPine ? engine::makeNeedleTree(foot, 7.4f * size) : engine::makeLeafyTree(foot, 7.0f * size));
        }
    }
    mPines.load(engine::Mesh(makePlant(engine::PlantKind::PINE)), lighting);
    mPines.setSurface(getPlantSurface(engine::PlantKind::PINE));
    mPines.setCopies(pines);
    mBroadleaves.load(engine::Mesh(makePlant(engine::PlantKind::BROADLEAF)), lighting);
    mBroadleaves.setSurface(getPlantSurface(engine::PlantKind::BROADLEAF));
    mBroadleaves.setCopies(broadleaves);
    mReeds.load(engine::Mesh(makePlant(engine::PlantKind::REEDS)), lighting);
    mReeds.setSurface(getPlantSurface(engine::PlantKind::REEDS));
    mReeds.setCopies(reeds);
    CORE_ASSERT(mPines.getCount() > 0);
}

void Valley::addTo(engine::WindNoise& noise) const
{
    CORE_ASSERT(!mWindThings.empty());
    for (engine::WindThing thing : mWindThings)
    {
        thing.place += mPlace;
        (void)noise.add(thing); // Nothing moves it later
    }
    CORE_ASSERT(noise.getCount() >= mWindThings.size());
}

Vector3 Valley::getFire() const
{
    return mPlace + getCamp();
}

Vector3 Valley::getHub() const
{
    return mPlace + getAxle();
}

Vector3 Valley::getCamp() const
{
    return { CAMP.x, mGround.getHeight(CAMP.x, CAMP.z) + 0.15f, CAMP.z };
}

Vector3 Valley::getAxle() const
{
    const Vector3 out = { std::cos(mFacing), 0.0f, std::sin(mFacing) };
    return Vector3{ MILL.x, mGround.getHeight(MILL.x, MILL.z) + MILL_HEIGHT + 0.5f, MILL.z } + out * 2.4f;
}

void Valley::update(const engine::Wind& wind, float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    const Vector3 air = wind.getAt(getHub());
    const float speed = length(air);
    if (speed > 0.2f)
    {
        // The sails face into it, and the cap takes its time
        const float wanted = std::atan2(-air.z, -air.x);
        mFacing += std::remainder(wanted - mFacing, TURN) * (1.0f - std::exp(-dt * 0.5f));
    }
    const float turning = std::min(speed * 0.28f, 4.0f); // A miller would slow them in a gale
    mTurning += (turning - mTurning) * (1.0f - std::exp(-dt * 0.7f));
    mTurned = std::fmod(mTurned + mTurning * dt, TURN);
    CORE_ASSERT(std::isfinite(mFacing + mTurned));
}

void Valley::drawMill(const engine::Lighting& lighting) const
{
    const Vector3 foot = { MILL.x, mGround.getHeight(MILL.x, MILL.z) - 1.0f, MILL.z };
    const engine::Material stone{ &lighting.getShader(), { 222, 212, 192, 255 }, {}, { .roughness = 0.9f } };
    const engine::Material wood{ &lighting.getShader(), { 112, 78, 54, 255 }, {}, { .roughness = 0.75f } };
    const engine::Material cloth{ &lighting.getShader(), { 236, 228, 208, 255 }, {}, { .roughness = 0.9f } };
    CORE_ASSERT(mTower.isLoaded() && mRoof.isLoaded());
    constexpr int PARTS = 5;
    constexpr float TALL = (MILL_HEIGHT + 1.0f) / PARTS;
    for (int i = 0; i < PARTS; i++)
    {
        const float wide = 2.5f - 0.2f * (float)i;
        engine::drawMesh(mTower, engine::makeScale({ wide, TALL, wide }) * engine::makeTranslation(foot + UP * (TALL * (float)i)), stone);
    }
    engine::drawMesh(mRoof, engine::makeScale({ 2.1f, 2.2f, 2.1f }) * engine::makeTranslation(foot + UP * (MILL_HEIGHT + 1.0f)), wood);
    const auto drawBox = [this](Vector3 size, const Matrix& place, const engine::Material& material)
    {
        engine::drawMesh(mBox, engine::makeScale(size) * place, material);
    };
    drawBox({ 1.1f, 2.0f, 0.12f }, engine::makeTranslation(foot + Vector3{ 0.0f, 1.9f, 2.48f }), wood);
    // Made with the axle along z, then turned to face the wind
    const Matrix cap = turnBy(UP, std::numbers::pi_v<float> / 2.0f - mFacing) * engine::makeTranslation(getAxle());
    drawBox({ 0.24f, 0.24f, 2.6f }, engine::makeTranslation({ 0.0f, 0.0f, -1.1f }) * cap, wood);
    for (int i = 0; i < 4; i++)
    {
        const Matrix sail = turnBy({ 0.0f, 0.0f, 1.0f }, mTurned + (float)i * TURN / 4.0f) * cap;
        drawBox({ 0.14f, SAIL, 0.1f }, engine::makeTranslation({ 0.0f, SAIL / 2.0f, 0.0f }) * sail, wood);
        // A little twist is what makes wind turn them
        drawBox({ 1.1f, SAIL - 1.1f, 0.03f }, turnBy(UP, 0.25f) * engine::makeTranslation({ 0.6f, SAIL / 2.0f + 0.5f, 0.1f }) * sail, cloth);
    }
    CORE_ASSERT(std::isfinite(mTurned));
}

void Valley::drawCamp(const engine::Lighting& lighting) const
{
    constexpr int LOGS = 5;
    constexpr int STONES = 11;
    const Vector3 fire = getCamp();
    const engine::Material wood{ &lighting.getShader(), { 84, 62, 46, 255 }, {}, { .roughness = 0.9f } };
    const engine::Material stone{ &lighting.getShader(), { 128, 124, 118, 255 }, {}, { .roughness = 0.9f } };
    CORE_ASSERT(mLog.isLoaded() && mBall.isLoaded());
    const Matrix leaning = turnBy({ 0.0f, 0.0f, 1.0f }, 0.75f) * engine::makeTranslation({ 0.42f, -0.15f, 0.0f });
    for (int i = 0; i < LOGS; i++)
    {
        engine::drawMesh(mLog, leaning * turnBy(UP, (float)i * TURN / LOGS) * engine::makeTranslation(fire), wood);
    }
    for (int i = 0; i < STONES; i++)
    {
        const float angle = (float)i * TURN / STONES;
        const Vector3 place = fire + Vector3{ std::cos(angle) * 0.85f, -0.1f, std::sin(angle) * 0.85f };
        engine::drawMesh(mBall, engine::makeScale({ 0.3f, 0.24f, 0.34f }) * turnBy(UP, angle * 3.0f) * engine::makeTranslation(place), stone);
    }
    CORE_ASSERT(std::isfinite(fire.y));
}

// From a mirror to dull metal, and one that isn't metal, to see the sky in
void Valley::drawBalls(const engine::Lighting& lighting) const
{
    const std::array<engine::Surface, 4> surfaces = { { { .metalness = 1.0f, .roughness = 0.04f },
                                                        { .metalness = 1.0f, .roughness = 0.3f },
                                                        { .metalness = 1.0f, .roughness = 0.65f },
                                                        { .roughness = 0.12f } } };
    const engine::Material stone{ &lighting.getShader(), { 128, 124, 118, 255 }, {}, { .roughness = 0.9f } };
    CORE_ASSERT(mBall.isLoaded() && mBox.isLoaded());
    for (std::size_t i = 0; i < surfaces.size(); i++)
    {
        const float x = -4.5f + (float)i * 2.1f;
        const float z = 11.0f - std::abs((float)i - 1.5f) * 0.5f;
        const Vector3 foot = { x, mGround.getHeight(x, z), z };
        const engine::Color color = surfaces[i].metalness > 0.0f ? engine::Color{ 236, 232, 224, 255 } : engine::Color{ 140, 24, 20, 255 };
        engine::drawMesh(mBox, engine::makeScale({ 0.8f, 1.2f, 0.8f }) * engine::makeTranslation(foot + UP * 0.3f), stone);
        engine::drawMesh(mBall, engine::makeTranslation(foot + UP * 1.48f), { &lighting.getShader(), color, {}, surfaces[i] });
    }
    CORE_ASSERT(lighting.getShader().isLoaded());
}

void Valley::draw(const engine::Lighting& lighting)
{
    CORE_ASSERT(mGround.isGenerated());
    CORE_ASSERT(mPines.getCount() > 0);
    if (length(mPlace) > OUT_OF_SIGHT)
    {
        return;
    }
    engine::pushTransform(engine::makeTranslation(mPlace));
    drawMill(lighting);
    drawCamp(lighting);
    drawBalls(lighting);
    mReeds.draw();
    mBroadleaves.draw();
    mPines.draw();
    mGround.draw(lighting, { 214, 196, 168, 255 });
    engine::popTransform();
}
