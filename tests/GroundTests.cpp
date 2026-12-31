#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <string>

#include <core/Assert.h>
#include <engine/BlockShapes.h>
#include <engine/Clouds.h>
#include <engine/Grass.h>
#include <engine/GroundMesh.h>
#include <engine/PaintedGround.h>
#include <engine/PaintedSpots.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Clouds.h>
#include <objects/Ground.h>
#include <objects/Plants.h>
#include <objects/Rewinder.h>
#include <objects/Shape.h>
#include <objects/World.h>

#include "PackedText.h"

// Land that's shaped and painted by hand, what's planted on it, painted skies, and blocks
using core::Data;
using engine::GroundArea;
using engine::GroundPoint;
using engine::GroundSurface;
using engine::PaintedGround;
using engine::PaintedSpots;
using engine::Vector2;
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::GameObject;
using objects::Ground;
using objects::Plants;
using objects::World;

namespace
{
    void run(World& world, float seconds)
    {
        constexpr float STEP = 0.02f;
        for (int i = 0; i < (int)std::lround(seconds / STEP); i++)
        {
            world.fixedUpdate(STEP);
        }
        world.update(0.0f, 1.0f);
    }

    // A slope up along x, with a bump in it
    PaintedGround makeSlope(int across)
    {
        PaintedGround ground(across);
        const GroundArea area = ground.getArea();
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                ground.setHeight({ x, z }, (float)x * 0.25f);
            }
        }
        return ground;
    }

    Ground& addGround(World& world, const PaintedGround& painted)
    {
        Ground& ground = world.add("Ground").add<Ground>();
        ground.size = (float)painted.getAcross();
        ground.detail = 1.0f;
        ground.onChanged();
        ground.setPainted(painted);
        return ground;
    }
}

TEST_CASE("whole numbers fit in little text, and come back out")
{
    core::resetFailedAsserts();
    engine::PackedText packed;
    const std::array<std::int32_t, 9> all = { 0, 0, 0, 1, -1, 40, -5000, 1000000, 0 };
    std::for_each(all.begin(), all.end(), [&packed](std::int32_t step) { packed.addStep(step); });
    engine::PackedText taken(packed.write());
    for (const std::int32_t step : all)
    {
        CHECK(taken.takeStep() == step);
    }
    CHECK(taken.isGood());
    CHECK(engine::PackedText().write().empty());
    engine::PackedText wrong("\x01\x02!!");
    (void)wrong.takeStep();
    CHECK_FALSE(wrong.isGood());
    CHECK(engine::SquareName::read("-1,2") == engine::SquareName{ -1, 2 });
    CHECK_FALSE(engine::SquareName::read("1").has_value());
    CHECK_FALSE(engine::SquareName::read("1,2x").has_value());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("ground keeps its shape, paint and grass in a file")
{
    core::resetFailedAsserts();
    PaintedGround ground = makeSlope(40);
    ground.setShares({ 3, 4 }, { 0.5f, 0.5f, 0.0f, 0.0f, 0.0f });
    ground.setShares({ -20, 20 }, { 0.0f, 0.0f, 0.0f, 0.0f, 1.0f });
    ground.setGrass({ 0, 0 }, 25);
    ground.setGrass({ 1, 0 }, 900);
    ground.setHeight({ 400, 0 }, 9.0f); // Past the edge
    CHECK(ground.getGrass({ 1, 0 }) == PaintedGround::MOST_GRASS);
    CHECK(ground.getHeight({ 400, 0 }) == doctest::Approx(5.0f));
    CHECK(ground.getHeightAt(2.5f, 0.0f) == doctest::Approx(0.625f).epsilon(0.01));
    const Data written = ground.write();
    CHECK(PaintedGround::findProblem(written).empty());
    CHECK(PaintedGround::read(written, 40) == ground);
    CHECK(PaintedGround(40).write().getCount() == 0);

    PaintedGround other = ground;
    other.setHeight({ 7, -3 }, 4.0f);
    CHECK(ground.findChanged(other) == GroundArea{ { 7, -3 }, { 7, -3 } });
    CHECK(ground.findChanged(ground).isEmpty());
    other.resize(20);
    CHECK(other.getHeight({ 7, -3 }) == doctest::Approx(4.0f).epsilon(0.001));
    Data broken = Data::makeGroup();
    broken.set("0,0", "?!");
    CHECK_FALSE(PaintedGround::findProblem(broken).empty());
    CHECK(PaintedGround::read(broken, 40) == PaintedGround(40));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("changing one place of the ground only changes that part of the file")
{
    PaintedGround ground = makeSlope(64);
    const Data before = ground.write();
    ground.setHeight({ 20, 20 }, 9.0f);
    const Data after = ground.write();
    int count = 0;
    for (std::size_t i = 0; i < after.getCount(); i++)
    {
        count += after.at(i).write(false) == before.get(after.getName(i)).write(false) ? 0 : 1;
    }
    CHECK(count == 1);
}

TEST_CASE("a line meets the ground just where it's drawn")
{
    core::resetFailedAsserts();
    const PaintedGround ground = makeSlope(32);
    for (const Vector2 at : { Vector2{ 0.3f, 0.8f }, Vector2{ -7.6f, 3.1f }, Vector2{ 12.0f, -12.0f } })
    {
        const engine::RayHit down = engine::castGround(ground, { { at.x * 2.0f, 50.0f, at.y * 2.0f }, { 0.0f, -1.0f, 0.0f } }, 2.0f);
        REQUIRE(down.isHit);
        CHECK(down.point.y == doctest::Approx(ground.getHeightAt(at.x, at.y)).epsilon(0.01));
    }
    const Vector3 way = normalize(Vector3{ 1.0f, -0.05f, 0.1f });
    const engine::RayHit along = engine::castGround(ground, { { -10.0f, 0.5f, 0.0f }, way }, 1.0f);
    REQUIRE(along.isHit);
    CHECK(along.point.y == doctest::Approx(ground.getHeightAt(along.point.x, along.point.z)).epsilon(0.02));
    CHECK_FALSE(engine::castGround(ground, { { 100.0f, 50.0f, 0.0f }, { 0.0f, -1.0f, 0.0f } }, 1.0f).isHit);
    const std::vector<GroundArea> parts = engine::splitGround(PaintedGround(100));
    CHECK(parts.size() == 16);
    const engine::MeshData mesh = engine::makeGroundMesh(ground, ground.getArea(), { .apart = 1.0f });
    CHECK(mesh.positions.size() == 33u * 33u);
    CHECK(mesh.indices.size() == 32u * 32u * 6u);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("spots keep their distance and come back from a file")
{
    core::resetFailedAsserts();
    PaintedSpots spots;
    CHECK(spots.add({ { 10.0f, -400.5f }, 1.2f, 0.25f }));
    CHECK(spots.add({ { 11.0f, -400.5f }, 0.8f, 0.75f }));
    CHECK_FALSE(spots.add({ { 9000.0f, 0.0f } }));
    CHECK(spots.hasNear({ 10.4f, -400.5f }, 0.5f));
    CHECK_FALSE(spots.hasNear({ 13.0f, -400.5f }, 1.0f));
    const Data written = spots.write();
    CHECK(PaintedSpots::findProblem(written).empty());
    CHECK(PaintedSpots::read(written) == spots);
    CHECK(spots.remove({ 11.0f, -400.0f }, 0.8f) == 1);
    CHECK(spots.getCount() == 1);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("someone walks up the ground, and stays on it when it's raised")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeSlope(32));
    GameObject& person = world.add("Person");
    person.setPosition({ -8.0f, 0.0f, 0.3f });
    Character& character = person.add<Character>();
    world.start();
    run(world, 1.0f);
    CHECK(character.isOnGround());
    CHECK(person.getPosition().y == doctest::Approx(-2.0f).epsilon(0.05));
    character.walk({ 2.0f, 0.0f, 0.0f });
    run(world, 2.0f);
    CHECK(person.getPosition().x > -5.0f);
    CHECK(person.getPosition().y == doctest::Approx(ground.getHeight(person.getPosition())).epsilon(0.08));
    character.walk({});
    PaintedGround& painted = ground.edit({ { -16, -16 }, { 16, 16 } });
    for (int i = 0; i < 33 * 33; i++)
    {
        const GroundPoint point = { i % 33 - 16, i / 33 - 16 };
        painted.setHeight(point, painted.getHeight(point) - 3.0f);
    }
    run(world, 2.0f);
    CHECK(character.isOnGround());
    CHECK(person.getPosition().y == doctest::Approx(ground.getHeight(person.getPosition())).epsilon(0.08));
    CHECK(person.getPosition().y < -3.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("ground comes back from a scene, wherever its object is")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeSlope(32));
    ground.getObject().setPosition({ 10.0f, 2.0f, 0.0f });
    CHECK(ground.getHeight({ 14.0f, 0.0f, 0.0f }) == doctest::Approx(3.0f));
    CHECK(ground.isBeneath({ 25.0f, 90.0f, 0.0f }));
    CHECK_FALSE(ground.isBeneath({ 27.0f, 0.0f, 0.0f }));
    World other;
    REQUIRE(other.load(world.save()).isOk());
    const Ground* pRead = other.findComponent<Ground>();
    REQUIRE(pRead != nullptr);
    CHECK(pRead->getPainted() == ground.getPainted());
    const std::vector<World::Met> met = other.castRay({ { 14.0f, 50.0f, 0.2f }, { 0.0f, -1.0f, 0.0f } });
    REQUIRE(met.size() == 1);
    CHECK(met.front().hit.point.y == doctest::Approx(3.0f).epsilon(0.01));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("plants stand on the ground, follow it, and are in the way")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeSlope(32));
    Plants& plants = world.add("Trees", &ground.getObject()).add<Plants>();
    plants.kind = engine::PlantKind::BROADLEAF;
    PaintedSpots spots;
    CHECK(spots.add({ { 4.0f, 0.0f }, 1.0f, 0.0f }));
    plants.setSpots(spots);
    const std::vector<const Ground*> grounds = Ground::listAll(world);
    const auto findFoot = [&plants, &grounds]() { return engine::transform({}, plants.findPlace(plants.getSpots().getAll().front(), grounds)).y; };
    CHECK(std::abs(findFoot() - 1.0f) < 0.2f);
    ground.edit({ { 3, -1 }, { 5, 1 } }).setHeight({ 4, 0 }, 3.0f);
    CHECK(std::abs(findFoot() - 3.0f) < 0.3f);
    ground.setPainted(PaintedGround(32));
    GameObject& person = world.add("Person");
    person.setPosition({ 1.0f, 0.0f, 0.0f });
    Character& character = person.add<Character>();
    world.start();
    character.walk({ 3.0f, 0.0f, 0.0f });
    run(world, 2.0f);
    CHECK(person.getPosition().x < 4.0f); // Its trunk is there
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("ground, plants and clouds that change in play go back when it's rewound")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, PaintedGround(32));
    Plants& plants = world.add("Stones").add<Plants>();
    objects::Clouds& clouds = world.add("Clouds").add<objects::Clouds>();
    world.start();
    objects::Rewinder rewinder;
    for (int i = 0; i < 60; i++)
    {
        PaintedSpots spots = plants.getSpots();
        CHECK(spots.add({ { (float)i, 0.0f } }));
        plants.setSpots(spots);
        ground.edit({ { 0, 0 }, { 0, 0 } }).setHeight({ 0, 0 }, (float)i);
        clouds.setPainted({ { { 0.0f, 0.0f }, 1000.0f + 100.0f * (float)i, 1.0f } });
        world.fixedUpdate(0.02f);
        world.update(0.02f, 1.0f);
        rewinder.keep(world, objects::Rewinder::Pace::ALL);
    }
    rewinder.goTo(world, 10);
    CHECK(ground.getPainted().getHeight({ 0, 0 }) == doctest::Approx(10.0f));
    CHECK(plants.getSpots().getCount() == 11);
    REQUIRE(clouds.getPainted().size() == 1);
    CHECK(clouds.getPainted().front().radius == doctest::Approx(2000.0f));
    rewinder.goTo(world, 40);
    CHECK(ground.getPainted().getHeight({ 0, 0 }) == doctest::Approx(40.0f));
    rewinder.goTo(world, 5);
    CHECK(ground.getPainted().getHeight({ 0, 0 }) == doctest::Approx(5.0f));
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("painted clouds are kept with the scene")
{
    core::resetFailedAsserts();
    World world;
    objects::Clouds& clouds = world.add("Clouds").add<objects::Clouds>();
    clouds.weather = objects::Clouds::Weather::STORMY;
    clouds.setPainted({ { { 0.0f, -6000.0f }, 2500.0f, 1.0f }, { { 4000.0f, 200.0f }, 1000.0f, -0.5f } });
    World other;
    REQUIRE(other.load(world.save()).isOk());
    const objects::Clouds* pRead = other.findComponent<objects::Clouds>();
    REQUIRE(pRead != nullptr);
    CHECK(pRead->weather == objects::Clouds::Weather::STORMY);
    REQUIRE(pRead->getPainted().size() == 2);
    CHECK(pRead->getPainted().front().at.y == doctest::Approx(-6000.0f));
    CHECK(pRead->getPainted().back().amount == doctest::Approx(-0.5f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("ramps and stairs are solid, face outwards and can be walked up")
{
    core::resetFailedAsserts();
    CHECK(engine::countStairs(3.0f) == 15);
    CHECK(engine::countStairs(0.1f) == 1);
    for (const engine::MeshData& data : { engine::makeRamp(), engine::makeStairs(5) })
    {
        for (std::size_t i = 0; i < data.indices.size(); i += 3)
        {
            const Vector3 a = data.positions[data.indices[i]];
            const Vector3 across = cross(data.positions[data.indices[i + 1]] - a, data.positions[data.indices[i + 2]] - a);
            CHECK(dot(across, data.normals[data.indices[i]]) > 0.0f);
        }
    }
    for (const Body::Form form : { Body::Form::RAMP, Body::Form::STAIRS })
    {
        World world;
        addGround(world, PaintedGround(32));
        GameObject& block = world.add("Block");
        block.setPosition({ 0.0f, 1.0f, 0.0f });
        block.setScale({ 2.0f, 2.0f, 4.0f });
        block.add<objects::Shape>().form = form == Body::Form::RAMP ? objects::Shape::Form::RAMP : objects::Shape::Form::STAIRS;
        Body& body = block.add<Body>();
        body.kind = Body::Kind::STILL;
        body.form = form;
        GameObject& person = world.add("Person");
        person.setPosition({ 0.0f, 0.0f, 4.0f });
        Character& character = person.add<Character>();
        world.start();
        character.walk({ 0.0f, 0.0f, -2.0f });
        run(world, 2.8f);
        CAPTURE((int)form);
        CHECK(person.getPosition().z < -0.5f);
        CHECK(person.getPosition().y > 1.0f);
        CHECK(person.getPosition().y < 2.2f);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("grass knows which quarters of a metre are bare, also once they change")
{
    core::resetFailedAsserts();
    float bareUntil = -5.0f;
    const auto getHeight = [](float x, float /*z*/) { return 0.2f * x; };
    const auto getLength = [](float /*x*/, float /*z*/) { return 1.0f; };
    const auto getBare = [&bareUntil](float x, float /*z*/) { return x < bareUntil ? 0.2f * x : INFINITY; };
    engine::Grass grass;
    grass.plant({ -8.0f, -8.0f }, { 8.0f, 8.0f }, getHeight, getLength, {}, getBare);
    CHECK(grass.isBare({ -5.1f, 3.0f }));
    CHECK_FALSE(grass.isBare({ -4.9f, 3.0f }));
    CHECK_FALSE(grass.isBare({ 100.0f, 3.0f }));
    bareUntil = 1.25f;
    grass.plantAgain({ -8.0f, -8.0f }, { 8.0f, -5.0f }, getHeight, getLength, {}, getBare);
    CHECK(grass.isBare({ 1.2f, -7.0f }));
    CHECK_FALSE(grass.isBare({ 1.3f, -7.0f }));
    CHECK_FALSE(grass.isBare({ 1.2f, 3.0f })); // Too far from what was planted again
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("grass that's planted again in one place is as if all of it was")
{
    core::resetFailedAsserts();
    bool isCut = false;
    const auto getHeight = [&isCut](float x, float z) { return 0.1f * x + (isCut && std::abs(z - 10.0f) < 4.0f ? 2.0f : 0.0f); };
    const auto getLength = [&isCut](float x, float z) { return x < -20.0f || (isCut && std::hypot(x - 5.0f, z - 10.0f) < 4.0f) ? 0.0f : 0.5f + 0.01f * z; };
    const auto isSame = [](const engine::Image& one, const engine::Image& other)
    {
        const std::span<const engine::Color> first = one.getPixels();
        const std::span<const engine::Color> second = other.getPixels();
        return std::equal(first.begin(), first.end(), second.begin(), second.end());
    };
    engine::Grass grass;
    grass.plant({ -32.0f, -32.0f }, { 32.0f, 32.0f }, getHeight, getLength);
    engine::Image picture = grass.makeFarPicture();
    const engine::Image before = picture;
    CHECK(picture.getWidth() == 64);
    isCut = true;
    grass.plantAgain({ -32.0f, 3.0f }, { 32.0f, 17.0f }, getHeight, getLength);
    grass.repaintFarPicture(picture, { -32.0f, 3.0f }, { 32.0f, 17.0f });
    engine::Grass whole;
    whole.plant({ -32.0f, -32.0f }, { 32.0f, 32.0f }, getHeight, getLength);
    CHECK_FALSE(isSame(picture, before));
    CHECK(isSame(picture, whole.makeFarPicture()));
    CHECK(core::getNumFailedAsserts() == 0);
}
