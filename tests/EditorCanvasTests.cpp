#include "EditorTester.h"

#include <objects/Canvas.h>
#include <objects/Element.h>

// Canvases made and changed in the editor
using core::Data;
using objects::GameObject;

namespace
{
    constexpr const char* YARD = "assets/editor_test_yard.scene";

    constexpr const char* PLUS = "+"; // Which the icon on the button is

    const GameObject* findNamed(const objects::World& world, const std::string& path)
    {
        const std::vector<GameObject*> objects = world.list();
        const auto it = std::find_if(objects.begin(), objects.end(), [&path](const GameObject* pObject) { return pObject->getPath() == path; });
        return it != objects.end() ? *it : nullptr;
    }
}

TEST_CASE("the Hierarchy's menu adds elements to a canvas, and one when there's none")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        tester.giveSettings();
        REQUIRE(tester.editor.getScene().make(YARD).isOk());
        const objects::World& world = tester.editor.getScene().getWorld();
        CHECK(world.listCanvases().empty());
        const auto add = [&tester](const std::string& name)
        {
            tester.frame(4);
            tester.click(tester.find("Hierarchy", { PLUS }));
            tester.choose("UI");
            tester.choose(name);
        };
        add("Button");
        REQUIRE(world.listCanvases().size() == 1);
        CHECK(findNamed(world, "Canvas/Button") != nullptr);
        add("Row");
        const GameObject* pRow = findNamed(world, "Canvas/Row");
        REQUIRE(pRow != nullptr);
        CHECK(world.listCanvases().size() == 1);
        CHECK(pRow->get<objects::Panel>()->flow == ui::Flow::ROW);
        CHECK(pRow->get<objects::Panel>()->style == "plain");
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a hidden canvas is seen in the editor while something on it is chosen")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        tester.giveSettings();
        REQUIRE(tester.editor.getScene().make(YARD).isOk());
        tester.ask("object add", { { "name", "Pause" }, { "components", "Canvas" } });
        tester.ask("object set", { { "object", "Pause" }, { "value", "Canvas.shown" }, { "to", "no" } });
        tester.ask("object add", { { "name", "Title" }, { "components", "Text" }, { "parent", "Pause" } });
        const objects::World& world = tester.editor.getScene().getWorld();
        const GameObject* pTitle = findNamed(world, "Pause/Title");
        REQUIRE(pTitle != nullptr);
        CHECK(tester.lookIntoCanvases());
        CHECK_FALSE(world.listCanvases().front()->isGone());
        tester.ask("object select", { { "object", "Camera" } });
        CHECK(tester.lookIntoCanvases());
        CHECK_FALSE(tester.lookIntoCanvases());
        world.settleCanvases({ 1280.0f, 720.0f }, 1.0f);
        world.settleCanvases({ 1280.0f, 720.0f }, 1.0f);
        CHECK(world.listCanvases().front()->isGone());
        CHECK_FALSE(world.findCanvasArea(*pTitle).has_value());
        tester.ask("object select", { { "object", "Pause" } });
        CHECK(tester.lookIntoCanvases());
        CHECK_FALSE(world.listCanvases().front()->isGone());
        CHECK(tester.ask("object get", { { "object", "Pause" }, { "value", "Canvas.shown" } }).getFlag(true) == false);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
