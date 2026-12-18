#include "Place.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <engine/Conversions.h>
#include <engine/PathGizmos.h>
#include <engine/SoundField.h>

#include "core/Assert.h"

using acoustics::Material;
using engine::Vector3;

namespace
{
    constexpr engine::Color GRASS = { 96, 132, 72, 255 };
    constexpr engine::Color CLIFF = { 140, 132, 122, 255 };
    constexpr engine::Color HALL = { 186, 180, 170, 255 };
    constexpr engine::Color PILLAR = { 160, 152, 142, 255 };
    constexpr engine::Color CARPET = { 140, 60, 62, 255 };
    constexpr engine::Color CURTAIN = { 88, 70, 120, 255 };
    constexpr engine::Color CEILING = { 226, 220, 208, 255 };
    constexpr engine::Color DOOR = { 150, 104, 62, 255 };
    constexpr engine::Color ROCK = { 112, 100, 90, 255 };
    constexpr engine::Color SILT = { 126, 106, 82, 255 };
    constexpr engine::Color POOL = { 50, 92, 120, 255 };

    constexpr Vector3 CLOSED = { 8.3f, 1.1f, -20.0f };
    constexpr float SLIDE = 1.45f;
    constexpr float DOOR_SECONDS = 0.8f;
    constexpr Vector3 CHAMBER = { 1.5f, 0.0f, -70.0f };
    constexpr int SEGMENTS = 11;

    // Where the cave's middle is, this many steps in
    Vector3 findCave(int step)
    {
        const float way = (float)step / (float)(SEGMENTS - 1);
        const float bend = std::sin(way * 2.6f) * 4.0f * (1.0f - way);
        return { CHAMBER.x * way + bend, 0.0f, -40.6f - way * 21.0f };
    }
}

engine::Matrix Place::Block::getPlace() const
{
    return engine::makeRotation(engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, turn)) * engine::makeTranslation(middle);
}

Place::Block& Place::add(Vector3 middle, Vector3 size, Material material, engine::Color color, float turn)
{
    CORE_ASSERT(size.x > 0.0f && size.y > 0.0f && size.z > 0.0f);
    Block block;
    block.middle = middle;
    block.size = size;
    block.material = material;
    block.color = color;
    block.turn = turn;
    block.mesh = engine::Mesh::makeCube(size);
    block.pCollider = std::make_unique<cyclone::BoxCollider>(engine::toCyclone(size * 0.5f));
    block.pCollider->offset = engine::toCyclone(block.getPlace());
    mBlocks.push_back(std::move(block));
    CORE_ASSERT(!mBlocks.empty());
    return mBlocks.back();
}

void Place::buildField()
{
    add({ 0.0f, -0.5f, 0.0f }, { 240.0f, 1.0f, 240.0f }, Material::EARTH, GRASS);
    add({ 0.0f, 14.0f, 57.0f }, { 90.0f, 30.0f, 6.0f }, Material::STONE, CLIFF);
    add({ -46.0f, 9.0f, 50.0f }, { 24.0f, 20.0f, 10.0f }, Material::STONE, CLIFF, 0.5f);
    CORE_ASSERT(mBlocks.size() == 3);
}

// Two cliffs facing each other, so an echo goes back and forth
void Place::buildGorge()
{
    const std::size_t before = mBlocks.size();
    add({ 52.0f, 14.0f, 0.0f }, { 6.0f, 30.0f, 80.0f }, Material::STONE, CLIFF);
    add({ 101.0f, 14.0f, 0.0f }, { 6.0f, 30.0f, 80.0f }, Material::STONE, CLIFF);
    CORE_ASSERT(mBlocks.size() == before + 2);
}

void Place::buildHall()
{
    const std::size_t before = mBlocks.size();
    add({ 0.0f, 0.0f, -24.0f }, { 17.2f, 0.04f, 29.2f }, Material::STONE, PILLAR);
    add({ 0.0f, 10.3f, -24.0f }, { 17.2f, 0.6f, 29.2f }, Material::WOOD, DOOR);
    add({ -8.3f, 5.0f, -24.0f }, { 0.6f, 10.0f, 29.2f }, Material::STONE, HALL);
    // Two sides and a top round each way in
    for (const float z : { -9.7f, -38.3f })
    {
        add({ -4.8f, 5.0f, z }, { 6.6f, 10.0f, 0.6f }, Material::STONE, HALL);
        add({ 4.8f, 5.0f, z }, { 6.6f, 10.0f, 0.6f }, Material::STONE, HALL);
        add({ 0.0f, 6.5f, z }, { 3.0f, 7.0f, 0.6f }, Material::STONE, HALL);
    }
    add({ 8.3f, 5.0f, -14.35f }, { 0.6f, 10.0f, 9.9f }, Material::STONE, HALL);
    add({ 8.3f, 5.0f, -29.65f }, { 0.6f, 10.0f, 17.9f }, Material::STONE, HALL);
    add({ 8.3f, 6.1f, -20.0f }, { 0.6f, 7.8f, 1.4f }, Material::STONE, HALL);
    for (const float z : { -16.0f, -24.0f, -32.0f })
    {
        add({ -5.0f, 5.0f, z }, { 0.9f, 10.0f, 0.9f }, Material::STONE, PILLAR);
        add({ 5.0f, 5.0f, z }, { 0.9f, 10.0f, 0.9f }, Material::STONE, PILLAR);
    }
    CORE_ASSERT(mBlocks.size() == before + 18);
}

void Place::buildRoom()
{
    add({ 11.1f, 0.0f, -20.0f }, { 5.0f, 0.06f, 6.0f }, Material::CLOTH, CARPET);
    add({ 11.1f, 3.15f, -20.0f }, { 5.4f, 0.3f, 6.6f }, Material::PLASTER, CEILING);
    add({ 13.75f, 1.5f, -20.0f }, { 0.3f, 3.0f, 6.6f }, Material::CLOTH, CURTAIN);
    add({ 11.1f, 1.5f, -23.15f }, { 5.0f, 3.0f, 0.3f }, Material::CLOTH, CURTAIN);
    add({ 11.1f, 1.5f, -16.85f }, { 5.0f, 3.0f, 0.3f }, Material::CLOTH, CURTAIN);
    add({ 11.6f, 0.4f, -22.3f }, { 2.6f, 0.8f, 1.1f }, Material::CLOTH, CARPET);
    mDoor = mBlocks.size();
    add(CLOSED, { 0.12f, 2.2f, 1.42f }, Material::WOOD, DOOR);
    CORE_ASSERT(mBlocks[mDoor].material == Material::WOOD);
}

void Place::buildCave()
{
    for (int i = 0; i < SEGMENTS; i++)
    {
        const Vector3 middle = findCave(i);
        // Uneven, but the same every time
        const float a = std::sin((float)i * 2.4f);
        const float b = std::sin((float)i * 1.7f + 1.0f);
        const float height = 3.2f + a * 0.6f;
        add(middle + Vector3{ -2.9f + b * 0.3f, 2.5f, 0.0f }, { 2.6f, 5.0f, 3.6f }, Material::STONE, ROCK, a * 0.25f);
        add(middle + Vector3{ 2.9f + a * 0.3f, 2.5f, 0.0f }, { 2.6f, 5.0f, 3.6f }, Material::STONE, ROCK, b * 0.25f);
        add(middle + Vector3{ 0.0f, height + 1.0f, 0.0f }, { 7.0f, 2.0f, 3.2f }, Material::STONE, ROCK, b * 0.15f);
        add(middle, { 5.0f, 0.05f + a * 0.01f, 3.2f }, Material::EARTH, SILT);
    }
    buildChamber(CHAMBER);
    CORE_ASSERT(mBlocks.size() > (std::size_t)SEGMENTS * 4);
}

void Place::buildChamber(Vector3 middle)
{
    constexpr int SIDES = 12;
    constexpr float RADIUS = 8.2f;
    for (int i = 1; i < SIDES; i++) // The first is where the cave comes in
    {
        const float angle = (float)i / (float)SIDES * 2.0f * std::numbers::pi_v<float>;
        const float off = RADIUS + std::sin((float)i * 3.1f) * 0.5f;
        add(middle + Vector3{ std::sin(angle) * off, 4.5f, std::cos(angle) * off }, { 5.4f, 9.0f, 2.2f }, Material::STONE, ROCK, angle);
    }
    add(middle + Vector3{ 0.0f, 6.6f, RADIUS }, { 6.0f, 5.6f, 2.2f }, Material::STONE, ROCK);
    add(middle + Vector3{ 0.0f, 9.6f, 0.0f }, { 20.0f, 1.8f, 20.0f }, Material::STONE, ROCK);
    add(middle, { 17.0f, 0.04f, 17.0f }, Material::EARTH, SILT);
    add(middle + Vector3{ -1.5f, 0.0f, -1.5f }, { 6.0f, 0.1f, 6.0f }, Material::WATER, POOL, 0.4f);
    CORE_ASSERT(middle.z < -60.0f);
}

void Place::build()
{
    CORE_ASSERT(mBlocks.empty());
    buildField();
    buildGorge();
    buildHall();
    buildRoom();
    buildCave();
    CORE_ASSERT(mDoor < mBlocks.size());
}

void Place::addTo(cyclone::World& world)
{
    for (Block& block : mBlocks)
    {
        world.colliders.push_back(block.pCollider.get());
    }
    world.updateColliders();
    CORE_ASSERT(world.colliders.size() >= mBlocks.size());
}

void Place::addTo(acoustics::Scene& scene)
{
    for (Block& block : mBlocks)
    {
        acoustics::Solid solid;
        solid.pShape = acoustics::makeBoxShape(engine::toAi(block.size));
        solid.material = block.material;
        solid.place = engine::toSoundPlace(block.getPlace());
        block.solid = scene.add(solid);
    }
    CORE_ASSERT(scene.getCount() >= mBlocks.size());
}

void Place::addLamps(engine::Lighting& lighting) const
{
    CORE_ASSERT(!mBlocks.empty());
    const engine::Color warm = { 255, 214, 160, 255 };
    const engine::Color cold = { 170, 205, 255, 255 };
    lighting.lights.clear();
    lighting.lights.push_back({ .position = { 0.0f, 7.0f, -17.0f }, .color = warm, .intensity = 14.0f, .range = 24.0f });
    lighting.lights.push_back({ .position = { 0.0f, 7.0f, -31.0f }, .color = warm, .intensity = 14.0f, .range = 24.0f });
    lighting.lights.push_back({ .position = { 11.1f, 2.6f, -20.0f }, .color = warm, .intensity = 2.5f, .range = 8.0f });
    lighting.lights.push_back({ .position = findCave(3) + Vector3{ 0.0f, 2.2f, 0.0f }, .color = warm, .intensity = 2.0f, .range = 10.0f });
    lighting.lights.push_back({ .position = findCave(8) + Vector3{ 0.0f, 2.2f, 0.0f }, .color = warm, .intensity = 2.0f, .range = 10.0f });
    lighting.lights.push_back({ .position = CHAMBER + Vector3{ 0.0f, 6.5f, 0.0f }, .color = cold, .intensity = 12.0f, .range = 18.0f });
    CORE_ASSERT(lighting.lights.size() == 6);
}

void Place::moveDoor(bool isOpen, float dt, cyclone::World& world, acoustics::Scene& scene)
{
    CORE_ASSERT(dt >= 0.0f);
    const float wanted = isOpen ? 1.0f : 0.0f;
    const float before = mOpen;
    mOpen += std::clamp(wanted - mOpen, -dt / DOOR_SECONDS, dt / DOOR_SECONDS);
    if (mOpen == before)
    {
        return;
    }
    Block& door = mBlocks[mDoor];
    door.middle = CLOSED + Vector3{ 0.0f, 0.0f, mOpen * SLIDE };
    door.pCollider->offset = engine::toCyclone(door.getPlace());
    world.updateColliders();
    scene.move(door.solid, engine::toSoundPlace(door.getPlace()));
    CORE_ASSERT(mOpen >= 0.0f && mOpen <= 1.0f);
}

void Place::draw(const engine::Lighting& lighting) const
{
    CORE_ASSERT(!mBlocks.empty());
    for (const Block& block : mBlocks)
    {
        engine::Material material{ &lighting.getShader(), block.color };
        material.surface.roughness = block.material == Material::WATER ? 0.1f : 0.8f;
        engine::drawMesh(block.mesh, block.getPlace(), material);
    }
}

Vector3 Place::getFeet(Spot spot)
{
    constexpr std::array<Vector3, (std::size_t)Spot::COUNT> FEET = { { { 0.0f, 0.1f, 4.0f }, { 0.0f, 0.1f, -14.0f }, { 10.2f, 0.1f, -19.0f }, { 1.5f, 0.1f, -65.0f }, { 72.0f, 0.1f, 3.0f } } };
    CORE_ASSERT(spot < Spot::COUNT);
    return FEET[(std::size_t)spot];
}

Vector3 Place::getSpeaker(Spot spot)
{
    constexpr std::array<Vector3, (std::size_t)Spot::COUNT> SPEAKERS = { { { 3.0f, 1.2f, -2.0f }, { 1.0f, 1.2f, -27.0f }, { 12.4f, 1.2f, -20.5f }, { 3.5f, 1.2f, -73.0f }, { 74.0f, 1.2f, -3.0f } } };
    CORE_ASSERT(spot < Spot::COUNT);
    return SPEAKERS[(std::size_t)spot];
}
