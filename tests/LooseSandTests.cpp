#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <map>
#include <memory>
#include <numbers>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <cyclone/cyclone.h>
#include <engine/Conversions.h>
#include <engine/LooseGrains.h>
#include <engine/LooseSand.h>
#include <engine/PaintedGround.h>
#include <engine/Parallel.h>
#include <engine/RockShapes.h>
#include <engine/SandBodies.h>
#include <engine/SandFeet.h>
#include <engine/SandMesh.h>
#include <engine/Skeleton.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Ground.h>
#include <objects/Lifter.h>
#include <objects/Rewinder.h>
#include <objects/Shape.h>
#include <objects/World.h>

// Sand that's dug, heaped up and pushed, and what lies in it
using engine::GroundArea;
using engine::GroundPoint;
using engine::GroundSurface;
using engine::LooseSand;
using engine::PaintedGround;
using engine::SandBodies;
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::GameObject;
using objects::Ground;
using objects::World;

namespace
{
    constexpr double SMALLEST = 1.0e-6; // Cubic metres that rounding can make of a whole pit

    PaintedGround makeBeach(int across, float slope = 0.0f)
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
                ground.setHeight({ x, z }, (float)x * slope);
            }
        }
        return ground;
    }

    void run(LooseSand& sand, float seconds)
    {
        for (int i = 0; i < (int)std::lround(seconds * 60.0f); i++)
        {
            sand.step();
        }
    }

    // Gives what came out
    float digPit(LooseSand& sand, GroundPoint middle, float radius, float depth)
    {
        const int reach = (int)std::ceil(radius / sand.getCell());
        float dug = 0.0f;
        for (int z = -reach; z <= reach; z++)
        {
            for (int x = -reach; x <= reach; x++)
            {
                const float away = std::hypot((float)x, (float)z) * sand.getCell() / radius;
                dug += away < 1.0f ? sand.dig({ middle.x + x, middle.z + z }, depth * std::sqrt(1.0f - away * away)) : 0.0f;
            }
        }
        return dug;
    }

    // How much more there is than the ground alone has, counted point by point
    double measure(const LooseSand& sand)
    {
        double sum = 0.0;
        LooseSand::Heights heights{};
        LooseSand::Heights ground{};
        for (std::size_t i = 0; i < sand.getTileCount(); i++)
        {
            sand.readAround(i, heights);
            sand.readGround(i, ground);
            for (int j = 0; j < LooseSand::TILE * LooseSand::TILE; j++)
            {
                const std::size_t at = (std::size_t)((j / LooseSand::TILE + 1) * LooseSand::AROUND + j % LooseSand::TILE + 1);
                sum += (double)heights[at] - (double)ground[at];
            }
        }
        return sum * (double)sand.getCell() * (double)sand.getCell();
    }

    float findSteepest(const LooseSand& sand, GroundPoint middle, int reach)
    {
        float steepest = 0.0f;
        for (int z = -reach; z < reach; z++)
        {
            for (int x = -reach; x < reach; x++)
            {
                const float here = sand.getHeight({ middle.x + x, middle.z + z });
                const float right = sand.getHeight({ middle.x + x + 1, middle.z + z });
                const float below = sand.getHeight({ middle.x + x, middle.z + z + 1 });
                steepest = std::max({ steepest, std::abs(right - here), std::abs(below - here) });
            }
        }
        return std::atan(steepest / sand.getCell()) * 180.0f / std::numbers::pi_v<float>;
    }

    std::vector<float> readAll(const LooseSand& sand, int reach)
    {
        std::vector<float> all;
        for (int i = 0; i < reach * reach * 4; i++)
        {
            all.push_back(sand.getHeight({ i % (reach * 2) - reach, i / (reach * 2) - reach }));
        }
        return all;
    }
}

TEST_CASE("sand that nobody touched is just the ground")
{
    const PaintedGround ground = makeBeach(16, 0.25f);
    LooseSand sand;
    sand.lieOn(ground, {});
    run(sand, 0.5f);
    CHECK(sand.getTileCount() == 0);
    CHECK(sand.countMoving() == 0);
    CHECK(sand.getHeightAt(1.5f, 0.3f) == doctest::Approx(0.375f).epsilon(0.001));
    CHECK(sand.isLoose({ 5, 5 }));
}

TEST_CASE("a pit in dry sand closes to a slope, and nothing is lost")
{
    const PaintedGround ground = makeBeach(16);
    LooseSand sand;
    sand.lieOn(ground, { .dampFrom = 2.0f });
    const float dug = digPit(sand, { 0, 0 }, 0.5f, 0.4f);
    CHECK(findSteepest(sand, { 0, 0 }, 32) > 50.0f);
    CHECK(measure(sand) == doctest::Approx(-(double)dug).epsilon(0.001));
    run(sand, 4.0f);
    CHECK(sand.countMoving() == 0);
    CHECK(findSteepest(sand, { 0, 0 }, 48) < 38.0f);
    CHECK(std::abs(measure(sand) - sand.getCubicMetres()) < SMALLEST);
    CHECK(sand.getHeight({ 0, 0 }) < -0.1f);
    CHECK(sand.getHeight({ 17, 0 }) < -0.005f); // Its edge fell in
    CHECK(sand.getMoved() > 0.0);
}

TEST_CASE("damp sand keeps steep walls")
{
    const PaintedGround ground = makeBeach(16);
    LooseSand sand;
    sand.lieOn(ground, { .dampFrom = 0.02f });
    digPit(sand, { 0, 0 }, 0.5f, 0.5f);
    run(sand, 4.0f);
    CHECK(sand.countMoving() == 0);
    CHECK(findSteepest(sand, { 0, 0 }, 32) > 50.0f);
    CHECK(sand.getDamp({ 0, 0 }) > 0.5f);
    CHECK(sand.getDamp({ 40, 40 }) == doctest::Approx(0.0f));
}

TEST_CASE("sand that's poured makes a heap with an even slope")
{
    const PaintedGround ground = makeBeach(16);
    LooseSand sand;
    sand.lieOn(ground, {});
    for (int i = 0; i < 100; i++)
    {
        sand.pour({ i % 3, 3 }, 0.001f);
        sand.step();
    }
    run(sand, 4.0f);
    CHECK(sand.getCubicMetres() == doctest::Approx(0.1).epsilon(0.001));
    CHECK(std::abs(measure(sand) - 0.1) < 0.0001);
    CHECK(sand.getHeight({ 1, 3 }) > 0.2f);
    CHECK(findSteepest(sand, { 0, 0 }, 40) < 38.0f);
    CHECK(sand.countMoving() == 0);
}

TEST_CASE("sand goes over the edge of one tile into the next, just as within it")
{
    const PaintedGround ground = makeBeach(16);
    LooseSand inside;
    LooseSand across;
    inside.lieOn(ground, { .dampFrom = 1.0f });
    across.lieOn(ground, { .dampFrom = 1.0f });
    inside.pour({ 16, 16 }, 0.03f);
    across.pour({ 32, 32 }, 0.03f); // Right where four meet
    run(inside, 4.0f);
    run(across, 4.0f);
    CHECK(across.getTileCount() >= 4);
    CHECK(std::abs(measure(across) - 0.03) < 0.0001);
    for (int i = -8; i <= 8; i++) // Not exactly, as sand differs a little from place to place
    {
        CHECK(std::abs(across.getHeight({ 32 + i, 32 }) - inside.getHeight({ 16 + i, 16 })) < 0.02f);
    }
}

TEST_CASE("sand slides the same however many threads there are")
{
    const PaintedGround ground = makeBeach(16, 0.1f);
    std::vector<float> alone;
    std::vector<float> together;
    const auto work = [&ground](std::vector<float>& all)
    {
        LooseSand sand;
        sand.lieOn(ground, {});
        digPit(sand, { 3, -5 }, 0.9f, 0.7f);
        run(sand, 1.0f);
        all = readAll(sand, 64);
    };
    std::thread single([&work, &alone]()
    {
        engine::runLoopsHere();
        work(alone);
    });
    single.join();
    work(together);
    CHECK(alone == together);
}

TEST_CASE("nothing digs deeper than sand goes, nor where there's none")
{
    PaintedGround ground = makeBeach(16);
    PaintedGround::Shares path{};
    path[(std::size_t)GroundSurface::ROCK] = 1.0f;
    for (int i = -8; i <= 8; i++)
    {
        ground.setShares({ 2, i }, path);
    }
    LooseSand sand;
    sand.lieOn(ground, { .depth = 0.3f });
    CHECK(sand.dig({ 0, 0 }, 5.0f) > 0.0f);
    CHECK(sand.getHeight({ 0, 0 }) == doctest::Approx(-0.3f).epsilon(0.001));
    CHECK(sand.dig({ 0, 0 }, 1.0f) == doctest::Approx(0.0f));
    CHECK_FALSE(sand.isLoose({ 2 * 32, 0 }));
    CHECK(sand.dig({ 2 * 32, 0 }, 1.0f) == doctest::Approx(0.0f));
    digPit(sand, { 28, 0 }, 0.5f, 0.3f);
    run(sand, 3.0f);
    CHECK(sand.getHeight({ 40, 0 }) == doctest::Approx(0.0f));
    CHECK(std::abs(measure(sand) - sand.getCubicMetres()) < SMALLEST);
}

TEST_CASE("sand under something is pushed out from under it, and stays out")
{
    const PaintedGround ground = makeBeach(16);
    LooseSand sand;
    sand.lieOn(ground, {});
    const auto stand = [&sand]()
    {
        sand.startCovers();
        for (int i = 0; i < 21 * 21; i++)
        {
            sand.cover({ i % 21 - 10, i / 21 - 10 }, -0.1f);
        }
    };
    stand();
    float pushed = 0.0f;
    for (int i = 0; i < 21 * 21; i++)
    {
        const GroundPoint point = { i % 21 - 10, i / 21 - 10 };
        pushed += sand.pushOut(point, { (float)point.x, (float)point.z });
    }
    CHECK(pushed == doctest::Approx(21 * 21 * 0.1f / (32.0f * 32.0f)).epsilon(0.01));
    for (int i = 0; i < 240; i++)
    {
        stand();
        sand.step();
    }
    CHECK(sand.countMoving() == 0);
    CHECK(sand.getHeight({ 0, 0 }) <= -0.0999f);
    CHECK(sand.getHeight({ 12, 0 }) > 0.02f); // The ridge around it
    CHECK(std::abs(measure(sand)) < SMALLEST);
    const float ridge = sand.getHeight({ 12, 0 });
    run(sand, 0.1f);
    sand.startCovers();
    run(sand, 3.0f);
    CHECK(sand.getHeight({ 12, 0 }) <= ridge);
    CHECK(std::abs(measure(sand)) < SMALLEST);
}

TEST_CASE("sand goes back to how it was kept, and only what changed is kept again")
{
    const PaintedGround ground = makeBeach(16);
    LooseSand sand;
    sand.lieOn(ground, {});
    digPit(sand, { 0, 0 }, 0.6f, 0.5f);
    run(sand, 0.1f);
    const std::vector<float> before = readAll(sand, 64);
    const LooseSand::Kept kept = sand.keep();
    run(sand, 1.0f);
    const std::vector<float> after = readAll(sand, 64);
    CHECK(before != after);
    sand.putBack(kept);
    CHECK(readAll(sand, 64) == before);
    run(sand, 1.0f);
    CHECK(readAll(sand, 64) == after); // The very same again
}

TEST_CASE("sand is smooth again where the ground under it was changed")
{
    PaintedGround ground = makeBeach(16);
    LooseSand sand;
    sand.lieOn(ground, {});
    digPit(sand, { 0, 0 }, 0.3f, 0.3f);
    digPit(sand, { 160, 0 }, 0.3f, 0.3f);
    ground.setHeight({ 0, 0 }, 1.0f);
    sand.smoothen({ { -1, -1 }, { 1, 1 } });
    CHECK(sand.getHeightAt(0.0f, 0.0f) == doctest::Approx(1.0f));
    CHECK(sand.getHeightAt(5.0f, 0.0f) < -0.2f);
}

TEST_CASE("sand has about the same points on coarse ground and fine")
{
    const PaintedGround ground = makeBeach(16);
    for (const float apart : { 0.25f, 0.5f, 1.0f, 2.0f, 4.0f })
    {
        LooseSand sand;
        sand.lieOn(ground, { .apart = apart });
        CHECK(sand.getCell() == doctest::Approx(std::max(apart / 64.0f, 1.0f / 32.0f)));
        const float dug = digPit(sand, { 0, 0 }, 0.4f, 0.3f);
        run(sand, 3.0f);
        CHECK(dug > 0.0f);
        CHECK(std::abs(measure(sand) - sand.getCubicMetres()) < SMALLEST * 4.0);
        CHECK(sand.isTiled({ 0, 0 }));
        CHECK_FALSE(sand.isTiled({ 6, 6 }));
    }
}

namespace
{
    // Something loose on a beach
    struct Thing
    {
        cyclone::RigidBody body;
        std::unique_ptr<cyclone::Collider> pCollider;
    };

    class Beach
    {
    public:
        explicit Beach(const PaintedGround& ground, const engine::SandSettings& settings = {}) { sand.lieOn(ground, settings); }

        Thing& add(std::unique_ptr<cyclone::Collider> pCollider, const cyclone::Matrix3& inertia, float mass, Vector3 at)
        {
            Thing& thing = *things.emplace_back(std::make_unique<Thing>());
            thing.pCollider = std::move(pCollider);
            thing.pCollider->pBody = &thing.body;
            thing.pCollider->touches &= ~engine::SAND_LAYER;
            thing.body.setMass((cyclone::real)mass);
            thing.body.setInertiaTensor(inertia);
            thing.body.setPosition(engine::toCyclone(at));
            thing.pCollider->updateInternals();
            physics.bodies.push_back(&thing.body);
            physics.colliders.push_back(thing.pCollider.get());
            return thing;
        }

        // As heavy as stone
        Thing& addBoulder(float radius, Vector3 at)
        {
            const float mass = 2600.0f * 4.18879f * radius * radius * radius;
            const cyclone::real spin = (cyclone::real)(0.4f * mass * radius * radius);
            cyclone::Matrix3 inertia;
            inertia.setDiagonal(spin, spin, spin);
            return add(std::make_unique<cyclone::SphereCollider>((cyclone::real)radius), inertia, mass, at);
        }

        Thing& addCrate(Vector3 half, float mass, Vector3 at)
        {
            cyclone::Matrix3 inertia;
            inertia.setBlockInertiaTensor(engine::toCyclone(half), (cyclone::real)mass);
            return add(std::make_unique<cyclone::BoxCollider>(engine::toCyclone(half)), inertia, mass, at);
        }

        void run(float seconds)
        {
            constexpr float STEP = 1.0f / 60.0f;
            for (int i = 0; i < (int)std::lround(seconds / STEP); i++)
            {
                bodies.step(sand, physics, {}, 1.0f, STEP);
                sand.step();
                physics.runPhysics((cyclone::real)STEP);
            }
        }

        LooseSand sand;
        SandBodies bodies;
        cyclone::World physics;
        std::vector<std::unique_ptr<Thing>> things;
    };
}

TEST_CASE("how high up a shape begins and ends is where a line down and up would meet it")
{
    std::vector<std::unique_ptr<cyclone::Collider>> shapes;
    shapes.push_back(std::make_unique<cyclone::SphereCollider>((cyclone::real)0.7));
    shapes.push_back(std::make_unique<cyclone::BoxCollider>(cyclone::Vector3((cyclone::real)0.3, (cyclone::real)0.6, (cyclone::real)0.9)));
    shapes.push_back(std::make_unique<cyclone::CapsuleCollider>((cyclone::real)0.3, (cyclone::real)0.6));
    shapes.push_back(std::make_unique<cyclone::ConvexCollider>(cyclone::ConvexCollider::wedge(cyclone::Vector3((cyclone::real)0.7, (cyclone::real)0.4, (cyclone::real)0.5))));
    int hits = 0;
    for (std::size_t i = 0; i < shapes.size() * 3; i++)
    {
        cyclone::Collider& shape = *shapes[i % shapes.size()];
        const float turn = (float)(i / shapes.size()) * 0.8f;
        shape.offset = engine::toCyclone(engine::makeRotation(engine::fromEuler(turn, turn * 0.4f, turn * 1.7f)) * engine::makeTranslation({ 2.0f, 1.0f, -3.0f }));
        shape.updateInternals();
        cyclone::ShapeColumns columns;
        columns.set(shape);
        for (int j = 0; j < 21 * 21; j++)
        {
            const cyclone::real x = (cyclone::real)(2.0f + (float)(j % 21 - 10) * 0.117f);
            const cyclone::real z = (cyclone::real)(-3.0f + (float)(j / 21 - 10) * 0.117f);
            const cyclone::ShapeColumns::Column column = columns.find(x, z);
            const cyclone::ShapeHit up = cyclone::ShapeQueries::castRay(shape, { x, -9, z }, { 0, 1, 0 }, 100);
            const cyclone::ShapeHit down = cyclone::ShapeQueries::castRay(shape, { x, 11, z }, { 0, -1, 0 }, 100);
            REQUIRE(column.isHit == up.isHit);
            if (column.isHit)
            {
                CHECK((double)column.lowest == doctest::Approx((double)up.distance - 9.0).epsilon(0.001));
                CHECK((double)column.highest == doctest::Approx(11.0 - (double)down.distance).epsilon(0.001));
                hits++;
            }
        }
    }
    CHECK(hits > 500);
}

TEST_CASE("a dozen boulders in one heap come to rest in the sand, and are quick to work out")
{
    const PaintedGround ground = makeBeach(16);
    Beach beach(ground);
    for (int i = 0; i < 12; i++)
    {
        beach.addBoulder(0.35f + 0.02f * (float)i, { (float)(i % 3 - 1) * 0.7f, 1.0f + 0.8f * (float)(i / 3), (float)(i % 2) * 0.6f });
    }
    double most = 0.0;
    double all = 0.0;
    constexpr int STEPS = 300;
    for (int i = 0; i < STEPS; i++)
    {
        const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        beach.bodies.step(beach.sand, beach.physics, {}, 1.0f, 1.0f / 60.0f);
        const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        most = std::max(most, took);
        all += took;
        beach.sand.step();
        beach.physics.runPhysics((cyclone::real)(1.0 / 60.0));
    }
    MESSAGE("a step took ", all / STEPS, " ms, and ", most, " at most");
    for (const std::unique_ptr<Thing>& pThing : beach.things)
    {
        CHECK((float)pThing->body.getPosition().y > -0.6f);
        CHECK((float)pThing->body.getLinearVelocity().magnitude() < 0.3f);
    }
}

TEST_CASE("a boulder dropped on sand sinks in some way, throws up a rim and rests")
{
    const PaintedGround ground = makeBeach(16);
    Beach beach(ground);
    const Thing& boulder = beach.addBoulder(0.5f, { 0.1f, 1.5f, 0.0f });
    beach.run(6.0f);
    const float sunk = 0.5f - (float)boulder.body.getPosition().y;
    CHECK(sunk > 0.25f);
    CHECK(sunk < 0.45f);
    CHECK((float)boulder.body.getPosition().x == doctest::Approx(0.1f).epsilon(0.05)); // It didn't bounce aside
    CHECK_FALSE(boulder.body.isAwake());
    CHECK(beach.sand.countMoving() == 0);
    CHECK(beach.bodies.count() == 1);
    CHECK(std::abs(measure(beach.sand)) < SMALLEST);
    float rim = 0.0f;
    for (int i = 0; i < 40; i++)
    {
        rim = std::max(rim, beach.sand.getHeight({ i, 0 }));
    }
    CHECK(rim > 0.08f);
}

TEST_CASE("what's only close above low ground doesn't touch the sand there")
{
    PaintedGround ground = makeBeach(16);
    const GroundArea area = ground.getArea();
    for (int z = area.lowest.z; z <= area.highest.z; z++)
    {
        for (int x = area.lowest.x; x <= area.highest.x; x++)
        {
            ground.setHeight({ x, z }, -2.0f);
        }
    }
    Beach beach(ground);
    const Thing& ball = beach.addBoulder(0.4f, { 0.0f, -1.5f, 0.0f });
    beach.run(0.05f);
    CHECK((float)ball.body.getPosition().y > -1.6f);
    CHECK(beach.sand.getHeight({ 0, 0 }) == doctest::Approx(-2.0f).epsilon(0.0001));
    CHECK(beach.sand.getMoved() <= 0.0);
}

TEST_CASE("a crate lies flat on sand, barely in it")
{
    const PaintedGround ground = makeBeach(16);
    Beach beach(ground);
    const Thing& crate = beach.addCrate({ 0.3f, 0.3f, 0.3f }, 30.0f, { 0.0f, 0.8f, 0.0f });
    beach.run(3.0f);
    CHECK((float)crate.body.getPosition().y == doctest::Approx(0.29f).epsilon(0.06));
    CHECK((float)crate.body.getDirectionInWorldSpace({ 0, 1, 0 }).y > 0.98f);
    CHECK_FALSE(crate.body.isAwake());
}

TEST_CASE("something fast ploughs a furrow with more sand ahead of it, and stops")
{
    const PaintedGround ground = makeBeach(16);
    Beach beach(ground);
    Thing& boulder = beach.addBoulder(0.4f, { -2.0f, 0.6f, 0.0f });
    boulder.body.setLinearVelocity({ 4, 0, 0 });
    beach.run(6.0f);
    const float x = (float)boulder.body.getPosition().x;
    CHECK(x > -1.7f);
    CHECK(x < 4.0f);
    CHECK_FALSE(boulder.body.isAwake());
    const int middle = beach.sand.findPoint(x, 0.0f).x;
    float ahead = 0.0f;
    float behind = 0.0f;
    for (int i = 8; i < 32; i++)
    {
        ahead = std::max(ahead, beach.sand.getHeight({ middle + i, 0 }));
        behind = std::max(behind, beach.sand.getHeight({ middle - i, 0 }));
    }
    CHECK(ahead > behind);
}

TEST_CASE("something wakes up when the sand under it is dug away, and nothing sinks through firm ground")
{
    const PaintedGround ground = makeBeach(16);
    Beach beach(ground, { .depth = 0.3f });
    const Thing& crate = beach.addCrate({ 0.2f, 0.2f, 0.2f }, 20.0f, { 0.0f, 0.4f, 0.0f });
    beach.run(3.0f);
    REQUIRE_FALSE(crate.body.isAwake());
    digPit(beach.sand, { 0, 0 }, 0.8f, 1.0f);
    beach.run(0.1f);
    CHECK(crate.body.isAwake());
    beach.run(3.0f);
    CHECK((float)crate.body.getPosition().y < 0.1f);
    const Thing& heavy = beach.addCrate({ 0.1f, 0.5f, 0.1f }, 4000.0f, { 3.0f, 0.8f, 0.0f });
    beach.run(3.0f);
    CHECK((float)cyclone::ShapeQueries::findBottom(*heavy.pCollider) > -0.32f);
}

TEST_CASE("sand that nothing moves on costs nothing more")
{
    const PaintedGround ground = makeBeach(16);
    Beach beach(ground);
    beach.addBoulder(0.4f, { 0.0f, 0.8f, 0.0f });
    beach.run(6.0f);
    const int version = beach.sand.getVersion();
    const float height = beach.sand.getHeight({ 15, 0 });
    beach.run(1.0f);
    CHECK(beach.sand.getVersion() == version);
    CHECK(beach.sand.getHeight({ 15, 0 }) == height);
}

namespace
{
    void run(World& world, float seconds)
    {
        constexpr float STEP = 1.0f / 60.0f;
        for (int i = 0; i < (int)std::lround(seconds / STEP); i++)
        {
            world.fixedUpdate(STEP);
        }
        world.update(0.0f, 1.0f);
    }

    Ground& addGround(World& world, const PaintedGround& painted)
    {
        Ground& ground = world.add("Ground").add<Ground>();
        ground.size = (float)painted.getAcross();
        ground.detail = 1.0f;
        ground.looseSand = true;
        ground.onChanged();
        ground.setPainted(painted);
        return ground;
    }

    Body& addBall(World& world, float radius, Vector3 at)
    {
        GameObject& object = world.add("Boulder");
        object.setPosition(at);
        Body& body = object.add<Body>();
        body.form = Body::Form::BALL;
        body.fits = false;
        body.size = { radius * 2.0f, radius * 2.0f, radius * 2.0f };
        body.mass = 2600.0f * 4.18879f * radius * radius * radius;
        return body;
    }
}

TEST_CASE("in a scene, a boulder lies in the sand, and someone walks over the rim it made")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeBeach(32));
    ground.getObject().setPosition({ 5.0f, 2.0f, 0.0f });
    const Body& boulder = addBall(world, 0.5f, { 5.0f, 3.5f, 0.0f });
    GameObject& person = world.add("Person");
    person.setPosition({ 2.0f, 2.1f, 0.95f });
    Character& character = person.add<Character>();
    world.start();
    run(world, 1.5f);
    REQUIRE(ground.getSand() != nullptr);
    CHECK(ground.getSand()->getTileCount() >= 4);
    CHECK(boulder.getObject().getPosition().y < 2.3f);
    CHECK(boulder.getObject().getPosition().y > 2.0f);
    CHECK(ground.getHeight({ 5.0f, 0.0f, 0.7f }) > 2.04f);
    CHECK(character.isOnGround());
    character.walk({ 1.5f, 0.0f, 0.0f });
    float highest = 0.0f;
    for (int i = 0; i < 40; i++)
    {
        run(world, 0.1f);
        const Vector3 at = person.getPosition();
        highest = std::max(highest, at.y);
        CHECK(std::abs(at.y - ground.getHeight(at)) < 0.12f);
    }
    CHECK(person.getPosition().x > 7.0f);
    CHECK(highest > 2.01f);
    world.stop();
    CHECK(ground.getHeight({ 5.0f, 0.0f, 0.0f }) == doctest::Approx(2.0f)); // Smooth for the next time
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a crate stands on firm ground beside sand, and doesn't sink into sand that isn't loose")
{
    core::resetFailedAsserts();
    for (const bool isLoose : { true, false })
    {
        World world;
        PaintedGround painted = makeBeach(32);
        PaintedGround::Shares rock{};
        rock[(std::size_t)GroundSurface::ROCK] = 1.0f;
        for (int i = 0; i < 33 * 17; i++)
        {
            painted.setShares({ i % 17, i / 17 - 16 }, rock); // Everything to the right
        }
        Ground& ground = addGround(world, painted);
        ground.looseSand = isLoose;
        const Body& onRock = addBall(world, 0.3f, { 4.0f, 0.5f, 0.0f });
        const Body& onSand = addBall(world, 0.3f, { -4.0f, 0.5f, 0.0f });
        world.start();
        run(world, 2.0f);
        CHECK(onRock.getObject().getPosition().y == doctest::Approx(0.3f).epsilon(0.05));
        CHECK((ground.getSand() != nullptr) == isLoose);
        CHECK((onSand.getObject().getPosition().y < 0.25f) == isLoose);
        ground.looseSand = !isLoose; // While it's played
        run(world, 0.1f);
        CHECK((ground.getSand() != nullptr) != isLoose);
        CHECK(core::getNumFailedAsserts() == 0);
        world.stop();
    }
}

TEST_CASE("sand goes back when it's rewound, and is smooth where it's painted again")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeBeach(32));
    const Body& boulder = addBall(world, 0.4f, { 0.0f, 0.6f, 0.0f });
    world.start();
    objects::Rewinder rewinder;
    std::vector<std::vector<float>> all;
    for (int i = 0; i < 80; i++)
    {
        world.fixedUpdate(1.0f / 60.0f);
        world.update(1.0f / 60.0f, 1.0f);
        rewinder.keep(world, objects::Rewinder::Pace::ALL);
        all.push_back(readAll(*ground.getSand(), 40));
    }
    const float lies = boulder.getObject().getPosition().y;
    for (const std::size_t which : { (std::size_t)60, (std::size_t)5, (std::size_t)25, (std::size_t)79 })
    {
        rewinder.goTo(world, which);
        CHECK(readAll(*ground.getSand(), 40) == all[which]);
    }
    rewinder.goTo(world, 20);
    for (int i = 0; i < 59; i++)
    {
        world.fixedUpdate(1.0f / 60.0f);
    }
    CHECK(readAll(*ground.getSand(), 40) == all.back());
    CHECK(boulder.getObject().getPosition().y == doctest::Approx(lies));
    const float before = ground.getHeight({ 0.0f, 0.0f, 0.55f });
    ground.edit({ { -2, -2 }, { 2, 2 } }).setHeight({ 9, 9 }, 0.0f);
    boulder.getObject().getWorld().remove(boulder.getObject());
    run(world, 0.1f);
    CHECK(before != doctest::Approx(0.0f));
    CHECK(ground.getHeight({ 0.0f, 0.0f, 0.55f }) == doctest::Approx(0.0f));
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

namespace
{
    // How far out of a rock's flat sides a place is, or below nothing inside
    float findOutside(const engine::RockSides& rock, Vector3 place)
    {
        float most = -1.0e9f;
        for (const std::vector<int>& side : rock.sides)
        {
            const Vector3 first = rock.corners[(std::size_t)side[0]];
            const Vector3 out = cross(rock.corners[(std::size_t)side[1]] - first, rock.corners[(std::size_t)side[2]] - first);
            most = length(out) > 1.0e-7f ? std::max(most, dot(normalize(out), place - first)) : most;
        }
        return most;
    }

    // Counts what it's told
    class Listener : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "SandListener";
        static constexpr const char* HELP = "Counts knocks";

        int knocks = 0;
        float hardest = 0.0f;
        std::string other;

        void visit(objects::Properties& /*values*/) override {}

        void onKnock(const objects::Knock& knock) override
        {
            knocks++;
            hardest = std::max(hardest, knock.speed);
            other = knock.pOther != nullptr ? knock.pOther->getName() : other;
        }
    };
}

TEST_CASE("every rock is closed, rounded outwards and as large as what's drawn of it")
{
    core::resetFailedAsserts();
    for (std::uint32_t seed = 0; seed < 200; seed++)
    {
        CAPTURE(seed);
        const engine::RockSides rock = engine::makeRockSides(seed);
        REQUIRE(rock.corners.size() >= 8);
        std::map<std::pair<int, int>, int> edges;
        for (const std::vector<int>& side : rock.sides)
        {
            REQUIRE(side.size() >= 3);
            for (std::size_t i = 0; i < side.size(); i++)
            {
                edges[{ side[i], side[(i + 1) % side.size()] }]++;
            }
        }
        const bool isClosed = std::all_of(edges.begin(), edges.end(), [&edges](const auto& edge) { return edge.second == 1 && edges.count({ edge.first.second, edge.first.first }) == 1; });
        CHECK(isClosed);
        const bool isRounded = std::all_of(rock.corners.begin(), rock.corners.end(), [&rock](Vector3 corner) { return findOutside(rock, corner) < 0.002f; });
        CHECK(isRounded);
        float furthest = -1.0f;
        for (const Vector3 place : engine::makeRock(seed).positions)
        {
            furthest = std::max(furthest, findOutside(rock, place));
        }
        CHECK(furthest < 0.03f);
        CHECK(furthest > -0.03f);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("in a scene, a rock lies half in the sand, and landing there is a knock")
{
    core::resetFailedAsserts();
    World world;
    (void)addGround(world, makeBeach(32));
    GameObject& rock = world.add("Rock");
    rock.setPosition({ 0.0f, 1.5f, 0.0f });
    objects::Shape& shape = rock.add<objects::Shape>();
    shape.form = objects::Shape::Form::ROCK;
    shape.seed = 7;
    Body& body = rock.add<Body>();
    body.form = Body::Form::ROCK;
    body.mass = 1000.0f;
    const Listener& listener = rock.add<Listener>();
    world.start();
    run(world, 5.0f);
    CHECK(rock.getPosition().y < 0.35f);
    CHECK(rock.getPosition().y > -0.1f);
    CHECK_FALSE(body.getRigidBody()->isAwake());
    CHECK(listener.knocks >= 1);
    CHECK(listener.knocks < 5);
    CHECK(listener.hardest > 3.0f);
    CHECK(listener.other == "Ground");
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("feet are found by their bones' names, without their toes or what steers them")
{
    engine::Skeleton skeleton;
    REQUIRE(skeleton.addBone("Hips", -1, { { 0.0f, 1.0f, 0.0f } }) == 0);
    REQUIRE(skeleton.addBone("LeftFoot", 0, { { 0.1f, 0.1f, 0.0f } }) == 1);
    REQUIRE(skeleton.addBone("LeftFootToes", 1, { { 0.1f, 0.0f, 0.1f } }) == 2);
    REQUIRE(skeleton.addBone("ankle.R", 0, { { -0.1f, 0.1f, 0.0f } }) == 3);
    REQUIRE(skeleton.addBone("foot_ik.R", 0, { { -0.1f, 0.1f, 0.0f } }) == 4);
    CHECK(engine::findFeet(skeleton) == std::vector<int>{ 1, 3 });
}

TEST_CASE("feet leave prints in sand, one after the other to the left and right")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeBeach(32));
    GameObject& person = world.add("Person");
    person.setPosition({ -3.0f, 0.1f, 0.0f });
    Character& character = person.add<Character>();
    world.start();
    run(world, 0.5f);
    character.walk({ 1.5f, 0.0f, 0.0f });
    run(world, 3.5f);
    REQUIRE(ground.getSand() != nullptr);
    float left = 0.0f;
    float right = 0.0f;
    float beside = 0.0f;
    for (int i = 0; i < 200; i++)
    {
        const float x = -2.0f + (float)i * 0.02f;
        for (int j = 1; j < 16; j++)
        {
            left = std::min(left, ground.getHeight({ x, 0.0f, (float)j * -0.02f }));
            right = std::min(right, ground.getHeight({ x, 0.0f, (float)j * 0.02f }));
        }
        beside = std::max(beside, std::abs(ground.getHeight({ x, 0.0f, 1.5f })));
    }
    CHECK(left < -0.01f);
    CHECK(right < -0.01f);
    CHECK(left > -0.12f);
    CHECK(right > -0.12f);
    CHECK(beside == 0.0f);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a print is as deep as its sole says, and no sand is lost")
{
    const PaintedGround ground = makeBeach(16);
    LooseSand sand;
    sand.lieOn(ground, {});
    engine::pressSole(sand, { .middle = { 0.2f, 0.3f }, .ahead = { 1.0f, 0.0f } });
    const GroundPoint middle = sand.findPoint(0.2f, 0.3f);
    CHECK(sand.getHeight(middle) < -0.01f);
    CHECK(std::abs(measure(sand)) < SMALLEST);
    engine::pressHollow(sand, { 2.0f, 2.0f }, 0.2f, 0.1f);
    CHECK(sand.getHeight(sand.findPoint(2.0f, 2.0f)) == doctest::Approx(-0.1f).epsilon(0.2));
    CHECK(std::abs(measure(sand)) < SMALLEST);
}

TEST_CASE("sand is dug and heaped up by what an object can be told to do")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeBeach(32));
    ground.getObject().setPosition({ 0.0f, 1.0f, 0.0f });
    world.start();
    run(world, 0.1f);
    ground.dig({ 2.0f, 1.0f, 0.0f });
    ground.heap({ -2.0f, 1.0f, 0.0f });
    run(world, 0.5f);
    CHECK(ground.getHeight({ 2.0f, 0.0f, 0.0f }) < 0.95f);
    CHECK(ground.getHeight({ -2.0f, 0.0f, 0.0f }) > 1.05f);
    ground.dig({ 200.0f, 0.0f, 0.0f }); // Outside of it
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("somebody lifts what they look at, carries it along and throws it")
{
    core::resetFailedAsserts();
    World world;
    (void)addGround(world, makeBeach(32));
    GameObject& person = world.add("Person");
    person.setPosition({ 0.0f, 0.1f, 0.0f });
    Character& character = person.add<Character>();
    objects::Lifter& lifter = person.add<objects::Lifter>();
    Body& ball = addBall(world, 0.25f, { 0.0f, 1.6f, -2.0f });
    ball.kind = Body::Kind::MOVES;
    world.start();
    run(world, 0.05f);
    lifter.lift(); // Before it has fallen out of sight
    REQUIRE(lifter.getLifted() == &ball.getObject());
    run(world, 1.0f);
    CHECK(ball.getObject().getPosition().y > 1.2f);
    character.walk({ 1.5f, 0.0f, 0.0f });
    run(world, 1.5f);
    CHECK(ball.getObject().getPosition().x > 1.5f);
    CHECK(lifter.getLifted() != nullptr);
    lifter.letGo();
    CHECK(lifter.getLifted() == nullptr);
    const float x = ball.getObject().getPosition().x;
    run(world, 1.5f);
    CHECK(ball.getObject().getPosition().x > x + 0.3f);
    CHECK(ball.getObject().getPosition().y < 0.3f);
    lifter.lift(); // Nothing's in front of them now
    CHECK(lifter.getLifted() == nullptr);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("something too heavy isn't lifted")
{
    World world;
    GameObject& person = world.add("Person");
    objects::Lifter& lifter = person.add<objects::Lifter>();
    lifter.strongest = 50.0f;
    (void)addBall(world, 0.25f, { 0.0f, 0.0f, -2.0f });
    world.start();
    run(world, 0.05f);
    lifter.lift();
    CHECK(lifter.getLifted() == nullptr);
    lifter.strongest = 500.0f;
    lifter.lift();
    CHECK(lifter.getLifted() != nullptr);
    world.stop();
}

TEST_CASE("somebody takes a handful of sand, carries it and throws it, also after rewinding")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeBeach(32));
    ground.getObject().setPosition({ 3.0f, 1.0f, 0.0f });
    GameObject& person = world.add("Person");
    person.setPosition({ 0.0f, 2.5f, 0.0f });
    person.setTurn(engine::fromEuler(-1.05f, 0.0f, 0.0f));
    objects::Lifter& lifter = person.add<objects::Lifter>();
    world.start();
    run(world, 0.05f);
    lifter.lift();
    Vector3 place{};
    REQUIRE(lifter.findSand(place));
    run(world, 0.5f);
    const LooseSand& sand = *ground.getSand();
    const engine::LooseGrains& grains = *ground.getGrains();
    const auto isAllThere = [&sand, &grains]() { return std::abs(measure(sand) + grains.getCubicMetres(sand)) < SMALLEST; };
    CHECK(grains.getCubicMetres(sand) == doctest::Approx(0.002).epsilon(0.01));
    CHECK(isAllThere());
    REQUIRE(lifter.findSand(place));
    CHECK(place.y > 1.6f); // In their hands, not on the ground
    CHECK(place.y < 2.2f);
    objects::Rewinder rewinder;
    float highest = 0.0f;
    std::vector<Vector3> places;
    for (int i = 0; i < 75; i++)
    {
        person.setPosition({ (float)std::min(i, 20) * 0.05f, 2.5f, 0.0f });
        i == 20 ? lifter.letGo() : void();
        world.fixedUpdate(1.0f / 60.0f);
        rewinder.keep(world, objects::Rewinder::Pace::ALL);
        places.push_back(!grains.getGrains().empty() ? grains.getGrains().front().place : Vector3{});
        CHECK(isAllThere());
        for (const engine::LooseGrains::Grain& grain : grains.getGrains())
        {
            highest = i > 20 ? std::max(highest, grain.place.x + 3.0f) : highest;
        }
    }
    CHECK(!lifter.findSand(place));
    CHECK(highest > 2.0f); // A metre from where it was let go
    CHECK(grains.getGrains().size() < 1000);
    rewinder.goTo(world, 25);
    CHECK(grains.getGrains().size() > 7000);
    CHECK(engine::distance(grains.getGrains().front().place, places[25]) == 0.0f);
    CHECK(isAllThere());
    run(world, 0.25f);
    CHECK(engine::distance(grains.getGrains().front().place, places[40]) < 1.0e-6f);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("nobody takes sand where there's none, or when they shouldn't")
{
    World world;
    Ground& ground = addGround(world, makeBeach(32));
    GameObject& person = world.add("Person");
    person.setPosition({ 0.0f, 1.5f, 0.0f });
    person.setTurn(engine::fromEuler(-1.05f, 0.0f, 0.0f));
    objects::Lifter& lifter = person.add<objects::Lifter>();
    lifter.sand = 0.0f;
    world.start();
    run(world, 0.05f);
    Vector3 place{};
    lifter.lift();
    CHECK(!lifter.findSand(place));
    lifter.sand = 2.0f;
    person.setTurn({});
    lifter.lift(); // Looking straight ahead
    CHECK(!lifter.findSand(place));
    person.setTurn(engine::fromEuler(-1.05f, 0.0f, 0.0f));
    lifter.lift();
    CHECK(lifter.findSand(place));
    ground.looseSand = false;
    run(world, 0.1f); // It's gone along with the rest
    CHECK(!lifter.findSand(place));
    world.stop();
}

TEST_CASE("many rocks that land on top of each other come to rest, and no sand is lost")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeBeach(32));
    std::vector<Body*> rocks;
    for (int i = 0; i < 8; i++)
    {
        GameObject& rock = world.add("Rock");
        rock.setPosition({ (float)(i % 2) * 0.5f, 0.6f + (float)i * 0.8f, 0.0f });
        objects::Shape& shape = rock.add<objects::Shape>();
        shape.form = objects::Shape::Form::ROCK;
        shape.seed = i;
        rocks.push_back(&rock.add<Body>());
        rocks.back()->form = Body::Form::ROCK;
        rocks.back()->mass = 900.0f;
    }
    world.start();
    run(world, 12.0f);
    const auto isResting = [](const Body* pBody) { return !pBody->getRigidBody()->isAwake() && pBody->getObject().getPosition().y > -0.6f; };
    CHECK(std::all_of(rocks.begin(), rocks.end(), isResting));
    CHECK(std::abs(measure(*ground.getSand())) < SMALLEST * 10.0);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a rock that's dragged deep through sand piles it up gently, never as a wall")
{
    core::resetFailedAsserts();
    World world;
    Ground& ground = addGround(world, makeBeach(32));
    GameObject& rock = world.add("Rock");
    rock.setPosition({ -1.0f, 0.1f, 0.0f });
    rock.add<objects::Shape>().form = objects::Shape::Form::ROCK;
    Body& body = rock.add<Body>();
    body.form = Body::Form::ROCK;
    body.mass = 900.0f;
    world.start();
    for (int i = 0; i < 60; i++)
    {
        body.setVelocity({ 1.5f, (0.1f - rock.getPosition().y) * 10.0f, 0.0f });
        world.fixedUpdate(1.0f / 60.0f);
    }
    const LooseSand& sand = *ground.getSand();
    float highest = 0.0f;
    for (int z = -60; z <= 60; z++)
    {
        for (int x = -90; x <= 60; x++)
        {
            highest = std::max(highest, sand.getHeight({ x, z }));
        }
    }
    CHECK(rock.getPosition().x > -0.5f);
    CHECK(highest > 0.1f);
    CHECK(highest < 0.45f);
    CHECK(std::abs(measure(sand)) < SMALLEST * 10.0);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("sand that nobody touched is drawn just as high as the ground, however it's smoothed")
{
    const PaintedGround ground = makeBeach(16, 0.1f);
    LooseSand sand;
    sand.lieOn(ground, {});
    (void)sand.dig({ 5, 5 }, 0.0001f);
    REQUIRE(sand.getTileCount() > 0);
    const engine::GroundLook look{};
    const engine::MeshData mesh = engine::makeSandMesh(sand, 0, ground, look, 1);
    LooseSand::Heights heights{};
    sand.readGround(0, heights);
    for (int i = 0; i < (LooseSand::TILE + 1) * (LooseSand::TILE + 1); i++)
    {
        const std::size_t at = LooseSand::findPlace(i % (LooseSand::TILE + 1) + 1, i / (LooseSand::TILE + 1) + 1, LooseSand::AROUND);
        REQUIRE(std::abs(mesh.positions[(std::size_t)i].y - heights[at]) < 0.0002f);
    }
}
