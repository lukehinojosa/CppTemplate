#include "Fields.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <random>

#include <engine/PathGizmos.h>
#include <engine/SoundField.h>

#include "core/Assert.h"

using engine::Color;
using engine::Vector3;

namespace
{
    constexpr float TURN = 2.0f * std::numbers::pi_v<float>;
    constexpr float SIZE = 240.0f;
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
    constexpr Vector3 LONE_TREE = { 14.0f, 0.0f, -16.0f };
    constexpr Vector3 LEAFY = { -55.0f, 0.0f, -45.0f };
    constexpr Vector3 PINES = { 55.0f, 0.0f, -45.0f };
    constexpr Vector3 POND = { 0.0f, 0.0f, 58.0f };
    constexpr Vector3 SHED = { 48.0f, 0.0f, 38.0f }; // The middle of its floor
    constexpr Vector3 SHED_SIZE = { 6.0f, 2.8f, 4.0f };
    constexpr float LINE = -78.0f; // Along z, this far west
    constexpr float POLE = 8.0f;
    constexpr Color WOOD = { 128, 98, 70, 255 };
    constexpr Color IRON = { 70, 72, 76, 255 };

    struct Spot
    {
        Vector3 eye{};
        Vector3 lookAt{};
    };
    constexpr std::array<Spot, Fields::SPOTS> SPOT_LIST = { { { { 0.0f, 1.7f, 0.0f }, { 14.0f, 4.0f, -16.0f } },
                                                               { { -55.0f, 1.7f, -40.0f }, { -60.0f, 5.0f, -60.0f } },
                                                               { { 55.0f, 1.7f, -40.0f }, { 50.0f, 5.0f, -60.0f } },
                                                               { { 0.0f, 1.7f, 40.0f }, { 0.0f, 1.0f, 58.0f } },
                                                               { { -72.0f, 1.7f, 4.0f }, { -78.0f, 7.0f, -10.0f } },
                                                               { { 48.0f, 1.7f, 38.0f }, { 48.0f, 1.5f, 42.0f } } } };

    std::vector<Vector3> scatter(Vector3 middle, float reach, int count, float apart, unsigned int seed)
    {
        std::minstd_rand random(seed);
        std::uniform_real_distribution<float> any(0.0f, 1.0f);
        std::vector<Vector3> feet;
        for (int tries = 0; tries < count * 20 && (int)feet.size() < count; tries++)
        {
            const float angle = any(random) * TURN;
            const float away = std::sqrt(any(random)) * reach;
            const Vector3 foot = middle + Vector3{ std::cos(angle) * away, 0.0f, std::sin(angle) * away };
            if (std::none_of(feet.begin(), feet.end(), [foot, apart](Vector3 other) { return distance(foot, other) < apart; }))
            {
                feet.push_back(foot);
            }
        }
        CORE_ASSERT(!feet.empty());
        return feet;
    }

    engine::Matrix stand(Vector3 foot, Vector3 size)
    {
        return engine::makeScale(size) * engine::makeTranslation(foot);
    }
}

Vector3 Fields::getEye(std::size_t spot)
{
    CORE_ASSERT(spot < SPOTS);
    return SPOT_LIST[spot].eye;
}

Vector3 Fields::getLookAt(std::size_t spot)
{
    CORE_ASSERT(spot < SPOTS);
    return SPOT_LIST[spot].lookAt;
}

void Fields::build(const engine::Lighting& lighting)
{
    CORE_ASSERT(lighting.getShader().isLoaded());
    mGround = engine::Mesh::makePlane({ SIZE, SIZE }, 1, 1);
    mWater = engine::Mesh::makePlane({ 26.0f, 26.0f }, 1, 1);
    mBox = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
    plant(lighting);
    buildShed();
    buildLine();
    CORE_ASSERT(!mThings.empty());
}

void Fields::unload()
{
    for (engine::InstancedMesh* pMesh : { &mTrunks, &mCrowns, &mPines, &mReeds })
    {
        pMesh->unload();
    }
    for (engine::Mesh* pMesh : { &mGround, &mWater, &mBox })
    {
        *pMesh = engine::Mesh();
    }
    CORE_ASSERT(!mBox.isLoaded());
}

void Fields::plant(const engine::Lighting& lighting)
{
    std::vector<engine::InstancedMesh::Copy> trunks;
    std::vector<engine::InstancedMesh::Copy> crowns;
    std::vector<engine::InstancedMesh::Copy> pines;
    std::vector<engine::InstancedMesh::Copy> reeds;
    CORE_ASSERT(mThings.empty());
    std::vector<Vector3> leafy = scatter(LEAFY, 24.0f, 40, 5.0f, 3);
    leafy.push_back(LONE_TREE);
    for (std::size_t i = 0; i < leafy.size(); i++)
    {
        const float tall = 10.0f + (float)(i % 5) * 1.2f;
        trunks.push_back({ stand(leafy[i], { 0.28f, tall * 0.7f, 0.28f }), { 92, 70, 52, 255 } });
        crowns.push_back({ stand(leafy[i] + UP * (tall * 0.68f), { tall * 0.3f, tall * 0.26f, tall * 0.3f }), { 78, 112, 54, 255 } });
        mThings.push_back(engine::makeLeafyTree(leafy[i], tall));
    }
    for (const Vector3 foot : scatter(PINES, 24.0f, 44, 4.0f, 5))
    {
        const float tall = 13.0f + std::fmod(foot.x * 7.3f, 3.0f);
        trunks.push_back({ stand(foot, { 0.2f, tall * 0.45f, 0.2f }), { 86, 64, 48, 255 } });
        pines.push_back({ stand(foot + UP * (tall * 0.35f), { tall * 0.17f, tall * 0.65f, tall * 0.17f }), { 46, 76, 52, 255 } });
        mThings.push_back(engine::makeNeedleTree(foot, tall));
    }
    for (int i = 0; i < 48; i++)
    {
        const float angle = (float)i / 48.0f * TURN;
        const float out = 13.5f + 2.0f * std::sin((float)i * 2.3f);
        const Vector3 foot = POND + Vector3{ std::cos(angle) * out, 0.0f, std::sin(angle) * out };
        for (int j = 0; j < 9; j++)
        {
            const float turned = (float)j * 2.4f;
            const Vector3 stalk = foot + Vector3{ std::cos(turned), 0.0f, std::sin(turned) } * (0.12f * (float)j);
            reeds.push_back({ stand(stalk, { 0.02f, 1.3f + 0.05f * (float)j, 0.02f }), { 170, 176, 104, 255 } });
        }
        mThings.push_back(engine::makeReeds(foot, 0.6f, 1.6f));
    }
    sow();
    mTrunks.load(engine::Mesh::makeCylinder(1.0f, 1.0f, 8), lighting);
    mTrunks.setSurface({ .roughness = 0.9f });
    mTrunks.setCopies(trunks);
    mCrowns.load(engine::Mesh::makeSphere(1.0f, 7, 10), lighting);
    mCrowns.setSurface({ .roughness = 0.8f, .sway = 0.1f });
    mCrowns.setCopies(crowns);
    mPines.load(engine::Mesh::makeCone(1.0f, 1.0f, 9), lighting);
    mPines.setSurface({ .roughness = 0.85f, .sway = 0.09f });
    mPines.setCopies(pines);
    mReeds.load(engine::Mesh::makeCylinder(1.0f, 1.0f, 4), lighting);
    mReeds.setSurface({ .roughness = 0.75f, .sway = 5.0f });
    mReeds.setCopies(reeds);
    CORE_ASSERT(mTrunks.getCount() > mPines.getCount());
}

// Grass everywhere but the pond and the shed
void Fields::sow()
{
    const std::size_t before = mThings.size();
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 15; j++)
        {
            const Vector3 middle = { -98.0f + 14.0f * (float)i, 0.0f, -98.0f + 14.0f * (float)j };
            if (distance(middle, POND) > 16.0f && distance(middle, SHED) > 6.0f)
            {
                mThings.push_back(engine::makeGrass(middle, 8.0f));
            }
        }
    }
    CORE_ASSERT(mThings.size() > before);
}

// Boards with gaps between them, on a floor, under a roof
void Fields::buildShed()
{
    const Vector3 half = SHED_SIZE * 0.5f;
    const float tall = SHED_SIZE.y;
    const Vector3 middle = SHED + UP * (tall * 0.5f);
    CORE_ASSERT(half.x > 0.0f);
    mBoxes.push_back({ middle + Vector3{ -half.x, 0.0f, 0.0f }, { 0.06f, tall, SHED_SIZE.z }, WOOD });
    mBoxes.push_back({ middle + Vector3{ half.x, 0.0f, 0.0f }, { 0.06f, tall, SHED_SIZE.z }, WOOD });
    mBoxes.push_back({ middle + Vector3{ 0.0f, 0.0f, -half.z }, { SHED_SIZE.x, tall, 0.06f }, WOOD });
    // The front, with a doorway
    mBoxes.push_back({ middle + Vector3{ -1.75f, 0.0f, half.z }, { 2.5f, tall, 0.06f }, WOOD });
    mBoxes.push_back({ middle + Vector3{ 1.75f, 0.0f, half.z }, { 2.5f, tall, 0.06f }, WOOD });
    mBoxes.push_back({ SHED + Vector3{ 0.0f, 2.45f, half.z }, { 1.0f, 0.7f, 0.06f }, WOOD });
    mBoxes.push_back({ SHED + Vector3{ 0.0f, tall + 0.05f, 0.0f }, { SHED_SIZE.x + 0.4f, 0.1f, SHED_SIZE.z + 0.4f }, { 90, 84, 80, 255 } });
    mDoor = mBoxes.size();
    mBoxes.push_back({ SHED + Vector3{ 0.0f, 1.05f, half.z + 0.6f }, { 1.0f, 2.1f, 0.05f }, { 150, 112, 76, 255 } });
    // Air whistles through the gaps between boards, more when the door shuts and the shed is a pipe
    for (const float side : { -1.0f, 1.0f })
    {
        mThings.push_back(engine::makeGap(middle + Vector3{ side * half.x, 0.0f, 0.4f * side }, { side, 0.0f, 0.0f }, 0.015f, tall, SHED_SIZE.x));
        mThings.push_back(engine::makeGap(middle + Vector3{ 0.9f * side, 0.0f, -half.z }, { 0.0f, 0.0f, -1.0f }, 0.012f, tall, SHED_SIZE.z));
    }
    mDoorGaps = { mThings.size() };
    mThings.push_back(engine::makeGap(SHED + Vector3{ 0.0f, 1.05f, half.z }, { 0.0f, 0.0f, 1.0f }, 0.02f, 2.1f, SHED_SIZE.z));
    CORE_ASSERT(mDoor < mBoxes.size());
}

// Poles with wires between them, and a wire fence
void Fields::buildLine()
{
    constexpr int POLES = 5;
    constexpr float APART = 30.0f;
    CORE_ASSERT(mDoor > 0);
    for (int i = 0; i < POLES; i++)
    {
        const float z = -60.0f + (float)i * APART;
        mBoxes.push_back({ { LINE, POLE * 0.5f, z }, { 0.25f, POLE, 0.25f }, WOOD });
        mBoxes.push_back({ { LINE, POLE - 0.4f, z }, { 2.2f, 0.14f, 0.14f }, WOOD });
        if (i + 1 < POLES)
        {
            for (const float x : { -1.0f, 0.0f, 1.0f })
            {
                const Vector3 from = { LINE + x, POLE - 0.3f, z };
                const Vector3 to = from + Vector3{ 0.0f, 0.0f, APART };
                mBoxes.push_back({ (from + to) * 0.5f, { 0.02f, 0.02f, APART }, IRON });
                mThings.push_back(engine::makeWire(from, to, x == 0.0f ? 0.006f : 0.014f));
            }
        }
    }
    for (int i = 0; i < 6; i++)
    {
        const Vector3 from = { -30.0f + (float)i * 10.0f, 1.0f, -8.0f };
        mBoxes.push_back({ from + Vector3{ 0.0f, -0.4f, 0.0f }, { 0.1f, 1.2f, 0.1f }, WOOD });
        mBoxes.push_back({ from + Vector3{ 5.0f, 0.0f, 0.0f }, { 10.0f, 0.01f, 0.01f }, IRON });
        mThings.push_back(engine::makeWire(from, from + Vector3{ 10.0f, 0.0f, 0.0f }, 0.003f));
    }
    CORE_ASSERT(!mBoxes.empty());
}

void Fields::addTo(engine::WindNoise& noise)
{
    CORE_ASSERT(noise.getCount() == 0);
    for (const engine::WindThing& thing : mThings)
    {
        (void)noise.add(thing); // In the same order, so their numbers match
    }
    CORE_ASSERT(noise.getCount() == mThings.size());
}

void Fields::addTo(acoustics::Scene& scene)
{
    CORE_ASSERT(!mBoxes.empty());
    acoustics::Solid ground;
    ground.pShape = acoustics::makeBoxShape({ SIZE, 1.0f, SIZE });
    ground.material = acoustics::Material::EARTH;
    ground.place.position = { 0.0f, -0.5f, 0.0f };
    (void)scene.add(ground); // Its number isn't needed
    for (std::size_t i = 0; i < mBoxes.size(); i++)
    {
        const Box& box = mBoxes[i];
        acoustics::Solid solid;
        solid.pShape = acoustics::makeBoxShape(engine::toAi(box.size));
        solid.material = acoustics::Material::WOOD;
        solid.place.position = engine::toAi(box.middle);
        const std::size_t number = scene.add(solid);
        mDoorSolid = i == mDoor ? number : mDoorSolid;
    }
    CORE_ASSERT(scene.getCount() == mBoxes.size() + 1);
}

void Fields::setDoor(bool isOpen, engine::WindNoise& noise, acoustics::Scene& scene)
{
    if (isOpen == mIsOpen)
    {
        return;
    }
    mIsOpen = isOpen;
    CORE_ASSERT(mDoorSolid > 0);
    const float half = SHED_SIZE.z * 0.5f;
    // Open, it stands to one side
    mBoxes[mDoor].middle = SHED + Vector3{ isOpen ? 1.0f : 0.0f, 1.05f, half + (isOpen ? 0.6f : 0.03f) };
    acoustics::Place place;
    place.position = engine::toAi(mBoxes[mDoor].middle);
    scene.move(mDoorSolid, place);
    for (const std::size_t gap : mDoorGaps)
    {
        noise.setOn(gap, !isOpen);
    }
    CORE_ASSERT(mDoor < mBoxes.size());
}

void Fields::drawBoxes(const engine::Lighting& lighting) const
{
    CORE_ASSERT(mBox.isLoaded());
    for (const Box& box : mBoxes)
    {
        const engine::Material material{ &lighting.getShader(), box.color, {}, { .roughness = 0.85f } };
        engine::drawMesh(mBox, engine::makeScale(box.size) * engine::makeTranslation(box.middle), material);
    }
}

void Fields::draw(const engine::Lighting& lighting) const
{
    CORE_ASSERT(mGround.isLoaded());
    engine::drawMesh(mGround, engine::makeIdentity(), { &lighting.getShader(), { 104, 124, 72, 255 }, {}, { .roughness = 0.95f } });
    if (!lighting.isCasting())
    {
        engine::drawMesh(mWater, engine::makeTranslation(POND + UP * 0.02f), { &lighting.getShader(), { 44, 60, 66, 255 }, {}, { .roughness = 0.08f } });
    }
    drawBoxes(lighting);
    CORE_ASSERT(mTrunks.getCount() > 0);
    mTrunks.draw();
    mCrowns.draw();
    mPines.draw();
    mReeds.draw();
}
