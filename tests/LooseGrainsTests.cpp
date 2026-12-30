#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <thread>
#include <vector>

#include <cyclone/cyclone.h>
#include <cyclone/shapeQueries.h>
#include <engine/Conversions.h>
#include <engine/LooseGrains.h>
#include <engine/LooseSand.h>
#include <engine/PaintedGround.h>
#include <engine/Parallel.h>
#include <engine/RockShapes.h>

// Handfuls of sand that are taken, carried and thrown
using engine::GroundArea;
using engine::GroundSurface;
using engine::LooseGrains;
using engine::LooseSand;
using engine::PaintedGround;
using engine::Vector3;
using State = engine::LooseGrains::State;

namespace
{
    constexpr float STEP = 1.0f / 60.0f;
    constexpr float HANDFUL = 0.002f; // Cubic metres

    struct Beach
    {
        PaintedGround ground = PaintedGround(8);
        LooseSand sand;
        LooseGrains grains;
        std::vector<const cyclone::Collider*> colliders;
        float water = -1000.0f;

        Beach()
        {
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
            sand.lieOn(ground, {});
        }

        void run(float seconds)
        {
            for (int i = 0; i < (int)std::lround(seconds / STEP); i++)
            {
                grains.step(sand, { .colliders = colliders, .findWater = [this](float, float) { return water; } }, STEP);
                sand.step();
            }
        }

        double sum() const { return sand.getCubicMetres() + grains.getCubicMetres(sand); }
    };

    cyclone::ConvexCollider makeStone(Vector3 place, float size)
    {
        const engine::RockSides sides = engine::makeRockSides(3);
        std::vector<cyclone::Vector3> corners;
        for (const Vector3 corner : sides.corners)
        {
            corners.push_back(engine::toCyclone(corner * size));
        }
        cyclone::ConvexCollider stone;
        stone.setShape(corners, sides.sides);
        stone.offset = engine::toCyclone(engine::makeTranslation(place));
        stone.updateInternals();
        return stone;
    }

    float findHighest(const LooseGrains& grains)
    {
        float highest = -1000.0f;
        for (const LooseGrains::Grain& grain : grains.getGrains())
        {
            highest = std::max(highest, grain.place.y);
        }
        return highest;
    }
}

TEST_CASE("a handful of sand leaves a hollow of just its size and becomes a ball")
{
    Beach beach;
    const int number = beach.grains.scoop(beach.sand, {}, HANDFUL);
    REQUIRE(number != 0);
    CHECK(beach.sand.getCubicMetres() == doctest::Approx(-HANDFUL).epsilon(0.01));
    CHECK(std::abs(beach.sum()) < 1.0e-9);
    beach.grains.carry(number, { 0.0f, 1.0f, 0.0f });
    beach.run(0.4f);
    const LooseGrains::Handful* pHandful = beach.grains.findHandful(number);
    REQUIRE(pHandful != nullptr);
    CHECK(pHandful->radius == doctest::Approx(0.078f).epsilon(0.03));
    for (const LooseGrains::Grain& grain : beach.grains.getGrains())
    {
        REQUIRE(distance(grain.place, { 0.0f, 1.0f, 0.0f }) < pHandful->radius * 1.15f);
    }
    CHECK(beach.sand.getHeightAt(0.0f, 0.0f) < -0.02f);
}

TEST_CASE("sand that's dropped goes back into the ground, and none is lost")
{
    Beach beach;
    const int number = beach.grains.scoop(beach.sand, { 1.0f, 0.0f, 1.0f }, HANDFUL);
    beach.grains.carry(number, { -1.0f, 1.0f, 0.0f });
    beach.run(0.5f);
    beach.grains.letGo(number, {});
    CHECK(beach.grains.findHandful(number) == nullptr);
    beach.run(0.3f);
    CHECK(beach.grains.count(State::FREE) > 5000);
    beach.run(2.5f);
    CHECK(beach.grains.getGrains().empty());
    CHECK(std::abs(beach.sum()) < 1.0e-9);
    CHECK(beach.sand.getHeightAt(-1.0f, 0.0f) > 0.02f);
    CHECK(beach.sand.getHeightAt(-1.0f, 0.0f) < 0.1f);
}

TEST_CASE("sand thrown at a rock stops at it and runs down it")
{
    Beach beach;
    const cyclone::ConvexCollider stone = makeStone({ 0.0f, 0.4f, 0.0f }, 1.2f);
    beach.colliders = { &stone };
    const int number = beach.grains.scoop(beach.sand, { 0.0f, 0.0f, 2.0f }, HANDFUL);
    beach.grains.carry(number, { 0.0f, 0.8f, 1.6f });
    beach.run(0.4f);
    beach.grains.letGo(number, { 0.0f, 1.0f, -9.0f });
    float furthest = 10.0f;
    for (int i = 0; i < 30; i++)
    {
        beach.run(STEP);
        for (const LooseGrains::Grain& grain : beach.grains.getGrains())
        {
            const cyclone::SurfacePoint surface = cyclone::ShapeQueries::findNearest(stone, engine::toCyclone(grain.place));
            REQUIRE((float)surface.distance > -0.002f);
            furthest = std::min(furthest, grain.place.z);
        }
    }
    CHECK(furthest > -5.0f);
    const std::size_t half = beach.grains.getGrains().size();
    CHECK(half > 500);
    beach.run(4.0f);
    MESSAGE("half a second after: ", half, ", then ", beach.grains.getGrains().size(), " of them lying ", beach.grains.count(State::LYING));
    CHECK(beach.grains.count(State::FREE) == 0);
    CHECK(beach.grains.getGrains().size() < half);
    CHECK(std::abs(beach.sum()) < 1.0e-9);
}

TEST_CASE("grains wedged between others come to rest too, wherever the handful lands")
{
    for (const int moved : { 15, 16, 21, 25, 36, 39 }) // These used to leave a few that fell and were pushed back for good
    {
        Beach beach;
        cyclone::BoxCollider table({ 0.5f, 0.1f, 0.5f });
        table.offset = engine::toCyclone(engine::makeTranslation({ 0.0f, 0.5f, 0.0f }));
        table.updateInternals();
        beach.colliders = { &table };
        beach.grains.drop(beach.sand, { 0.0007f * (float)moved, 0.72f + 0.0003f * (float)moved, 0.0f }, HANDFUL, {});
        const std::size_t all = beach.grains.getGrains().size();
        beach.run(6.0f);
        CAPTURE(moved);
        CHECK(beach.grains.count(State::FREE) == 0);
        CHECK(beach.grains.getGrains().size() == all);
        beach.run(1.0f); // None of them wakes again
        CHECK(beach.grains.count(State::FREE) == 0);
    }
}

TEST_CASE("sand on a table stays there as a heap until the table is gone")
{
    Beach beach;
    cyclone::BoxCollider table({ 0.5f, 0.1f, 0.5f });
    table.offset = engine::toCyclone(engine::makeTranslation({ 0.0f, 0.5f, 0.0f }));
    table.updateInternals();
    beach.colliders = { &table };
    beach.grains.drop(beach.sand, { 0.0f, 0.72f, 0.0f }, HANDFUL, {});
    const std::size_t all = beach.grains.getGrains().size();
    CHECK(all > 7000);
    beach.run(6.0f); // The last ones may only just have stopped rolling after 4
    MESSAGE("left on it ", beach.grains.getGrains().size(), " of ", all, ", lying ", beach.grains.count(State::LYING), ", as high as ", findHighest(beach.grains) - 0.6f);
    CHECK(beach.grains.getGrains().size() == all);
    CHECK(beach.grains.count(State::FREE) == 0);
    CHECK(findHighest(beach.grains) > 0.63f);
    CHECK(findHighest(beach.grains) < 0.72f);
    beach.colliders.clear();
    beach.sand.pour({ 0, 0 }, 1.0e-6f); // As it only looks again when something is going on
    beach.run(2.0f);
    CHECK(beach.grains.getGrains().empty());
}

TEST_CASE("thrown sand pushes what it hits")
{
    Beach beach;
    cyclone::RigidBody body;
    body.setMass(5);
    cyclone::Matrix3 inertia;
    inertia.setBlockInertiaTensor({ 0.15f, 0.15f, 0.15f }, 5);
    body.setInertiaTensor(inertia);
    body.setPosition({ 0, 1, 0 });
    body.integrate((cyclone::real)0.0001);
    cyclone::BoxCollider crate({ 0.15f, 0.15f, 0.15f }, &body);
    crate.updateInternals();
    beach.colliders = { &crate };
    beach.grains.drop(beach.sand, { 0.0f, 1.0f, 0.4f }, HANDFUL, { 0.0f, 0.0f, -10.0f });
    for (int i = 0; i < 10; i++)
    {
        beach.run(STEP);
        body.integrate((cyclone::real)STEP);
        crate.updateInternals();
    }
    MESSAGE("it moves at ", (float)body.getLinearVelocity().z);
    CHECK((float)body.getLinearVelocity().z < -2.0f);
    CHECK((float)body.getLinearVelocity().z > -4.2f);
}

TEST_CASE("sand sinks slowly in water, and is damp after")
{
    Beach beach;
    beach.water = 1.0f;
    beach.grains.drop(beach.sand, { 0.0f, 1.3f, 0.0f }, 0.0005f, {});
    float splashed = 0.0f;
    for (int i = 0; i < 60; i++)
    {
        beach.run(STEP);
        splashed += beach.grains.getSplash().cubicMetres;
    }
    CHECK(splashed == doctest::Approx(0.0005f).epsilon(0.05));
    CHECK(beach.grains.getGrains().size() > 1000);
    beach.run(9.0f);
    CHECK(beach.grains.getGrains().empty());
}

TEST_CASE("grains go the same way however many threads there are")
{
    const auto throwSome = [](bool isAlone)
    {
        Beach beach;
        const cyclone::ConvexCollider stone = makeStone({ 0.0f, 0.4f, 0.0f }, 1.2f);
        beach.colliders = { &stone };
        beach.grains.drop(beach.sand, { 0.0f, 1.3f, 0.3f }, HANDFUL, { 0.0f, -3.0f, -2.0f });
        const auto go = [&beach]() { beach.run(0.7f); };
        if (isAlone)
        {
            std::thread([&go]()
            {
                engine::runLoopsHere();
                go();
            }).join();
        }
        else
        {
            go();
        }
        return beach.grains.keep().grains;
    };
    const std::vector<LooseGrains::Grain> one = throwSome(true);
    const std::vector<LooseGrains::Grain> many = throwSome(false);
    REQUIRE(one.size() == many.size());
    REQUIRE(!one.empty());
    for (std::size_t i = 0; i < one.size(); i++)
    {
        REQUIRE(distance(one[i].place, many[i].place) == 0.0f);
    }
}

TEST_CASE("a handful of sand hitting a rock is quick to work out")
{
    Beach beach;
    const cyclone::ConvexCollider stone = makeStone({ 0.0f, 0.4f, 0.0f }, 1.2f);
    beach.colliders = { &stone };
    beach.grains.drop(beach.sand, { 0.0f, 1.3f, 0.3f }, HANDFUL, { 0.0f, -3.0f, -2.0f });
    using Clock = std::chrono::steady_clock;
    double longest = 0.0;
    double sum = 0.0;
    for (int i = 0; i < 60; i++)
    {
        const Clock::time_point start = Clock::now();
        beach.grains.step(beach.sand, { .colliders = beach.colliders }, STEP);
        const double took = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
        longest = std::max(longest, took);
        sum += took;
    }
    MESSAGE("a step took ", sum / 60.0, " ms, and ", longest, " at most");
    CHECK(sum / 60.0 < 100.0);
}
