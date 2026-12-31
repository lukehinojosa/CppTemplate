#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <vector>

#include <core/Assert.h>
#include <engine/GroundHollow.h>
#include <engine/RiverCourse.h>
#include <engine/WaterFall.h>
#include <engine/WaterSurface.h>
#include <objects/Body.h>
#include <objects/Ground.h>
#include <objects/Path.h>
#include <objects/Water.h>
#include <objects/World.h>

#include "WaterRiver.h"

// Water that runs down along a path, and into other water
using engine::GroundPath;
using engine::PaintedGround;
using engine::RiverCourse;
using engine::Vector2;
using engine::Vector3;
using engine::WaterSurface;
using objects::Ground;
using objects::Path;
using objects::Water;
using objects::World;

namespace
{
    // Falls towards +x with bumps along the way, down to a hollow at that end
    PaintedGround makeHill(int across, float slope, float bumps, float apart = 1.0f)
    {
        PaintedGround ground(across);
        const engine::GroundArea area = ground.getArea();
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                const float far = (float)x * apart;
                const float hollow = std::clamp((far - 18.0f) / 5.0f, 0.0f, 1.0f) * 1.5f;
                ground.setHeight({ x, z }, 2.0f - slope * far + bumps * std::sin(far * 0.6f) - hollow);
            }
        }
        return ground;
    }

    // From the hill's top to its foot, with a bend
    struct Hill
    {
        World world;
        Ground* pGround = nullptr;
        Water* pRiver = nullptr;
        Path* pPath = nullptr;

        explicit Hill(float slope = 0.04f)
        {
            core::resetFailedAsserts();
            pGround = &world.add("Land").add<Ground>();
            pGround->size = 64.0f;
            pGround->detail = 0.25f;
            pGround->onChanged();
            pGround->setPainted(makeHill(256, slope, 0.1f, 0.25f));
            objects::GameObject& object = world.add("River");
            pPath = &object.add<Path>();
            pPath->points = { { -26.0f, 0.0f, 0.0f }, { -5.0f, 0.0f, 5.0f }, { 14.0f, 0.0f, 0.0f }, { 27.0f, 0.0f, 0.0f } };
            pPath->width = 4.0f;
            pPath->depth = 0.8f;
            pPath->falls = true;
            pRiver = &object.add<Water>();
            pRiver->flow = 1.0f;
            pRiver->detail = 0.25f;
            pGround->followPaths();
        }
        Hill(const Hill&) = delete;
        Hill& operator=(const Hill&) = delete;
        ~Hill() { CHECK(core::getNumFailedAsserts() == 0); }

        Water& addPond(float height)
        {
            objects::GameObject& object = world.add("Pond");
            object.setPosition({ 25.0f, height, 0.0f });
            Water& pond = object.add<Water>();
            pond.size = 24.0f;
            pond.isSea = false;
            return pond;
        }
        void run(float seconds)
        {
            world.isPlaying() ? void() : world.start();
            for (int i = 0; i < (int)std::lround(seconds / 0.02f); i++)
            {
                world.fixedUpdate(0.02f);
                world.update(0.02f, 1.0f);
            }
        }
    };

    // How much goes by, in cubic metres a second
    float measureFlow(const WaterSurface& water, float x)
    {
        float all = 0.0f;
        const int count = (int)std::ceil(62.0f / water.getCell());
        for (int i = 0; i < count; i++)
        {
            const float z = -31.0f + (float)i * water.getCell();
            const WaterSurface::Spot spot = water.readAt({ x, z });
            all += spot.depth * spot.flow.x * water.getCell();
        }
        return all;
    }

    // On average, over all that's wet
    float findFoam(WaterSurface& water)
    {
        std::vector<WaterSurface::Cell> cells((std::size_t)water.getAcross() * (std::size_t)water.getAcross());
        REQUIRE(water.readAll(cells));
        float all = 0.0f;
        float wet = 0.0f;
        for (const WaterSurface::Cell& cell : cells)
        {
            all += cell.depth > 0.02f ? cell.foam : 0.0f;
            wet += cell.depth > 0.02f ? 1.0f : 0.0f;
        }
        return all / std::max(wet, 1.0f);
    }

    double weigh(WaterSurface& water)
    {
        std::vector<WaterSurface::Cell> cells((std::size_t)water.getAcross() * (std::size_t)water.getAcross());
        REQUIRE(water.readAll(cells));
        double all = 0.0;
        std::for_each(cells.begin(), cells.end(), [&all](const WaterSurface::Cell& cell) { all += cell.depth; });
        return all * water.getCell() * water.getCell();
    }

    // By itself, as a world without a window only has still water
    void startRiver(objects::WaterRiver& river, const Ground& land, WaterSurface& water)
    {
        const engine::WaterSettings settings = { .size = river.getSize(), .detail = 0.25f, .isSea = false, .roughness = objects::WaterRiver::ROUGHNESS, .fineness = engine::WaterDetail::PLAIN };
        river.prepare(WaterSurface::countAcross(settings), WaterSurface::findCell(settings));
        std::vector<float> ground;
        const int across = WaterSurface::countAcross(settings);
        for (int i = 0; i < across * across; i++)
        {
            const Vector2 at = Vector2{ (float)(i % across) - 0.5f * (float)(across - 1), (float)(i / across) - 0.5f * (float)(across - 1) } * WaterSurface::findCell(settings);
            const float height = land.getHeight(river.getMiddle() + Vector3{ at.x, 0.0f, at.y }) - river.getMiddle().y;
            ground.push_back(river.wall(i % across, i / across, height));
        }
        REQUIRE(water.start(settings, ground, river.fill(ground)));
        water.setSprings({ river.makeSpring() });
        water.setMouth(river.makeMouth(river.getMouth().y));
    }

    void flowOn(WaterSurface& water, int seconds)
    {
        for (int i = 0; i < seconds * 60; i++)
        {
            water.update(1.0f / 60.0f);
        }
    }
}

TEST_CASE("A river's bed only goes down, and never stands over the land")
{
    core::resetFailedAsserts();
    const PaintedGround land = makeHill(64, 0.01f, 0.4f);
    GroundPath path = { .points = { { -28.0f, 0.0f, 0.0f }, { 28.0f, 0.0f, 3.0f } }, .width = 4.0f, .banks = 3.0f, .depth = 0.0f, .evens = 2.0f, .falls = true, .ragged = 0.0f };
    const engine::GroundWay way = findWay(land, path, 1.0f);
    REQUIRE(way.places.size() > 20);
    for (std::size_t i = 1; i < way.places.size(); i++)
    {
        CHECK(way.places[i].y < way.places[i - 1].y);
    }
    // Another goes across it without damming it
    const GroundPath across = { .points = { { 0.0f, 3.0f, -20.0f }, { 0.0f, 2.0f, 20.0f } }, .width = 4.0f, .banks = 3.0f, .depth = 0.0f, .falls = true, .ragged = 0.0f };
    PaintedGround laid = land;
    std::vector<std::uint8_t> bare((std::size_t)65 * 65);
    layPath(laid, path, way, 1.0f, land.getArea(), bare);
    const float before = laid.getHeight({ 0, 1 });
    layPath(laid, across, findWay(land, across, 1.0f), 1.0f, land.getArea(), bare);
    CHECK(laid.getHeight({ 0, 1 }) <= before);
    CHECK(laid.getHeight({ 0, 10 }) > land.getHeight({ 0, 10 }) + 1.0f);
    path.falls = false;
    CHECK(findWay(land, path, 1.0f) != way);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Rivers are deeper where more flows, slower where it's flat, and stand still before what holds them up")
{
    core::resetFailedAsserts();
    GroundPath path = { .points = { {}, {} }, .width = 6.0f, .depth = 2.0f };
    engine::GroundWay way;
    float height = 10.0f;
    for (int i = 0; i < 100; i++)
    {
        height -= i < 50 ? 0.03f : 0.003f;
        way.places.push_back({ (float)i, height, 0.0f });
    }
    const RiverCourse stream = findCourse(path, way, 1.0f, 1.0f, 0.04f);
    RiverCourse river = findCourse(path, way, 1.0f, 8.0f, 0.04f);
    REQUIRE(river.places.size() == 100);
    const auto deep = [](const RiverCourse& course, std::size_t at) { return course.places[at].level - course.places[at].bed; };
    CHECK(deep(river, 20) > deep(stream, 20) * 2.0f);
    CHECK(deep(river, 80) > deep(river, 20) * 1.5f);
    CHECK(river.places[20].speed > river.places[80].speed);
    for (std::size_t i = 1; i < river.places.size(); i++)
    {
        CHECK(river.places[i].level <= river.places[i - 1].level);
    }
    const RiverCourse::Near near = river.find({ 30.4f, 2.0f }, 3.0f);
    CHECK(near.at == doctest::Approx(30.4f));
    CHECK(near.away == doctest::Approx(2.0f));
    CHECK(river.find({ 30.0f, 4.0f }, 3.0f).at < 0.0f);
    const std::vector<RiverCourse::Near> all = river.findAll({ -5.0f, -5.0f }, 0.5f, 32, 3.0f);
    CHECK(all[20 * 32 + 24].at == doctest::Approx(river.find({ 7.0f, 5.0f }, 3.0f).at));
    CHECK(all[14 * 32 + 25].at == doctest::Approx(7.5f));

    const float high = river.places[60].bed + 3.0f;
    river.holdBack(high);
    CHECK(river.places[90].level == doctest::Approx(high));
    CHECK(river.places[90].speed < 0.6f * river.places[10].speed);
    CHECK(findCourse(path, {}, 1.0f, 1.0f, 0.04f).places.empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("As much water comes out of a river as goes in, and it stays between its banks")
{
    Hill hill;
    objects::WaterRiver river;
    REQUIRE(river.follow(*hill.pRiver));
    REQUIRE(river.isRunning());
    CHECK_FALSE(river.follow(*hill.pRiver)); // Nothing else to do
    WaterSurface water;
    startRiver(river, *hill.pGround, water);
    const double before = weigh(water);
    CHECK(before > 20.0);
    flowOn(water, 60);
    CHECK(weigh(water) == doctest::Approx(before).epsilon(0.2)); // It began about as it goes on
    for (const float x : { -15.0f, -5.0f, 5.0f, 12.0f })
    {
        CHECK(measureFlow(water, x - river.getMiddle().x) == doctest::Approx(1.0f).epsilon(0.15));
    }
    CHECK(water.readAt({ 0.0f, 20.0f }).depth <= 0.0f);
    CHECK(water.readAt({ 0.0f, -15.0f }).depth <= 0.0f);
    CHECK(findFoam(water) < 0.15f);
    const double later = weigh(water);
    flowOn(water, 30);
    CHECK(weigh(water) == doctest::Approx(later).epsilon(0.02));
}

TEST_CASE("A river's end leaves no ridge on the floor of what it runs into")
{
    core::resetFailedAsserts();
    const PaintedGround land = makeHill(256, 0.04f, 0.0f, 0.25f);
    const GroundPath path = { .points = { { -20.0f, 0.0f, 0.0f }, { 25.0f, 0.0f, 0.0f } }, .width = 5.0f, .banks = 3.0f, .depth = 0.9f, .evens = 2.0f, .falls = true, .ragged = 0.0f };
    PaintedGround laid = land;
    std::vector<std::uint8_t> bare((std::size_t)257 * 257);
    layPath(laid, path, findWay(land, path, 0.25f), 0.25f, land.getArea(), bare);
    float highest = -10.0f;
    for (int z = -40; z <= 40; z++)
    {
        for (int x = 88; x <= 127; x++) // From where it's down in the hollow
        {
            highest = std::max(highest, laid.getHeight({ x, z }) - land.getHeight({ x, z }));
        }
    }
    CHECK(highest < 0.2f); // Which evening out its height comes to
    CHECK(laid.getHeight({ 0, 0 }) < land.getHeight({ 0, 0 }) - 0.8f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A river is out of sight everywhere past its mouth")
{
    core::resetFailedAsserts();
    WaterSurface water;
    const engine::WaterSettings settings = { .size = 32.0f, .detail = 0.5f, .isSea = false, .fineness = engine::WaterDetail::PLAIN };
    REQUIRE(water.start(settings, std::vector<float>((std::size_t)64 * 64, -1.0f)));
    water.setMouth({ .place = { 2.0f, 0.0f }, .radius = 3.0f, .way = { 1.0f, 0.0f }, .half = 2.0f });
    float before = 0.0f;
    const int last = (int)((7.0f + 1.5f * water.getCell()) * 10.0f); // Its last cells reach that far
    for (int i = 0; i < last; i++)
    {
        const float x = -2.0f + (float)i * 0.1f;
        const float gone = water.findFaded({ x, 0.0f });
        CHECK(gone >= before);
        CHECK(gone - before < 0.2f);
        before = gone;
    }
    CHECK(before == doctest::Approx(1.0f));
    CHECK(water.findFaded({ -1.5f, 0.0f }) == doctest::Approx(0.0f));

    // And what it runs into is only seen where it isn't
    WaterSurface pond;
    REQUIRE(pond.start(settings, std::vector<float>((std::size_t)64 * 64, -1.0f)));
    pond.setCurrents({ { .place = { 2.0f, 0.0f }, .radius = 3.0f, .speed = { 1.0f, 0.0f }, .way = { 1.0f, 0.0f }, .half = 2.0f } });
    for (int i = 0; i < 89; i++)
    {
        const float x = -0.9f + (float)i * 0.1f;
        CHECK(pond.findCovered({ x, 0.0f }) == doctest::Approx(x < 5.0f ? 1.0f - water.findFaded({ x, 0.0f }) : 0.0f));
    }
    CHECK(pond.findCovered({ 0.0f, 6.0f }) == doctest::Approx(0.0f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A river runs into a pond as high as that, and each place is only in one of them")
{
    Hill hill;
    const Water& pond = hill.addPond(0.9f);
    hill.run(0.1f);
    const objects::WaterRiver& river = hill.pRiver->getRiver();
    REQUIRE(river.isRunning());
    CHECK(river.getInto() == pond.getId());
    CHECK(river.getMouth().y == doctest::Approx(0.9f));
    REQUIRE(pond.listInflows().size() == 1);
    float before = 100.0f;
    int both = 0;
    int none = 0;
    for (int i = 0; i < 112; i++)
    {
        const float x = -24.0f + (float)i * 0.5f;
        const Vector2 at = { x, 0.0f };
        const bool isIn = hill.pRiver->getDepth({ at.x, 0.0f, at.y }) > 0.0f;
        const bool isInPond = pond.getDepth({ at.x, 0.0f, at.y }) > 0.0f;
        both += isIn && isInPond ? 1 : 0;
        none += x > 15.0f && x < 30.0f && !isIn && !isInPond ? 1 : 0;
        if (isIn)
        {
            const float level = hill.pRiver->getSurface({ at.x, 0.0f, at.y });
            CHECK(level <= before + 0.001f);
            CHECK(level >= 0.89f);
            before = level;
        }
    }
    CHECK(both == 0);
    CHECK(none == 0);
    CHECK(pond.getDepth({ 28.0f, 0.0f, 8.0f }) > 0.0f);
    const Water* pOver = Water::findOver(hill.world, river.getMouth() + Vector3{ 2.0f, -0.05f, 0.0f });
    CHECK(pOver == &pond);

    pond.getObject().setPosition({ 25.0f, -20.0f, 0.0f }); // Which leaves nothing to run into
    hill.run(0.1f);
    CHECK(river.isRunning());
    CHECK(river.getInto().isNone());
}

TEST_CASE("A sea goes under a riverbed past its own edges")
{
    Hill hill;
    Water& sea = hill.addPond(0.9f);
    sea.isSea = true;
    hill.run(0.1f);
    const objects::WaterRiver& river = hill.pRiver->getRiver();
    REQUIRE(river.getInto() == sea.getId());
    const std::vector<WaterSurface::Bed> beds = river.listBeds(sea.getObject().getWorldPosition(), sea.size, 5);
    REQUIRE_FALSE(beds.empty());
    CHECK(beds.size() <= 5);
    WaterSurface water;
    const engine::WaterSettings settings = { .size = sea.size, .detail = 0.5f, .fineness = engine::WaterDetail::PLAIN };
    const std::size_t across = (std::size_t)WaterSurface::countAcross(settings);
    REQUIRE(water.start(settings, std::vector<float>(across * across, -1.0f)));
    water.setBeds(beds);
    CHECK(water.findUnder({ -14.0f, 0.0f }, 0.5f) > 3.0f); // Where the river still lies low
    CHECK(water.findUnder({ -14.0f, 15.0f }, 0.5f) <= 0.0f);
    CHECK(water.findUnder({ 14.0f, 0.0f }, 0.5f) <= 0.0f);
}

TEST_CASE("What floats is carried down a river and out into the pond")
{
    Hill hill;
    (void)hill.addPond(0.9f);
    objects::GameObject& object = hill.world.add("Crate");
    object.setPosition({ -20.0f, 3.2f, 1.5f });
    objects::Body& body = object.add<objects::Body>();
    body.fits = false;
    body.size = { 0.4f, 0.2f, 0.4f };
    body.mass = 8.0f;
    hill.run(60.0f);
    const Vector3 place = object.getWorldPosition();
    CHECK(place.x > 12.0f);
    CHECK(place.y < 2.0f);
    CHECK(body.getUnderWater() > 0.0f);
}

TEST_CASE("Rivers are only there with a path that goes over ground")
{
    Hill hill;
    hill.run(0.02f);
    const objects::WaterRiver& river = hill.pRiver->getRiver();
    CHECK(river.isRunning());
    const int version = river.getVersion();
    hill.run(0.1f);
    CHECK(river.getVersion() == version);
    hill.pPath->points[1].z = -6.0f;
    hill.run(0.02f);
    CHECK(river.getVersion() != version);
    hill.pPath->isLoop = true;
    hill.run(0.02f);
    CHECK_FALSE(river.isRunning());
    CHECK(hill.pRiver->getDepth({ 0.0f, -10.0f, 0.0f }) <= 0.0f); // Rather than a pond
    hill.pPath->isLoop = false;
    hill.pRiver->flow = 0.0f;
    hill.run(0.02f);
    CHECK_FALSE(river.isRunning());
    hill.pRiver->flow = 1.0f;
    hill.pPath->points = { { 500.0f, 0.0f, 0.0f }, { 600.0f, 0.0f, 0.0f } };
    hill.run(0.02f);
    CHECK_FALSE(river.isRunning());
    hill.pPath->points = { { -500.0f, 0.0f, 0.0f }, { 10.0f, 0.0f, 0.0f } }; // Only what's on the ground
    hill.run(0.02f);
    CHECK(river.isRunning());
    CHECK(river.getSize() < 70.0f);
}

namespace
{
    // High land with a hollow on it, a cliff at x = 8 and a pond at its foot
    PaintedGround makeCliff(int across, float apart)
    {
        PaintedGround ground(across);
        const engine::GroundArea area = ground.getArea();
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                const Vector2 at = { (float)x * apart, (float)z * apart };
                const float hollow = std::clamp(1.0f - length(at - Vector2{ -16.0f, 0.0f }) / 5.0f, 0.0f, 1.0f) * 3.0f;
                const float high = 6.0f - 0.02f * at.x - std::min(hollow, 1.2f);
                const float pond = length(at - Vector2{ 14.0f, 0.0f }) < 7.0f ? 2.0f : 0.0f;
                ground.setHeight({ x, z }, std::lerp(high, -pond, std::clamp(at.x - 8.0f, 0.0f, 1.0f)));
            }
        }
        return ground;
    }

    GroundPath makeOver()
    {
        return { .points = { { -16.0f, 0.0f, 0.0f }, { -4.0f, 0.0f, 1.0f }, { 4.0f, 0.0f, 0.0f }, { 14.0f, 0.0f, 0.0f } }, .width = 2.0f, .banks = 1.5f, .depth = 0.5f, .evens = 6.0f, .falls = true };
    }

    // From a pond over a cliff into another one
    struct Cliff
    {
        World world;
        Ground* pGround = nullptr;
        Water* pRiver = nullptr;
        Water* pPond = nullptr;

        explicit Cliff(bool hasPond = true)
        {
            core::resetFailedAsserts();
            pGround = &world.add("Land").add<Ground>();
            pGround->size = 48.0f;
            pGround->detail = 0.25f;
            pGround->onChanged();
            pGround->setPainted(makeCliff(192, 0.25f));
            objects::GameObject& object = world.add("River");
            Path& path = object.add<Path>();
            const GroundPath over = makeOver();
            path.points = over.points;
            path.width = over.width;
            path.evens = over.evens;
            path.depth = over.depth;
            path.banks = over.banks;
            path.falls = true;
            pRiver = &object.add<Water>();
            pRiver->flow = 0.6f;
            pRiver->detail = 0.2f;
            pGround->followPaths();
            if (hasPond)
            {
                objects::GameObject& other = world.add("Pond");
                other.setPosition({ 14.0f, -0.4f, 0.0f });
                pPond = &other.add<Water>();
                pPond->size = 16.0f;
                pPond->isSea = false;
            }
        }
        Cliff(const Cliff&) = delete;
        Cliff& operator=(const Cliff&) = delete;
        ~Cliff() { CHECK(core::getNumFailedAsserts() == 0); }

        void run(float seconds)
        {
            world.isPlaying() ? void() : world.start();
            for (int i = 0; i < (int)std::lround(seconds / 0.02f); i++)
            {
                world.fixedUpdate(0.02f);
                world.update(0.02f, 1.0f);
            }
        }
    };
}

TEST_CASE("Water stands in a hollow up to its lowest edge")
{
    core::resetFailedAsserts();
    const PaintedGround land = makeCliff(192, 0.25f);
    const float brim = engine::findBrim(land, { -64, 0 });
    CHECK(brim > land.getHeight({ -64, 0 }) + 0.8f);
    CHECK(brim < 6.4f);
    CHECK(engine::findBrim(land, { 0, 0 }) == doctest::Approx(land.getHeight({ 0, 0 }))); // On a slope there's none
    const engine::GroundHollow hollow = engine::fillHollow(land, { -64, 0 }, brim);
    CHECK(hollow.has({ -64, 0 }));
    CHECK(hollow.has({ -64, 12 }));
    CHECK_FALSE(hollow.has({ 0, 0 }));
    CHECK(engine::fillHollow(land, { 0, 0 }, 1.0f).area.isEmpty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A bed that begins in a hollow starts at its edge, and ends where the land drops away")
{
    core::resetFailedAsserts();
    const PaintedGround land = makeCliff(192, 0.25f);
    const GroundPath path = makeOver();
    const engine::GroundWay way = engine::findWay(land, path, 0.25f);
    CHECK(way.isFromHollow);
    CHECK(way.places.front().x * 0.25f > -14.0f);
    CHECK(way.places.front().y == doctest::Approx(way.brim).epsilon(0.02));
    REQUIRE(way.lip > 0);
    CHECK(way.places[(std::size_t)way.lip].x * 0.25f == doctest::Approx(8.0f).epsilon(0.05));
    CHECK(way.places[(std::size_t)way.lip].y > 5.0f);
    PaintedGround laid = land;
    std::vector<std::uint8_t> bare((std::size_t)(land.getAcross() + 1) * (std::size_t)(land.getAcross() + 1), 0);
    engine::layPath(laid, path, way, 0.25f, land.getArea(), bare);
    for (int z = -10; z <= 10; z++)
    {
        for (int x = 28; x <= 80; x++)
        {
            CHECK(laid.getHeight({ x, z }) <= land.getHeight({ x, z }) + 0.003f); // Nothing sticks out over the edge
        }
    }
    CHECK(laid.getHeight({ 31, 0 }) < land.getHeight({ 31, 0 }) - 0.3f);
    CHECK(laid.getHeight({ -64, 0 }) == doctest::Approx(land.getHeight({ -64, 0 }))); // And the hollow stays as it is
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("A river falls from a cliff into the pond at its foot")
{
    Cliff cliff;
    cliff.run(6.0f);
    const objects::WaterRiver& river = cliff.pRiver->getRiver();
    REQUIRE(river.isFalling());
    const objects::WaterRiver::Fall& fall = river.getFall();
    CHECK(fall.onto == cliff.pPond->getId());
    CHECK(river.getInto().isNone());
    CHECK(fall.lip.x == doctest::Approx(8.0f).epsilon(0.05));
    CHECK(fall.down == doctest::Approx(fall.lip.y + 0.4f).epsilon(0.02));
    CHECK(fall.speed > 1.0f);
    // The hollow is full, the river runs, and nothing under the edge is in it
    float level = 0.0f;
    CHECK(cliff.pRiver->findStill({ -16.0f, 5.5f, 0.0f }, level));
    CHECK(level == doctest::Approx(6.08f).epsilon(0.01));
    CHECK(cliff.pRiver->findStill({ 2.0f, 5.5f, 0.2f }, level));
    CHECK_FALSE((cliff.pRiver->findStill({ 9.5f, 0.0f, 0.0f }, level) && level > 1.0f));
    CHECK(river.owns({ 2.0f, 5.5f, 0.0f }));
    CHECK_FALSE(river.owns({ 12.0f, fall.lip.y - fall.down - 0.5f, 3.0f })); // Not the pond's floor, even if some got down there
}

TEST_CASE("As much water goes over a cliff as its river has, and its hollow stays full")
{
    Cliff cliff;
    objects::WaterRiver river;
    REQUIRE(river.follow(*cliff.pRiver));
    REQUIRE(river.isFalling());
    WaterSurface water;
    startRiver(river, *cliff.pGround, water);
    const double before = weigh(water);
    CHECK(before > 25.0);
    flowOn(water, 60);
    CHECK(weigh(water) == doctest::Approx(before).epsilon(0.15));
    const Vector3 middle = river.getMiddle();
    const Vector2 lip = { river.getFall().lip.x - middle.x, river.getFall().lip.z - middle.z };
    CHECK(measureFlow(water, lip.x - 2.0f) == doctest::Approx(0.6f).epsilon(0.2));
    CHECK(measureFlow(water, lip.x) == doctest::Approx(0.6f).epsilon(0.25));
    CHECK(water.readAt(lip).flow.x > 0.8f);
    CHECK(water.readAt({ -16.0f - middle.x, -middle.z }).depth > 1.0f);
    // Seen up to the edge, and gone a little way past it, where the falling water takes over
    CHECK(water.findFaded(lip) == doctest::Approx(0.0f));
    CHECK(water.findFaded(lip + Vector2{ river.makeMouth(0.0f).seen, 0.0f }) == doctest::Approx(1.0f));
}

TEST_CASE("Falling water comes down where its speed takes it")
{
    core::resetFailedAsserts();
    const engine::WaterFall::Shape shape = { .lip = { 1.0f, 10.0f, 2.0f }, .way = { 0.0f, 1.0f }, .half = 2.0f, .speed = 3.0f, .down = 4.905f };
    CHECK(engine::WaterFall::findSeconds(shape) == doctest::Approx(1.0f));
    const Vector3 middle = engine::WaterFall::findLanding(shape, 0.0f);
    CHECK(middle.x == doctest::Approx(1.0f));
    CHECK(middle.y == doctest::Approx(5.095f));
    CHECK(middle.z == doctest::Approx(5.0f));
    const Vector3 side = engine::WaterFall::findLanding(shape, 1.0f);
    CHECK(side.x == doctest::Approx(-1.0f));
    CHECK(side.z < middle.z); // Slower along its banks
    CHECK(engine::WaterFall::findLandingSpeed(shape) == doctest::Approx(std::sqrt(9.0f + 9.81f * 9.81f)));
    CHECK(engine::WaterFall::findAmount(shape) == doctest::Approx(1.2f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Without water at a cliff's foot a river falls on the ground there")
{
    Cliff cliff(false);
    cliff.run(1.0f);
    const objects::WaterRiver& river = cliff.pRiver->getRiver();
    REQUIRE(river.isFalling());
    CHECK(river.getFall().onto.isNone());
    CHECK(river.getFall().down > 6.0f);
}
