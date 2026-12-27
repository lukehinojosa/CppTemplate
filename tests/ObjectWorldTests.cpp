#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <core/Data.h>
#include <engine/Conversions.h>
#include <engine/Lighting.h>
#include <engine/Storage.h>
#include <objects/Body.h>
#include <objects/Camera.h>
#include <objects/Character.h>
#include <objects/Level.h>
#include <objects/Shape.h>
#include <objects/World.h>

// What's solid in a scene: levels, whoever walks about in them, and what bumps into what
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::GameObject;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;

    class Listener : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Listener";

        std::vector<std::string> hit;
        float fastest = 0.0f;
        Vector3 normal{};

        void onKnock(const objects::Knock& knock) override
        {
            hit.push_back(knock.pOther != nullptr ? knock.pOther->getName() : "nothing");
            fastest = std::max(fastest, knock.speed);
            normal = knock.normal;
        }
    };

    GameObject& addGround(World& world)
    {
        GameObject& ground = world.add("Ground");
        ground.setPosition({ 0.0f, -0.5f, 0.0f });
        Body& body = ground.add<Body>();
        body.kind = Body::Kind::STILL;
        body.fits = false;
        body.size = { 40.0f, 1.0f, 40.0f };
        return ground;
    }

    void run(World& world, float seconds)
    {
        const int steps = (int)std::lround(seconds / STEP);
        for (int i = 0; i < steps; i++)
        {
            world.fixedUpdate(STEP);
        }
        world.update(0.0f, 1.0f);
    }
}

TEST_CASE("a character walks, jumps and lands")
{
    core::resetFailedAsserts();
    World world;
    addGround(world);
    GameObject& person = world.add("Person");
    person.setPosition({ 0.0f, 0.5f, 0.0f });
    Character& character = person.add<Character>();
    world.start();
    run(world, 1.0f);
    CHECK(character.isOnGround());
    CHECK(person.getPosition().y == doctest::Approx(0.0f).epsilon(0.03));
    character.walk({ 2.0f, 0.0f, 0.0f });
    run(world, 1.0f);
    CHECK(person.getPosition().x > 1.6f);
    CHECK(person.getPosition().x < 2.1f);
    character.walk({});
    character.jump();
    run(world, 0.2f);
    CHECK_FALSE(character.isOnGround());
    CHECK(person.getPosition().y > 0.5f);
    bool hasLanded = false;
    for (int i = 0; i < 60 && !hasLanded; i++)
    {
        world.fixedUpdate(STEP);
        hasLanded = character.hasLanded();
    }
    CHECK(hasLanded);
    CHECK(character.getFallSpeed() > 2.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a character goes where their object is put, and is seen between steps")
{
    World world;
    addGround(world);
    GameObject& person = world.add("Person");
    Character& character = person.add<Character>();
    world.start();
    run(world, 0.2f);
    person.setPosition({ 5.0f, 0.0f, 3.0f });
    run(world, 0.2f);
    CHECK(person.getPosition().x == doctest::Approx(5.0f));
    character.walk({ 5.0f, 0.0f, 0.0f });
    run(world, 0.5f);
    const float before = person.getPosition().x;
    world.fixedUpdate(STEP);
    world.update(0.0f, 0.0f);
    CHECK(person.getPosition().x == doctest::Approx(before));
    world.update(0.0f, 0.5f);
    CHECK(person.getPosition().x == doctest::Approx(before + 0.05f).epsilon(0.002));
    world.update(0.0f, 1.0f);
    CHECK(person.getPosition().x == doctest::Approx(before + 0.1f).epsilon(0.002));
}

TEST_CASE("someone crouching can only stand where there's room")
{
    World world;
    addGround(world);
    GameObject& person = world.add("Person");
    Character& character = person.add<Character>();
    GameObject& roof = world.add("Roof");
    roof.setPosition({ 0.0f, 5.0f, 0.0f });
    Body& body = roof.add<Body>();
    body.kind = Body::Kind::CARRIED;
    body.fits = false;
    body.size = { 4.0f, 0.2f, 4.0f };
    world.start();
    run(world, 0.2f);
    CHECK(character.setHeight(1.0f));
    roof.setPosition({ 0.0f, 1.4f, 0.0f });
    run(world, 0.1f);
    CHECK_FALSE(character.setHeight(character.height));
    CHECK(character.getHeight() == doctest::Approx(1.0f));
    roof.setPosition({ 0.0f, 5.0f, 0.0f });
    run(world, 0.1f);
    CHECK(character.setHeight(character.height));
}

TEST_CASE("what bumps into something is told how hard, and lying there says nothing")
{
    World world;
    addGround(world);
    GameObject& ball = world.add("Ball");
    ball.setPosition({ 0.0f, 3.0f, 0.0f });
    ball.add<objects::Shape>();
    ball.add<Body>();
    Listener& listener = ball.add<Listener>();
    world.start();
    run(world, 1.0f);
    REQUIRE_FALSE(listener.hit.empty());
    CHECK(listener.hit.front() == "Ground");
    CHECK(listener.fastest > 5.0f);
    CHECK(listener.fastest < 8.0f);
    CHECK(std::abs(listener.normal.y) > 0.9f);
    run(world, 2.0f);
    listener.hit.clear();
    run(world, 1.0f);
    CHECK(listener.hit.empty());
}

TEST_CASE("a carried body is seen between steps, and steps from where it really is")
{
    World world;
    GameObject& lift = world.add("Lift");
    Body& body = lift.add<Body>();
    body.kind = Body::Kind::CARRIED;
    body.fits = false;
    world.start();
    world.fixedUpdate(STEP);
    world.fixedUpdate(STEP);
    lift.setPosition({ 0.0f, 1.0f, 0.0f });
    world.fixedUpdate(STEP);
    world.update(0.0f, 0.25f);
    CHECK(lift.getPosition().y == doctest::Approx(0.25f));
    world.update(0.0f, 0.75f);
    CHECK(lift.getPosition().y == doctest::Approx(0.75f));
    world.fixedUpdate(STEP);
    CHECK(lift.getPosition().y == doctest::Approx(1.0f));
    CHECK((float)body.getRigidBody()->getPosition().y == doctest::Approx(1.0f));
}

TEST_CASE("a cylinder stands on its end and rolls on its side")
{
    World world;
    addGround(world);
    GameObject& barrel = world.add("Barrel");
    barrel.setPosition({ 0.0f, 0.55f, 0.0f });
    Body& body = barrel.add<Body>();
    body.form = Body::Form::CYLINDER;
    body.fits = false;
    body.size = { 0.7f, 1.0f, 0.7f };
    world.start();
    run(world, 2.0f);
    CHECK(barrel.getPosition().y == doctest::Approx(0.5f).epsilon(0.05));
    CHECK(rotate({ 0.0f, 1.0f, 0.0f }, barrel.getWorldTurn()).y > 0.99f);
    CHECK(body.getCollider()->type == cyclone::ColliderType::Convex);
}

TEST_CASE("a body thrown before it has started keeps its speed")
{
    World world;
    GameObject& ball = world.add("Ball");
    Body& body = ball.add<Body>();
    body.setVelocity({ 5.0f, 0.0f, 0.0f });
    world.start();
    run(world, 0.5f);
    CHECK(ball.getPosition().x == doctest::Approx(2.5f).epsilon(0.05));
}

TEST_CASE("a level is solid, lights the scene and can be walked on")
{
    core::resetFailedAsserts();
    World world;
    GameObject& place = world.add("Level");
    objects::Level& level = place.add<objects::Level>();
    level.file = TEST_LEVEL;
    REQUIRE(level.getLevel() != nullptr);
    engine::Lighting lighting;
    world.light(lighting, {});
    CHECK(lighting.lights.size() == 4u);
    engine::Box box;
    CHECK(level.findBox(box));
    CHECK(box.highest.x - box.lowest.x > 30.0f);

    GameObject& person = world.add("Person");
    person.setPosition(level.getLevel()->find("start")->getPosition());
    const Character& character = person.add<Character>();
    world.start();
    run(world, 0.5f);
    CHECK(world.getPhysics().colliders.size() > 20u);
    CHECK(character.isOnGround());
    level.isSolid = false;
    level.onChanged();
    run(world, 0.5f);
    CHECK(person.getPosition().y < -1.0f);
    world.stop();
    CHECK(world.getPhysics().colliders.empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a level whose file is missing is only that")
{
    World world;
    objects::Level& level = world.add("Level").add<objects::Level>();
    level.file = "assets/no such level.glb";
    CHECK(level.getLevel() == nullptr);
    engine::Box box;
    CHECK_FALSE(level.findBox(box));
    world.start();
    run(world, 0.1f);
    CHECK(world.getPhysics().colliders.empty());
}

TEST_CASE("a camera object goes where a camera is")
{
    World world;
    const objects::Camera& camera = world.add("Camera").add<objects::Camera>();
    engine::Camera3D wanted{};
    wanted.position = { 1.0f, 2.0f, 3.0f };
    wanted.target = wanted.position + normalize(Vector3{ 0.6f, -0.5f, 0.8f });
    wanted.up = normalize(Vector3{ 0.1f, 1.0f, 0.05f });
    wanted.fovy = 60.0f;
    camera.follow(wanted);
    engine::Camera3D got = wanted;
    camera.aim(got);
    CHECK(distance(got.position, wanted.position) < 1e-4f);
    CHECK(dot(normalize(got.target - got.position), normalize(wanted.target - wanted.position)) > 0.9999f);
    const Vector3 ahead = normalize(wanted.target - wanted.position);
    const Vector3 up = normalize(wanted.up - ahead * dot(wanted.up, ahead));
    CHECK(dot(rotate({ 0.0f, 1.0f, 0.0f }, camera.getObject().getWorldTurn()), up) > 0.9999f);
}

TEST_CASE("the playground's scene has all it needs")
{
    const std::string assets = PLAYGROUND_ASSETS;
    const core::Result<core::Data> scene = core::Data::read(engine::readText(assets + "/playground.scene"));
    REQUIRE(scene.isOk());
    const core::Data& all = scene.getValue().get("objects");
    int coins = 0;
    for (std::size_t i = 0; i < all.getCount(); i++)
    {
        const std::string prefab = all.at(i).get("prefab").getText();
        coins += prefab == "assets/coin.prefab" ? 1 : 0;
        if (!prefab.empty())
        {
            CAPTURE(prefab);
            CHECK(std::filesystem::exists(assets + prefab.substr(std::string("assets").size())));
        }
    }
    CHECK(all.getCount() > 40u);
    CHECK(coins == 10);
}
