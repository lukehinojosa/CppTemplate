#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include <cyclone/cyclone.h>

#include <engine/Conversions.h>
#include <engine/Level.h>

using namespace engine;

namespace
{
    constexpr cyclone::real STEP = (cyclone::real)0.02;

    void run(cyclone::World& world, Level& level, int steps)
    {
        for (int i = 0; i < steps; i++)
        {
            world.runPhysics(STEP);
            level.afterStep();
        }
        level.update(1.0f);
    }
}

// PLAYGROUND_LEVEL is the level of the playground example, so this checks that too
TEST_CASE("A level from Blender has its objects, their properties and its lights")
{
    Level level;
    REQUIRE(level.load(PLAYGROUND_LEVEL));
    const LevelObject* pFerry = level.find("ferry");
    REQUIRE(pFerry != nullptr);
    CHECK(pFerry->kind == "platform");
    CHECK(pFerry->getNumber("seconds", 0.0f) == 3.0f);
    CHECK(pFerry->getFlag("moves", false));
    CHECK(pFerry->getText("sound", "none") == "none");
    // Upwards is z in Blender and y here
    CHECK(level.find("lift")->getVector("to", {}).y == 6.0f);
    REQUIRE(pFerry->pBody != nullptr);
    CHECK_FALSE(pFerry->pBody->hasFiniteMass());
    CHECK(level.find("crate_0_0")->pBody->getMass() == doctest::Approx(12.0f));
    CHECK(level.find("terrace")->pCollider == nullptr);
    CHECK(level.findKind("coin").size() == 10u);
    CHECK(level.getLights().size() == 4u);
    CHECK(level.getScenery().getTriangles().size() > 1000u);
    CHECK(level.find("door_area")->box.highest.x == doctest::Approx(2.4f));
    CHECK(level.find("bomb_0")->pCollider->type == cyclone::ColliderType::Convex);
    CHECK(level.find("ball_0")->pCollider->type == cyclone::ColliderType::Sphere);
    CHECK_FALSE(level.load("no such level.glb"));
}

TEST_CASE("Loose things in a level stay where they were put")
{
    Level level;
    REQUIRE(level.load(PLAYGROUND_LEVEL));
    cyclone::World world;
    level.addTo(world);
    run(world, level, 250);
    for (const LevelObject& object : level.getObjects())
    {
        if (object.pBody != nullptr && object.pBody->hasFiniteMass())
        {
            CAPTURE(object.name);
            CHECK(distance(object.getPosition(), object.getStart()) < 0.1f);
        }
    }
    level.removeFrom(world);
    CHECK(world.colliders.empty());
    CHECK(world.bodies.empty());
}

TEST_CASE("A lift takes what's fixed to it and whoever stands on it along")
{
    Level level;
    REQUIRE(level.load(PLAYGROUND_LEVEL));
    cyclone::World world;
    level.addTo(world);
    cyclone::Character character;
    character.addTo(world);
    LevelObject* pLift = level.find("lift");
    REQUIRE(pLift != nullptr);
    character.setFeet(toCyclone(pLift->getStart() + Vector3{ 0.0f, 0.25f, 0.0f }));
    for (int i = 1; i <= 200; i++)
    {
        level.carry(*pLift, pLift->getStart() + Vector3{ 0.0f, 0.02f * (float)i, 0.0f }, Level::getStartTurn(*pLift), (float)STEP);
        character.move(world, cyclone::Vector3(), STEP);
        world.runPhysics(STEP);
        level.afterStep();
    }
    level.update(1.0f);
    CHECK(pLift->getPosition().y == doctest::Approx(pLift->getStart().y + 4.0f).epsilon(0.001));
    const LevelObject* pRail = level.find("lift_rail_0");
    CHECK(pRail->owner >= 0);
    CHECK(pRail->getPosition().y == doctest::Approx(pRail->getStart().y + 4.0f).epsilon(0.001));
    CHECK(pRail->pCollider->getAxis(3).y > 4.0f);
    CHECK(character.isOnGround());
    CHECK((float)character.getFeet().y == doctest::Approx(4.2f).epsilon(0.02));
    // It stops when it's no longer carried
    run(world, level, 50);
    CHECK(pLift->getPosition().y == doctest::Approx(pLift->getStart().y + 4.0f).epsilon(0.02));
}

TEST_CASE("A lift coming down on someone leaves them standing on something")
{
    Level level;
    REQUIRE(level.load(PLAYGROUND_LEVEL));
    cyclone::World world;
    level.addTo(world);
    cyclone::Character character;
    character.addTo(world);
    LevelObject* pLift = level.find("lift");
    REQUIRE(pLift != nullptr);
    character.setFeet(toCyclone(pLift->getStart()));
    for (int i = 300; i >= -300; i--)
    {
        const float height = std::max((float)std::abs(i) - 100.0f, 0.0f) * 0.02f;
        level.carry(*pLift, pLift->getStart() + Vector3{ 0.0f, height, 0.0f }, Level::getStartTurn(*pLift), (float)STEP);
        character.move(world, cyclone::Vector3(), STEP);
        world.runPhysics(STEP);
        level.afterStep();
        CHECK((float)character.getFeet().y > -0.5f);
    }
    CHECK(character.isOnGround());
    CHECK((float)character.getFeet().y == doctest::Approx(4.2f).epsilon(0.02));
}

TEST_CASE("The stairs can be climbed anywhere along them, and the steep slope can't")
{
    Level level;
    REQUIRE(level.load(PLAYGROUND_LEVEL));
    cyclone::World world;
    level.addTo(world);
    cyclone::Character character;
    character.addTo(world);
    const auto walk = [&](const Vector3& from, const cyclone::Vector3& way, int steps)
    {
        character.setFeet(toCyclone(from));
        for (int i = 0; i < steps; i++)
        {
            character.move(world, way, STEP);
            world.runPhysics(STEP);
        }
        return (float)character.getFeet().y;
    };
    // The first is exactly where they end
    for (const float x : { -3.0f, -3.2f, -4.3f, -5.5f })
    {
        CAPTURE(x);
        CHECK(walk({ x, 0.02f, 0.0f }, cyclone::Vector3(0, 0, -3), 200) == doctest::Approx(3.2f).epsilon(0.01));
    }
    CHECK(walk({ 5.4f, 0.02f, 0.0f }, cyclone::Vector3(0, 0, -3), 200) == doctest::Approx(3.2f).epsilon(0.01));
    CHECK(walk({ -12.0f, 0.02f, -14.0f }, cyclone::Vector3(3, 0, 0), 200) < 0.3f);
}

TEST_CASE("A spinner turns to where it's told without wandering off")
{
    Level level;
    REQUIRE(level.load(PLAYGROUND_LEVEL));
    cyclone::World world;
    level.addTo(world);
    LevelObject* pSpinner = level.find("spinner");
    REQUIRE(pSpinner != nullptr);
    Quaternion turn = identity();
    for (int i = 1; i <= 500; i++)
    {
        turn = fromAxisAngle({ 0.0f, 1.0f, 0.0f }, 0.05f * (float)i);
        level.carry(*pSpinner, pSpinner->getStart(), turn, (float)STEP);
        world.runPhysics(STEP);
        level.afterStep();
    }
    level.update(1.0f);
    CHECK(distance(pSpinner->getPosition(), pSpinner->getStart()) < 0.005f);
    const Vector3 ahead = rotate({ 0.0f, 0.0f, 1.0f }, turn);
    CHECK(dot(pSpinner->getForward(), ahead) > 0.999f);
}

TEST_CASE("Sound meets a level's ground and walls, and follows what moves")
{
    Level level;
    REQUIRE(level.load(PLAYGROUND_LEVEL));
    acoustics::Space space;
    level.addTo(space);
    const acoustics::Scene& scene = space.getScene();
    CHECK(scene.getCount() > 2u);
    const LevelObject* pStart = level.find("start");
    REQUIRE(pStart != nullptr);
    const Vector3 start = pStart->getPosition();
    const acoustics::Hit ground = scene.cast({ start.x, start.y + 1.0f, start.z }, { 0.0f, -1.0f, 0.0f }, 5.0f);
    CHECK(ground.isSolid);

    LevelObject* pFerry = level.find("ferry");
    REQUIRE(pFerry != nullptr);
    const Vector3 away = pFerry->getStart() + Vector3{ 0.0f, 50.0f, 0.0f };
    const acoustics::Vec3 above = { away.x, away.y + 2.0f, away.z };
    CHECK_FALSE(scene.cast(above, { 0.0f, -1.0f, 0.0f }, 4.0f).isSolid);
    for (int i = 0; i < 2; i++)
    {
        level.carry(*pFerry, away, Level::getStartTurn(*pFerry), 1.0f / 60.0f);
        level.afterStep();
        level.update(1.0f);
    }
    CHECK(scene.cast(above, { 0.0f, -1.0f, 0.0f }, 4.0f).isSolid);
    level.leave(space);
    CHECK_FALSE(space.isInUse());
}
