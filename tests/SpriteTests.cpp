#include <doctest/doctest.h>

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/FileChoices.h>
#include <engine/SpriteSheet.h>
#include <engine/Storage.h>
#include <engine/Texture.h>
#include <objects/Body.h>
#include <objects/Camera.h>
#include <objects/Character.h>
#include <objects/Sprite.h>
#include <objects/UsualEvents.h>
#include <objects/World.h>

// Drawings that stand in a world, and what's solid when it's flat
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::GameObject;
using objects::SeenFrom;
using objects::Sprite;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;
    constexpr const char* PICTURE = "test_sprite.png";
    constexpr const char* CHOICES = "test_sprite.png.import";

    // Two rows of frames of 8 by 8: three in the first, and one in the second. Each has 4 by 6 pixels drawn, one above the
    // bottom.
    struct Drawn
    {
        explicit Drawn(const std::string& choices)
        {
            engine::Image picture(24, 16, engine::BLANK);
            for (const engine::Vector2 corner : { engine::Vector2{ 0.0f, 0.0f }, { 8.0f, 0.0f }, { 16.0f, 0.0f }, { 0.0f, 8.0f } })
            {
                picture.paste(engine::Image(4, 6, engine::WHITE), (int)corner.x + 2, (int)corner.y + 1);
            }
            REQUIRE(picture.save(PICTURE));
            REQUIRE(engine::writeText(CHOICES, choices));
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

    // Keeps what it hears
    class Hearer : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Hearer";

        std::vector<std::string> heard;

        void connect(objects::Events& events) override
        {
            events.on<objects::Reached>([this](const objects::Reached& reached) { heard.push_back(reached.mark); });
            events.on<objects::Finished>([this](const objects::Finished& finished) { heard.push_back(finished.move); });
        }
    };

    constexpr const char* ROWS = R"({"frame_width":8,"frame_height":8,"frames_per_second":10,"by_row":true,"pixels_per_metre":4,
        "moves":[{"from":"row 1","name":"walk","marks":"footstep 0.1"},{"from":"row 2","name":"jump","speed":2,"goes_round":false}]})";

    void step(World& world, float seconds)
    {
        const int steps = (int)std::lround(seconds / STEP);
        for (int i = 0; i < steps; i++)
        {
            world.fixedUpdate(STEP);
            world.update(STEP, 1.0f);
        }
    }

    GameObject& addSolid(World& world, const std::string& name, Vector3 place, Vector3 size, SeenFrom seenFrom, Body::Kind kind)
    {
        GameObject& object = world.add(name);
        object.setPosition(place);
        Body& body = object.add<Body>();
        body.kind = kind;
        body.fits = false;
        body.size = size;
        body.seenFrom = seenFrom;
        return object;
    }

    Sprite& addSprite(World& world, const std::string& name, Vector3 place)
    {
        GameObject& object = world.add(name);
        object.setPosition(place);
        Sprite& sprite = object.add<Sprite>();
        sprite.file = PICTURE;
        return sprite;
    }
}

TEST_CASE("the rows of a picture are moves, which go by what was chosen for them")
{
    const Drawn drawn(ROWS);
    engine::SpriteSheet sheet;
    REQUIRE(sheet.read(PICTURE));
    REQUIRE(sheet.getMotionCount() == 2);
    const engine::SpriteSheet::Motion& walk = sheet.getMotion(sheet.findMotion("walk"));
    CHECK(walk.frames.size() == 3);
    CHECK(walk.from == "row 1");
    CHECK(walk.goesRound);
    const int jump = sheet.findMotion("jump");
    REQUIRE(jump >= 0);
    CHECK(sheet.getMotion(jump).frames.size() == 1); // Not the empty ones after it
    CHECK_FALSE(sheet.getMotion(jump).goesRound);
    CHECK(sheet.getSeconds(jump) == doctest::Approx(0.05f));
    CHECK(sheet.findStep(0, 0.15f) == 1);
    CHECK(sheet.findStep(0, 0.35f) == 0);
    CHECK(sheet.getPixelsPerMetre() == 4.0f);
    CHECK(sheet.isSolidAt(0, { 2.0f, 1.0f }));
    CHECK_FALSE(sheet.isSolidAt(0, { 1.0f, 1.0f }));
    CHECK_FALSE(sheet.isSolidAt(0, { 90.0f, 1.0f }));
}

TEST_CASE("a sprite stands on its object's place, and only what's drawn of it can be pointed at")
{
    const Drawn drawn(ROWS);
    World world;
    Sprite& sprite = addSprite(world, "Hero", { 3.0f, 2.0f, 0.0f });
    engine::Box box;
    REQUIRE(sprite.findBox(box));
    CHECK(box.lowest.y == doctest::Approx(0.0f)); // Though there's a gap below what's drawn
    CHECK(box.highest.y == doctest::Approx(1.5f));
    CHECK(sprite.getSize().x == doctest::Approx(1.0f));
    const auto isHit = [&sprite](float x, float y) { return sprite.castRay({ { x, y, 5.0f }, { 0.0f, 0.0f, -1.0f } }).isHit; };
    CHECK(isHit(3.0f, 2.7f));
    CHECK(isHit(3.4f, 2.1f));
    CHECK_FALSE(isHit(3.7f, 2.1f));
    CHECK_FALSE(isHit(3.0f, 1.9f));
    sprite.origin = Sprite::Origin::MIDDLE;
    REQUIRE(sprite.findBox(box));
    CHECK(box.lowest.y == doctest::Approx(-0.75f));
    sprite.file = "test_no_sprite.png";
    CHECK_FALSE(sprite.findBox(box));
}

TEST_CASE("sprites are drawn from the back to the front")
{
    const Drawn drawn(ROWS);
    World world;
    const Vector3 forward = { 0.0f, 0.0f, -1.0f };
    Sprite& near = addSprite(world, "Near", { 0.0f, 0.0f, 1.0f });
    Sprite& away = addSprite(world, "Away", { 0.0f, -1.0f, 0.0f });
    CHECK(away.findOrder(forward).isBefore(near.findOrder(forward)));
    away.layer = 1;
    CHECK(near.findOrder(forward).isBefore(away.findOrder(forward)));
    Sprite& low = addSprite(world, "Low", { 0.0f, -2.0f, 0.0f });
    away.layer = 0;
    CHECK_FALSE(away.findOrder(forward).isBefore(low.findOrder(forward)));
    away.isByFoot = true;
    low.isByFoot = true;
    CHECK(away.findOrder(forward).isBefore(low.findOrder(forward)));
    CHECK_FALSE(low.findOrder(forward).isBefore(away.findOrder(forward)));
}

TEST_CASE("a sprite does its move, tells of its marks, and goes back to it after another")
{
    const Drawn drawn(ROWS);
    World world;
    Sprite& sprite = addSprite(world, "Hero", {});
    sprite.move = "walk";
    const std::vector<std::string>& heard = world.add("Hearer").add<Hearer>().heard;
    world.start();
    step(world, 0.16f);
    CHECK(heard == std::vector<std::string>{ "footstep" });
    sprite.play("jump");
    step(world, 0.02f);
    CHECK(sprite.getPlaying() == "jump");
    step(world, 0.1f);
    CHECK(sprite.getPlaying() == "walk");
    REQUIRE(heard.size() >= 2);
    CHECK(heard[1] == "jump");
    world.stop();
}

TEST_CASE("a sprite falls onto a floor and stays on it, as deep in the scene as it was")
{
    const Drawn drawn(ROWS);
    World world;
    addSolid(world, "Floor", { 0.0f, -0.5f, 0.0f }, { 20.0f, 1.0f, 1.0f }, SeenFrom::SIDE, Body::Kind::STILL);
    Sprite& sprite = addSprite(world, "Crate", { 0.0f, 2.0f, 0.5f });
    Body& body = sprite.getObject().add<Body>();
    body.seenFrom = SeenFrom::SIDE;
    GameObject& ball = addSolid(world, "Ball", { 5.0f, 3.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, SeenFrom::SIDE, Body::Kind::MOVES);
    ball.get<Body>()->form = Body::Form::BALL;
    ball.get<Body>()->setVelocity({ 1.0f, 0.0f, 3.0f });
    world.start();
    step(world, 3.0f);
    CHECK(sprite.getObject().getPosition().y == doctest::Approx(0.0f).epsilon(0.02));
    CHECK(sprite.getObject().getPosition().z == doctest::Approx(0.5f));
    CHECK(ball.getPosition().y == doctest::Approx(0.5f).epsilon(0.05));
    CHECK(ball.getPosition().z == doctest::Approx(0.0f));
    CHECK(ball.getPosition().x > 5.2f);
    world.stop();
}

TEST_CASE("nothing falls when it's seen from above, though it's still in the way")
{
    core::resetFailedAsserts();
    World world;
    addSolid(world, "Wall", { 3.0f, 0.0f, 0.0f }, { 1.0f, 6.0f, 1.0f }, SeenFrom::ABOVE, Body::Kind::STILL);
    GameObject& crate = addSolid(world, "Crate", { 0.0f, 4.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, SeenFrom::ABOVE, Body::Kind::MOVES);
    GameObject& person = world.add("Person");
    Character& character = person.add<Character>();
    character.seenFrom = SeenFrom::ABOVE;
    world.start();
    step(world, 1.0f);
    CHECK(crate.getPosition().y == doctest::Approx(4.0f));
    CHECK(person.getPosition().y == doctest::Approx(0.0f));
    character.walk({ 0.0f, 1.0f, 0.0f });
    step(world, 1.0f);
    CHECK(person.getPosition().y == doctest::Approx(1.0f).epsilon(0.2));
    character.walk({ 3.0f, 0.0f, 0.0f });
    step(world, 2.0f);
    CHECK(person.getPosition().x == doctest::Approx(2.5f - character.radius).epsilon(0.05));
    CHECK(person.getPosition().z == doctest::Approx(0.0f));
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("someone in a side view walks, jumps and stands, and never leaves the picture")
{
    core::resetFailedAsserts();
    World world;
    addSolid(world, "Floor", { 0.0f, -0.5f, 0.0f }, { 20.0f, 1.0f, 1.0f }, SeenFrom::SIDE, Body::Kind::STILL);
    addSolid(world, "Wall", { 4.0f, 1.0f, 0.0f }, { 1.0f, 2.0f, 1.0f }, SeenFrom::SIDE, Body::Kind::STILL);
    GameObject& person = world.add("Person");
    person.setPosition({ 0.0f, 0.3f, 0.0f });
    Character& character = person.add<Character>();
    character.seenFrom = SeenFrom::SIDE;
    world.start();
    step(world, 0.5f);
    CHECK(character.isOnGround());
    character.jump();
    step(world, 0.2f);
    CHECK(person.getPosition().y > 0.5f);
    step(world, 1.0f);
    CHECK(character.isOnGround());
    character.walk({ 3.0f, 0.0f, 3.0f });
    step(world, 2.0f);
    CHECK(person.getPosition().z == doctest::Approx(0.0f));
    CHECK(person.getPosition().x == doctest::Approx(3.5f - character.radius).epsilon(0.05));
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a flat camera sees as much of the world as it's told, and gives the usual view back")
{
    core::resetFailedAsserts();
    World world;
    objects::Camera& camera = world.add("Camera").add<objects::Camera>();
    engine::Camera3D aimed{};
    aimed.fovy = 75.0f;
    aimed.projection = engine::Projection::PERSPECTIVE;
    camera.isFlat = true;
    camera.height = 9.0f;
    camera.aim(aimed);
    CHECK(aimed.projection == engine::Projection::ORTHOGRAPHIC);
    CHECK(aimed.fovy == 9.0f);
    camera.isFlat = false;
    camera.aim(aimed);
    CHECK(aimed.projection == engine::Projection::PERSPECTIVE);
    CHECK(aimed.fovy > 30.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}
