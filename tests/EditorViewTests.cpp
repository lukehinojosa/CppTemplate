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
    for (const char* pWhat : { "normals", "colors", "roughness", "metalness", "sun_shadows", "lamp_shadows" })
    {
        const Data shown = tester.ask("view show", { { "what", pWhat } });
        CHECK(shown.get("what").getText() == pWhat);
        CHECK(!shown.get("means").getText().empty());
        CHECK(tester.ask("view get").get("show").getText() == pWhat);
        tester.frame(2);
    }
    CHECK(!tester.tryTo("view show", { { "what", "smells" } }).isOk());
    CHECK(tester.ask("view get").get("show").getText() == "lamp_shadows");
    CHECK(tester.ask("view show", { { "what", "light" } }).get("what").getText() == "light");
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
    tester.ask("window open", { { "title", "Costs" } });
    tester.frame(3);
    CHECK(!tester.editor.getPlayer().getGame().isMeasuring());
}
