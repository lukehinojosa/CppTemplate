#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

#include <core/Assert.h>
#include <engine/GroundPath.h>
#include <objects/Ground.h>
#include <objects/Path.h>
#include <objects/Plants.h>
#include <objects/Rewinder.h>
#include <objects/World.h>

// Paths along a curve, and what they do to the land under them
using engine::GroundPath;
using engine::GroundSurface;
using engine::GroundWay;
using engine::PaintedGround;
using engine::Vector3;
using objects::GameObject;
using objects::Ground;
using objects::Path;
using objects::World;

namespace
{
    // Long waves along x, with grass all over
    PaintedGround makeWaves(int across, float high)
    {
        PaintedGround ground(across);
        const engine::GroundArea area = ground.getArea();
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                ground.setHeight({ x, z }, high * std::sin((float)x * 0.5f));
                ground.setGrass({ x, z }, 30);
            }
        }
        return ground;
    }

    PaintedGround lay(const PaintedGround& land, const GroundPath& path, float apart = 1.0f)
    {
        PaintedGround laid = land;
        std::vector<std::uint8_t> bare((std::size_t)(land.getAcross() + 1) * (std::size_t)(land.getAcross() + 1));
        layPath(laid, path, findWay(land, path, apart), apart, land.getArea(), bare);
        return laid;
    }

    float getSoil(const PaintedGround& ground, engine::GroundPoint point)
    {
        return ground.getShares(point)[(std::size_t)GroundSurface::SOIL];
    }

    Ground& addGround(World& world, const PaintedGround& painted)
    {
        Ground& ground = world.add("Land").add<Ground>();
        ground.size = (float)painted.getAcross();
        ground.detail = 1.0f;
        ground.onChanged();
        ground.setPainted(painted);
        return ground;
    }
}

TEST_CASE("Curves go through all of their points, smoothly and in even steps")
{
    core::resetFailedAsserts();
    const std::vector<Vector3> points = { { 0.0f, 0.0f, 0.0f }, { 10.0f, 1.0f, 0.0f }, { 10.0f, 1.0f, 0.0f }, { 11.0f, 0.0f, 9.0f }, { -4.0f, 0.0f, 12.0f } };
    for (const bool isLoop : { false, true })
    {
        const std::vector<Vector3> places = engine::walkCurve(points, isLoop, 0.5f);
        for (const Vector3 point : points)
        {
            CHECK(std::any_of(places.begin(), places.end(), [point](Vector3 place) { return distance(place, point) < 0.01f; }));
        }
        CHECK(distance(places.back(), isLoop ? points.front() : points.back()) < 0.01f);
        for (std::size_t i = 2; i < places.size(); i++)
        {
            const Vector3 before = places[i - 1] - places[i - 2];
            const Vector3 after = places[i] - places[i - 1];
            CHECK(length(after) < 0.8f);
            CHECK(dot(normalize(before), normalize(after)) > 0.8f); // No corners
        }
    }
    CHECK(engine::walkCurve({}, true, 1.0f).empty());
    CHECK(engine::walkCurve(std::vector<Vector3>{ { 1.0f, 0.0f, 1.0f } }, true, 1.0f).size() == 1);
    CHECK(engine::walkCurve(std::vector<Vector3>{ {}, {}, {} }, false, 1.0f).size() == 1);
    CHECK(engine::walkCurve(std::vector<Vector3>{ {}, { 1.0e6f, 0.0f, 0.0f } }, false, 0.1f).size() < 20000);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A path is even and bare, and leaves the land beside it as it was")
{
    core::resetFailedAsserts();
    const PaintedGround land = makeWaves(64, 1.0f);
    GroundPath path = { .points = { { -25.0f, 0.0f, 0.0f }, { 25.0f, 0.0f, 0.0f } }, .width = 4.0f, .banks = 3.0f, .depth = 0.0f, .evens = 12.5f, .ragged = 0.0f };
    const PaintedGround laid = lay(land, path);
    for (int x = -12; x <= 12; x++)
    {
        CHECK(std::abs(laid.getHeight({ x, 0 })) < 0.15f); // The waves were a metre high
        CHECK(laid.getHeight({ x, 2 }) == doctest::Approx(laid.getHeight({ x, 0 })).epsilon(0.02).scale(1.0)); // Level from side to side
        CHECK(getSoil(laid, { x, 0 }) == doctest::Approx(1.0f));
        CHECK(laid.getGrass({ x, 0 }) == 0);
        CHECK(laid.getHeight({ x, 6 }) == land.getHeight({ x, 6 }));
        CHECK(laid.getGrass({ x, 6 }) == 30);
        CHECK(getSoil(laid, { x, 6 }) == doctest::Approx(0.0f));
    }

    path.depth = 0.5f;
    path.points[0].y = 2.0f;
    path.points[1].y = 2.0f;
    const PaintedGround raised = lay(land, path);
    CHECK(raised.getHeight({ 0, 0 }) == doctest::Approx(laid.getHeight({ 0, 0 }) + 1.5f).epsilon(0.02));
    path.isShaping = false;
    path.clears = false;
    path.paint = 0.5f;
    const PaintedGround painted = lay(land, path);
    CHECK(painted.getHeight({ 3, 0 }) == land.getHeight({ 3, 0 }));
    CHECK(painted.getGrass({ 3, 0 }) == 30);
    CHECK(getSoil(painted, { 3, 0 }) == doctest::Approx(0.5f).epsilon(0.02));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A path may go past the edge, over itself, round in a loop or nowhere")
{
    core::resetFailedAsserts();
    const PaintedGround land = makeWaves(32, 0.5f);
    CHECK(lay(land, { .points = { { -500.0f, 0.0f, 0.0f }, { 500.0f, 0.0f, 3.0f } } }) != land);
    CHECK(lay(land, { .points = { { 100.0f, 0.0f, 100.0f }, { 120.0f, 0.0f, 100.0f } } }) == land);
    CHECK(lay(land, { .points = { { 3.0f, 0.0f, 3.0f } } }) != land); // Only a spot
    CHECK(lay(land, {}) == land);
    const PaintedGround loop = lay(land, { .points = { { -8.0f, 0.0f, -8.0f }, { 8.0f, 0.0f, -8.0f }, { 8.0f, 0.0f, 8.0f }, { -8.0f, 0.0f, 8.0f } }, .isLoop = true, .width = 3.0f });
    CHECK(getSoil(loop, { -9, 0 }) > 0.8f); // Where the last goes on to the first
    CHECK(getSoil(loop, { 0, 0 }) == doctest::Approx(0.0f));
    (void)lay(land, { .points = { { -9.0f, 0.0f, -9.0f }, { 9.0f, 0.0f, 9.0f }, { 9.0f, 0.0f, -9.0f }, { -9.0f, 0.0f, 9.0f } } });
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Land is as it was where a path is moved away, and shows what's shaped by hand since")
{
    core::resetFailedAsserts();
    World world;
    const PaintedGround land = makeWaves(48, 0.8f);
    Ground& ground = addGround(world, land);
    GameObject& object = world.add("Path");
    Path& path = object.add<Path>();
    path.points = { { -15.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 3.0f }, { 15.0f, 0.0f, 0.0f } };
    CHECK(ground.getShaped() == land);
    ground.followPaths();
    CHECK(ground.getPainted() == land);
    CHECK(ground.getShaped() != land);
    CHECK(ground.getSurface({ 0.0f, 0.0f, 3.0f }) == GroundSurface::SOIL);
    CHECK(ground.isBare({ 0.0f, 0.0f, 3.0f }));
    const int version = ground.getVersion();
    ground.followPaths();
    CHECK(ground.getVersion() == version); // Nothing to do

    object.setPosition({ 0.0f, 0.0f, 10.0f });
    ground.followPaths();
    CHECK(ground.getVersion() != version);
    CHECK(ground.getSurface({ 0.0f, 0.0f, 3.0f }) == GroundSurface::GRASS);
    CHECK_FALSE(ground.isBare({ 0.0f, 0.0f, 3.0f }));
    CHECK(ground.getShaped().getHeight({ 0, 3 }) == land.getHeight({ 0, 3 }));
    CHECK(ground.getSurface({ 0.0f, 0.0f, 13.0f }) == GroundSurface::SOIL);

    engine::GroundPoint far = { 2, -15 };
    ground.edit({ far, far }).setHeight(far, 5.0f);
    ground.edit({ { -2, 10 }, { 2, 16 } }).setHeight({ 0, 13 }, 9.0f);
    ground.followPaths();
    CHECK(ground.getShaped().getHeight(far) == doctest::Approx(5.0f));
    PaintedGround again = ground.getShaped();
    Ground& other = addGround(world, ground.getPainted()); // Laid all at once, it comes to the same
    other.followPaths();
    CHECK(other.getShaped() == again);

    path.setOn(false);
    ground.followPaths();
    CHECK(ground.getShaped() == ground.getPainted());
    CHECK_FALSE(ground.hasPaths());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("The later path goes over the earlier, and each can be found and clicked")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeWaves(48, 0.3f));
    Path& one = world.add("One").add<Path>();
    one.points = { { -15.0f, 0.0f, 0.0f }, { 15.0f, 0.0f, 0.0f } };
    GameObject& turned = world.add("Two");
    turned.setAngles({ 0.0f, 90.0f, 0.0f });
    turned.setPosition({ 5.0f, 0.0f, 0.0f });
    Path& two = turned.add<Path>();
    two.points = one.points;
    two.surface = GroundSurface::ROCK;
    ground.followPaths();
    CHECK(ground.getSurface({ 5.0f, 0.0f, 0.0f }) == GroundSurface::ROCK);
    world.add("Far").add<Path>().points = { { -1.0e30f, 0.0f, 1.0e30f }, { 0.0f, 1.0e30f, 1.0e20f } };
    ground.followPaths();
    CHECK(std::isfinite(ground.getHeight({ 5.0f, 0.0f, 0.0f })));
    CHECK(ground.getSurface({ 5.0f, 0.0f, 9.0f }) == GroundSurface::ROCK);
    CHECK(ground.getSurface({ -5.0f, 0.0f, 0.0f }) == GroundSurface::SOIL);
    const Vector3 end = two.findPlace(0);
    CHECK(std::abs(end.x - 5.0f) < 0.01f);
    CHECK(std::abs(std::abs(end.z) - 15.0f) < 0.01f);
    CHECK(distance(two.findPoint(end, 0.5f), Vector3{ -15.0f, 0.5f, 0.0f }) < 0.01f);
    CHECK(one.castRay({ { -5.0f, 20.0f, 0.0f }, { 0.0f, -1.0f, 0.0f } }).isHit);
    CHECK_FALSE(one.castRay({ { -5.0f, 20.0f, 6.0f }, { 0.0f, -1.0f, 0.0f } }).isHit);
    engine::Box box;
    REQUIRE(two.findBox(box));
    CHECK(box.highest.x == doctest::Approx(16.0f).epsilon(0.01));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Trees on a path are gone until it's moved, and people walk on what it shaped")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, PaintedGround(48));
    objects::Plants& plants = world.add("Trees").add<objects::Plants>();
    engine::PaintedSpots spots;
    REQUIRE(spots.add({ { 0.0f, 0.0f }, 1.0f, 0.0f }));
    REQUIRE(spots.add({ { 0.0f, 12.0f }, 1.0f, 0.0f }));
    plants.setSpots(spots);
    GameObject& object = world.add("Path");
    Path& path = object.add<Path>();
    path.depth = 1.0f;
    path.width = 4.0f;
    ground.followPaths();
    const engine::Ray down = { { 0.0f, 30.0f, 0.0f }, { 0.0f, -1.0f, 0.0f } };
    CHECK_FALSE(plants.castRay(down).isHit);
    CHECK(plants.getSpots().getCount() == 2);

    objects::Rewinder rewinder;
    world.start();
    world.fixedUpdate(0.02f);
    const auto findFloor = [&world]() { return (float)world.getPhysics().castRay({ 0, 10, 0 }, { 0, -1, 0 }, 100).point.y; };
    CHECK(findFloor() == doctest::Approx(-1.0f).epsilon(0.02));
    rewinder.keep(world, objects::Rewinder::Pace::ALL);
    object.setPosition({ 0.0f, 0.0f, 12.0f });
    world.fixedUpdate(0.02f);
    rewinder.keep(world, objects::Rewinder::Pace::ALL);
    CHECK(findFloor() == doctest::Approx(0.0f));
    CHECK(plants.castRay(down).isHit);
    CHECK(ground.getHeight({}) == doctest::Approx(0.0f));
    rewinder.goTo(world, 0);
    world.fixedUpdate(0.02f);
    CHECK(findFloor() == doctest::Approx(-1.0f).epsilon(0.02));
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}
