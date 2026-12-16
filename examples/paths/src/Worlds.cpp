#include "Worlds.h"

#include <cmath>
#include <numbers>
#include <utility>

#include <ai/AirMap.h>
#include <ai/SurfaceMap.h>
#include <engine/PathGizmos.h>

#include "Shape.h"
#include "core/Assert.h"

using engine::Color;
using engine::Vector3;

namespace
{
    constexpr float PI = std::numbers::pi_v<float>;
    constexpr Color STONE = { 176, 172, 164, 255 };
    constexpr Color DARK_STONE = { 140, 138, 136, 255 };
    constexpr Color GRASS = { 122, 160, 96, 255 };
    constexpr Color BRICK = { 190, 118, 92, 255 };
    constexpr Color TEAL = { 92, 150, 156, 255 };
    constexpr Color SAND = { 214, 188, 142, 255 };
    constexpr Color HULL = { 104, 112, 134, 255 };

    const ai::Walker PERSON = { .radius = 0.28f, .height = 1.6f, .step = 0.35f, .steepest = 46.0f, .ledgeRoom = 0.1f };

    void finish(World& world, const Shape& shape)
    {
        world.shape = shape.getMesh();
        world.tree = ai::TriangleTree(shape.getTriangles());
        CORE_ASSERT(world.pMap != nullptr);
        CORE_ASSERT(world.pMap->getPlaceCount() > 0);
    }

    // Two floors up by stairs and a ramp, a bridge, and two roofs near enough to leap between
    World makeTown()
    {
        World world;
        world.pName = "Town";
        world.pAbout = "Stairs, a ramp, a bridge and a leap between two roofs";
        world.focus = { 0.0f, 1.2f, 0.0f };
        world.distance = 24.0f;
        world.start = { -10.0f, 0.0f, 8.0f };
        Shape shape;
        shape.addBox({ 0.0f, -0.25f, 0.0f }, { 24.0f, 0.5f, 20.0f }, GRASS);
        shape.addBox({ -7.0f, 1.5f, -4.0f }, { 6.0f, 3.0f, 7.0f }, BRICK);
        shape.addStairs({ -7.0f, 0.0f, 5.0f }, 2.2f, 3.0f, 14, 0.4f, STONE, PI);
        shape.addBox({ 7.0f, 1.5f, -4.0f }, { 5.0f, 3.0f, 7.0f }, TEAL);
        shape.addBox({ 0.25f, 2.85f, -2.2f }, { 8.5f, 0.3f, 1.6f }, STONE);
        // Up to the second floor, which is only reached from the first
        shape.addStairs({ -9.2f, 3.0f, -1.2f }, 1.2f, 2.0f, 9, 0.37f, DARK_STONE, PI);
        shape.addBox({ -7.0f, 4.0f, -6.0f }, { 5.8f, 2.0f, 3.0f }, BRICK);
        shape.addBox({ -1.6f, 2.5f, -8.5f }, { 2.6f, 5.0f, 2.0f }, SAND);
        const float length = std::sqrt(8.0f * 8.0f + 3.0f * 3.0f);
        shape.addBox({ 7.0f, 1.41f, 3.5f }, { 2.0f, 0.2f, length }, STONE, engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, std::atan2(3.0f, 8.0f)));
        // Walls and pillars to go round
        shape.addBox({ 0.0f, 0.9f, 1.0f }, { 7.0f, 1.8f, 0.4f }, SAND);
        shape.addBox({ 3.3f, 0.9f, 3.6f }, { 0.4f, 1.8f, 5.6f }, SAND);
        for (int i = 0; i < 4; i++)
        {
            shape.addBox({ -3.0f + (float)i * 1.9f, 1.3f, 7.6f }, { 0.6f, 2.6f, 0.6f }, STONE);
        }
        std::unique_ptr<ai::SurfaceMap> pMap = std::make_unique<ai::SurfaceMap>(shape.getTriangles(), PERSON);
        const bool canLeap = pMap->addJump({ -4.5f, 5.0f, -6.6f }, { -2.6f, 5.0f, -8.0f }, 1, 1.0f) && pMap->addJump({ -2.6f, 5.0f, -8.0f }, { -4.5f, 5.0f, -6.6f }, 1, 1.0f);
        CORE_ASSERT(canLeap);
        world.pMap = std::move(pMap);
        CORE_ASSERT(!shape.getTriangles().empty());
        CORE_ASSERT(world.pMap->findPlace(engine::toAi(world.start), 1.0f) >= 0);
        finish(world, shape);
        return world;
    }

    World makePlanet()
    {
        constexpr float RADIUS = 7.0f;
        constexpr float HILLS = 0.55f;
        World world;
        world.pName = "Planet";
        world.pAbout = "Up is away from its middle, so there's no edge to fall off";
        world.isInSpace = true;
        world.distance = 22.0f;
        world.start = { 0.0f, RADIUS, 0.0f };
        Shape shape;
        shape.addPlanet(RADIUS, HILLS, 40, { 96, 142, 92, 255 }, { 206, 190, 146, 255 });
        constexpr int ROCKS = 46;
        for (int i = 0; i < ROCKS; i++)
        {
            // Spread evenly, each one turned from the last by the same odd angle
            const float y = 1.0f - 2.0f * ((float)i + 0.5f) / (float)ROCKS;
            const float round = (float)i * 2.399963f;
            const float out = std::sqrt(1.0f - y * y);
            const Vector3 way = { out * std::cos(round), y, out * std::sin(round) };
            const engine::Quaternion turn = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, (float)i) * engine::fromTo({ 0.0f, 1.0f, 0.0f }, way);
            const float size = 0.7f + 0.5f * std::sin((float)i * 1.7f);
            const Vector3 rock = i % 5 == 0 ? Vector3{ 3.6f, 1.6f, 0.4f } : Vector3{ 0.6f + size, 0.9f + size, 0.7f + size * 0.5f };
            shape.addBox(way * (getPlanetHeight(way, RADIUS, HILLS) + rock.y * 0.25f), rock, i % 3 == 0 ? DARK_STONE : BRICK, turn);
        }
        world.pMap = std::make_unique<ai::SurfaceMap>(shape.getTriangles(), PERSON, ai::UpRule::awayFrom({}));
        CORE_ASSERT(!shape.getTriangles().empty());
        CORE_ASSERT(world.pMap->findPlace(engine::toAi(world.start), 1.0f) >= 0);
        finish(world, shape);
        return world;
    }

    World makeStation()
    {
        constexpr float INSIDE = 8.0f;
        constexpr float WIDTH = 6.0f;
        World world;
        world.pName = "Space station";
        world.pAbout = "It spins, so up is towards the line through its middle";
        world.isInSpace = true;
        world.distance = 25.0f;
        world.start = { 0.0f, -INSIDE, 1.0f };
        Shape shape;
        shape.addRing(INSIDE, INSIDE + 0.5f, WIDTH, 48, { 196, 200, 208, 255 }, HULL);
        constexpr int ROOMS = 10;
        for (int i = 0; i < ROOMS; i++)
        {
            const float angle = 2.0f * PI * (float)i / (float)ROOMS;
            const engine::Quaternion turn = engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, angle);
            // Each is a wall across with a doorway at one side, then at the other, and a step up
            const float side = i % 2 == 0 ? 1.0f : -1.0f;
            shape.addBox(rotate({ side * 1.0f, -INSIDE + 0.9f, 0.0f }, turn), { 4.0f, 2.2f, 0.3f }, i % 2 == 0 ? TEAL : BRICK, turn);
            const engine::Quaternion further = engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, angle - 0.27f);
            const engine::Quaternion furthest = engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, angle - 0.42f);
            shape.addBox(rotate({ side * -1.8f, -INSIDE + 0.2f, 0.0f }, further), { 1.8f, 0.7f, 1.6f }, SAND, further);
            shape.addBox(rotate({ side * -1.8f, -INSIDE + 0.05f, 0.0f }, furthest), { 1.8f, 0.5f, 0.8f }, SAND, furthest);
        }
        world.pMap = std::make_unique<ai::SurfaceMap>(shape.getTriangles(), PERSON, ai::UpRule::towardsLine({}, { 1.0f, 0.0f, 0.0f }));
        CORE_ASSERT(!shape.getTriangles().empty());
        CORE_ASSERT(world.pMap->findPlace(engine::toAi(world.start), 1.0f) >= 0);
        finish(world, shape);
        return world;
    }

    // Every side of it is ground to something that climbs
    World makeWalls()
    {
        World world;
        world.pName = "Walls and ceilings";
        world.pAbout = "Beetles go up walls, along ceilings and round corners";
        world.body = Body::BEETLE;
        world.speed = 1.5f;
        world.focus = { 0.0f, 2.6f, 0.0f };
        world.distance = 14.0f;
        world.mapReach = 2.5f;
        world.start = { 0.0f, 0.0f, 3.0f };
        Shape shape;
        shape.addBox({ 0.0f, -0.2f, 0.0f }, { 10.0f, 0.4f, 8.0f }, SAND);
        shape.addBox({ -3.5f, 2.2f, 0.0f }, { 0.8f, 4.8f, 5.0f }, BRICK);
        shape.addBox({ 3.5f, 2.2f, 0.0f }, { 0.8f, 4.8f, 5.0f }, BRICK);
        shape.addBox({ 0.0f, 5.0f, 0.0f }, { 9.0f, 0.8f, 6.0f }, TEAL);
        shape.addBox({ 0.0f, 3.9f, 1.2f }, { 1.4f, 1.6f, 1.4f }, STONE);
        shape.addBox({ 0.6f, 0.7f, -1.4f }, { 1.8f, 1.6f, 1.8f }, STONE, engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, 0.5f));
        const ai::Walker beetle = { .radius = 0.16f, .height = 0.3f, .step = 0.06f, .steepest = 60.0f, .ledgeRoom = 0.0f };
        world.pMap = std::make_unique<ai::SurfaceMap>(shape.getTriangles(), beetle, ai::UpRule::anySurface(), 0.2f);
        CORE_ASSERT(!shape.getTriangles().empty());
        CORE_ASSERT(world.pMap->findPlace(engine::toAi(world.start), 1.0f) >= 0);
        finish(world, shape);
        return world;
    }

    World makeSky()
    {
        World world;
        world.pName = "Air";
        world.pAbout = "Birds find their way through windows and between pillars";
        world.body = Body::BIRD;
        world.speed = 3.2f;
        world.focus = { 0.0f, 3.0f, 0.0f };
        world.distance = 21.0f;
        world.mapReach = 1.3f;
        world.start = { -7.0f, 3.0f, 0.0f };
        Shape shape;
        shape.addBox({ 0.0f, -0.25f, 0.0f }, { 18.0f, 0.5f, 14.0f }, GRASS);
        // Walls right across, each with a window somewhere else
        const auto addWall = [&shape](float x, float windowY, float windowZ, Color color)
        {
            constexpr float HIGH = 7.0f;
            constexpr float HALF = 7.0f;
            constexpr float WINDOW = 0.9f;
            const float below = windowY - WINDOW;
            const float above = HIGH - windowY - WINDOW;
            const float before = windowZ - WINDOW + HALF;
            const float after = HALF - windowZ - WINDOW;
            shape.addBox({ x, below / 2.0f, 0.0f }, { 0.4f, below, HALF * 2.0f }, color);
            shape.addBox({ x, HIGH - above / 2.0f, 0.0f }, { 0.4f, above, HALF * 2.0f }, color);
            shape.addBox({ x, windowY, -HALF + before / 2.0f }, { 0.4f, WINDOW * 2.0f, before }, color);
            shape.addBox({ x, windowY, HALF - after / 2.0f }, { 0.4f, WINDOW * 2.0f, after }, color);
        };
        addWall(-4.5f, 1.8f, -4.0f, BRICK);
        addWall(0.0f, 5.0f, 3.0f, SAND);
        addWall(4.5f, 2.2f, 0.0f, TEAL);
        for (int i = 0; i < 6; i++)
        {
            const int row = i / 2;
            shape.addBox({ i % 2 == 0 ? -2.2f : 2.2f, 3.0f, -5.0f + (float)row * 4.5f }, { 0.7f, 6.0f, 0.7f }, STONE);
        }
        // It can't go over the walls, as the map ends at their tops
        world.pMap = std::make_unique<ai::AirMap>(shape.getTriangles(), ai::Vec3{ -9.0f, 0.0f, -7.0f }, ai::Vec3{ 9.0f, 7.0f, 7.0f }, 0.3f, 0.45f);
        CORE_ASSERT(!shape.getTriangles().empty());
        CORE_ASSERT(world.pMap->findPlace(engine::toAi(world.start), 1.0f) >= 0);
        finish(world, shape);
        return world;
    }
}

World makeWorld(int number)
{
    CORE_ASSERT(number >= 0 && number < WORLDS);
    switch (number)
    {
    case 0:
        return makeTown();
    case 1:
        return makePlanet();
    case 2:
        return makeStation();
    case 3:
        return makeWalls();
    default:
        return makeSky();
    }
}
