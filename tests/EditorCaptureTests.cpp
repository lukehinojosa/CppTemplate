#include "EditorTester.h"

#include <cmath>

#include <engine/Lighting.h>
#include <objects/Light.h>
#include <objects/Shape.h>

#include "../libs/editor/src/AroundShots.h"

// Pictures of an object from every side
using editor::Angle;
using editor::EditorTester;
using editor::ObjectSet;
using engine::Vector2;
using engine::Vector3;
using objects::GameObject;
using objects::World;

namespace
{
    GameObject& addBox(World& world, const char* pName, Vector3 position, Vector3 scale)
    {
        GameObject& object = world.add(pName);
        object.setPosition(position);
        object.setScale(scale);
        (void)object.add<objects::Shape>();
        return object;
    }

    // Seen from one of the angles, named as on the sheet
    std::string listInTheWay(const World& world, const GameObject& wanted, const std::string& side)
    {
        const std::array<const World*, 1> worlds = { &world };
        const std::vector<Vector3> corners = editor::findCorners({ &wanted });
        std::string names;
        for (const Angle& angle : editor::getAngles())
        {
            if (side == angle.pName)
            {
                for (const GameObject* pObject : editor::findInTheWay(worlds, ObjectSet{ &wanted }, editor::fitCamera(angle.facing, corners)))
                {
                    names += (names.empty() ? "" : " ") + pObject->getName();
                }
                return names;
            }
        }
        FAIL("there's no such side");
        return names;
    }
}

TEST_CASE("an object fills each picture of it, from every side")
{
    core::resetFailedAsserts();
    World world;
    const std::array<Vector3, 4> shapes = { { { 1.0f, 1.0f, 1.0f }, { 12.0f, 0.1f, 0.1f }, { 0.02f, 0.05f, 0.02f }, { 30.0f, 0.2f, 40.0f } } };
    for (const Vector3 shape : shapes)
    {
        GameObject& object = addBox(world, "Thing", { 40.0f, 3.0f, -7.0f }, shape);
        object.setAngles({ 20.0f, 50.0f, 0.0f });
        const std::vector<Vector3> corners = editor::findCorners({ &object });
        REQUIRE(corners.size() == 8);
        for (const Angle& angle : editor::getAngles())
        {
            const engine::Camera3D camera = editor::fitCamera(angle.facing, corners);
            const editor::SceneSight sight(camera, { -1.0f, -1.0f, 2.0f, 2.0f });
            float furthest = 0.0f;
            for (const Vector3 corner : corners)
            {
                const std::optional<Vector2> spot = sight.find(corner);
                REQUIRE(spot.has_value());
                furthest = std::max({ furthest, std::abs(spot->x), std::abs(spot->y) });
            }
            CAPTURE(angle.pName);
            CHECK(furthest < 0.95f);
            CHECK(furthest > (shape.x < 0.1f ? 0.1f : 0.85f)); // A tiny one can't be seen from any nearer
        }
        world.remove(object);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the pictures go all around, above and below, and an object's front stays its front")
{
    core::resetFailedAsserts();
    World world;
    GameObject& object = addBox(world, "Thing", {}, { 1.0f, 1.0f, 1.0f });
    const std::vector<Vector3> corners = editor::findCorners({ &object });
    std::vector<Vector3> eyes;
    for (const Angle& angle : editor::getAngles())
    {
        const engine::Camera3D camera = editor::fitCamera(angle.facing, corners);
        eyes.push_back(normalize(camera.position));
    }
    CHECK(eyes[0].z < -0.9f); // The way it faces
    CHECK(eyes[1].x > 0.9f);
    CHECK(eyes[2].z > 0.9f);
    CHECK(eyes[3].x < -0.9f);
    CHECK((eyes[4].x > 0.3f && eyes[4].z < -0.3f));
    CHECK((eyes[5].x > 0.3f && eyes[5].z > 0.3f));
    CHECK(eyes[8].y > 0.99f);
    CHECK(eyes[9].y < -0.99f);

    // Wherever someone looks from, one of the pictures is from near there
    for (int i = 0; i < 200; i++)
    {
        const float height = 1.0f - 2.0f * ((float)i + 0.5f) / 200.0f;
        const float around = (float)i * 2.399963f;
        const float across = std::sqrt(1.0f - height * height);
        const Vector3 way = { std::cos(around) * across, height, std::sin(around) * across };
        float nearest = -1.0f;
        for (const Vector3 eye : eyes)
        {
            nearest = std::max(nearest, dot(way, eye));
        }
        CHECK(engine::toDegrees(std::acos(std::min(nearest, 1.0f))) < 62.0f);
    }

    CHECK(editor::findTurn(object) == doctest::Approx(0.0f));
    object.setAngles({ 0.0f, -90.0f, 0.0f });
    const engine::Camera3D turned = editor::fitCamera({ editor::getAngles()[0].facing.turn + editor::findTurn(object), 0.0f }, editor::findCorners({ &object }));
    CHECK(dot(normalize(turned.position), object.getForward()) > 0.99f);
    object.setAngles({ 90.0f, 0.0f, 0.0f });
    CHECK(editor::findTurn(object) == doctest::Approx(0.0f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what hides an object from a side is left out, and what only stands by it isn't")
{
    core::resetFailedAsserts();
    World world;
    const GameObject& crate = addBox(world, "Crate", { 0.0f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f });
    (void)addBox(world, "Ground", { 0.0f, -0.5f, 0.0f }, { 50.0f, 1.0f, 50.0f });
    GameObject& wall = addBox(world, "Wall", { 0.0f, 2.0f, -1.5f }, { 6.0f, 4.0f, 0.2f });
    (void)addBox(world, "Post", { 1.5f, 0.5f, 0.0f }, { 0.05f, 1.0f, 0.05f });
    CHECK(listInTheWay(world, crate, "front") == "Wall");
    CHECK(listInTheWay(world, crate, "back").empty());
    CHECK(listInTheWay(world, crate, "right").empty()); // The post hides too little
    CHECK(listInTheWay(world, crate, "top").empty());
    CHECK(listInTheWay(world, crate, "bottom") == "Ground");
    wall.setActive(false);
    CHECK(listInTheWay(world, crate, "front").empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a world is lit without what's left out")
{
    World world;
    world.add("Lamp").add<objects::Light>();
    const GameObject& other = world.add("Other");
    world.find("Other")->add<objects::Light>();
    engine::Lighting lighting;
    world.light(lighting, {});
    CHECK(lighting.lights.size() == 2);
    lighting.lights.clear();
    const objects::LeftOut leftOut = [&other](const GameObject& object) { return &object == &other; };
    world.light(lighting, {}, &leftOut);
    CHECK(lighting.lights.size() == 1);
}

TEST_CASE("pictures are put on a sheet in rows, each under its label")
{
    core::resetFailedAsserts();
    std::vector<editor::SheetPart> parts;
    for (int i = 0; i < 5; i++)
    {
        parts.push_back({ engine::Image(10, 10, { (unsigned char)(i * 40), 0, 0, 255 }), engine::Image(10, 3, engine::WHITE) });
    }
    const engine::Image sheet = editor::makeSheet(parts, 4);
    CHECK(sheet.getWidth() == 4 * 10 + 3 * 4);
    CHECK(sheet.getHeight() == 2 * 13 + 4);
    CHECK(sheet.getPixel(14, 0).g == 255);
    CHECK(sheet.getPixel(14, 3).r == 40);
    CHECK(sheet.getPixel(5, 25).r == 160);
    CHECK(sheet.getPixel(5, 18).g == 255);
    CHECK(editor::makeSheet({}, 4).isEmpty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Hierarchy's menu has pictures of what's clicked")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        EditorTester tester;
        REQUIRE(tester.editor.getScene().make("assets/editor_test_yard.scene", editor::OpenScene::Start::EMPTY).isOk());
        tester.ask("object add", { { "name", "Barn" }, { "components", "Shape" } });
        tester.ask("object add", { { "name", "Crate" }, { "components", "Shape" } }); // Which leaves this one chosen
        tester.frame(6);
        tester.click(tester.findRow(0), 1);
        tester.choose("Picture from every side"); // Which says there's no window, as there's none in a test
        REQUIRE(tester.editor.getChosenEdits().getChosen().size() == 1);
        CHECK(tester.editor.getChosenEdits().find(tester.editor.getChosenEdits().getChosen().front())->getName() == "Barn");
        CHECK(tester.editor.getCommands().find("capture object") != nullptr);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the command for pictures of an object says what's wrong")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    EditorTester tester;
    CHECK_FALSE(tester.tryTo("capture object", { { "object", "Crate" } }).isOk());
    REQUIRE(tester.editor.getScene().make("assets/editor_test_yard.scene", editor::OpenScene::Start::EMPTY).isOk());
    CHECK(tester.tryTo("capture object").getError().find("nothing is chosen") != std::string::npos);
    CHECK(tester.tryTo("capture object", { { "object", "Crate" } }).getError().find("Crate") != std::string::npos);
    tester.ask("object add", { { "name", "Crate" }, { "components", "Shape" } });
    CHECK(tester.tryTo("capture object", { { "size", 5 } }).getError().find("size") != std::string::npos);
    CHECK(tester.tryTo("capture object").getError().find("window") != std::string::npos);
    tester.ask("object set", { { "object", "Crate" }, { "value", "active" }, { "to", "no" } });
    CHECK(tester.tryTo("capture object").getError().find("turned off") != std::string::npos);
    CHECK(core::getNumFailedAsserts() == 0);
}
