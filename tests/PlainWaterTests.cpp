#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <vector>

#include <engine/WaterSurface.h>

#include "WaterModel.h"

// Water that the processor works out, for where there are no compute shaders
using engine::Vector2;
using engine::Vector4;
using engine::WaterDetail;
using engine::WaterSettings;
using engine::WaterSurface;

namespace
{
    // A beach that rises along the way the waves go, with a bump on it
    std::vector<float> makeShore(const WaterSettings& settings, float slope)
    {
        const int across = WaterSurface::countAcross(settings);
        const float cell = WaterSurface::findCell(settings);
        std::vector<float> ground;
        ground.reserve((std::size_t)across * (std::size_t)across);
        for (int i = 0; i < across * across; i++)
        {
            const float x = ((float)(i % across) - 0.5f * (float)across) * cell;
            const float z = ((float)(i / across) - 0.5f * (float)across) * cell;
            ground.push_back(x * slope + 0.3f * std::exp(-(x * x + z * z) * 0.5f));
        }
        return ground;
    }

    double weigh(WaterSurface& water)
    {
        std::vector<WaterSurface::Cell> cells((std::size_t)water.getAcross() * (std::size_t)water.getAcross());
        REQUIRE(water.readAll(cells));
        double all = 0.0;
        std::for_each(cells.begin(), cells.end(), [&all](const WaterSurface::Cell& cell) { all += cell.depth; });
        return all * water.getCell() * water.getCell();
    }

    void run(WaterSurface& water, float seconds)
    {
        for (int i = 0; i < (int)std::lround(seconds * 60.0f); i++)
        {
            water.update(1.0f / 60.0f);
        }
    }
}

TEST_CASE("water on the processor flows as the shaders do")
{
    const WaterSettings settings = { .size = 5.0f, .detail = 0.0625f, .isSea = true, .way = { 1.0f, 0.0f }, .waveHeight = 0.3f, .wavePeriod = 1.5f, .soaksIn = false, .fineness = WaterDetail::PLAIN };
    const std::vector<float> ground = makeShore(settings, 0.2f);
    WaterSurface water;
    REQUIRE(water.start(settings, ground));
    const int across = water.getAcross();
    model::WaterModel model(across, { .cell = water.getCell(), .isSea = true });
    model.ground = ground;
    std::vector<WaterSurface::Cell> cells(ground.size());
    REQUIRE(water.readAll(cells));
    for (std::size_t i = 0; i < cells.size(); i++)
    {
        model.at((int)i % across, (int)i / across) = { cells[i].depth, cells[i].u, cells[i].w };
    }
    std::transform(water.getWaves().begin(), water.getWaves().end(), model.rules.waves.begin(), [](const Vector4& wave) { return model::Wave{ wave.x, wave.y, wave.z, wave.w }; });
    for (int i = 0; i < 240; i++)
    {
        water.update(WaterSurface::STEP);
        model.step();
    }
    REQUIRE(water.readAll(cells));
    float off = 0.0f;
    for (std::size_t i = 0; i < cells.size(); i++)
    {
        const model::Cell& expected = model.read((int)i % across, (int)i / across);
        off = std::max({ off, std::abs(cells[i].depth - expected.depth), 0.1f * std::abs(cells[i].u - expected.u), 0.1f * std::abs(cells[i].w - expected.w) });
    }
    CHECK(model.getFastest() > 0.3f);
    CHECK(off < 0.001f);
    MESSAGE("off by ", off);
}

TEST_CASE("the sea's crests are neither straight nor equally high all along, and no higher than it's deep enough for")
{
    const WaterSettings settings = { .size = 48.0f, .way = { 1.0f, 0.0f }, .waveHeight = 3.0f, .fineness = WaterDetail::PLAIN };
    WaterSurface water;
    REQUIRE(water.start(settings, makeShore(settings, 0.08f)));
    float highest = -10.0f;
    float lowest = 10.0f;
    float most = 0.0f;
    for (int i = -60; i <= 60; i++)
    {
        const float high = water.findSwell({ -20.0f, (float)i * 0.5f });
        highest = std::max(highest, high);
        lowest = std::min(lowest, high);
    }
    std::for_each(water.getWaves().begin(), water.getWaves().end(), [&most](const Vector4& wave) { most += wave.x; });
    CHECK(highest - lowest > 0.2f);
    CHECK(most > 0.3f);
    CHECK(most < 0.5f * 0.08f * 24.0f + 0.1f);
}

TEST_CASE("high waves break without going jagged along their crests")
{
    const WaterSettings settings = { .size = 48.0f, .way = { 1.0f, 0.0f }, .waveHeight = 1.5f, .fineness = WaterDetail::PLAIN };
    WaterSurface water;
    REQUIRE(water.start(settings, makeShore(settings, 0.12f)));
    const int across = water.getAcross();
    const std::vector<float> ground = makeShore(settings, 0.12f);
    std::vector<WaterSurface::Cell> cells(ground.size());
    float jagged = 0.0f;
    for (int i = 0; i < 20; i++)
    {
        run(water, 0.5f);
        REQUIRE(water.readAll(cells));
        for (int z = 2; z < across - 2; z++)
        {
            for (int x = 2; x < across / 2; x++)
            {
                const auto read = [&cells, &ground, across, x, z](int off) { return ground[(std::size_t)((z + off) * across + x)] + cells[(std::size_t)((z + off) * across + x)].depth; };
                jagged = std::max(jagged, std::min(std::abs(read(0) - read(-1)), std::abs(read(1) - read(0))) * ((read(0) - read(-1)) * (read(1) - read(0)) < 0.0f ? 1.0f : 0.0f));
            }
        }
    }
    MESSAGE("at most ", jagged, " m from one cell to the next and back");
    CHECK(jagged < 0.1f);
}

TEST_CASE("coarse waves run up a beach and back, foam, and leave it wet")
{
    const WaterSettings settings = { .size = 48.0f, .way = { 1.0f, 0.0f }, .fineness = WaterDetail::PLAIN };
    WaterSurface water;
    REQUIRE(water.start(settings, makeShore(settings, 0.08f)));
    CHECK(water.getAcross() == WaterSurface::MOST_PLAIN);
    float furthest = -10.0f;
    float least = 10.0f;
    float foamiest = 0.0f;
    for (int i = 0; i < 40; i++)
    {
        run(water, 0.5f);
        float edge = -10.0f;
        for (int along = 0; along < 170; along++)
        {
            const float x = (float)along * 0.1f - 5.0f;
            const WaterSurface::Spot spot = water.readAt({ x, 10.0f });
            edge = spot.depth > 0.005f ? x : edge;
            foamiest = std::max(foamiest, spot.foam);
        }
        furthest = std::max(furthest, edge);
        least = std::min(least, edge);
    }
    MESSAGE("the edge went from ", least, " to ", furthest, ", with as much foam as ", foamiest);
    CHECK(furthest > 0.5f);
    CHECK(furthest - least > 1.0f);
    CHECK(foamiest > 0.2f);
    CHECK(water.readAt({ furthest - 0.3f, 10.0f }).damp > 0.3f);
    CHECK(water.readAt({ 20.0f, 10.0f }).damp <= 0.0f);
}

TEST_CASE("coarse water in a pond stays as much, spreads out when some is poured in, and goes back to how it was")
{
    const WaterSettings settings = { .size = 24.0f, .isSea = false, .soaksIn = false, .fineness = WaterDetail::PLAIN };
    std::vector<float> ground = makeShore(settings, 0.0f);
    std::transform(ground.begin(), ground.end(), ground.begin(), [](float height) { return height - 0.5f; });
    WaterSurface water;
    REQUIRE(water.start(settings, ground));
    const double before = weigh(water);
    run(water, 1.0f);
    CHECK(weigh(water) == doctest::Approx(before).epsilon(0.0001));
    CHECK(std::abs(water.readAt({ 3.0f, 2.0f }).flow.x) < 0.001f);
    const WaterSurface::Kept kept = water.keep();
    water.pour({ 5.0f, 5.0f }, 1.0f, 1.5f);
    run(water, 0.1f);
    CHECK(water.readAt({ 5.0f, 5.0f }).depth > 0.51f); // Later it's a ring that spreads
    run(water, 0.3f);
    CHECK(weigh(water) == doctest::Approx(before + 1.0).epsilon(0.002));
    run(water, 20.0f);
    CHECK(water.readAt({ -8.0f, -8.0f }).depth == doctest::Approx(0.5f + 1.0f / (24.0f * 24.0f)).epsilon(0.01));
    water.putBack(kept);
    CHECK(weigh(water) == doctest::Approx(before).epsilon(0.001));
}

TEST_CASE("coarse water runs into what's dug, and is pushed aside")
{
    const WaterSettings settings = { .size = 24.0f, .isSea = false, .soaksIn = false, .fineness = WaterDetail::PLAIN };
    const std::size_t cells = (std::size_t)WaterSurface::countAcross(settings) * (std::size_t)WaterSurface::countAcross(settings);
    WaterSurface water;
    REQUIRE(water.start(settings, std::vector<float>(cells, -0.2f)));
    WaterSurface::Block hole{};
    hole.fill(-1.0f);
    water.setGround({ 4, 4 }, hole);
    run(water, 10.0f);
    const Vector2 middle = water.findPlace(4 * WaterSurface::BLOCK + 8, 4 * WaterSurface::BLOCK + 8);
    CHECK(water.readAt(middle).depth > 0.95f);
    CHECK(water.readAt(middle).depth < 1.03f);
    const WaterSurface::Stir stir = { .at = 20 * water.getAcross() + 20, .rises = 0.1f, .speed = { 1.0f, 0.0f }, .share = 0.5f };
    const double before = weigh(water);
    water.stir({ &stir, 1 });
    run(water, 0.1f);
    CHECK(weigh(water) == doctest::Approx(before + 0.1 * water.getCell() * water.getCell()).epsilon(0.0001));
}

TEST_CASE("a whirlpool comes to rest")
{
    const WaterSettings settings = { .size = 24.0f, .isSea = false, .soaksIn = false, .fineness = WaterDetail::PLAIN };
    const int across = WaterSurface::countAcross(settings);
    const float cell = WaterSurface::findCell(settings);
    std::vector<WaterSurface::Cell> cells((std::size_t)across * (std::size_t)across);
    for (int i = 0; i < across * across; i++)
    {
        const float x = ((float)(i % across) - 0.5f * (float)across) * cell;
        const float z = ((float)(i / across) - 0.5f * (float)across) * cell;
        const float speed = 3.0f * std::exp(-(x * x + z * z));
        cells[(std::size_t)i] = { .depth = 1.0f, .u = -z * speed, .w = x * speed };
    }
    WaterSurface water;
    REQUIRE(water.start(settings, std::vector<float>(cells.size(), -1.0f), cells));
    const auto findFastest = [&water, &cells]()
    {
        REQUIRE(water.readAll(cells));
        return std::accumulate(cells.begin(), cells.end(), 0.0f, [](float most, const WaterSurface::Cell& each) { return std::max({ most, std::abs(each.u), std::abs(each.w) }); });
    };
    CHECK(findFastest() > 1.0f);
    run(water, 15.0f);
    CHECK(findFastest() < 0.75f);
}

TEST_CASE("coarse water is quick to work out")
{
    const WaterSettings settings = { .size = 48.0f, .way = { 1.0f, 0.0f }, .fineness = WaterDetail::PLAIN };
    WaterSurface water;
    REQUIRE(water.start(settings, makeShore(settings, 0.08f)));
    run(water, 1.0f);
    constexpr int STEPS = 240;
    const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    run(water, (float)STEPS / 60.0f);
    const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    MESSAGE("a frame took ", took / STEPS, " ms");
    CHECK(took / STEPS < 60.0);
}

TEST_CASE("Deep water comes to rest however long frames take")
{
    const WaterSettings settings = { .size = 10.0f, .detail = 0.0625f, .isSea = false, .soaksIn = false, .fineness = WaterDetail::PLAIN };
    const float cell = WaterSurface::findCell(settings);
    const int across = WaterSurface::countAcross(settings);
    std::vector<float> ground;
    for (int i = 0; i < across * across; i++)
    {
        const float x = ((float)(i % across) - 0.5f * (float)across) * cell;
        const float z = ((float)(i / across) - 0.5f * (float)across) * cell;
        ground.push_back(-3.0f + (x * x + z * z) * 0.13f);
    }
    float shorter = 0.0f; // Seconds
    float longer = 0.0f;
    SUBCASE("sixty a second, or so")
    {
        shorter = 0.013f;
        longer = 0.0175f;
    }
    SUBCASE("many a second")
    {
        shorter = 0.0045f;
        longer = 0.0082f;
    }
    SUBCASE("some twice as long")
    {
        shorter = 0.0165f;
        longer = 0.0095f;
    }
    WaterSurface water;
    REQUIRE(water.start(settings, ground));
    water.pour({ 1.0f, 0.5f }, 0.05f);
    std::vector<WaterSurface::Cell> cells(ground.size());
    float passed = 0.0f;
    for (int i = 0; i < 5000 && passed < 15.0f; i++)
    {
        const float seconds = i % 3 == 0 ? shorter : longer;
        water.update(seconds);
        passed += seconds;
    }
    REQUIRE(water.readAll(cells));
    float quickest = 0.0f;
    float foamiest = 0.0f;
    for (const WaterSurface::Cell& each : cells)
    {
        quickest = each.depth > 0.3f ? std::max({ quickest, std::abs(each.u), std::abs(each.w) }) : quickest;
        foamiest = std::max(foamiest, each.depth > 0.1f ? each.foam : 0.0f);
    }
    CHECK(quickest < 0.06f);
    CHECK(foamiest < 0.1f);
}

namespace
{
    // A long basin, level with its bed so far below
    WaterSurface& startBasin(WaterSurface& water, float deep)
    {
        const WaterSettings settings = { .size = 32.0f, .detail = 0.25f, .isSea = false, .waveHeight = 0.0f, .soaksIn = false, .roughness = 0.06f, .fineness = WaterDetail::PLAIN };
        const int across = WaterSurface::countAcross(settings);
        REQUIRE(water.start(settings, std::vector<float>((std::size_t)across * (std::size_t)across, -deep)));
        return water;
    }
}

TEST_CASE("water that's still falls asleep, and only wakes around what stirs it")
{
    WaterSurface water;
    startBasin(water, 0.5f);
    CHECK(water.findAwake() == 1.0f);
    run(water, 3.0f);
    CHECK(water.isAsleep());
    const int news = water.getNews();
    run(water, 1.0f);
    CHECK(water.getNews() == news);

    water.pour({ -12.0f, -12.0f }, 0.02f);
    run(water, 0.1f);
    CHECK(water.findAwake() > 0.0f);
    CHECK(water.findAwake() < 0.3f);
    run(water, 0.5f);
    CHECK(water.readAt({ -12.0f, -10.0f }).depth != 0.5f);
    CHECK(water.readAt({ 12.0f, 12.0f }).depth == doctest::Approx(0.5f).epsilon(0.001));
}

TEST_CASE("what's poured into sleeping water spreads over all of it, and none is lost on the way")
{
    WaterSurface water;
    startBasin(water, 0.3f);
    run(water, 3.0f);
    REQUIRE(water.isAsleep());
    const double before = weigh(water);
    for (int i = 0; i < 20; i++)
    {
        water.pour({ -10.0f, 0.0f }, 0.2f, 1.5f);
        run(water, 0.1f);
    }
    run(water, 60.0f);
    CHECK(weigh(water) - before == doctest::Approx(4.0).epsilon(0.005));
    // A metre in every corner of it
    const float expected = (float)(weigh(water) / (32.0 * 32.0));
    for (const Vector2 place : { Vector2{ -15.0f, -15.0f }, Vector2{ 15.0f, -15.0f }, Vector2{ 15.0f, 15.0f }, Vector2{ 0.0f, 0.0f } })
    {
        CHECK(std::abs(water.readAt(place).depth - expected) < 0.015f); // It sloshes for minutes
    }
    MESSAGE("awake after a minute: ", water.findAwake());
}

TEST_CASE("a slow spring raises all of a sleeping pond, not only what's around it")
{
    WaterSurface water;
    startBasin(water, 0.4f);
    run(water, 3.0f);
    water.setSprings({ { .place = { -12.0f, -12.0f }, .radius = 1.0f, .flow = 0.05f } });
    run(water, 80.0f);
    CHECK(weigh(water) == doctest::Approx(32.0 * 32.0 * 0.4 + 0.05 * 80.0).epsilon(0.0002));
    CHECK(water.readAt({ -8.0f, -8.0f }).depth > 0.402f);
    // It goes up and down by a few millimetres, so not just at one moment
    constexpr int MOMENTS = 10;
    float off = 0.0f;
    for (int i = 0; i < MOMENTS; i++)
    {
        run(water, 2.0f);
        off += (water.readAt({ -8.0f, -8.0f }).depth - water.readAt({ 14.0f, 14.0f }).depth) / (float)MOMENTS;
    }
    CHECK(std::abs(off) < 0.006f);
    MESSAGE("off by ", off, ", awake ", water.findAwake());
}

TEST_CASE("puddles that soak away stay awake until they have, and other settings wake a pond")
{
    WaterSettings settings = { .size = 32.0f, .detail = 0.25f, .isSea = false, .waveHeight = 0.0f, .fineness = WaterDetail::PLAIN };
    const int across = WaterSurface::countAcross(settings);
    const std::size_t count = (std::size_t)across * (std::size_t)across;
    WaterSurface water;
    REQUIRE(water.start(settings, std::vector<float>(count, -0.05f), {}, std::vector<WaterSurface::Soil>(count, { 0.005f, 0.0f })));
    run(water, 5.0f);
    CHECK_FALSE(water.isAsleep());
    CHECK(water.readAt({}).depth < 0.03f);
    CHECK(water.readAt({}).depth > 0.0f);
    settings.keepsLevel = true;
    water.suit(settings);
    run(water, 4.0f);
    CHECK(water.isAsleep());
    settings.keepsLevel = false;
    water.suit(settings);
    run(water, 20.0f);
    CHECK(water.readAt({}).depth <= 0.0015f);
}

TEST_CASE("no water is lost where someone stops again and again, however thin it is")
{
    for (const float deep : { 0.01f, 0.04f })
    {
        WaterSurface water;
        startBasin(water, deep);
        run(water, 0.5f);
        const double before = weigh(water);
        WaterSurface::Block flat{};
        flat.fill(-deep);
        WaterSurface::Block legs = flat;
        for (const int cell : { 119, 120, 135, 136 })
        {
            legs[(std::size_t)cell] = 1.7f;
        }
        for (int i = 0; i < 300; i++)
        {
            water.setGround({ 2, 2 }, i % 2 == 0 ? legs : flat);
            run(water, 0.2f);
        }
        CHECK(weigh(water) == doctest::Approx(before).epsilon(0.0005));
        MESSAGE("of ", before * 1000.0, " litres, ", (before - weigh(water)) * 1000.0, " are gone");
    }
}

TEST_CASE("a film of water doesn't go up with ground that jumps, but deeper water does")
{
    for (const float deep : { 0.01f, 0.2f })
    {
        WaterSurface water;
        startBasin(water, deep);
        run(water, 0.5f);
        WaterSurface::Block pillar{};
        pillar.fill(-deep);
        std::fill(pillar.begin() + 64, pillar.begin() + 192, 1.7f);
        water.setGround({ 2, 2 }, pillar);
        run(water, 0.1f);
        const float cell = water.getCell();
        const Vector2 corner = water.findPlace(2 * WaterSurface::BLOCK, 2 * WaterSurface::BLOCK);
        const float over = water.readAt({ corner.x + 8.0f * cell, corner.y + 8.0f * cell }).depth;
        CHECK((over > 0.1f) == (deep > 0.1f));
        CHECK((over <= 0.0f) == (deep < 0.1f));
    }
}

TEST_CASE("a sleeping pond wakes where the ground under it goes, and when it's put back")
{
    WaterSurface water;
    startBasin(water, 0.5f);
    run(water, 1.0f);
    const WaterSurface::Kept kept = water.keep();
    run(water, 3.0f);
    REQUIRE(water.isAsleep());
    WaterSurface::Block hole{};
    hole.fill(-0.9f);
    water.setGround({ 2, 2 }, hole);
    run(water, 0.2f);
    CHECK(water.findAwake() > 0.0f);
    run(water, 30.0f);
    const float cell = water.getCell();
    const Vector2 corner = water.findPlace(2 * WaterSurface::BLOCK, 2 * WaterSurface::BLOCK);
    CHECK(water.readAt({ corner.x + 8.0f * cell, corner.y + 8.0f * cell }).depth > 0.85f);
    CHECK(weigh(water) == doctest::Approx(32.0 * 32.0 * 0.5).epsilon(0.001));
    water.putBack(kept);
    CHECK(water.findAwake() == 1.0f);
}
