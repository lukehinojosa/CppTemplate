#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <vector>

#include <engine/BakedLight.h>
#include <engine/Capsules.h>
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
    using engine::Bounces;
    CHECK(RayParts{}.pickBounces(false) == Bounces::NONE);
    CHECK(RayParts{ .bounces = Bounces::AUTOMATIC }.pickBounces(false) == Bounces::QUICK);
    CHECK(RayParts{ .bounces = Bounces::AUTOMATIC }.pickBounces(true) == Bounces::NONE);
    CHECK(RayParts{ .bounces = Bounces::QUICK }.pickBounces(true) == Bounces::QUICK);
    CHECK(RayParts{ .bounces = Bounces::FINE }.pickBounces(true) == Bounces::FINE);
    CHECK_FALSE(RayParts{}.hasGrain());
    CHECK_FALSE(RayParts{ .bounces = Bounces::QUICK }.hasGrain());
    CHECK(RayParts{ .bounces = Bounces::FINE }.hasGrain());
    CHECK(RayParts{ .hasReflections = true }.hasGrain());
    const Paths paths;
    CHECK(paths.getFrames() == 0);
    CHECK_FALSE(paths.areFor(View{}));
}

TEST_CASE("A capsule is fitted to the skin each bone moves, and bodies are kept together")
{
    // A leg's skin, as rings round an upright line from 0.1 to 0.9 m up, and a few corners no bone moves enough
    std::vector<Vector3> corners;
    std::vector<int> bones;
    for (int ring = 0; ring <= 20; ring++)
    {
        for (int i = 0; i < 12; i++)
        {
            const float angle = (float)i * 0.5235988f;
            corners.push_back({ 1.0f + 0.08f * std::cos(angle), 0.1f + 0.04f * (float)ring, 0.08f * std::sin(angle) });
            bones.push_back(1);
        }
    }
    corners.push_back({ 5.0f, 5.0f, 5.0f });
    bones.push_back(-1);
    corners.push_back({ 0.0f, 0.0f, 0.0f });
    bones.push_back(0);
    const std::vector<BoneCapsule> fitted = fitBoneCapsules(corners, bones, 2);
    REQUIRE(fitted.size() == 1); // Bone 0 moves too few to fit one
    CHECK(fitted[0].bone == 1);
    const Capsule& leg = fitted[0].shape;
    CHECK(leg.radius == doctest::Approx(0.08f).epsilon(0.02));
    CHECK(std::abs(leg.from.x - 1.0f) < 0.01f);
    CHECK(std::abs(std::min(leg.from.y, leg.to.y) - (0.1f + 0.08f)) < 0.05f);
    CHECK(std::abs(std::max(leg.from.y, leg.to.y) - (0.9f - 0.08f)) < 0.05f);

    Capsules capsules;
    CHECK(capsules.isEmpty());
    capsules.add(std::vector<Capsule>{ leg, leg });
    capsules.add(std::vector<Capsule>{});
    CHECK(capsules.getParts().size() == 2);
    capsules.clear();
    CHECK(capsules.isEmpty());
}
