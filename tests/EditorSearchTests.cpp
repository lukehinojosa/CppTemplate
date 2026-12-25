#include "EditorTester.h"

#include <editor/Search.h>
#include <engine/Storage.h>

// Finding commands, objects and files with one search
using core::Data;
using editor::EditorTester;
using editor::Found;

namespace
{
    int rate(const char* pName, const std::vector<std::string>& words, const char* pOther = "", const char* pHelp = "")
    {
        return editor::rateMatch(pName, pOther, pHelp, words);
    }

    // The first that's found, as its kind and name
    std::string findFirst(EditorTester& tester, const std::string& text)
    {
        const std::vector<Found> found = tester.editor.search(text);
        return found.empty() ? "nothing" : std::to_string((int)found.front().kind) + " " + found.front().name;
    }

    bool has(const std::vector<Found>& found, const std::string& target)
    {
        return std::any_of(found.begin(), found.end(), [&target](const Found& each) { return each.target == target; });
    }

    void openWith(EditorTester& tester, const char* pText)
    {
        tester.key(ImGuiKey_K, ImGuiMod_Ctrl);
        REQUIRE(tester.getSearch().isOpen());
        tester.type(pText);
        CHECK(tester.getSearch().getText() == pText);
        REQUIRE(!tester.getSearch().getFound().empty());
    }

    void fillScene(EditorTester& tester)
    {
        tester.giveSettings();
        REQUIRE(tester.editor.getScene().make("assets/editor_test_yard.scene").isOk());
        tester.ask("object add", { { "name", "Post" } });
        tester.ask("object add", { { "name", "Lamp" }, { "parent", "Post" }, { "components", "Light" } });
        tester.ask("object add", { { "name", "Lamp Shade" } });
        tester.ask("object select");
        tester.frame(3);
    }
}

TEST_CASE("a name that fits better is rated higher")
{
    CHECK(rate("Lamp", { "lamp" }) > rate("Lamp Shade", { "lamp" }));
    CHECK(rate("Lamp Shade", { "lamp" }) > rate("Street Lamp", { "lamp" }));
    CHECK(rate("Street Lamp", { "lamp" }) > rate("Clamp", { "lamp" }));
    CHECK(rate("Clamp", { "lamp" }) > rate("Post", { "lamp" }, "Lamp"));
    CHECK(rate("Post", { "lamp" }, "Lamp") > rate("Post", { "lamp" }, "", "Has a lamp on it"));
    CHECK(rate("Post", { "lamp" }) == 0);
}

TEST_CASE("words are found in any order, and all of them have to be there")
{
    CHECK(rate("Step Back", { "back", "step" }) > 0);
    CHECK(rate("Step Back", { "back", "stop" }) == 0);
    CHECK(rate("Step Back", { "sb" }) > 0);
    CHECK(rate("DoorBell", { "bell" }) > rate("Doorbell", { "bell" }));
    CHECK(rate("crate.prefab", { ".prefab" }) > 0);
    CHECK(rate("Lamp", {}) > 0);
    CHECK(rate("a", { "abc" }) == 0);
    CHECK(rate("Caf\xC3\xA9", { "caf\xC3\xA9" }) > 0);
}

TEST_CASE("a typed line is split into words, with quotes around spaces")
{
    using Words = std::vector<std::string>;
    CHECK(editor::splitWords("object  set \"Lamp Shade\" name ") == Words{ "object", "set", "Lamp Shade", "name" });
    CHECK(editor::splitWords("a \"\" b") == Words{ "a", "", "b" });
    CHECK(editor::splitWords("say \"not done") == Words{ "say", "not done" });
    CHECK(editor::splitWords("   ").empty());
}

TEST_CASE("one search finds commands, objects and files")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    fillScene(tester);
    REQUIRE(engine::writeText(std::string(FOLDER) + "/" + TEST_ASSETS + "/lamp.txt", "a lamp"));
    (void)tester.editor.getFiles().lookAgain();
    CHECK(findFirst(tester, "lamp") == "1 Lamp");
    CHECK(findFirst(tester, "lamp sh") == "1 Lamp Shade");
    CHECK(findFirst(tester, "lamp.txt") == "2 lamp.txt");
    CHECK(findFirst(tester, "undo") == "0 Undo");
    CHECK(findFirst(tester, "hierarchy") == "0 Hierarchy");
    CHECK(findFirst(tester, "nothing is called this") == "nothing");
    CHECK(tester.editor.search("light", Found::Kind::OBJECT).size() == 2); // By its component, as the sun has it too
    CHECK(tester.editor.search("post lamp", Found::Kind::OBJECT).front().name == "Lamp"); // By what it's inside
    for (const Found& found : tester.editor.search("lamp", Found::Kind::FILE))
    {
        CHECK(found.kind == Found::Kind::FILE);
    }
    CHECK(tester.editor.search("").empty()); // Until something has been used
    CHECK(tester.editor.search("", Found::Kind::OBJECT).size() == 7); // A new scene has four
    const Data told = tester.ask("search find", { { "text", "lamp" }, { "count", 1 } });
    REQUIRE(told.getCount() == 1);
    CHECK(told.at(0).get("name").getText() == "Lamp");
    CHECK(told.at(0).get("kind").getText() == "object");
    CHECK(!tester.tryTo("search find", { { "text", "lamp" }, { "count", 0 } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's found is used with the keys")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    fillScene(tester);
    openWith(tester, "lamp");
    CHECK(tester.getSearch().getPlace() == 0);
    tester.key(ImGuiKey_DownArrow);
    CHECK(tester.getSearch().getPlace() == 1);
    const std::string wanted = tester.getSearch().getFound()[1].name;
    tester.key(ImGuiKey_Enter);
    CHECK(!tester.getSearch().isOpen());
    CHECK(wanted == "Lamp Shade");
    CHECK(listNames(*tester.editor.getEdits().getWorld()) == "Camera Sun Sky Ground Post Post/Lamp Lamp Shade");
    REQUIRE(tester.editor.getEdits().getChosen().size() == 1);
    CHECK(tester.editor.getEdits().find(tester.editor.getEdits().getChosen().front())->getName() == wanted);

    tester.key(ImGuiKey_K, ImGuiMod_Ctrl); // With nothing typed it's what was used last
    REQUIRE(tester.getSearch().getFound().size() == 1);
    CHECK(tester.getSearch().getFound().front().name == "Lamp Shade");
    tester.key(ImGuiKey_Escape);
    CHECK(!tester.getSearch().isOpen());

    openWith(tester, "undo");
    tester.key(ImGuiKey_Enter);
    CHECK(listNames(*tester.editor.getEdits().getWorld()) == "Camera Sun Sky Ground Post Post/Lamp");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the search goes round its list and between kinds")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    fillScene(tester);
    openWith(tester, "lamp");
    tester.key(ImGuiKey_UpArrow);
    CHECK(tester.getSearch().getPlace() == tester.getSearch().getFound().size() - 1);
    tester.key(ImGuiKey_DownArrow);
    CHECK(tester.getSearch().getPlace() == 0);
    tester.key(ImGuiKey_Tab);
    CHECK(tester.getSearch().getText() == "lamp");
    CHECK(!has(tester.getSearch().getFound(), tester.editor.search("lamp", Found::Kind::OBJECT).front().target));
    tester.key(ImGuiKey_Tab);
    CHECK(tester.getSearch().getFound().size() == 2);
    tester.type(" sh"); // The text still has the keys
    CHECK(tester.getSearch().getFound().size() == 1);
    tester.ask("search open", { { "text", "post" } }); // While it's open already
    tester.frame(3);
    CHECK(tester.getSearch().getText() == "post");
    REQUIRE(!tester.getSearch().getFound().empty());
    CHECK(tester.getSearch().getFound().front().name == "Post");
    tester.type("er");
    CHECK(tester.getSearch().getText() == "poster");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a command is typed out in the search, and answers there")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    fillScene(tester);
    openWith(tester, "object set");
    CHECK(tester.getSearch().getFound().front().target == "object set");
    tester.key(ImGuiKey_Enter); // It needs more, so that's asked for
    REQUIRE(tester.getSearch().isOpen());
    CHECK(tester.getSearch().getText() == "object set ");
    CHECK(tester.getSearch().getAnswer().starts_with("object set <"));
    tester.type("\"Lamp Shade\" position.y 3");
    tester.key(ImGuiKey_Enter);
    CHECK(tester.getSearch().isOpen()); // To read what it says
    CHECK(!tester.getSearch().getAnswer().empty());
    CHECK(tester.editor.getEdits().getWorld()->find("Lamp Shade")->getPosition().y == doctest::Approx(3.0f));
    tester.key(ImGuiKey_Escape);

    openWith(tester, "object get Nobody");
    tester.key(ImGuiKey_Enter);
    CHECK(tester.getSearch().isOpen());
    CHECK(tester.getSearch().getAnswer().find("Nobody") != std::string::npos);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what can't be used now says so, and an object that's added while searching is found")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    fillScene(tester);
    openWith(tester, "step back");
    CHECK(!tester.editor.canUse(tester.getSearch().getFound().front()));
    tester.key(ImGuiKey_Enter);
    CHECK(tester.getSearch().isOpen());
    CHECK(!tester.getSearch().getAnswer().empty());
    tester.key(ImGuiKey_Escape);
    openWith(tester, "lamp");
    const std::size_t before = tester.getSearch().getFound().size();
    tester.key(ImGuiKey_DownArrow);
    const std::string chosen = tester.getSearch().getFound()[1].target;
    tester.ask("object add", { { "name", "Lamp" } });
    tester.frame(2);
    CHECK(tester.getSearch().getFound().size() == before + 1);
    CHECK(tester.getSearch().getFound()[tester.getSearch().getPlace()].target == chosen);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the search waits for a question to be answered")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    fillScene(tester);
    tester.editor.askName("Save layout", "layout save");
    tester.frame(3);
    REQUIRE(ImGui::GetTopMostPopupModal() != nullptr);
    tester.key(ImGuiKey_K, ImGuiMod_Ctrl);
    CHECK(!tester.getSearch().isOpen());
    CHECK(ImGui::GetTopMostPopupModal() != nullptr);
    CHECK(!tester.tryTo("search open").isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's found is used with the mouse")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    fillScene(tester);
    openWith(tester, "lamp");
    const ImGuiWindow* pRows = nullptr;
    for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
    {
        pRows = std::string(pEach->Name).find("/##found") != std::string::npos ? pEach : pRows;
    }
    REQUIRE(pRows != nullptr);
    tester.click({ pRows->Pos.x + 100.0f, pRows->Pos.y + ImGui::GetFrameHeight() * 1.5f });
    CHECK(!tester.getSearch().isOpen());
    REQUIRE(tester.editor.getEdits().getChosen().size() == 1);
    CHECK(tester.editor.getEdits().find(tester.editor.getEdits().getChosen().front())->getName() == "Lamp Shade");
    tester.key(ImGuiKey_K, ImGuiMod_Ctrl);
    CHECK(tester.getSearch().isOpen());
    tester.click({ 20.0f, 880.0f }); // Beside it
    CHECK(!tester.getSearch().isOpen());
    CHECK(core::getNumFailedAsserts() == 0);
}
