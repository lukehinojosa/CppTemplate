#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <numbers>
#include <thread>
#include <utility>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Audio.h>
#include <engine/LooseSand.h>
#include <engine/PaintedGround.h>
#include <engine/WaterInside.h>
#include <engine/WaterSurface.h>
#include <objects/Body.h>
#include <objects/Ground.h>
#include <objects/Soak.h>
#include <objects/Water.h>
#include <objects/World.h>

#include "WaterModel.h"

// Water that flows, with the same steps as on the graphics card, and what it does to sand
using engine::GroundArea;
using engine::GroundPoint;
using engine::GroundSurface;
using engine::LooseSand;
using engine::PaintedGround;
using engine::Vector2;
using model::WaterModel;
using objects::GameObject;
using objects::Water;
using objects::World;

namespace
{
    void run(WaterModel& water, float seconds)
    {
        const int steps = (int)std::lround(seconds / water.rules.seconds);
        for (int i = 0; i < steps; i++)
        {
            water.step();
        }
    }

    PaintedGround makeSand(int across)
    {
        PaintedGround ground(across);
        PaintedGround::Shares shares{};
        shares[(std::size_t)GroundSurface::SAND] = 1.0f;
        const GroundArea area = ground.getArea();
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                ground.setShares({ x, z }, shares);
            }
        }
        return ground;
    }

    // A pit with straight walls
    void digSquare(LooseSand& sand, int half, float depth)
    {
        for (int z = -half; z <= half; z++)
        {
            for (int x = -half; x <= half; x++)
            {
                (void)sand.dig({ x, z }, depth);
            }
        }
    }

    void run(LooseSand& sand, float seconds)
    {
        for (int i = 0; i < (int)std::lround(seconds * 60.0f); i++)
        {
            sand.step();
        }
    }

    float findSteepest(const LooseSand& sand, int reach)
    {
        float steepest = 0.0f;
        for (int z = -reach; z < reach; z++)
        {
            for (int x = -reach; x < reach; x++)
            {
                const float here = sand.getHeight({ x, z });
                steepest = std::max({ steepest, std::abs(sand.getHeight({ x + 1, z }) - here), std::abs(sand.getHeight({ x, z + 1 }) - here) });
            }
        }
        return std::atan(steepest / sand.getCell()) * 180.0f / std::numbers::pi_v<float>;
    }

    void soakAll(LooseSand& sand)
    {
        LooseSand::Spots all;
        all.set();
        for (std::size_t i = 0; i < sand.getTileCount(); i++)
        {
            sand.soak(i, all);
        }
    }
}

TEST_CASE("still water stays still, however uneven the ground under it is")
{
    WaterModel water(32, {});
    for (int i = 0; i < 32 * 32; i++)
    {
        const float x = (float)(i % 32);
        const float z = (float)(i / 32);
        water.ground[(std::size_t)i] = 0.2f * std::sin(x * 0.5f) * std::cos(z * 0.7f) - 0.1f + (i % 7 == 0 ? 0.05f : 0.0f);
    }
    water.fillToLevel();
    const double before = water.getCubicMetres();
    run(water, 1.5f);
    CHECK(water.getFastest() < 0.001f);
    CHECK(water.getCubicMetres() == doctest::Approx(before).epsilon(0.0001));
}

TEST_CASE("water in a pool sloshes and calms down, and none is lost")
{
    WaterModel water(24, {});
    for (int i = 0; i < 24 * 24; i++)
    {
        water.ground[(std::size_t)i] = -0.4f;
        water.at(i % 24, i / 24).depth = i % 24 < 12 ? 0.6f : 0.2f;
    }
    const double before = water.getCubicMetres();
    run(water, 0.2f);
    const float fastest = water.getFastest();
    CHECK(fastest > 0.4f);
    run(water, 6.0f);
    CHECK(water.getCubicMetres() == doctest::Approx(before).epsilon(0.0005));
    CHECK(water.getFastest() < fastest * 0.6f);
}

TEST_CASE("a wall of water runs out over dry ground, about as fast as it should")
{
    WaterModel water(96, { .roughness = 0.0f });
    for (int i = 0; i < 96 * 96; i++)
    {
        water.at(i % 96, i / 96).depth = i % 96 < 40 ? 0.5f : 0.0f;
    }
    run(water, 0.5f);
    int front = 0;
    for (int x = 0; x < 96; x++)
    {
        front = water.read(x, 48).depth > 0.005f ? x : front;
    }
    const float speed = (float)(front - 39) * water.rules.cell / 0.5f;
    const float fastest = 2.0f * std::sqrt(9.81f * 0.5f); // That it could be with nothing to slow it
    CHECK(speed > fastest * 0.6f);
    CHECK(speed < fastest * 1.05f);
    CHECK(water.read(39, 48).depth == doctest::Approx(0.5f * 4.0f / 9.0f).epsilon(0.1));
}

TEST_CASE("a swell in the open sea leaves by its sides")
{
    WaterModel water(48, { .isSea = true });
    std::fill(water.ground.begin(), water.ground.end(), -0.6f);
    water.fillToLevel();
    for (int i = 0; i < 48 * 48; i++)
    {
        const float away = (float)(i % 48) - 24.0f;
        water.at(i % 48, i / 48).depth += 0.15f * std::exp(-away * away / 30.0f);
    }
    run(water, 4.0f);
    CHECK(water.getFastest() < 0.03f);
    CHECK(std::abs(water.getSurface(24, 24)) < 0.01f);
}

TEST_CASE("sand under water slides until it's far less steep, and none is lost")
{
    const PaintedGround ground = makeSand(16);
    LooseSand dry;
    LooseSand wet;
    dry.lieOn(ground, {});
    wet.lieOn(ground, {});
    digSquare(dry, 10, 0.25f);
    digSquare(wet, 10, 0.25f);
    const double dug = wet.getCubicMetres();
    for (int i = 0; i < 12; i++)
    {
        soakAll(wet);
        run(wet, 0.5f);
        run(dry, 0.5f);
    }
    CHECK(findSteepest(wet, 40) < 28.0f);
    CHECK(findSteepest(wet, 40) < findSteepest(dry, 40) - 5.0f);
    CHECK(wet.getCubicMetres() == doctest::Approx(dug).epsilon(0.0001));
    CHECK(wet.getDamp({ 0, 0 }) == doctest::Approx(1.0f));
}

TEST_CASE("water carries sand along that was disturbed, but no other")
{
    core::resetFailedAsserts();
    const PaintedGround ground = makeSand(16);
    LooseSand sand;
    sand.lieOn(ground, {});
    CHECK(sand.wash({ 0, 0 }, { 0.002f, 0.0f }) <= 0.0f); // Nobody has touched any
    digSquare(sand, 8, 0.15f);
    run(sand, 3.0f);
    const double dug = sand.getCubicMetres();
    const float before = sand.getHeight({ 0, 0 });
    CHECK(sand.wash({ 0, 0 }, { 0.002f, 0.0f }) > 0.0f);
    CHECK(sand.getHeight({ 0, 0 }) < before);
    CHECK(sand.getHeight({ 1, 0 }) > before);
    CHECK(sand.getCubicMetres() == doctest::Approx(dug).epsilon(0.0001));
    CHECK(sand.wash({ 200, 200 }, { 0.002f, 0.0f }) <= 0.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("sand that water moves by hardly anything rests, until all of it together can be seen")
{
    core::resetFailedAsserts();
    const PaintedGround ground = makeSand(16);
    LooseSand sand;
    sand.lieOn(ground, {});
    digSquare(sand, 8, 0.15f);
    run(sand, 5.0f);
    REQUIRE(sand.countMoving() == 0);
    const std::size_t tile = (std::size_t)sand.findSlot({ 0, 0 });
    const std::uint32_t drawn = sand.getDrawn(tile);
    const std::uint32_t drawnFar = sand.getDrawn(tile, true);
    const float before = sand.getHeight({ 4, 4 });
    CHECK(sand.wash({ 4, 4 }, { 0.0001f, 0.0f }) > 0.0f);
    sand.step();
    CHECK(sand.countMoving() == 0);
    CHECK(sand.getDrawn(tile) == drawn);
    CHECK(sand.getHeight({ 4, 4 }) < before); // Though it isn't as it was
    int washes = 1;
    while (sand.getDrawn(tile) == drawn && washes < 50)
    {
        sand.wash({ 4, 4 }, { 0.0001f, 0.0f });
        sand.step();
        washes++;
    }
    CHECK(washes >= 3);
    CHECK(washes < 12);
    CHECK(sand.getDrawn(tile, true) == drawnFar); // From further off it takes more
    CHECK(sand.countMoving() > 0);
    sand.dig({ 4, 4 }, 0.01f);
    CHECK(sand.getDrawn(tile, true) != drawnFar);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("water has as many cells as it needs, and no more than the most")
{
    using engine::WaterSurface;
    CHECK(WaterSurface::countAcross({ .size = 48.0f, .detail = 0.0625f }) == 768);
    CHECK(WaterSurface::countAcross({ .size = 4.0f, .detail = 1.0f }) == WaterSurface::LEAST_ACROSS);
    CHECK(WaterSurface::countAcross({ .size = 400.0f, .detail = 0.05f }) == WaterSurface::MOST_ACROSS);
    CHECK(WaterSurface::findCell({ .size = 48.0f, .detail = 0.0625f }) == doctest::Approx(0.0625f));
    const WaterSurface water;
    CHECK_FALSE(water.isStarted());
    CHECK(water.readAt({ 0.0f, 0.0f }).depth <= 0.0f);
}

TEST_CASE("in a scene without a window, water lies flat and everything goes on")
{
    core::resetFailedAsserts();
    World world;
    GameObject& sea = world.add("Sea");
    sea.setPosition({ 0.0f, 1.0f, 0.0f });
    Water& water = sea.add<Water>();
    world.start();
    for (int i = 0; i < 30; i++)
    {
        world.fixedUpdate(1.0f / 60.0f);
        world.update(1.0f / 60.0f, 1.0f);
    }
    CHECK_FALSE(water.isFlowing());
    CHECK(water.getDepth({ 1.0f, 0.0f, 1.0f }) == doctest::Approx(water.depth)); // Things float on it all the same
    CHECK(water.getSurface({ 1.0f, 0.0f, 1.0f }) == doctest::Approx(1.0f));
    water.sendWave();
    water.pour({ 0.0f, 1.0f, 0.0f });
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what falls into water is heard, unless the water is silent")
{
    core::resetFailedAsserts();
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    audio.setMasterVolume(0.0f); // Nobody has to hear it
    for (const float loudness : { 1.0f, 0.0f })
    {
        World world;
        world.setServices({ .pAudio = &audio });
        world.add("Pond").add<Water>().loudness = loudness;
        GameObject& stone = world.add("Stone");
        stone.setPosition({ 0.0f, 1.0f, 0.0f });
        stone.add<objects::Body>().mass = 500.0f;
        world.start();
        CHECK(audio.getField().countPlaying() == 0);
        for (int i = 0; i < 40; i++)
        {
            world.fixedUpdate(1.0f / 60.0f);
        }
        CHECK(stone.getWorldPosition().y < 0.5f);
        CHECK(audio.getField().countPlaying() == (loudness > 0.0f ? 1u : 0u));
        for (int i = 0; i < 300 && audio.getField().countPlaying() > 0; i++)
        {
            audio.update(0.01f);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        CHECK(audio.getField().countPlaying() == 0); // It ends by itself
        world.stop();
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("What was in water stays wet up to there, however it's turned, until it has dried")
{
    const engine::Matrix standing = engine::makeTranslation({ 2.0f, 1.0f, -3.0f });
    objects::Soak soak;
    CHECK(soak.isDry());
    CHECK(soak.find(standing).amount == 0.0f);
    soak.reach(standing, 1.25f);
    const engine::Surface::Wet wet = soak.find(standing);
    CHECK(wet.amount == 1.0f);
    CHECK(wet.way.y == doctest::Approx(1.0f));
    CHECK(wet.level == doctest::Approx(1.25f));

    // On its side and somewhere else, what was up now points along x
    const engine::Matrix turned = engine::makeRotation(engine::fromAxisAngle({ 0.0f, 0.0f, 1.0f }, -0.5f * std::numbers::pi_v<float>)) * engine::makeTranslation({ 10.0f, 5.0f, 0.0f });
    const engine::Surface::Wet lifted = soak.find(turned);
    CHECK(lifted.way.x == doctest::Approx(1.0f));
    CHECK(lifted.level == doctest::Approx(10.25f));

    soak.dry(objects::Soak::DRIES_IN - 5.0f);
    CHECK(soak.find(turned).amount > 0.0f);
    CHECK(soak.find(turned).amount < 1.0f);
    soak.dry(6.0f);
    CHECK(soak.isDry());
}

TEST_CASE("What's wet above the water dries from the top down")
{
    const engine::Matrix place = engine::makeIdentity();
    objects::Soak soak;
    soak.reach(place, 0.5f);
    float before = 0.5f;
    for (int i = 0; i < 20; i++)
    {
        soak.dry(0.1f);
        soak.reach(place, 0.2f);
        const engine::Surface::Wet wet = soak.find(place);
        CHECK(wet.level < before);
        CHECK(wet.level > 0.2f);
        CHECK(wet.amount == 1.0f);
        before = wet.level;
    }
    soak.reach(place, 0.6f); // And a wave wets it again at once
    CHECK(soak.find(place).level == doctest::Approx(0.6f));
}

TEST_CASE("How wet something is goes back when the game is rewound")
{
    objects::Soak soak;
    soak.reach(engine::makeIdentity(), 0.5f);
    core::Snapshot kept;
    kept(soak);
    soak.dry(100.0f);
    CHECK(soak.isDry());
    core::Snapshot back(kept.getFilled());
    back(soak);
    CHECK(back.isDone());
    CHECK(soak.find(engine::makeIdentity()).level == doctest::Approx(0.5f));
}

TEST_CASE("the haze under water takes as much of each color as the water does, and darkens further down")
{
    core::resetFailedAsserts();
    const engine::WaterColors colors = { .color = { 0.02f, 0.2f, 0.25f }, .takes = { 0.45f, 0.12f, 0.08f }, .sky = { 0.4f, 0.5f, 0.7f }, .sun = { 3.0f, 2.8f, 2.4f } };
    const engine::Fog near = engine::WaterInside::makeFog(colors, 0.5f, 1.0f);
    const float gray = near.getThickness();
    CHECK(gray + near.air.hides.x == doctest::Approx(0.45f).epsilon(0.01));
    CHECK(gray + near.air.hides.y == doctest::Approx(0.12f).epsilon(0.01));
    CHECK(gray + near.air.hides.z == doctest::Approx(0.08f).epsilon(0.01));
    CHECK(near.color.z > near.color.x);
    const engine::Fog far = engine::WaterInside::makeFog(colors, 10.0f, 1.0f);
    CHECK(far.color.z < near.color.z);
    CHECK(far.color.x / near.color.x < far.color.z / near.color.z); // Red goes first
    CHECK(core::getNumFailedAsserts() == 0);
}
