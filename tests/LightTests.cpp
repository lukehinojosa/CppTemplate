#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include <engine/BakedLight.h>
#include <engine/Level.h>
#include <engine/Paths.h>
#include <engine/Rays.h>

using namespace engine;

namespace
{
    float getBrightness(Vector3 light)
    {
        return (light.x + light.y + light.z) / 3.0f;
    }

    std::ptrdiff_t count(const Level& level, LightKind kind)
    {
        return std::count_if(level.getLights().begin(), level.getLights().end(), [kind](const Light& each) { return each.kind == kind; });
    }
}

// GALLERY_LEVEL is the level of the gallery example, so these check that too
TEST_CASE("Baked light is read beside its level and can be measured anywhere")
{
    BakedLight light;
    REQUIRE(light.load(GALLERY_LEVEL));
    CHECK(light.isLoaded());
    CHECK(light.getRange() > 0.0f);
    for (const Vector3 place : { Vector3{ -4.0f, 1.5f, 1.0f }, Vector3{ 4.0f, 1.5f, -2.0f }, Vector3{ 500.0f, -80.0f, 500.0f } })
    {
        for (const Vector3& side : light.measure(place))
        {
            CHECK(std::isfinite(side.x + side.y + side.z));
            CHECK(getBrightness(side) >= 0.0f);
        }
    }
    // Past the edge it's as it was there
    CHECK(light.measure({ 500.0f, 1.5f, 1.0f })[2].x == light.measure({ 900.0f, 1.5f, 1.0f })[2].x);
    // The hall with a window in its roof is brighter than the dark room beside it
    CHECK(getBrightness(light.measure({ -4.0f, 1.5f, 1.0f })[2]) > getBrightness(light.measure({ 6.5f, 1.5f, 1.0f })[2]));
    CHECK_FALSE(light.load("no such level.glb"));
    CHECK_FALSE(light.isLoaded());
}

TEST_CASE("A level brings every kind of light and the rooms that shiny things reflect")
{
    Level level;
    REQUIRE(level.load(GALLERY_LEVEL));
    CHECK(level.getBakedLight().isLoaded());
    CHECK(count(level, LightKind::SPOT) >= 1);
    CHECK(count(level, LightKind::PANEL) >= 1);
    CHECK(count(level, LightKind::TUBE) >= 1);
    CHECK(count(level, LightKind::POINT) >= 1);
    for (const Room& room : level.getRooms())
    {
        CHECK(room.eye.x > room.box.lowest.x);
        CHECK(room.eye.x < room.box.highest.x);
        CHECK(room.eye.y < room.box.highest.y);
    }
    CHECK(level.getRooms().size() == 2u);
    CHECK(level.find("panel_front")->isLamp);
    CHECK_FALSE(level.find("stand_statue")->isLamp);
    CHECK(level.find("ball_mirror")->isUnreflected);
}

TEST_CASE("What stays still in a level is in exactly the same place at any time between steps")
{
    Level level;
    REQUIRE(level.load(GALLERY_LEVEL));
    level.afterStep();
    level.afterStep();
    LevelObject* pCrate = level.find("crate_0");
    REQUIRE(pCrate != nullptr);
    level.update(0.0f);
    const Matrix before = pCrate->place;
    for (const float alpha : { 0.13f, 0.5f, 0.87f, 1.0f })
    {
        level.update(alpha);
        CHECK(pCrate->place.m0 == before.m0);
        CHECK(pCrate->place.m6 == before.m6);
        CHECK(pCrate->place.m13 == before.m13);
    }
}

TEST_CASE("No rays are followed unless they're asked for, and no paths without a picture")
{
    CHECK_FALSE(RayParts{}.isAny());
    CHECK(RayParts{ .hasReflections = true }.isAny());
    const Paths paths;
    CHECK(paths.getFrames() == 0);
    CHECK_FALSE(paths.areFor(View{}));
}
