#include "EditorTester.h"

#include <engine/Storage.h>
#include <objects/SceneMerge.h>

#include "../libs/editor/src/SceneCheck.h"

// What's there in every scene, worked on beside the one that's open
using core::Data;
using editor::Edits;
using objects::GameObject;
using objects::World;

namespace
{
    constexpr const char* YARD = "assets/editor_test_yard.scene";
    constexpr const char* HILL = "assets/editor_tests/hill.scene";

    // Points at another object
    class Pointer : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestPointer";

        objects::Reference<GameObject> target;

        void visit(objects::Properties& values) override { values("target", target); }
    };
    const objects::AddComponent<Pointer> POINTER;

    void open(editor::EditorTester& tester)
    {
        tester.giveSettings();
        REQUIRE(tester.editor.getScene().make(YARD).isOk());
        REQUIRE(tester.editor.makeGlobal().isOk());
    }

    std::string describe(editor::EditorTester& tester) { return listNames(tester.editor.getScene().getWorld()) + " | " + listNames(tester.editor.getGlobal().getWorld()); }
    Data readFile(const std::string& path) { return engine::readData(std::string(FOLDER) + "/" + path).getValue(); }
}

TEST_CASE("a Global scene is made once it's needed, and the project's settings name it")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        REQUIRE(tester.editor.getScene().make(YARD).isOk());
        CHECK_FALSE(tester.editor.makeGlobal().isOk()); // There's no settings file to name it
        CHECK_FALSE(tester.editor.getGlobal().isOpen());
        tester.giveSettings();
        tester.ask("object add", { { "name", "Score" }, { "parent", "Global" } });
        CHECK(tester.getSetting("scenes.global") == GLOBAL_SCENE);
        CHECK(engine::readText(std::string(FOLDER) + "/config/test.yaml").find("width: 640") != std::string::npos);
        CHECK(describe(tester) == "Camera Sun Sky Ground | Score");
        CHECK(tester.ask("scene global").getText() == GLOBAL_SCENE);
        // It isn't one of those to open
        const Data scenes = tester.ask("scene list");
        CHECK(scenes.getCount() == 1);
        CHECK_FALSE(tester.tryTo("scene open", { { "name", GLOBAL_SCENE }, { "discard", true } }).isOk());
        CHECK_FALSE(tester.tryTo("asset delete", { { "path", GLOBAL_SCENE }, { "anyway", true } }).isOk());
        CHECK_FALSE(tester.editor.getGlobal().isSaved());
        tester.ask("scene save");
        CHECK(tester.editor.getGlobal().isSaved());
        // One that couldn't be opened isn't given up for a new one
        const std::string path = std::string(FOLDER) + "/" + GLOBAL_SCENE;
        const std::string text = engine::readText(path);
        tester.editor.getGlobal().close();
        REQUIRE(engine::writeText(path, "<<<<<<< HEAD\n" + text));
        CHECK_FALSE(tester.editor.makeGlobal().isOk());
        CHECK(engine::readText(path).starts_with("<<<<<<<"));
        REQUIRE(engine::writeText(path, text));
        REQUIRE(tester.editor.makeGlobal().isOk());
        CHECK(readFile(GLOBAL_SCENE).get("objects").getCount() == 1);
        CHECK(readFile(YARD).get("objects").getCount() == 4);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a scene can point at what's Global, and nothing Global at a scene")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        tester.ask("object add", { { "name", "Score" }, { "parent", "Global:" }, { "components", "TestPointer" } });
        tester.ask("object add", { { "name", "Coin" }, { "components", "TestPointer" } });
        const GameObject& score = *tester.editor.getGlobal().getWorld().find("Score");
        tester.ask("object set", { { "object", "Coin" }, { "value", "TestPointer.target" }, { "to", "Score" } });
        const World& level = tester.editor.getScene().getWorld();
        CHECK(level.find("Coin")->get<Pointer>()->target.get(level) == &score);
        CHECK(editor::findLost(level).empty());
        const core::Result<Data> refused = tester.tryTo("object set", { { "object", "Score" }, { "value", "TestPointer.target" }, { "to", "Coin" } });
        REQUIRE_FALSE(refused.isOk());
        CHECK(refused.getError().find("Global can't point") != std::string::npos);
        // A name that both have is the scene's own, unless it says otherwise
        tester.ask("object add", { { "name", "Score" } });
        CHECK(tester.ask("object get", { { "object", "Score" } }).get("path").getText() == "Score");
        CHECK(tester.ask("object get", { { "object", "Global:Score" } }).get("path").getText() == "Global:Score");
        tester.ask("object set", { { "object", "Coin" }, { "value", "TestPointer.target" }, { "to", "Global:Score" } });
        CHECK(level.find("Coin")->get<Pointer>()->target.get(level) == &score);
        CHECK(tester.ask("object list").getCount() == 7);
        tester.ask("scene save");

        // By name, for whoever settles what two people changed
        const objects::SceneNames names = editor::Settling::findNames(level.save(), level.getGlobal());
        CHECK(names.describe(objects::writeId(score.getId())) == "Global:Score");
        CHECK(names.describe(objects::writeId(level.find("Coin")->getId())) == "Coin");

        // Opened again, it's still what's pointed at, without being told that it's gone
        REQUIRE(tester.editor.getScene().open(YARD).isOk());
        CHECK(level.find("Coin")->get<Pointer>()->target.get(level) == &score);
        tester.ask("object delete", { { "object", "Global:Score" } });
        CHECK(editor::findLost(level).size() == 1);
        CHECK(tester.ask("scene check").getCount() == 1);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("changes to a scene and to what's Global are undone in the order they were made")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        tester.ask("object add", { { "name", "One" } });
        tester.ask("object add", { { "name", "Two" }, { "parent", "Global" } });
        tester.ask("object add", { { "name", "Three" } });
        tester.ask("edit undo");
        CHECK(describe(tester) == "Camera Sun Sky Ground One | Two");
        tester.ask("edit undo");
        CHECK(describe(tester) == "Camera Sun Sky Ground One | ");
        tester.ask("edit undo");
        CHECK(tester.editor.getScene().isSaved());
        CHECK(tester.editor.getGlobal().isSaved());
        CHECK_FALSE(tester.tryTo("edit undo").isOk());
        tester.ask("edit redo");
        tester.ask("edit redo");
        CHECK(describe(tester) == "Camera Sun Sky Ground One | Two");
        // Something new in either gives up what was undone in both
        tester.ask("object add", { { "name", "Four" }, { "parent", "Global:Two" } });
        CHECK_FALSE(tester.tryTo("edit redo").isOk());
        CHECK(describe(tester) == "Camera Sun Sky Ground One | Two Two/Four");
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("only the scene or what's Global has anything chosen")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        tester.ask("object add", { { "name", "Score" }, { "parent", "Global" } });
        Edits& level = tester.editor.getEdits();
        Edits& global = *tester.editor.findGlobalEdits();
        CHECK(&tester.editor.getChosenEdits() == &global);
        tester.ask("object select", { { "object", "Sun" } });
        CHECK(global.getChosen().empty());
        CHECK(&tester.editor.getChosenEdits() == &level);
        tester.ask("object select", { { "object", "Score" }, { "also", true } });
        CHECK(level.getChosen().empty());
        CHECK(global.getChosen().size() == 1);
        tester.ask("object copy");
        CHECK(describe(tester) == "Camera Sun Sky Ground | Score Score");
        tester.ask("object select");
        CHECK(global.getChosen().empty());
        CHECK(level.getChosen().empty());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("an object becomes Global and stops being it, keeping what points at it and where it is")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        World& level = tester.editor.getScene().getWorld();
        World& global = tester.editor.getGlobal().getWorld();
        tester.ask("object add", { { "name", "Shelf" } });
        tester.ask("object set", { { "object", "Shelf" }, { "value", "position" }, { "to", "1,2,3" } });
        tester.ask("object add", { { "name", "Radio" }, { "parent", "Shelf" }, { "components", "TestPointer" } });
        tester.ask("object add", { { "name", "Knob" }, { "parent", "Shelf/Radio" } });
        tester.ask("object add", { { "name", "Coin" }, { "components", "TestPointer" } });
        tester.ask("object set", { { "object", "Coin" }, { "value", "TestPointer.target" }, { "to", "Knob" } });
        const std::string before = level.save().write();
        const objects::Id knob = level.find("Knob")->getId();

        const Data moved = tester.ask("object move", { { "object", "Radio" }, { "parent", "Global" } });
        CHECK(moved.at(0).get("path").getText() == "Global:Radio");
        CHECK(describe(tester) == "Camera Sun Sky Ground Shelf Coin | Radio Radio/Knob");
        CHECK(global.find("Radio")->getWorldPosition().y == 2.0f);
        CHECK(level.find("Coin")->get<Pointer>()->target.get(level) == global.find("Knob"));
        CHECK(global.find("Knob")->getId() == knob);
        CHECK(&tester.editor.getChosenEdits() == tester.editor.findGlobalEdits());

        // Both halves go back at once, and come again
        tester.ask("edit undo");
        CHECK(level.save().write() == before);
        CHECK(global.getCount() == 0);
        CHECK(tester.editor.getGlobal().isSaved());
        tester.ask("edit redo");
        CHECK(describe(tester) == "Camera Sun Sky Ground Shelf Coin | Radio Radio/Knob");
        tester.ask("object move", { { "object", "Global:Radio" }, { "parent", "Shelf" } });
        CHECK(describe(tester) == "Camera Sun Sky Ground Shelf Shelf/Radio Shelf/Radio/Knob Coin | ");
        CHECK(level.find("Radio")->getWorldPosition().y == 2.0f);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's Global stays as it is while another scene is opened, and what was moved from the last one can't be undone")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        REQUIRE(engine::writeText(std::string(FOLDER) + "/" + HILL, "{ \"objects\": [] }"));
        tester.ask("object add", { { "name", "Score" }, { "parent", "Global" } });
        tester.ask("object move", { { "object", "Sun" }, { "parent", "Global" } });
        tester.ask("object add", { { "name", "Music" }, { "parent", "Global" } });
        REQUIRE(tester.editor.getScene().save().isOk());
        tester.ask("scene open", { { "name", HILL } });
        CHECK(describe(tester) == " | Score Sun Music");
        CHECK_FALSE(tester.editor.getGlobal().isSaved());
        tester.ask("edit undo");
        CHECK(describe(tester) == " | Score Sun");
        CHECK_FALSE(tester.tryTo("edit undo").isOk());
        CHECK(describe(tester) == " | Score Sun");
        CHECK_FALSE(tester.editor.getGlobal().isSaved());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Hierarchy has what's Global above the scene, to choose, drag and add to")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        tester.ask("object add", { { "name", "Score" }, { "parent", "Global" } });
        tester.ask("object add", { { "name", "Music" }, { "parent", "Global" } });
        tester.frame(6);
        Edits& level = tester.editor.getEdits();
        Edits& global = *tester.editor.findGlobalEdits();
        tester.click(tester.findRow(1));
        CHECK(level.getChosen().size() == 1);
        CHECK(global.getChosen().empty());
        tester.click(tester.findRow(0, true));
        CHECK(level.getChosen().empty());
        REQUIRE(global.getChosen().size() == 1);
        CHECK(global.find(global.getChosen().front())->getName() == "Score");

        // Into the scene's Ground, and back onto the line that says Global
        tester.drag(tester.findRow(0, true), tester.findRow(3));
        CHECK(describe(tester) == "Camera Sun Sky Ground Ground/Score | Music");
        tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
        CHECK(describe(tester) == "Camera Sun Sky Ground | Score Music");
        tester.click(tester.findRow(1));
        tester.drag(tester.findRow(1), tester.findRow(-1, true));
        CHECK(describe(tester) == "Camera Sky Ground | Score Music Sun");
        // Onto the scene's own line goes outside all others there
        tester.drag(tester.findRow(2, true), tester.findRow(-1));
        CHECK(describe(tester) == "Camera Sky Ground Sun | Score Music");

        // Closed, it still shows what's chosen by something else
        const ImVec2 line = tester.findRow(-1, true);
        tester.click({ line.x - 100.0f, line.y });
        CHECK(tester.isGlobalClosed());
        tester.ask("object select", { { "object", "Music" } });
        tester.frame(2);
        CHECK_FALSE(tester.isGlobalClosed());
        // The Inspector has it
        const std::string id = objects::writeId(global.getChosen().front());
        tester.click(tester.find("Inspector", { id, "name", "##value" }));
        tester.key(ImGuiKey_A, ImGuiMod_Ctrl);
        tester.type("Song");
        tester.key(ImGuiKey_Enter);
        CHECK(describe(tester) == "Camera Sky Ground Sun | Score Song");
        tester.key(ImGuiKey_S, ImGuiMod_Ctrl);
        CHECK(tester.editor.getGlobal().isSaved());
        CHECK(tester.editor.getScene().isSaved());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("clicking in the Scene window chooses the nearest, whether it's Global or the scene's, and its handles move it")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        tester.ask("object add", { { "name", "Back" }, { "components", "Shape" } });
        tester.ask("object add", { { "name", "Front" }, { "components", "Shape" }, { "parent", "Global" } });
        tester.ask("object set", { { "object", "Back" }, { "value", "position" }, { "to", "0,20,-4" } });
        tester.ask("object set", { { "object", "Front" }, { "value", "position" }, { "to", "0,20,0" } });
        constexpr engine::Rectangle PICTURE = { 100.0f, 50.0f, 800.0f, 600.0f };
        const engine::Camera3D camera = { .position = { 0.0f, 20.0f, 8.0f }, .target = { 0.0f, 20.0f, 0.0f }, .up = { 0.0f, 1.0f, 0.0f }, .fovy = 45.0f, .projection = engine::Projection::PERSPECTIVE };
        const editor::SceneSight sight(camera, PICTURE);
        const engine::Vector2 middle = { 500.0f, 350.0f };
        const auto nameChosen = [&tester]()
        {
            const Edits& edits = tester.editor.getChosenEdits();
            return edits.getChosen().size() == 1 ? tester.editor.namePath(*edits.find(edits.getChosen().front())) : std::string();
        };
        tester.clickScene(middle, sight, PICTURE);
        CHECK(nameChosen() == "Global:Front");
        tester.dragScene({ 0.0f, 2.0f, 0.0f }, sight);
        CHECK(tester.editor.getGlobal().getWorld().find("Front")->getPosition().y == doctest::Approx(22.0f));
        tester.ask("edit undo");
        CHECK(tester.editor.getGlobal().getWorld().find("Front")->getPosition().y == doctest::Approx(20.0f));
        tester.clickScene(middle, sight, PICTURE); // Again, for what's behind it
        CHECK(nameChosen() == "Back");
        tester.dragScene({ 1.0f, 0.0f, 0.0f }, sight);
        CHECK(tester.editor.getScene().getWorld().find("Back")->getPosition().x == doctest::Approx(1.0f));
        tester.clickScene({ 110.0f, 60.0f }, sight, PICTURE);
        CHECK(nameChosen().empty());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("changes to what's Global are asked about when it would be closed, and not when only the scene is")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        tester.ask("object add", { { "name", "Score" }, { "parent", "Global" } });
        tester.frame(3);
        const auto isAsking = []() { return ImGui::IsPopupOpen("Unsaved changes", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel); };
        Data given = Data::makeGroup();
        given.set("name", YARD);
        tester.editor.use("scene open", given);
        tester.frame(3);
        CHECK_FALSE(isAsking());
        tester.editor.use("editor quit");
        tester.frame(3);
        CHECK(isAsking());
        tester.key(ImGuiKey_Escape);
        CHECK_FALSE(isAsking());
        CHECK(tester.editor.getGlobal().getWorld().getCount() == 1);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what two people both changed in the Global scene is settled as in any other")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        tester.ask("object add", { { "name", "Score" }, { "parent", "Global" } });
        tester.ask("scene save");
        World here;
        World there;
        const Data base = readFile(GLOBAL_SCENE);
        REQUIRE(here.load(base).isOk());
        REQUIRE(there.load(base).isOk());
        here.find("Score")->setName("Points");
        there.find("Score")->setName("Tally");
        const Data merged = objects::mergeScenes({ base, here.save(), there.save(), "main", "counting" }, [](const std::string&) { return Data(); });
        REQUIRE(engine::writeText(std::string(FOLDER) + "/" + GLOBAL_SCENE, merged.write()));
        CHECK_FALSE(tester.tryTo("scene settle", { { "which", "all" }, { "side", "there" } }).isOk());
        REQUIRE(tester.editor.getGlobal().open(GLOBAL_SCENE).isOk());
        CHECK(&tester.editor.getUnsettled() == &tester.editor.getGlobal());
        tester.frame(6);
        tester.ask("scene settle", { { "which", "all" }, { "side", "there" } });
        CHECK(describe(tester) == "Camera Sun Sky Ground | Tally");
        tester.ask("scene save");
        CHECK_FALSE(readFile(GLOBAL_SCENE).has("conflicts"));
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("prefabs are used in both, moved files are followed, and a prefab that's open hides what's Global")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        open(tester);
        const std::string post = std::string(TEST_ASSETS) + "/post.prefab";
        tester.ask("object add", { { "name", "Post" }, { "components", "Light" } });
        tester.ask("prefab make", { { "object", "Post" }, { "path", post } });
        tester.ask("asset place", { { "path", post }, { "parent", "Global" } });
        CHECK(describe(tester) == "Camera Sun Sky Ground Post | Post");
        World& level = tester.editor.getScene().getWorld();
        World& global = tester.editor.getGlobal().getWorld();
        // Put in the prefab from one, it's in the other
        tester.ask("object set", { { "object", "Global:Post" }, { "value", "Light.intensity" }, { "to", "4" } });
        tester.ask("prefab apply", { { "object", "Global:Post" } });
        CHECK(tester.ask("object get", { { "object", "Post" }, { "value", "Light.intensity" } }).getNumber() == 4.0);
        // One that becomes Global is still from it
        tester.ask("object move", { { "object", "Post" }, { "parent", "Global" } });
        CHECK(global.findInstance(*global.getRoots().back()) == global.getRoots().back());
        tester.ask("edit undo");
        CHECK(level.findInstance(*level.find("Post")) != nullptr);
        tester.ask("scene save");

        tester.ask("asset move", { { "path", GLOBAL_SCENE }, { "to", std::string(TEST_ASSETS) + "/always.scene" } });
        CHECK(tester.editor.getGlobal().getPath() == std::string(TEST_ASSETS) + "/always.scene");
        CHECK(tester.getSetting("scenes.global") == std::string(TEST_ASSETS) + "/always.scene");
        CHECK(tester.ask("scene list").getCount() == 1);

        tester.ask("scene open", { { "name", post } });
        CHECK(tester.editor.findGlobalEdits() == nullptr);
        CHECK_FALSE(tester.tryTo("object add", { { "name", "Bench" }, { "parent", "Global" } }).isOk());
        tester.frame(3);
        tester.ask("prefab close");
        CHECK(tester.editor.findGlobalEdits() != nullptr);
        CHECK(global.getCount() == 1);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
