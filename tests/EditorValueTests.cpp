#include "EditorTester.h"

#include <engine/Saves.h>
#include <objects/Value.h>

// What's published by name, seen and changed from the editor
using core::Data;
using objects::World;

namespace
{
    constexpr const char* YARD = "assets/editor_test_yard.scene";
    constexpr const char* FILE = "test_values"; // As the project is called Test

    struct ValueCleaner
    {
        ValueCleaner() { engine::Saves(1, FILE).remove(0); }
        ~ValueCleaner() { engine::Saves(1, FILE).remove(0); }
        ValueCleaner(const ValueCleaner&) = delete;
        ValueCleaner& operator=(const ValueCleaner&) = delete;
    };

    void addValue(editor::EditorTester& tester, const std::string& object, const std::string& parent, const std::string& name)
    {
        std::vector<std::pair<std::string, Data>> given = { { "name", object }, { "components", "Value" } };
        if (!parent.empty())
        {
            given.emplace_back("parent", parent);
        }
        tester.ask("object add", given);
        tester.ask("object set", { { "object", object }, { "value", "Value.name" }, { "to", name } });
    }

    // With coins in the scene, and the best there was in what's Global, which is saved
    void open(editor::EditorTester& tester)
    {
        tester.giveSettings();
        REQUIRE(tester.editor.getScene().make(YARD).isOk());
        addValue(tester, "Coins", "", "coins");
        tester.ask("object set", { { "object", "Coins" }, { "value", "Value.full" }, { "to", "12" } });
        addValue(tester, "Best", "Global", "best");
        tester.ask("object set", { { "object", "Best" }, { "value", "Value.saved" }, { "to", "yes" } });
    }

    Data readFile()
    {
        engine::SavedValues saved;
        saved.open("Test");
        return saved.getAll();
    }
}

TEST_CASE("the editor lists what would be published, and what's saved")
{
    const SceneCleaner cleaner;
    const ValueCleaner values;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        CHECK(tester.ask("value list").getCount() == 0);
        open(tester);
        const Data all = tester.ask("value list");
        REQUIRE(all.getCount() == 2);
        CHECK(all.at(0).get("name").getText() == "best");
        CHECK(all.at(0).get("from").getText() == "Global:Best");
        CHECK(all.at(0).get("saved").isNothing());
        CHECK(all.at(1).get("from").getText() == "Coins");
        CHECK(all.at(1).get("full").getNumber() == 12.0);
        CHECK(tester.ask("value list", { { "search", "coin" } }).getCount() == 1);
        CHECK(tester.ask("value get", { { "name", "best" } }).getNumber(-1.0) == 0.0);
        CHECK_FALSE(tester.tryTo("value get", { { "name", "gems" } }).isOk());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's saved can be changed and forgotten while the game is stopped")
{
    const SceneCleaner cleaner;
    const ValueCleaner values;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        CHECK_FALSE(tester.tryTo("value set", { { "name", "coins" }, { "to", "3" } }).isOk()); // It isn't one that's saved
        CHECK_FALSE(tester.tryTo("value set", { { "name", "best" }, { "to", "lots" } }).isOk());
        CHECK(readFile().getCount() == 0);
        tester.ask("value set", { { "name", "best" }, { "to", "9" } });
        CHECK(readFile().get("best").getNumber() == 9.0);
        CHECK(tester.ask("value get", { { "name", "best" } }).getNumber() == 9.0);
        // One that nothing here publishes can be too, as it's in the file
        tester.ask("object delete", { { "object", "Best" } });
        CHECK(tester.ask("value list").at(0).get("from").getText().empty());
        tester.ask("value set", { { "name", "best" }, { "to", "11" } });
        CHECK(readFile().get("best").getNumber() == 11.0);
        CHECK_FALSE(tester.tryTo("value forget").isOk());
        CHECK_FALSE(tester.tryTo("value forget", { { "name", "gems" } }).isOk());
        CHECK_FALSE(tester.tryTo("value forget", { { "name", "best" }, { "all", true } }).isOk());
        tester.ask("value forget", { { "name", "best" } });
        CHECK(readFile().getCount() == 0);
        CHECK(tester.ask("value forget", { { "all", true } }).getText() == "forgot 0 values");
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Values window chooses what publishes one, and forgets what's saved")
{
    const SceneCleaner cleaner;
    const ValueCleaner values;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        tester.ask("value set", { { "name", "best" }, { "to", "9" } });
        tester.ask("window open", { { "title", "Values" } });
        tester.editor.find("Values")->onUpdate(0.02f);
        tester.frame(4);
        tester.click(tester.find("Values", { "Forget All" }));
        tester.frame(3);
        CHECK(readFile().getCount() == 1); // It asks first
        tester.key(ImGuiKey_Escape);
        const ImGuiWindow* pRows = nullptr;
        for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
        {
            pRows = std::string(pEach->Name).find("Values/##values") != std::string::npos ? pEach : pRows;
        }
        REQUIRE(pRows != nullptr);
        const float row = ImGui::GetFrameHeight() + ImGui::GetStyle().CellPadding.y * 2.0f;
        const float top = pRows->Pos.y + ImGui::GetTextLineHeight() + ImGui::GetStyle().CellPadding.y * 2.0f;
        const float quarter = pRows->Size.x / 4.0f;
        tester.click({ pRows->Pos.x + quarter * 3.0f + 20.0f, top + row * 0.4f });
        REQUIRE(tester.editor.getChosenEdits().getChosen().size() == 1);
        CHECK(&tester.editor.getChosenEdits() == tester.editor.findGlobalEdits());
        tester.click({ pRows->Pos.x + quarter * 2.0f + 12.0f, top + row * 0.4f });
        CHECK(readFile().getCount() == 0);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
