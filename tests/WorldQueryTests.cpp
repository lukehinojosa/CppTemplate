#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <utility>
#include <vector>

#include <cyclone/cyclone.h>

using namespace cyclone;

namespace
{
    constexpr real DT = (real)(1.0 / 60.0);

    [[nodiscard]] bool isClose(const Vector3& a, const Vector3& b, real slack = (real)0.01)
    {
        return (a - b).magnitude() < slack;
    }

    void placeAt(Collider& collider, const Vector3& place, const Quaternion& turn = Quaternion(1, 0, 0, 0))
    {
        collider.offset.setOrientationAndPos(turn, place);
        collider.updateInternals();
    }

    // Two triangles for each square, all facing up, at a height for each corner
    template <typename Height> void makeGround(MeshCollider& mesh, int squares, real size, Height height)
    {
        std::vector<Vector3> vertices;
        std::vector<int> indices;
        for (int z = 0; z <= squares; z++)
        {
            for (int x = 0; x <= squares; x++)
            {
                const real px = ((real)x - (real)squares / 2) * size;
                const real pz = ((real)z - (real)squares / 2) * size;
                vertices.push_back(Vector3(px, height(px, pz), pz));
            }
        }
        const int row = squares + 1;
        for (int z = 0; z < squares; z++)
        {
            for (int x = 0; x < squares; x++)
            {
                const int a = z * row + x;
                for (int index : { a, a + row, a + 1, a + 1, a + row, a + row + 1 })
                {
                    indices.push_back(index);
                }
            }
        }
        mesh.setTriangles(vertices, indices);
    }

    real flat(real /*x*/, real /*z*/)
    {
        return 0;
    }

    struct Loose
    {
        RigidBody body;
        std::unique_ptr<Collider> pCollider;
    };

    std::unique_ptr<Loose> drop(World& world, std::unique_ptr<Collider> pCollider, const Vector3& place, const Matrix3& inertia)
    {
        std::unique_ptr<Loose> pLoose = std::make_unique<Loose>();
        pLoose->body.setPosition(place);
        pLoose->body.setMass(1);
        pLoose->body.setInertiaTensor(inertia);
        pLoose->pCollider = std::move(pCollider);
        pLoose->pCollider->pBody = &pLoose->body;
        world.bodies.push_back(&pLoose->body);
        world.colliders.push_back(pLoose->pCollider.get());
        return pLoose;
    }

    Matrix3 plainInertia()
    {
        return Matrix3((real)0.1, 0, 0, 0, (real)0.1, 0, 0, 0, (real)0.1);
    }

    void step(World& world, int steps)
    {
        for (int i = 0; i < steps; i++)
        {
            world.runPhysics(DT);
        }
    }

    // A level made of boxes with no body
    struct Level
    {
        World world;
        std::vector<std::unique_ptr<Collider>> parts;

        Level()
        {
            parts.push_back(std::make_unique<PlaneCollider>());
            world.colliders.push_back(parts.back().get());
        }

        BoxCollider& addBox(const Vector3& middle, const Vector3& halfSize, const Quaternion& turn = Quaternion(1, 0, 0, 0))
        {
            std::unique_ptr<BoxCollider> pBox = std::make_unique<BoxCollider>(halfSize);
            placeAt(*pBox, middle, turn);
            BoxCollider& box = *pBox;
            parts.push_back(std::move(pBox));
            world.colliders.push_back(&box);
            return box;
        }

        void walk(Character& character, const Vector3& velocity, int steps)
        {
            for (int i = 0; i < steps; i++)
            {
                character.move(world, velocity, DT);
                world.runPhysics(DT);
            }
        }
    };
}

TEST_CASE("A line finds the front of every shape")
{
    const Vector3 from(-5, 1, 0);
    const Vector3 way(1, 0, 0);
    SphereCollider sphere(1);
    BoxCollider box(Vector3(1, 1, 1));
    ConvexCollider convex = ConvexCollider::box(Vector3(1, 1, 1));
    CapsuleCollider capsule(1, 1);
    for (Collider* pCollider : std::initializer_list<Collider*>{ &sphere, &box, &convex, &capsule })
    {
        placeAt(*pCollider, Vector3(0, 1, 0));
        const ShapeHit hit = ShapeQueries::castRay(*pCollider, from, way, 100);
        CHECK(hit.isHit);
        CHECK(hit.distance == doctest::Approx(4));
        CHECK(isClose(hit.normal, Vector3(-1, 0, 0)));
        CHECK_FALSE(ShapeQueries::castRay(*pCollider, from, way * -1, 100).isHit);
        CHECK_FALSE(ShapeQueries::castRay(*pCollider, from, way, (real)3.9).isHit);
        CHECK_FALSE(ShapeQueries::castRay(*pCollider, Vector3(0, 1, 0), way, 100).isHit);
        CHECK_FALSE(ShapeQueries::castRay(*pCollider, from + Vector3(0, 5, 0), way, 100).isHit);
        const SurfacePoint inside = ShapeQueries::findNearest(*pCollider, Vector3((real)0.5, 1, 0));
        CHECK(inside.distance == doctest::Approx(-0.5));
        CHECK(isClose(inside.point, Vector3(1, 1, 0)));
        const ShapeHit ball = ShapeQueries::castSphere(*pCollider, from, way, (real)0.5, 100);
        CHECK(ball.isHit);
        CHECK(ball.distance == doctest::Approx(3.5).epsilon(0.001));
    }
}

TEST_CASE("A line down onto a mesh finds the same height everywhere as the ground was made from")
{
    MeshCollider mesh;
    const auto hills = [](real x, real z) { return std::sin(x * (real)0.7) + std::cos(z * (real)0.5); };
    makeGround(mesh, 40, (real)0.5, hills);
    placeAt(mesh, Vector3(0, 3, 0));
    int wrong = 0;
    for (int i = 0; i < 400; i++)
    {
        const real x = (real)(i % 20) * (real)0.93 - 9;
        const real z = (real)(i / 20) * (real)0.91 - 9;
        const ShapeHit hit = ShapeQueries::castRay(mesh, Vector3(x, 20, z), Vector3(0, -1, 0), 100);
        wrong += hit.isHit && std::abs(20 - hit.distance - 3 - hills(x, z)) < (real)0.06 && hit.normal.y > 0 ? 0 : 1;
    }
    CHECK(wrong == 0);
    // From underneath, the normal still faces back the way it came
    CHECK(ShapeQueries::castRay(mesh, Vector3(0, -20, 0), Vector3(0, 1, 0), 100).normal.y < 0);
}

TEST_CASE("The world gives the nearest thing on the layers asked for, and leaves out whoever is asking")
{
    Level level;
    BoxCollider& near = level.addBox(Vector3(2, 1, 0), Vector3((real)0.5, 1, 1));
    BoxCollider& far = level.addBox(Vector3(6, 1, 0), Vector3((real)0.5, 1, 1));
    far.layers = 4;
    const Vector3 from(0, 1, 0);
    CHECK(level.world.castRay(from, Vector3(1, 0, 0), 100).pCollider == &near);
    QueryFilter filter;
    filter.layers = 4;
    const WorldHit hit = level.world.castRay(from, Vector3(3, 0, 0), 100, filter);
    CHECK(hit.pCollider == &far);
    CHECK(hit.distance == doctest::Approx(5.5));
    near.isTrigger = true;
    CHECK(level.world.castRay(from, Vector3(1, 0, 0), 100).pCollider == &far);
    CHECK_FALSE(level.world.castRay(from, Vector3(-1, 0, 0), 100).isHit());

    std::array<Collider*, 8> found{};
    CHECK(level.world.findInSphere(Vector3(6, 4, 0), (real)1.5, found) == 0);
    CHECK(level.world.findInSphere(Vector3(6, 3, 0), (real)1.5, found) == 1);
    CHECK(found[0] == &far);
}

TEST_CASE("Every loose shape comes to rest on a mesh, at the height it would on flat ground")
{
    for (int shape = 0; shape < 4; shape++)
    {
        World world;
        MeshCollider ground;
        makeGround(ground, 12, (real)0.6, flat);
        world.colliders.push_back(&ground);
        std::unique_ptr<Collider> pCollider;
        real rest = (real)0.5;
        if (shape == 0)
        {
            pCollider = std::make_unique<SphereCollider>((real)0.5);
        }
        else if (shape == 1)
        {
            pCollider = std::make_unique<BoxCollider>(Vector3((real)0.5, (real)0.5, (real)0.5));
        }
        else if (shape == 2)
        {
            pCollider = std::make_unique<ConvexCollider>(ConvexCollider::box(Vector3((real)0.5, (real)0.5, (real)0.5)));
        }
        else
        {
            pCollider = std::make_unique<CapsuleCollider>((real)0.5, (real)0.5);
            rest = 1;
        }
        const std::unique_ptr<Loose> pLoose = drop(world, std::move(pCollider), Vector3((real)0.13, 2, (real)0.21), plainInertia());
        step(world, 240);
        INFO("shape " << shape);
        CHECK(std::abs(pLoose->body.getPosition().y - rest) < (real)0.03);
        CHECK(pLoose->body.getLinearVelocity().magnitude() < (real)0.1);
    }
}

TEST_CASE("A box sliding over a mesh doesn't catch on the edges between its triangles")
{
    World world;
    world.friction = 0;
    MeshCollider ground;
    makeGround(ground, 40, (real)0.5, flat);
    world.colliders.push_back(&ground);
    const Vector3 half((real)0.4, (real)0.4, (real)0.4);
    const std::unique_ptr<Loose> pLoose = drop(world, std::make_unique<BoxCollider>(half), Vector3(-8, (real)0.4, (real)0.1), plainInertia());
    pLoose->body.setLinearVelocity(Vector3(6, 0, 1));
    real highest = 0;
    for (int i = 0; i < 120; i++)
    {
        world.runPhysics(DT);
        highest = std::max(highest, pLoose->body.getPosition().y);
    }
    CHECK(highest < (real)0.45);
    CHECK(pLoose->body.getPosition().x > 1);
    CHECK(pLoose->body.getAngularVelocity().magnitude() < (real)0.5);
}

TEST_CASE("Capsules rest on boxes and on each other")
{
    Level level;
    level.addBox(Vector3(0, (real)0.5, 0), Vector3(2, (real)0.5, 2));
    const Quaternion lying((real)0.70710678, 0, 0, (real)0.70710678);
    const std::unique_ptr<Loose> pLower =
        drop(level.world, std::make_unique<CapsuleCollider>((real)0.3, (real)0.8), Vector3(0, (real)1.5, 0), Matrix3());
    pLower->body.setInertiaTensor(CapsuleCollider((real)0.3, (real)0.8).computeInertiaTensor(1));
    pLower->body.setOrientation(lying);
    step(level.world, 240);
    CHECK(std::abs(pLower->body.getPosition().y - (real)1.3) < (real)0.03);
    CHECK(pLower->body.getLinearVelocity().magnitude() < (real)0.1);

    CapsuleCollider a((real)0.5, 1);
    CapsuleCollider b((real)0.5, 1);
    placeAt(a, Vector3(0, 0, 0));
    placeAt(b, Vector3((real)0.9, (real)0.5, 0));
    std::array<Contact, 8> contacts;
    CollisionData data;
    data.contactArray = contacts.data();
    data.reset(8);
    const int count = CollisionTests::Generate(a, b, &data);
    CHECK(count >= 1);
    CHECK(contacts[0].penetration == doctest::Approx(0.1));
    CHECK(isClose(contacts[0].normal, Vector3(-1, 0, 0)));
}

TEST_CASE("Triggers say once when something comes in and once when it leaves, and don't get in its way")
{
    World world;
    BoxCollider zone(Vector3(1, 1, 1));
    zone.isTrigger = true;
    placeAt(zone, Vector3(0, 0, 0));
    world.colliders.push_back(&zone);
    const std::unique_ptr<Loose> pBall = drop(world, std::make_unique<SphereCollider>((real)0.2), Vector3(-3, 0, 0), plainInertia());
    pBall->body.setAcceleration(Vector3());
    pBall->body.setLinearDamping(1);
    pBall->body.setLinearVelocity(Vector3(3, 0, 0));
    int entered = 0;
    int left = 0;
    int insideFor = 0;
    for (int i = 0; i < 150; i++)
    {
        world.runPhysics(DT);
        entered += (int)world.getEntered().size();
        left += (int)world.getLeft().size();
        insideFor += (int)world.getInside().size();
        CHECK(world.getContactCount() == 0u);
    }
    CHECK(entered == 1);
    CHECK(left == 1);
    CHECK(insideFor > 40);
    CHECK(pBall->body.getLinearVelocity().x == doctest::Approx(3));
}

TEST_CASE("Layers let things pass through each other")
{
    Level level;
    const std::unique_ptr<Loose> pGhost = drop(level.world, std::make_unique<SphereCollider>((real)0.5), Vector3(0, 1, 0), plainInertia());
    const std::unique_ptr<Loose> pSolid = drop(level.world, std::make_unique<SphereCollider>((real)0.5), Vector3(3, 1, 0), plainInertia());
    pGhost->pCollider->layers = 2;
    level.parts[0]->touches = ~2u;
    step(level.world, 60);
    CHECK(pGhost->body.getPosition().y < -1);
    CHECK(pSolid->body.getPosition().y > (real)0.4);
}

TEST_CASE("A character walks at the speed asked for and stops at walls")
{
    Level level;
    level.addBox(Vector3(5, 1, 0), Vector3((real)0.5, 1, 4));
    Character character;
    character.addTo(level.world);
    character.setFeet(Vector3(0, (real)0.5, 0));
    level.walk(character, Vector3(), 60);
    CHECK(character.isOnGround());
    CHECK(std::abs(character.getFeet().y) < (real)0.01);

    level.walk(character, Vector3(3, 0, 0), 60);
    CHECK(character.getFeet().x > (real)2.8);
    CHECK(character.getFeet().x < (real)3.05);
    level.walk(character, Vector3(3, 0, 0), 60);
    CHECK(character.getFeet().x == doctest::Approx(5 - 0.5 - character.getSettings().radius).epsilon(0.005));
    // Slides along it
    level.walk(character, Vector3(3, 0, 3), 30);
    CHECK(character.getFeet().z > (real)1.3);
    CHECK(character.isOnGround());
    level.walk(character, Vector3(), 30);
    CHECK(character.getVelocity().magnitude() < (real)0.01);
}

TEST_CASE("A character climbs steps and walks back down them without leaving the ground")
{
    Level level;
    for (int i = 0; i < 6; i++)
    {
        const real height = (real)(i + 1) * (real)0.1;
        level.addBox(Vector3((real)(2 + i) * (real)0.5 + 10, height, 0), Vector3((real)10.25, height, 2));
    }
    Character character;
    character.addTo(level.world);
    character.setFeet(Vector3((real)-0.5, 0, 0));
    level.walk(character, Vector3(), 10);
    int inAir = 0;
    for (int i = 0; i < 120; i++)
    {
        level.walk(character, Vector3(3, 0, 0), 1);
        inAir += character.isOnGround() ? 0 : 1;
    }
    CHECK(character.getFeet().y == doctest::Approx(1.2).epsilon(0.01));
    CHECK(character.getFeet().x > (real)5);
    for (int i = 0; i < 150; i++)
    {
        level.walk(character, Vector3(-3, 0, 0), 1);
        inAir += character.isOnGround() ? 0 : 1;
    }
    CHECK(std::abs(character.getFeet().y) < (real)0.01);
    CHECK(inAir == 0);
}

TEST_CASE("A character walks up gentle slopes, stays put on them, and can't climb steep ones")
{
    for (real degrees : { (real)30, (real)65 })
    {
        Level level;
        const real angle = degrees * (real)R_PI / 180;
        const Quaternion turn(real_cos(angle / 2), 0, 0, real_sin(angle / 2));
        level.addBox(Vector3(5, 0, 0), Vector3(6, (real)0.1, 3), turn);
        Character character;
        character.addTo(level.world);
        const bool isSteep = degrees > 50;
        character.setFeet(isSteep ? Vector3(1, 0, 0) : Vector3(6, (real)0.9, 0));
        level.walk(character, Vector3(), 60);
        const Vector3 before = character.getFeet();
        level.walk(character, Vector3(), 60);
        CHECK(isClose(before, character.getFeet(), (real)0.005));
        level.walk(character, Vector3(3, 0, 0), 60);
        if (isSteep)
        {
            CHECK(character.getFeet().y < (real)0.1);
        }
        else
        {
            CHECK(character.isOnGround());
            CHECK(character.getFeet().x - before.x == doctest::Approx(3).epsilon(0.05));
        }
    }
}

TEST_CASE("A character jumps as high as asked, and lands")
{
    Level level;
    Character character;
    character.addTo(level.world);
    character.setFeet(Vector3(0, 0, 0));
    level.walk(character, Vector3(), 10);
    character.jump();
    real highest = 0;
    int landings = 0;
    for (int i = 0; i < 90; i++)
    {
        level.walk(character, Vector3(), 1);
        highest = std::max(highest, character.getFeet().y);
        landings += character.hasLanded() ? 1 : 0;
    }
    CHECK(highest > (real)1.05);
    CHECK(highest < (real)1.25);
    CHECK(landings == 1);
    CHECK(character.isOnGround());
}

TEST_CASE("Capsules and meshes can be asked whether they overlap something")
{
    MeshCollider ground;
    ground.setTriangles({ Vector3(-5, 0, -5), Vector3(-5, 0, 5), Vector3(5, 0, 5), Vector3(5, 0, -5) }, { 0, 1, 2, 0, 2, 3 });
    ground.updateInternals();
    CapsuleCollider capsule;
    capsule.radius = (real)0.3;
    capsule.halfHeight = (real)0.5;
    SphereCollider sphere((real)0.5);
    for (const real height : { (real)0.7, (real)3 })
    {
        capsule.offset.data[7] = height;
        sphere.offset.data[7] = height;
        capsule.updateInternals();
        sphere.updateInternals();
        CHECK(IntersectionTests::Overlap(capsule, ground) == (height < 1));
        CHECK(IntersectionTests::Overlap(ground, capsule) == (height < 1));
        CHECK(IntersectionTests::Overlap(sphere, capsule));
        CHECK_FALSE(IntersectionTests::Overlap(sphere, ground));
    }
}

TEST_CASE("A character rides a lift up, along and down again")
{
    Level level;
    RigidBody lift;
    lift.setMass(0);
    lift.setPosition(Vector3(0, (real)0.2, 0));
    BoxCollider floor(Vector3(2, (real)0.2, 2), &lift);
    level.world.bodies.push_back(&lift);
    level.world.colliders.push_back(&floor);
    level.world.updateColliders();
    Character character;
    character.addTo(level.world);
    character.setFeet(Vector3(1, (real)0.45, 0));
    level.walk(character, Vector3(), 30);
    for (const Vector3& velocity : { Vector3(0, 1, 0), Vector3(2, 0, 0), Vector3(0, -1, 0) })
    {
        for (int i = 0; i < 60; i++)
        {
            lift.setLinearVelocity(velocity);
            lift.setPosition(lift.getPosition() + velocity * DT);
            level.world.updateColliders();
            level.walk(character, Vector3(), 1);
            CHECK(character.isOnGround());
        }
        const real above = character.getFeet().y - lift.getPosition().y;
        CHECK(std::abs(above - (real)0.2) < (real)0.03);
        CHECK(std::abs(character.getFeet().x - lift.getPosition().x - 1) < (real)0.06);
    }
}

TEST_CASE("A character pushes a loose box along, but not a heavy one")
{
    for (real mass : { (real)10, (real)5000 })
    {
        Level level;
        const std::unique_ptr<Loose> pBox =
            drop(level.world, std::make_unique<BoxCollider>(Vector3((real)0.5, (real)0.5, (real)0.5)), Vector3(2, (real)0.5, 0), Matrix3());
        Matrix3 tensor;
        tensor.setBlockInertiaTensor(Vector3((real)0.5, (real)0.5, (real)0.5), mass);
        pBox->body.setMass(mass);
        pBox->body.setInertiaTensor(tensor);
        Character character;
        character.addTo(level.world);
        character.setFeet(Vector3(0, 0, 0));
        level.walk(character, Vector3(3, 0, 0), 75);
        const real moved = pBox->body.getPosition().x - 2;
        if (mass < 100)
        {
            CHECK(moved > (real)0.5);
        }
        else
        {
            CHECK(moved < (real)0.1);
        }
        CHECK(character.getFeet().x < pBox->body.getPosition().x);
        CHECK(std::abs(character.getFeet().y) < (real)0.05);
    }
}

TEST_CASE("A character stays on hilly mesh ground wherever it walks")
{
    World world;
    MeshCollider ground;
    const auto hills = [](real x, real z) { return std::sin(x * (real)0.5) * std::cos(z * (real)0.4); };
    makeGround(ground, 120, (real)0.5, hills);
    world.colliders.push_back(&ground);
    world.updateColliders();
    Character character;
    character.addTo(world);
    character.setFeet(Vector3(0, 1, 0));
    int wrong = 0;
    for (int i = 0; i < 900; i++)
    {
        const real angle = (real)i * (real)0.01;
        character.move(world, Vector3(std::cos(angle), 0, std::sin(angle)) * 5, DT);
        world.runPhysics(DT);
        const Vector3 feet = character.getFeet();
        const bool isFine = i < 30 || (character.isOnGround() && std::abs(feet.y - hills(feet.x, feet.z)) < (real)0.12);
        wrong += isFine ? 0 : 1;
    }
    CHECK(wrong == 0);
}

TEST_CASE("A character can only stand up from a crouch where there's room, and sets off triggers")
{
    Level level;
    level.addBox(Vector3(0, (real)1.5, 0), Vector3(1, (real)0.2, 1));
    BoxCollider& zone = level.addBox(Vector3(4, 1, 0), Vector3(1, 1, 1));
    zone.isTrigger = true;
    Character character;
    character.addTo(level.world);
    character.setFeet(Vector3(0, 0, 0));
    REQUIRE(character.setHeight(level.world, 1));
    level.walk(character, Vector3(), 10);
    CHECK_FALSE(character.setHeight(level.world, (real)1.8));
    bool hasEntered = false;
    for (int i = 0; i < 80; i++)
    {
        level.walk(character, Vector3(3, 0, 0), 1);
        hasEntered = hasEntered || !level.world.getEntered().empty();
    }
    CHECK(hasEntered);
    CHECK(character.setHeight(level.world, (real)1.8));
}
