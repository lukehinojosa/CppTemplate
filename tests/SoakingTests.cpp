#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <vector>

#include <core/Assert.h>
#include <engine/PaintedGround.h>
#include <engine/WaterSurface.h>
#include <objects/Ground.h>
#include <objects/Spring.h>
#include <objects/Water.h>
#include <objects/World.h>

#include "WaterSoil.h"

// Water that soaks into the ground, runs down drains and goes over into other water
using engine::GroundSurface;
using engine::PaintedGround;
using engine::Vector2;
using engine::WaterDetail;
using engine::WaterSettings;
using engine::WaterSurface;
using objects::Ground;
using objects::Spring;
using objects::Water;
using objects::World;

namespace
{
    const WaterSettings POND = { .size = 24.0f, .isSea = false, .fineness = WaterDetail::PLAIN };

    std::size_t countCells()
    {
        return (std::size_t)WaterSurface::countAcross(POND) * (std::size_t)WaterSurface::countAcross(POND);
    }

    double weigh(WaterSurface& water)
    {
        std::vector<WaterSurface::Cell> cells(countCells());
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

    // How much of a pond half a metre deep is left after a while on such ground
    double findLeft(WaterSurface::Soil soil, Vector2 flow, float seconds)
    {
        WaterSurface water;
        WaterSurface::Cell cell{};
        cell.depth = 0.5f;
        cell.u = flow.x;
        cell.w = flow.y;
        REQUIRE(water.start(POND, std::vector<float>(countCells(), -1.0f), std::vector<WaterSurface::Cell>(countCells(), cell), std::vector<WaterSurface::Soil>(countCells(), soil)));
        const double before = weigh(water);
        run(water, seconds);
        return weigh(water) / before;
    }
}

TEST_CASE("Water stays on rock, and is gone sooner the more the ground under it drinks")
{
    core::resetFailedAsserts();
    CHECK(findLeft({}, {}, 5.0f) == doctest::Approx(1.0).epsilon(0.001));
    const double soil = findLeft({ 0.01f, 0.0f }, {}, 5.0f);
    CHECK(soil == doctest::Approx(0.9).epsilon(0.03));
    CHECK(findLeft({ 0.05f, 0.0f }, {}, 5.0f) < soil - 0.3);
    CHECK(findLeft({ 0.2f, 0.0f }, {}, 5.0f) == doctest::Approx(0.0));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Less of it soaks in where it's fast, when it's told to")
{
    const Vector2 fast = { 1.0f, 0.0f };
    const double usual = findLeft({ 0.1f, 0.0f }, fast, 0.5f);
    const double less = findLeft({ 0.1f, 1.0f }, fast, 0.5f);
    CHECK(1.0 - less < (1.0 - usual) * 0.6);
    CHECK(findLeft({ 0.1f, 1.0f }, {}, 0.5f) == doctest::Approx(findLeft({ 0.1f, 0.0f }, {}, 0.5f)).epsilon(0.01)); // But as much where it stands
}

TEST_CASE("Springs fill water up, drains empty it, and it can be brought back to a level")
{
    core::resetFailedAsserts();
    WaterSurface water;
    REQUIRE(water.start(POND, std::vector<float>(countCells(), -0.5f)));
    const double before = weigh(water);
    water.setSprings({ { .place = { 4.0f, 4.0f }, .radius = 1.0f, .flow = 2.0f } });
    run(water, 3.0f);
    CHECK(weigh(water) == doctest::Approx(before + 6.0).epsilon(0.01));
    water.setSprings({ { .place = { 4.0f, 4.0f }, .radius = 1.0f, .flow = 2.0f }, { .place = { -4.0f, -4.0f }, .radius = 4.0f, .flow = -4.0f } });
    run(water, 3.0f);
    CHECK(weigh(water) == doctest::Approx(before).epsilon(0.01));
    water.setSprings({});
    water.even(0.05f);
    run(water, 2.0f);
    CHECK(weigh(water) == doctest::Approx(before * 1.2).epsilon(0.01));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A pond only begins in the hollow it's in the middle of")
{
    constexpr int ACROSS = 20;
    std::vector<float> ground((std::size_t)ACROSS * ACROSS, 1.0f);
    const auto at = [](int x, int z) { return (std::size_t)z * ACROSS + (std::size_t)x; };
    for (int i = 0; i < 16; i++)
    {
        ground[at(9 + i % 4, 9 + i / 4)] = -2.0f;
        ground[at(1 + i % 4, 1 + i / 4)] = -2.0f;
    }
    using objects::WaterSoil;
    const auto fill = [&ground](float full) { return WaterSoil::fillPond(WaterSoil::findPond(ground, ACROSS), ground, full); };
    CHECK(fill(1.0f)[at(10, 10)].depth == doctest::Approx(2.0f));
    CHECK(fill(1.0f)[at(2, 2)].depth == 0.0f);
    CHECK(fill(1.0f)[at(6, 6)].depth == 0.0f);
    CHECK(fill(0.5f)[at(10, 10)].depth == doctest::Approx(1.0f));
    CHECK(fill(0.0f)[at(10, 10)].depth == 0.0f);
    // It can't stand higher than where it runs off, down to low land that goes on past its square
    for (int i = 0; i < ACROSS * 4; i++)
    {
        ground[at(i % ACROSS, 16 + i / ACROSS)] = -1.5f;
    }
    for (int z = 13; z < 16; z++)
    {
        ground[at(10, z)] = -0.5f;
    }
    CHECK(fill(1.0f)[at(10, 10)].depth == doctest::Approx(1.5f));
    CHECK(fill(1.0f)[at(10, 18)].depth == 0.0f);
    std::fill(ground.begin(), ground.end(), 1.0f);
    CHECK(WaterSoil::findPond(ground, ACROSS).isIn[at(10, 10)] == 0);
}

TEST_CASE("How ground drinks is kept in its file, next to how it's painted")
{
    core::resetFailedAsserts();
    PaintedGround ground(32);
    CHECK(ground.getSoaking({ 2, 2 }) == PaintedGround::Soaking{});
    const core::Data plain = ground.write();
    ground.setSoaking({ 2, 2 }, { .speed = 0.0f });
    ground.setSoaking({ 3, 2 }, { .speed = 6.0f, .calms = 1.0f });
    ground.setSoaking({ 4, 2 }, { .speed = 10000.0f });
    const PaintedGround back = PaintedGround::read(ground.write(), 32);
    CHECK(back == ground);
    REQUIRE(back.getSoaking({ 2, 2 }).speed.has_value());
    CHECK(*back.getSoaking({ 2, 2 }).speed == 0.0f);
    CHECK_FALSE(back.getSoaking({ 2, 2 }).calms.has_value());
    CHECK(back.getSoaking({ 3, 2 }).speed.value_or(0.0f) == doctest::Approx(6.0f).epsilon(0.15));
    CHECK(back.getSoaking({ 3, 2 }).calms.value_or(0.0f) == doctest::Approx(1.0f));
    CHECK(back.getSoaking({ 4, 2 }).speed.value_or(0.0f) == doctest::Approx(PaintedGround::FASTEST_SOAK));
    ground.setSoaking({ 2, 2 }, {});
    ground.setSoaking({ 3, 2 }, {});
    ground.setSoaking({ 4, 2 }, {});
    CHECK(ground.write().write(false) == plain.write(false)); // Nothing of it stays behind
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Each surface drinks at its own speed, unless a place has one of its own")
{
    World world;
    Ground& ground = world.add("Land").add<Ground>();
    ground.size = 32.0f;
    ground.detail = 1.0f;
    ground.onChanged();
    PaintedGround painted(32);
    for (int i = 0; i < 9; i++)
    {
        painted.setShares({ 5 + i % 3, 5 + i / 3 }, { 0.0f, 0.0f, 1.0f, 0.0f, 0.0f });
        painted.setSoaking({ -6 + i % 3, 5 + i / 3 }, { .speed = 0.0f, .calms = 0.0f });
    }
    ground.setPainted(painted);
    CHECK(ground.findSoaking({ 0.0f, 0.0f, 0.0f }, 0.5f).speed == doctest::Approx(ground.soaks[0]));
    CHECK(ground.findSoaking({ 6.0f, 0.0f, 6.0f }, 0.5f).speed == doctest::Approx(ground.soaks[(std::size_t)GroundSurface::ROCK]));
    CHECK(ground.soaks[(std::size_t)GroundSurface::ROCK] == 0.0f);
    CHECK(ground.findSoaking({ -5.0f, 0.0f, 6.0f }, 0.5f).speed == 0.0f);
    CHECK(ground.findSoaking({ -5.0f, 0.0f, 6.0f }, 0.5f).calms == 0.0f);
    CHECK(ground.findSoaking({ 0.0f, 0.0f, 0.0f }, 0.5f).calms == doctest::Approx(0.5f));
}

TEST_CASE("Ponds from before keep their level, and new ones only have what runs in")
{
    World world;
    Water& water = world.add("Pond").add<Water>();
    water.isSea = false;
    CHECK(water.isCounted());
    core::Data written = water.save();
    CHECK_FALSE(written.get("staysFull").getFlag(true));
    core::Data old = core::Data::makeGroup();
    for (std::size_t i = 0; i < written.getCount(); i++)
    {
        written.getName(i) != "staysFull" ? old.set(written.getName(i), written.at(i)) : void();
    }
    Water& before = world.add("Old").add<Water>();
    before.load(old);
    CHECK(before.staysFull);
    CHECK_FALSE(before.isCounted());
    Water& now = world.add("Now").add<Water>();
    now.load(written);
    CHECK_FALSE(now.staysFull);
    core::Data few = core::Data::makeGroup();
    few.set("sea", false);
    now.load(few);
    CHECK_FALSE(now.staysFull);
}

TEST_CASE("A spring belongs to the smallest water around it")
{
    World world;
    Water& large = world.add("Large").add<Water>();
    large.size = 48.0f;
    large.isSea = false;
    Spring& spring = world.add("Spring").add<Spring>();
    spring.getObject().setPosition({ 10.0f, 0.0f, 0.0f });
    CHECK(spring.findWater() == &large);
    objects::GameObject& object = world.add("Small");
    object.setPosition({ 12.0f, 0.0f, 0.0f });
    Water& small = object.add<Water>();
    small.size = 16.0f;
    small.isSea = false;
    CHECK(spring.findWater() == &small);
    spring.getObject().setPosition({ -100.0f, 0.0f, 0.0f });
    CHECK(spring.findWater() == nullptr);
}
