#include <doctest/doctest.h>

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Texture.h>
#include <objects/Body.h>
#include <objects/Camera.h>
#include <objects/Character.h>
#include <objects/MoveNames.h>
#include <objects/Shape.h>
#include <objects/Sprite.h>
#include <objects/StandIn.h>
#include <objects/Walker.h>
#include <objects/World.h>

// Whoever the player walks about as, whatever their moves are called and whichever are missing
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::GameObject;
using objects::Heading;
using objects::MoveChoice;
using objects::SeenFrom;
using objects::Sprite;
using objects::Walker;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;
    constexpr const char* PICTURE = "test_walker.png";
    constexpr const char* CHOICES = "test_walker.png.import";
    constexpr const char* ROWS = R"({"frame_width":8,"frame_height":8,"frames_per_second":10,"by_row":true,"pixels_per_metre":4,
        "moves":[{"from":"row 1","name":"Hero_Walk"},{"from":"row 2","name":"wave","goes_round":false}]})";

    // Someone two frames wide, with a walk and a wave
    struct Drawn
    {
        Drawn()
        {
            engine::Image picture(16, 16, engine::BLANK);
            picture.paste(engine::Image(4, 6, engine::WHITE), 2, 1);
            picture.paste(engine::Image(4, 6, engine::WHITE), 10, 1);
            picture.paste(engine::Image(4, 6, engine::WHITE), 2, 9);
            REQUIRE(picture.save(PICTURE));
            REQUIRE(engine::writeText(CHOICES, ROWS));
            core::resetFailedAsserts();
        }
        ~Drawn()
        {
            CHECK(core::getNumFailedAsserts() == 0);
            std::remove(PICTURE);
            std::remove(CHOICES);
        }
        Drawn(const Drawn&) = delete;
        Drawn& operator=(const Drawn&) = delete;
    };

    void run(World& world, float seconds)
    {
        const int steps = (int)std::lround(seconds / STEP);
        for (int i = 0; i < steps; i++)
        {
            world.fixedUpdate(STEP);
            world.update(STEP, 1.0f);
        }
    }

    void addFloor(World& world, SeenFrom seenFrom)
    {
        GameObject& floor = world.add("Floor");
        floor.setPosition({ 0.0f, -0.5f, 0.0f });
        Body& body = floor.add<Body>();
        body.kind = Body::Kind::STILL;
        body.seenFrom = seenFrom;
        body.fits = false;
        body.size = { 20.0f, 1.0f, 20.0f };
    }

    Walker& addWalker(World& world, SeenFrom seenFrom)
    {
        GameObject& person = world.add("Person");
        person.add<Character>().seenFrom = seenFrom;
        return person.add<Walker>();
    }
}

TEST_CASE("moves are found by what they're called, and others stand in for those that aren't there")
{
    using Names = std::vector<std::string>;
    CHECK(objects::splitName("HeroWalk_2") == Names{ "hero", "walk", "2" });
    const Names all = { "Idle", "walk tired", "walk", "Run", "JumpUp", "wave" };
    CHECK(objects::chooseMove(all, "walk").name == "walk");
    CHECK(objects::chooseMove(all, "run").isOwn);
    CHECK(objects::chooseMove(all, "jump").name == "JumpUp");
    CHECK(objects::describeMove(all, "fall") == "Your jump, held at its end");
    CHECK_FALSE(objects::isUsualMove("wave"));
    CHECK(objects::isUsualMove("Walk Left"));
    const Names few = { "wave", "walking" };
    const MoveChoice run = objects::chooseMove(few, "run");
    CHECK(run.name == "walking");
    CHECK_FALSE(run.isOwn);
    CHECK(objects::describeMove(few, "run") == "Your walk, faster");
    CHECK(objects::chooseMove(few, "idle").name.empty());
    CHECK(objects::describeMove(few, "idle") == "A plain stand-in");
    CHECK(objects::chooseMove({}, "jump").name.empty());
}

TEST_CASE("a move for the way someone goes is chosen, or turned over from the other side")
{
    const std::vector<std::string> names = { "walk down", "walk up", "walk right", "idle" };
    CHECK(objects::chooseMove(names, "walk", Heading::UP).name == "walk up");
    CHECK(objects::chooseMove(names, "walk", Heading::DOWN).name == "walk down");
    const MoveChoice right = objects::chooseMove(names, "walk", Heading::RIGHT);
    CHECK(right.name == "walk right");
    CHECK_FALSE(right.isFlipped);
    const MoveChoice left = objects::chooseMove(names, "walk", Heading::LEFT);
    CHECK(left.name == "walk right");
    CHECK(left.isFlipped);
    const std::vector<std::string> lefts = { "walk_left" };
    CHECK_FALSE(objects::chooseMove(lefts, "walk", Heading::LEFT).isFlipped);
    CHECK(objects::chooseMove(lefts, "walk", Heading::RIGHT).isFlipped);
    CHECK(objects::chooseMove(names, "idle", Heading::LEFT).isFlipped);
}

TEST_CASE("a walker does the move that goes with what they do, facing where they go")
{
    const Drawn drawn;
    World world;
    addFloor(world, SeenFrom::SIDE);
    Walker& walker = addWalker(world, SeenFrom::SIDE);
    Sprite& sprite = walker.getObject().add<Sprite>();
    sprite.file = PICTURE;
    world.start();
    run(world, 0.3f);
    CHECK(walker.getDoing() == "idle");
    walker.walk({ -1.0f, 0.0f });
    run(world, 0.5f);
    CHECK(walker.getDoing() == "walk");
    CHECK(sprite.getPlaying() == "Hero_Walk");
    CHECK(sprite.isFlipped);
    CHECK(walker.getObject().getPosition().x < -1.0f);
    walker.walk({ 1.0f, 0.0f });
    walker.run(true);
    run(world, 0.5f);
    CHECK(walker.getDoing() == "run");
    CHECK(sprite.getPlaying() == "Hero_Walk");
    CHECK_FALSE(sprite.isFlipped);
    CHECK(sprite.moveSpeed > 1.5f);
    walker.walk({});
    run(world, 0.3f);
    walker.perform("wave");
    run(world, 0.06f);
    CHECK(sprite.getPlaying() == "wave");
    run(world, 0.5f);
    CHECK(walker.getDoing() == "idle");
}

TEST_CASE("a walker's jump is measured, and they're back where they started after falling off")
{
    World world;
    addFloor(world, SeenFrom::ANYWHERE);
    Walker& walker = addWalker(world, SeenFrom::ANYWHERE);
    walker.getObject().add<objects::Shape>();
    walker.deepest = 5.0f;
    core::resetFailedAsserts();
    world.start();
    run(world, 0.2f);
    walker.jump();
    run(world, 0.1f);
    CHECK(walker.getDoing() == "idle");
    run(world, 0.1f);
    CHECK(walker.getDoing() == "jump");
    run(world, 1.0f);
    CHECK(walker.getLastJump().y == doctest::Approx(1.2f).epsilon(0.1));
    walker.run(true);
    walker.walk({ 0.0f, -1.0f });
    float lowest = 0.0f;
    for (int i = 0; i < 400; i++)
    {
        run(world, STEP);
        lowest = std::min(lowest, walker.getObject().getPosition().y);
    }
    CHECK(lowest < -4.0f);
    CHECK(lowest > -8.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the camera goes along with a walker, as far from them as it was put")
{
    World world;
    addFloor(world, SeenFrom::SIDE);
    GameObject& seen = world.add("Camera");
    seen.setPosition({ 0.0f, 2.0f, 10.0f });
    seen.add<objects::Camera>().isFlat = true;
    Walker& walker = addWalker(world, SeenFrom::SIDE);
    core::resetFailedAsserts();
    world.start();
    walker.walk({ 1.0f, 0.0f });
    run(world, 2.0f);
    const float walked = walker.getObject().getPosition().x;
    CHECK(walked > 4.0f);
    CHECK(seen.getPosition().x > walked - 1.0f);
    CHECK(seen.getPosition().z == doctest::Approx(10.0f));
    walker.walk({});
    run(world, 1.0f);
    const float height = seen.getPosition().y;
    walker.jump();
    run(world, 0.25f);
    CHECK(walker.getObject().getPosition().y > 0.5f);
    CHECK(seen.getPosition().y == doctest::Approx(height).epsilon(0.01)); // It doesn't bob with each jump
    walker.view = Walker::View::STAYS;
    const float before = seen.getPosition().x;
    run(world, 0.5f);
    CHECK(seen.getPosition().x == before);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("looking round something has all of it in view")
{
    World world;
    GameObject& thing = world.add("Thing");
    thing.setPosition({ 5.0f, 1.0f, 0.0f });
    thing.add<objects::Shape>();
    thing.setScale({ 4.0f, 4.0f, 4.0f });
    GameObject& seen = world.add("Camera");
    seen.add<objects::Camera>().fieldOfView = 45.0f;
    objects::LookRound& look = seen.add<objects::LookRound>();
    look.around = thing;
    core::resetFailedAsserts();
    world.start();
    run(world, 0.1f);
    const Vector3 first = seen.getPosition();
    const Vector3 middle = { 5.0f, 1.0f, 0.0f };
    CHECK(distance(first, middle) > 6.0f);
    CHECK(dot(seen.getForward(), normalize(middle - first)) > 0.99f);
    run(world, 1.0f);
    CHECK(distance(first, seen.getPosition()) > 0.5f);
    CHECK(core::getNumFailedAsserts() == 0);
}
