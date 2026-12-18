#include <doctest/doctest.h>

#include <atomic>
#include <cstdlib>
#include <memory>
#include <new>
#include <vector>
#include <core/Assert.h>
#include <core/FixedVector.h>
#include <core/Result.h>
#include <cyclone/character.h>
#include <cyclone/constraintRope.h>
#include <cyclone/keyTable.h>
#include <cyclone/verletRope.h>
#include <cyclone/world.h>
#include <creatures/Animals.h>
#include <creatures2d/Creature.h>
#include <creatures2d/Soft.h>
#include <creatures2d/Ways.h>
#include <cyclone2d/world.h>
#include <engine/Effects.h>
#include <engine/Level.h>
#include <engine/SoundField.h>
#include <engine/Tilemap.h>
#include <ui/Canvas.h>
#include <ui/Theme.h>

namespace
{
    std::atomic<int> gNumAllocations = 0;
    constexpr float DT = 1.0f / 60.0f;
}

// Every new in the test program goes through here, so a test can check that something never allocates
void* operator new(std::size_t size)
{
    gNumAllocations++;
    void* pMemory = std::malloc(size > 0 ? size : 1);
    if (pMemory == nullptr)
    {
        std::abort();
    }
    return pMemory;
}

void operator delete(void* pMemory) noexcept
{
    std::free(pMemory);
}

void operator delete(void* pMemory, std::size_t) noexcept
{
    std::free(pMemory);
}

TEST_CASE("A failed check is counted and gives false, and a passing one isn't")
{
    core::resetFailedAsserts();
    CHECK(CORE_ASSERT(1 + 1 == 2));
    CHECK(core::getNumFailedAsserts() == 0);
    CHECK_FALSE(CORE_ASSERT(1 + 1 == 3));
    CHECK(core::getNumFailedAsserts() == 1);
    core::resetFailedAsserts();
}

TEST_CASE("A FixedVector refuses items past its size instead of growing")
{
    core::FixedVector<int, 2> list;
    CHECK(list.empty());
    CHECK(list.push(5));
    CHECK(list.push(7));
    CHECK(list.isFull());
    CHECK_FALSE(list.push(9));
    CHECK(list.size() == 2u);
    CHECK(list[1] == 7);
    CHECK(list.pop() == 7);
    CHECK(list.pop() == 5);
    CHECK(list.pop() == 0);
    core::resetFailedAsserts();
}

TEST_CASE("A Result holds either a value or the reason there isn't one")
{
    const core::Result<int> good = 4;
    CHECK(good.isOk());
    CHECK(good.getValue() == 4);

    const core::Result<int> bad = core::Result<int>::failure("no file");
    CHECK_FALSE(bad.isOk());
    CHECK(bad.getError() == "no file");
}

TEST_CASE("A KeyTable finds, replaces and erases among thousands of keys")
{
    cyclone::KeyTable table;
    for (int i = 0; i < 5000; i++)
    {
        table.set((std::uint64_t)i * 977, i);
    }
    CHECK(table.size() == 5000);
    table.set(977, 42);
    CHECK(table.size() == 5000);
    CHECK(table.find(977) == 42);

    for (int i = 0; i < 5000; i += 2)
    {
        table.erase((std::uint64_t)i * 977);
    }
    CHECK(table.size() == 2500);
    int wrong = 0;
    for (int i = 3; i < 5000; i++)
    {
        wrong += table.find((std::uint64_t)i * 977) == (i % 2 == 0 ? cyclone::KeyTable::NONE : i) ? 0 : 1;
    }
    CHECK(wrong == 0);
}

TEST_CASE("Inverting a matrix in place gives the same as asking for its inverse")
{
    cyclone::Matrix4 matrix;
    matrix.setDiagonal(2, 4, 5);
    matrix.data[3] = 6;
    const cyclone::Vector3 point(1, 2, 3);
    const cyclone::Vector3 there = matrix.transform(point);
    CHECK((matrix.inverse().transform(there) - point).magnitude() < 1e-5f);
    matrix.invert();
    CHECK((matrix.transform(there) - point).magnitude() < 1e-5f);

    cyclone::Matrix3 small(2, 1, 0, 0, 3, 1, 1, 0, 4);
    const cyclone::Vector3 turned = small.transform(point);
    small.invert();
    CHECK((small.transform(turned) - point).magnitude() < 1e-5f);
}

namespace
{
    // A pile of every kind of shape, kept awake so each step does the full amount of work
    struct Pile
    {
        cyclone::World world;
        std::vector<std::unique_ptr<cyclone::RigidBody>> bodies;
        std::vector<std::unique_ptr<cyclone::Collider>> colliders;

        // A tiny nudge makes the pile fall differently each time
        explicit Pile(float nudge)
        {
            colliders.push_back(std::make_unique<cyclone::PlaneCollider>());
            for (int i = 0; i < 24; i++)
            {
                bodies.push_back(std::make_unique<cyclone::RigidBody>());
                cyclone::RigidBody* pBody = bodies.back().get();
                pBody->setPosition(cyclone::Vector3((float)(i % 3) * 0.9f, 0.6f + (float)(i / 3) * 1.1f + nudge * (float)(i * 7 % 5), (float)(i % 2) * 0.3f));
                pBody->setMass(1);
                cyclone::Matrix3 inertia;
                inertia.setBlockInertiaTensor(cyclone::Vector3(0.4f, 0.4f, 0.4f), 1);
                pBody->setInertiaTensor(inertia);
                pBody->setCanSleep(false);
                if (i % 3 == 0)
                {
                    colliders.push_back(std::make_unique<cyclone::SphereCollider>(0.4f, pBody));
                }
                else if (i % 3 == 1)
                {
                    colliders.push_back(std::make_unique<cyclone::BoxCollider>(cyclone::Vector3(0.4f, 0.4f, 0.4f), pBody));
                }
                else
                {
                    colliders.push_back(std::make_unique<cyclone::ConvexCollider>(cyclone::ConvexCollider::octahedron(0.5f, pBody)));
                }
                world.bodies.push_back(pBody);
            }
            for (const std::unique_ptr<cyclone::Collider>& pCollider : colliders)
            {
                world.colliders.push_back(pCollider.get());
            }
        }

        void run(int steps)
        {
            for (int i = 0; i < steps; i++)
            {
                world.runPhysics(DT);
            }
        }
    };
}

TEST_CASE("After its first step, a 3D world never allocates, whatever the broad phase, resolver or way the pile falls")
{
    // The shape tests keep a little memory of their own, so let them fill it
    Pile(0.0f).run(120);
    for (cyclone::World::BroadPhase broadPhase : { cyclone::World::BroadPhase::ALL_PAIRS, cyclone::World::BroadPhase::BOUNDING_VOLUME_HIERARCHY,
                                            cyclone::World::BroadPhase::BSP_TREE, cyclone::World::BroadPhase::MULTI_RESOLUTION_MAP })
    {
        for (int fall = 0; fall < 10; fall++)
        {
            Pile pile((float)fall * 0.001f);
            pile.world.broadPhase = broadPhase;
            pile.world.resolverType = fall % 2 == 0 ? cyclone::World::Resolver::SEQUENTIAL : cyclone::World::Resolver::SIMULTANEOUS;
            pile.run(1);
            const int before = gNumAllocations;
            pile.run(240);
            const int allocations = gNumAllocations - before;
            CHECK(allocations == 0);
            CHECK(pile.world.getContactCount() > 10u);
        }
    }
}

TEST_CASE("Once warmed up, a level with people, triggers, effects and sounds in it never allocates")
{
    engine::Level level;
    REQUIRE(level.load(PLAYGROUND_LEVEL));
    cyclone::World world;
    level.addTo(world);
    cyclone::Character character;
    character.addTo(world);
    engine::SoundField field;
    level.addTo(field.getSpace());
    std::shared_ptr<engine::SoundField::Samples> pSamples = std::make_shared<engine::SoundField::Samples>();
    pSamples->sampleRate = 48000;
    pSamples->values.resize(4800, 0.1f);
    engine::Effects effects;
    std::vector<float> mixed(512);
    const std::string explosion = "explosion";
    engine::LevelObject* pFerry = level.find("ferry");
    REQUIRE(pFerry != nullptr);

    const auto run = [&](int steps)
    {
        for (int i = 0; i < steps; i++)
        {
            level.carry(*pFerry, pFerry->getStart(), engine::Level::getStartTurn(*pFerry), DT);
            character.move(world, cyclone::Vector3(i % 100 < 50 ? 3.0f : -3.0f, 0, -1), DT);
            world.runPhysics(DT);
            level.afterStep();
            level.update(0.5f);
            if (i % 10 == 0)
            {
                effects.play(explosion, { 0.0f, 1.0f, 0.0f });
                (void)field.start(pSamples, {}); // Nothing to stop later
            }
            effects.update(DT);
            field.update();
            field.mix(mixed.data(), 256, 48000);
        }
    };
    character.setFeet(cyclone::Vector3(8, 0, 10));
    run(400);
    character.setFeet(cyclone::Vector3(8, 0, 10));
    const int before = gNumAllocations;
    run(400);
    const int allocations = gNumAllocations - before;
    CHECK(allocations == 0);
}

TEST_CASE("After its first step, a 2D world never allocates")
{
    cyclone2d::World world;
    std::vector<std::unique_ptr<cyclone2d::RigidBody>> bodies;
    std::vector<std::unique_ptr<cyclone2d::Collider>> colliders;
    colliders.push_back(std::make_unique<cyclone2d::PlaneCollider>());
    for (int i = 0; i < 12; i++)
    {
        bodies.push_back(std::make_unique<cyclone2d::RigidBody>());
        cyclone2d::RigidBody* pBody = bodies.back().get();
        pBody->setPosition(cyclone2d::Vector2((float)(i % 3) * 0.8f, 0.6f + (float)(i / 3) * 1.1f));
        pBody->setBoxMass(1, cyclone2d::Vector2(0.5f, 0.5f));
        pBody->setCanSleep(false);
        if (i % 2 == 0)
        {
            colliders.push_back(std::make_unique<cyclone2d::CircleCollider>(0.5f, pBody));
        }
        else
        {
            colliders.push_back(std::make_unique<cyclone2d::BoxCollider>(cyclone2d::Vector2(0.5f, 0.5f), pBody));
        }
        world.bodies.push_back(pBody);
    }
    for (const std::unique_ptr<cyclone2d::Collider>& pCollider : colliders)
    {
        world.colliders.push_back(pCollider.get());
    }

    world.runPhysics(DT);
    const int before = gNumAllocations;
    for (int i = 0; i < 420; i++)
    {
        world.runPhysics(DT);
    }
    const int allocations = gNumAllocations - before;
    CHECK(allocations == 0);
    CHECK(world.getContactCount() > 3u);
}

TEST_CASE("Once warmed up, stepping a rope never allocates")
{
    cyclone::ConstraintRope rope(cyclone::Vector3(0, 1, 0), cyclone::Vector3(1, 0, 0), 3, 24, 0.05f);
    cyclone::RopeSphereCollider sphere;
    sphere.center = cyclone::Vector3(1.5f, 0.3f, 0);
    sphere.radius = 0.4f;
    rope.addSphere(sphere);
    cyclone::VerletRope band(cyclone::Vector3(0, 2, 0), cyclone::Vector3(2, 2, 0), 12);

    for (int i = 0; i < 240; i++)
    {
        rope.step(DT);
        band.integrate(DT);
    }
    const int before = gNumAllocations;
    for (int i = 0; i < 60; i++)
    {
        rope.step(DT);
        band.integrate(DT);
    }
    const int allocations = gNumAllocations - before;
    CHECK(allocations == 0);
}

TEST_CASE("Once warmed up, 2D creatures, blobs, cloth and finding ways never allocate")
{
    engine::Tilemap map(40, 12, 16, 16);
    engine::TileSet set;
    set.count = 1;
    set.columns = 1;
    set.infos.resize(1);
    set.infos[0].shape.isSolid = true;
    (void)map.addTileSet(set, engine::Image());
    const int layer = map.addLayer("rock");
    for (int x = 0; x < map.getWidth(); x++)
    {
        map.setTile(layer, x, 10, { 1 });
        map.setTile(layer, x, 11, { 1 });
        map.setTile(layer, x, 0, { 1 });
    }
    std::vector<creatures2d::Creature> animals;
    for (const char* pName : { "dog", "person", "spider", "centipede" })
    {
        const creatures::Design design = creatures::makeAnimal(pName);
        animals.emplace_back(design, 20.0f / design.getHipHeight(), engine::Vector2{ 160.0f + 80.0f * (float)animals.size(), 160.0f }, 628.0f);
        animals.back().setGoal({ 1.0f, 0.0f }, 0.6f);
    }
    creatures2d::Blob blob({ 100.0f, 60.0f }, 10.0f);
    creatures2d::Cloth cloth({ 300.0f, 20.0f }, 40.0f, 60.0f, 6, 8);
    creatures2d::Ways ways;
    ways.build(map, animals.front().getAbilities());
    std::vector<creatures2d::WayPoint> path;
    path.reserve(256);
    const creatures2d::PhysicsSettings settings;
    const auto stepAll = [&animals, &blob, &cloth, &ways, &path, &map, &settings](int steps) {
        for (int i = 0; i < steps; i++)
        {
            for (creatures2d::Creature& animal : animals)
            {
                animal.update(map, settings, DT);
            }
            animals[1].jump({ 0.0f, -1.0f });
            animals[2].setLimp(i % 120 < 60);
            blob.update(map, settings, DT);
            cloth.update(map, settings, { 40.0f, 0.0f }, DT);
            (void)ways.find({ 40.0f, 159.0f }, { 600.0f, 159.0f }, path);
        }
    };
    stepAll(120);
    const int before = gNumAllocations;
    stepAll(240);
    const int allocations = gNumAllocations - before;
    CHECK(allocations == 0);
    CHECK(path.size() > 1u);
}

TEST_CASE("Once warmed up, a menu that's being used never allocates")
{
    ui::Theme theme;
    ui::Canvas canvas(theme);
    const ui::Id panel = canvas.addPanel();
    const ui::Id slider = canvas.addSlider(panel, "Speed", { .low = 0.0f, .high = 1.0f }, 0.5f);
    const ui::Id list = canvas.addList(panel, 80.0f);
    for (int i = 0; i < 6; i++)
    {
        canvas.setIdle(canvas.addButton(list, "A button"), { ui::Idle::PULSE });
    }

    int before = 0;
    for (int i = 0; i < 240; i++)
    {
        if (i == 120)
        {
            before = gNumAllocations;
        }
        ui::Input input;
        const engine::Rectangle area = canvas.getArea(slider);
        input.pointer = { area.x + (float)(i % 120), area.y + area.height / 2.0f };
        input.isPointing = true;
        input.isPointerDown = i % 120 > 10;
        input.way.y = i % 30 == 0 ? 1.0f : 0.0f;
        canvas.update(input, DT, { 1280.0f, 720.0f }, 1.0f);
        canvas.setText(slider, "Speed"); // The same as before, as a HUD does each frame
    }
    const int allocations = gNumAllocations - before;
    CHECK(allocations == 0);
}
