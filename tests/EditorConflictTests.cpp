#include "EditorTester.h"

#include <editor/Git.h>
#include <engine/Storage.h>
#include <objects/Light.h>
#include <objects/SceneConflicts.h>
#include <objects/SceneMerge.h>

#include "../libs/editor/src/SceneCheck.h"

using core::Data;
using editor::Edits;
using objects::GameObject;
using objects::World;

namespace
{
    constexpr const char* YARD = "assets/editor_test_yard.scene";

    // The same scene as two people changed it, and merged: both moved the camera and made the sun brighter, one deleted
    // the sky while the other renamed it, and one added a tree
    Data makeMerged(const Data& base)
    {
        World here;
        World there;
        REQUIRE(here.load(base).isOk());
        REQUIRE(there.load(base).isOk());
        here.find("Camera")->setPosition({ 1.0f, 1.0f, 1.0f });
        there.find("Camera")->setPosition({ 2.0f, 2.0f, 2.0f });
        here.find("Sun")->get<objects::Light>()->intensity = 3.0f;
        there.find("Sun")->get<objects::Light>()->intensity = 5.0f;
        here.remove(*here.find("Sky"));
        there.find("Sky")->setName("Evening");
        there.add("Tree");
        return objects::mergeScenes({ base, here.save(), there.save(), "main", "lamps" }, [](const std::string&) { return Data(); });
    }

    void open(editor::EditorTester& tester)
    {
        editor::OpenScene& scene = tester.editor.getScene();
        REQUIRE(scene.make(YARD).isOk());
        const Data merged = makeMerged(scene.getWorld().save());
        REQUIRE(engine::writeText(std::string(FOLDER) + "/" + YARD, merged.write()));
        REQUIRE(scene.open(YARD).isOk());
        REQUIRE(scene.getSettling().getConflicts().list.size() == 3);
    }

    Data readFile() { return engine::readData(std::string(FOLDER) + "/" + YARD).getValue(); }
}

TEST_CASE("what two people both changed is settled in the editor, and can be undone")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        editor::OpenScene& scene = tester.editor.getScene();
        World& world = scene.getWorld();
        CHECK(listNames(world) == "Camera Sun Ground Tree");
        CHECK(scene.isSaved());
        const Data listed = tester.ask("scene conflicts");
        REQUIRE(listed.getCount() == 3);
        std::string names;
        for (std::size_t i = 0; i < listed.getCount(); i++)
        {
            names += listed.at(i).get("object").getText() + " " + listed.at(i).get("value").getText() + ": " + listed.at(i).get("main").getText() + " or " + listed.at(i).get("lamps").getText() + "\n";
            CHECK_FALSE(listed.at(i).get("settled").getFlag());
        }
        CHECK(names == "Evening : deleted or kept\nCamera position: [1.0, 1.0, 1.0] or [2.0, 2.0, 2.0]\nSun Light.intensity: 3.0 or 5.0\n");

        // Keeping what's here changes nothing but that it's settled
        tester.ask("scene settle", { { "which", "2" }, { "side", "here" } });
        CHECK_FALSE(scene.isSaved());
        CHECK(world.find("Camera")->getPosition().x == 1.0f);
        tester.ask("scene settle", { { "which", "3" }, { "side", "there" } });
        CHECK(world.find("Sun")->get<objects::Light>()->intensity == 5.0f);
        tester.ask("scene settle", { { "which", "1" }, { "side", "there" } });
        CHECK(world.find("Evening") != nullptr);

        // Undoing one has it be settled again
        CHECK(scene.getEdits().undo() == "Settle Evening");
        CHECK(world.find("Evening") == nullptr);
        CHECK(listNames(world) == "Camera Sun Ground Tree");
        CHECK_FALSE(tester.ask("scene conflicts").at(0).get("settled").getFlag());
        CHECK(tester.ask("scene conflicts").at(2).get("settled").getFlag());

        // Those that aren't stay in the file
        REQUIRE(scene.save().isOk());
        CHECK(scene.isSaved());
        REQUIRE(objects::readConflicts(readFile()).list.size() == 1);
        CHECK(objects::readConflicts(readFile()).there == "lamps");
        CHECK(tester.ask("scene settle", { { "which", "all" }, { "side", "there" } }).at(0).get("settled").getFlag());
        REQUIRE(scene.save().isOk());
        CHECK_FALSE(readFile().has("conflicts"));
        CHECK_FALSE(tester.tryTo("scene conflicts").isOk()); // There are none
        CHECK(world.find("Evening") != nullptr);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a conflict can be settled with something else, all at once, and after the editor was cut short")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        editor::OpenScene& scene = tester.editor.getScene();
        REQUIRE(scene.getEdits().set({ scene.getWorld().find("Camera")->getId() }, "position", objects::writeValue(engine::Vector3{ 7.0f, 7.0f, 7.0f })).isOk());
        CHECK_FALSE(tester.ask("scene conflicts").at(1).get("settled").getFlag()); // Not until someone says so
        CHECK(tester.ask("scene settle", { { "which", "2" }, { "side", "now" } }).at(1).get("settled").getFlag());
        CHECK(scene.getWorld().find("Camera")->getPosition().x == 7.0f);

        scene.keepCopy();
        editor::OpenScene again(std::string(FOLDER) + "/.editor/unsaved");
        again.setProject(FOLDER, "test");
        REQUIRE(again.recover());
        CHECK(again.getSettling().getConflicts().list.size() == 2);
        CHECK(again.getWorld().find("Camera")->getPosition().x == 7.0f);
        again.unload();

        tester.ask("scene settle", { { "which", "all" }, { "side", "there" } });
        CHECK(scene.getWorld().find("Camera")->getPosition().x == 7.0f); // It was settled already
        CHECK(scene.getWorld().find("Sun")->get<objects::Light>()->intensity == 5.0f);
        CHECK(scene.getWorld().find("Evening") != nullptr);
        CHECK(scene.getEdits().undo() == "Settle conflicts"); // Both at once
        CHECK(scene.getWorld().find("Sun")->get<objects::Light>()->intensity == 3.0f);
        CHECK_FALSE(tester.tryTo("scene settle", { { "which", "9" }, { "side", "here" } }).isOk());
        CHECK_FALSE(tester.tryTo("scene settle", { { "which", "1" }, { "side", "mine" } }).isOk());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Conflicts window settles with the mouse")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        tester.editor.show(*tester.editor.find("Conflicts"));
        tester.frame(6);
        open(tester);
        CHECK(tester.editor.getScene().getSettling().takeNew());
        CHECK_FALSE(tester.editor.getScene().getSettling().takeNew());
        tester.frame(3);
        const World& world = tester.editor.getScene().getWorld();
        const ImGuiWindow* pList = nullptr;
        for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
        {
            pList = std::string(pEach->Name).find("Conflicts/##conflicts") != std::string::npos ? pEach : pList;
        }
        REQUIRE(pList != nullptr);
        const std::string name = pList->Name;
        // The rows go by number, which the tester's names can't be
        const auto findChoice = [&tester, &name](int row, const char* pLabel)
        {
            const ImGuiWindow* pWindow = ImGui::FindWindowByName(name.c_str());
            const ImGuiID id = ImHashStr(pLabel, 0, ImHashData(&row, sizeof(row), pWindow->ID));
            for (int down = 0; down < (int)pWindow->Size.y; down += 5)
            {
                const ImVec2 place = { pWindow->Pos.x + 34.0f, pWindow->Pos.y + (float)down };
                tester.moveMouse(place);
                if (ImGui::GetCurrentContext()->HoveredId == id)
                {
                    return ImVec2(place.x, place.y + 3.0f);
                }
            }
            FAIL("it isn't in the window");
            return ImVec2();
        };
        tester.click(findChoice(1, "[2.0, 2.0, 2.0]##there"));
        CHECK(world.find("Camera")->getPosition().x == 2.0f);
        tester.click(findChoice(1, "[1.0, 1.0, 1.0]##here"));
        CHECK(world.find("Camera")->getPosition().x == 1.0f);
        tester.click(findChoice(0, "kept##there"));
        CHECK(world.find("Evening") != nullptr);
        tester.click(tester.find("Conflicts", { "Take all from lamps##there" }));
        CHECK(world.find("Sun")->get<objects::Light>()->intensity == 5.0f);
        CHECK(world.find("Camera")->getPosition().x == 1.0f);
        tester.frame(2);
        tester.click(tester.find("Conflicts", { "Save" }));
        CHECK_FALSE(readFile().has("conflicts"));
        CHECK(tester.editor.getScene().isSaved());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the editor says what points at something that's gone, and what Git left marks in")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        REQUIRE(scene.make(YARD).isOk());
        CHECK(editor::findLost(scene.getWorld()).empty());
        CHECK(tester.ask("scene check").getKind() == Data::Kind::TEXT);

        const std::string path = std::string(FOLDER) + "/" + YARD;
        const std::string text = engine::readText(path);
        REQUIRE(engine::writeText(path, "{\n<<<<<<< HEAD\n" + text));
        const core::Result<bool> opened = scene.open(YARD);
        REQUIRE_FALSE(opened.isOk());
        CHECK(opened.getError().find("git checkout -m") != std::string::npos);
        CHECK(scene.isOpen()); // What was open stays
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Git is set up once for each copy of a project, and keeps what was in its files")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    std::error_code error;
    std::filesystem::create_directories(FOLDER, error);
    if (!editor::askGit(FOLDER, { "init" }).has_value())
    {
        MESSAGE("Git isn't installed, so this isn't tested");
        return;
    }
    const std::string attributes = std::string(FOLDER) + "/.gitattributes";
    REQUIRE(engine::writeText(attributes, "*.glb binary"));
    CHECK(editor::isInGit(FOLDER));
    CHECK_FALSE(editor::canGitMerge(FOLDER, "C:/somewhere else/engine.exe"));
    REQUIRE(editor::setUpGit(FOLDER, "C:/somewhere else/engine.exe").isOk());
    CHECK(editor::canGitMerge(FOLDER, "C:/somewhere else/engine.exe"));
    CHECK_FALSE(editor::canGitMerge(FOLDER, "C:/moved/engine.exe")); // As Git would look in the wrong place
    const std::string text = engine::readText(attributes);
    CHECK(text.starts_with("*.glb binary\n"));
    REQUIRE(editor::setUpGit(FOLDER, "C:/moved/engine.exe").isOk());
    CHECK(engine::readText(attributes) == text);
    CHECK(core::getNumFailedAsserts() == 0);
}
