#include "EditorTester.h"

#include <engine/HostedGame.h>

// What the Scene window can show in place of light, and what a frame costs
using core::Data;
using editor::EditorTester;

TEST_CASE("the Scene window shows one part of what surfaces are like")
{
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.giveSettings();
    REQUIRE(tester.editor.getScene().make("assets/editor_test_yard.scene").isOk());
    CHECK(tester.ask("view show").get("what").getText() == "light");
    for (const char* pWhat : { "normals", "colors", "roughness", "metalness", "sun_shadows", "lamp_shadows", "patches", "bounced_light" })
    {
        const Data shown = tester.ask("view show", { { "what", pWhat } });
        CHECK(shown.get("what").getText() == pWhat);
        CHECK(!shown.get("means").getText().empty());
        CHECK(tester.ask("view get").get("show").getText() == pWhat);
        tester.frame(2);
    }
    CHECK(!tester.tryTo("view show", { { "what", "smells" } }).isOk());
    CHECK(tester.ask("view get").get("show").getText() == "bounced_light");
    CHECK(tester.ask("view show", { { "what", "light" } }).get("what").getText() == "light");
}

TEST_CASE("the Scene window is flat for a 2D game, and only slides and zooms then")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    EditorTester tester;
    tester.giveSettings();
    REQUIRE(tester.editor.getScene().make("assets/editor_test_yard.scene", editor::OpenScene::Start::FLAT).isOk());
    const engine::Rectangle picture = tester.findPicture();
    CHECK(tester.ask("view get").get("2d").getFlag()); // As its camera is
    const ImVec2 middle = { picture.x + picture.width * 0.5f, picture.y + picture.height * 0.5f };
    const engine::Camera3D before = tester.getCamera();
    tester.moveMouse(middle);
    tester.press(true, ImGuiMouseButton_Right);
    tester.moveMouse({ middle.x + 60.0f, middle.y + 20.0f });
    tester.press(false, ImGuiMouseButton_Right);
    const engine::Camera3D slid = tester.getCamera();
    CHECK(slid.position.x < before.position.x - 0.1f);
    CHECK(slid.position.y > before.position.y + 0.02f);
    CHECK(slid.target.x == doctest::Approx(slid.position.x));

    CHECK_FALSE(tester.ask("view 2d", { { "on", false } }).getFlag(true));
    tester.frame(60);
    CHECK_FALSE(tester.ask("view get").get("flat").getFlag());
    CHECK(tester.ask("view 2d").getFlag());
    tester.frame(60);
    CHECK(tester.ask("view get").get("flat").getFlag());
    CHECK(tester.getCamera().target.y == doctest::Approx(tester.getCamera().position.y));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a picture refuses to show what there isn't")
{
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.giveSettings();
    REQUIRE(tester.editor.getScene().make("assets/editor_test_yard.scene").isOk());
    CHECK(!tester.tryTo("capture scene", { { "show", "smells" } }).isOk());
    CHECK(!tester.tryTo("capture object", { { "object", "Ground" }, { "show", "smells" } }).isOk());
}

TEST_CASE("only a game that's playing has costs")
{
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.giveSettings();
    CHECK(!tester.tryTo("play costs").isOk());
    CHECK(!tester.tryTo("play light").isOk());
    tester.ask("window open", { { "title", "Costs" } });
    tester.frame(3);
    CHECK(!tester.editor.getPlayer().getGame().isMeasuring());
}
