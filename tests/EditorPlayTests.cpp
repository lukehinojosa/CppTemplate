#include "EditorTester.h"

#include <editor/PlayChanges.h>
#include <objects/Light.h>
#include <objects/Rewinder.h>
#include <objects/Shape.h>

#include "../libs/editor/src/RewindStrip.h"

// Choosing which changes made while the game plays to keep
using core::Data;
using editor::Edits;
using editor::EditorTester;
using editor::PlayChange;
using objects::GameObject;
using objects::Id;
using objects::World;

namespace
{
    constexpr const char* YARD = "assets/editor_test_yard.scene";

    // A game made from what's open in the editor, whose objects a test moves as a game would
    struct Played
    {
        explicit Played(EditorTester& tester) : tester(tester)
        {
            REQUIRE(tester.editor.getScene().save().isOk());
            REQUIRE(world.loadFile(tester.editor.getScene().getPath()).isOk());
            edits.setForPlay();
            edits.setWorld(&world);
            world.start();
        }

        // As the editor does when the game's world goes
        void stop()
        {
            tester.notePlayChanges(edits);
            world.stop();
        }

        Id find(const std::string& name) const
        {
            const GameObject* pObject = world.find(name);
            REQUIRE(pObject != nullptr);
            return pObject->getId();
        }

        EditorTester& tester;
        World world;
        Edits edits;
    };

    void openYard(EditorTester& tester)
    {
        REQUIRE(tester.editor.getScene().make(YARD, editor::OpenScene::Start::EMPTY).isOk());
        tester.ask("object add", { { "name", "Barn" } });
        tester.ask("object add", { { "name", "Lamp" }, { "components", "Light" } });
        tester.ask("object add", { { "name", "Crate" }, { "components", "Shape" } });
        tester.ask("object set", { { "object", "Crate" }, { "value", "position" }, { "to", "1,5,2" } });
    }

    std::string get(EditorTester& tester, const std::string& object, const std::string& value)
    {
        return tester.ask("object get", { { "object", object }, { "value", value } }).write(false);
    }

    // Has the strip that a paused game does
    struct StripWindow : editor::Window
    {
        StripWindow(objects::Rewinder& rewinder, World& world) : Window("Strip", "Tests/Strip"), rewinder(rewinder), world(world) {}

        void onDraw() override
        {
            const ImVec2 start = ImGui::GetCursorScreenPos();
            const ImVec2 room = ImGui::GetContentRegionAvail();
            const std::optional<std::size_t> moment = editor::drawRewindStrip(rewinder, start, { start.x + room.x, start.y + room.y });
            if (moment.has_value())
            {
                rewinder.goTo(world, *moment);
            }
        }

        objects::Rewinder& rewinder;
        World& world;
    };

    // Something in the strip, along the bottom of the window it's in
    ImVec2 findInStrip(EditorTester& tester, const char* pName)
    {
        const ImGuiWindow* pWindow = ImGui::FindWindowByName("Strip");
        REQUIRE(pWindow != nullptr);
        const ImGuiID wanted = ImHashStr(pName, 0, pWindow->ID);
        const float y = pWindow->Pos.y + pWindow->Size.y - ImGui::GetStyle().WindowPadding.y - ImGui::GetFrameHeight();
        for (int across = 4; across < (int)pWindow->Size.x; across += 4)
        {
            const float x = pWindow->Pos.x + (float)across;
            tester.moveMouse({ x, y });
            if (ImGui::GetCurrentContext()->HoveredId == wanted)
            {
                return { x + 4.0f, y };
            }
        }
        FAIL("it isn't in the strip");
        return {};
    }

    // Each on a line of its own
    std::string list(EditorTester& tester)
    {
        std::string text;
        for (const editor::Editor::ShownChange& shown : tester.editor.listPlayChanges())
        {
            text += shown.path + " " + shown.what + (shown.from.empty() ? "" : " " + shown.from) + (shown.to.empty() ? "" : " > " + shown.to) + (shown.isKept ? " kept" : "") + (shown.problem.empty() ? "" : " !") + "\n";
        }
        return text;
    }
}

TEST_CASE("only what was changed by hand while playing is listed and kept")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        EditorTester tester;
        openYard(tester);
        Played game(tester);
        const Id crate = game.find("Crate");
        const Id lamp = game.find("Lamp");
        game.world.find("Crate")->setPosition({ 1.0f, 0.5f, 2.0f }); // It fell
        REQUIRE(game.edits.set({ crate }, "position.x", Data(4.0)).isOk());
        for (int i = 1; i <= 5; i++) // Dragged while the game moves the lamp
        {
            game.world.find("Lamp")->setPosition({ 0.0f, (float)i, 0.0f });
            REQUIRE(game.edits.set({ lamp }, "Light.intensity", Data((double)i), true).isOk());
        }
        game.edits.letGo();
        REQUIRE(game.edits.set({ lamp }, "Light.range", Data(3.0)).isOk());
        game.edits.undo();
        for (int i = 0; i < 510; i++) // More than can be undone
        {
            REQUIRE(game.edits.set({ lamp }, "Light.angle", Data(20.0 + (double)(i % 2))).isOk());
        }
        REQUIRE(game.edits.set({ lamp }, "Light.angle", Data(30.0)).isOk()); // As in the scene
        game.stop();
        CHECK(list(tester) == "Crate position [1.0, 5.0, 2.0] > [4.0, 5.0, 2.0]\nLamp Light.intensity 1.0 > 5.0\n");
        CHECK(get(tester, "Lamp", "Light.intensity") == "1.0");

        CHECK_FALSE(tester.tryTo("play keep", { { "which", "3" } }).isOk());
        CHECK_FALSE(tester.tryTo("play keep", { { "which", "1,x" } }).isOk());
        tester.ask("play keep", { { "which", "2" } });
        CHECK(list(tester) == "Crate position [1.0, 5.0, 2.0] > [4.0, 5.0, 2.0]\nLamp Light.intensity > 5.0 kept\n");
        CHECK(get(tester, "Lamp", "Light.intensity") == "5.0");
        CHECK(get(tester, "Lamp", "position") == "[0.0, 0.0, 0.0]");
        CHECK_FALSE(tester.tryTo("play keep", { { "which", "2" } }).isOk());
        tester.ask("play keep", { { "which", "all" } });
        CHECK(get(tester, "Crate", "position") == "[4.0, 5.0, 2.0]");
        tester.ask("edit undo");
        tester.ask("edit undo");
        CHECK(list(tester) == "Crate position [1.0, 5.0, 2.0] > [4.0, 5.0, 2.0]\nLamp Light.intensity 1.0 > 5.0\n");
        CHECK(tester.ask("play forget", { { "which", "1" } }).getCount() == 1);
        CHECK(list(tester) == "Lamp Light.intensity 1.0 > 5.0\n");
        tester.ask("play forget", { { "which", "all" } });
        CHECK_FALSE(tester.tryTo("play keep", { { "which", "all" } }).isOk());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("objects and components that were added, moved and deleted while playing can be kept")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        EditorTester tester;
        openYard(tester);
        const std::string before = tester.editor.getScene().getWorld().save().write();
        Played game(tester);
        const Id barn = game.find("Barn");
        const Id lamp = game.find("Lamp");
        const Id post = game.edits.add({ .name = "Post", .parent = barn, .components = { "Shape" } })->getId();
        game.world.find("Barn/Post")->setPosition({ 0.0f, -9.0f, 0.0f }); // The game's doing
        const Id sign = game.edits.add({ .name = "Sign", .parent = post })->getId();
        REQUIRE(game.edits.set({ post }, "Shape.color", Data("#ff0000")).isOk());
        REQUIRE(game.edits.set({ sign }, "position.y", Data(2.0)).isOk());
        REQUIRE(game.edits.set({ lamp }, "position.x", Data(3.0)).isOk());
        REQUIRE(game.edits.move({ lamp }, post).isOk());
        REQUIRE(game.edits.addComponent({ lamp }, "Shape").isOk());
        REQUIRE(game.edits.set({ lamp }, "Shape.color", Data("#00ff00")).isOk());
        REQUIRE(game.edits.removeComponent({ lamp }, "Light").isOk());
        const Id spare = game.edits.add({ .name = "Spare" })->getId();
        REQUIRE(game.edits.remove({ spare, game.find("Crate") }).isOk());
        const Id spawned = game.world.add("Bullet").getId();
        REQUIRE(game.edits.set({ spawned }, "position.x", Data(3.0)).isOk());
        const Id shell = game.world.add("Shell").getId();
        REQUIRE(game.edits.remove({ shell }).isOk());
        game.stop();
        INFO(list(tester));
        CHECK(tester.editor.listPlayChanges().size() == 7);

        tester.ask("play keep", { { "which", "all" } });
        const World& world = tester.editor.getScene().getWorld();
        CHECK(listNames(world) == "Barn Barn/Post Barn/Post/Sign Barn/Post/Lamp");
        CHECK(get(tester, "Post", "Shape.color") == "\"#ff0000\"");
        CHECK(get(tester, "Post", "position") == "[0.0, 0.0, 0.0]");
        CHECK(get(tester, "Sign", "position") == "[0.0, 2.0, 0.0]");
        CHECK(get(tester, "Lamp", "Shape.color") == "\"#00ff00\"");
        CHECK(world.find("Lamp")->get<objects::Light>() == nullptr);
        for (const editor::Editor::ShownChange& shown : tester.editor.listPlayChanges())
        {
            CHECK((shown.isKept || shown.path == "Bullet"));
            CHECK(shown.problem.empty() == (shown.path != "Bullet"));
        }
        const std::string after = world.save().write();
        tester.ask("edit undo");
        CHECK(world.save().write() == before);
        tester.ask("edit redo");
        CHECK(world.save().write() == after);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("changes to a scene that isn't open wait until it is")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        EditorTester tester;
        openYard(tester);
        Played game(tester);
        REQUIRE(game.edits.set({ game.find("Lamp") }, "Light.intensity", Data(6.0)).isOk());
        game.stop();
        REQUIRE(tester.editor.getScene().make(std::string(TEST_ASSETS) + "/other.scene").isOk());
        CHECK(list(tester) == "Lamp Light.intensity > 6.0 !\n");
        CHECK_FALSE(tester.tryTo("play keep", { { "which", "all" } }).isOk());
        REQUIRE(tester.editor.getScene().open(YARD).isOk());
        tester.ask("play keep", { { "which", "all" } });
        CHECK(get(tester, "Lamp", "Light.intensity") == "6.0");
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("changes in the Global scene and the open one are kept as one")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        EditorTester tester;
        tester.giveSettings();
        openYard(tester);
        tester.ask("object add", { { "name", "Score" }, { "parent", "Global" }, { "components", "Light" } });
        REQUIRE(tester.editor.getGlobal().save().isOk());
        Played game(tester);
        World global;
        REQUIRE(global.loadFile(GLOBAL_SCENE).isOk());
        Edits globalEdits;
        globalEdits.setForPlay();
        globalEdits.setWorld(&global);
        REQUIRE(globalEdits.set({ global.find("Score")->getId() }, "Light.intensity", Data(8.0)).isOk());
        REQUIRE(game.edits.set({ game.find("Lamp") }, "Light.intensity", Data(6.0)).isOk());
        tester.notePlayChanges(globalEdits);
        game.stop();
        CHECK(list(tester) == "Global:Score Light.intensity 1.0 > 8.0\nLamp Light.intensity 1.0 > 6.0\n");
        tester.ask("play keep", { { "which", "all" } });
        CHECK(list(tester) == "Global:Score Light.intensity > 8.0 kept\nLamp Light.intensity > 6.0 kept\n");
        tester.ask("edit undo");
        CHECK(list(tester) == "Global:Score Light.intensity 1.0 > 8.0\nLamp Light.intensity 1.0 > 6.0\n");
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's from a prefab keeps its changes, and one added while playing stays one")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        EditorTester tester;
        openYard(tester);
        tester.ask("object move", { { "object", "Lamp" }, { "parent", "Barn" } });
        tester.ask("prefab make", { { "object", "Barn" }, { "path", TEST_ASSETS } });
        const std::string path = std::string(TEST_ASSETS) + "/Barn.prefab";
        Played game(tester);
        REQUIRE(game.edits.set({ game.find("Lamp") }, "Light.intensity", Data(6.0)).isOk());
        const core::Result<Id> added = game.edits.addFile(path);
        REQUIRE(added.isOk());
        REQUIRE(game.edits.set({ added.getValue() }, "name", Data("Other")).isOk());
        REQUIRE(game.edits.set({ game.find("Other/Lamp") }, "Light.range", Data(2.0)).isOk());
        game.stop();
        CHECK(list(tester) == "Barn/Lamp Light.intensity 1.0 > 6.0\nOther added, with 1 inside\n");
        tester.ask("play keep", { { "which", "all" } });
        CHECK(get(tester, "Barn/Lamp", "Light.intensity") == "6.0");
        CHECK(get(tester, "Other/Lamp", "Light.range") == "2.0");
        const World& world = tester.editor.getScene().getWorld();
        CHECK(world.find("Other")->getPrefab() == path);
        CHECK(world.save().write().find("\"changes\"") != std::string::npos);
        const std::string kept = world.save().write();
        REQUIRE(tester.editor.getScene().save().isOk());
        REQUIRE(tester.editor.getScene().open(YARD).isOk());
        CHECK(world.save().write() == kept);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Play Changes window keeps what's clicked")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        EditorTester tester;
        openYard(tester);
        tester.frame(3);
        Played game(tester);
        REQUIRE(game.edits.set({ game.find("Lamp") }, "Light.intensity", Data(6.0)).isOk());
        REQUIRE(game.edits.set({ game.find("Lamp") }, "Light.range", Data(7.0)).isOk());
        game.stop();
        tester.ask("play changes");
        tester.frame(4);
        const ImGuiWindow* pWindow = ImGui::FindWindowByName("Play Changes");
        REQUIRE(pWindow != nullptr);
        CHECK_FALSE(pWindow->Hidden);
        tester.click(tester.find("Play Changes", { "Keep All" }));
        tester.frame(2);
        CHECK(get(tester, "Lamp", "Light.intensity") == "6.0");
        CHECK(get(tester, "Lamp", "Light.range") == "7.0");
        CHECK(list(tester) == "Lamp Light.intensity > 6.0 kept\nLamp Light.range > 7.0 kept\n");
        tester.click(tester.find("Play Changes", { "Forget All" }));
        tester.frame(2);
        CHECK(tester.editor.listPlayChanges().empty());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what was changed by hand stays when the game goes back")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    openYard(tester);
    Played played(tester);
    objects::Rewinder rewinder;
    GameObject& lamp = *played.world.find("Lamp");
    const auto play = [&played, &rewinder, &lamp](int steps)
    {
        for (int i = 0; i < steps; i++)
        {
            lamp.setPosition(lamp.getPosition() + engine::Vector3{ 1.0f, 0.0f, 0.0f }); // As the game would
            played.world.fixedUpdate(0.02f);
            played.world.update(0.02f, 0.0f);
            rewinder.keep(played.world, objects::Rewinder::Pace::ALL);
            played.edits.setMoment(rewinder.getLastNumber());
        }
    };
    const auto goTo = [&played, &rewinder](std::size_t which)
    {
        rewinder.goTo(played.world, which);
        played.edits.setMoment(rewinder.getLastNumber());
        return played.edits.putChangesBack(rewinder.getNumber(which));
    };
    play(10);
    REQUIRE(played.edits.set({ played.find("Lamp") }, "Light.intensity", Data(4.0)).isOk());
    REQUIRE(played.edits.set({ played.find("Lamp") }, "Light.intensity", Data(6.0)).isOk());
    REQUIRE(played.edits.set({ played.find("Lamp") }, "position", Data::read("[50, 3, 0]").getValue()).isOk());
    REQUIRE(played.edits.remove({ played.find("Barn") }).isOk());
    REQUIRE(played.edits.addComponent({ played.find("Crate") }, "Light").isOk());
    play(10);

    CHECK(goTo(4) == 4);
    CHECK(lamp.get<objects::Light>()->intensity == 6.0f);
    CHECK(lamp.getPosition().x == 5.0f); // As the game moves it itself
    CHECK(played.world.find("Barn") == nullptr);
    CHECK(played.world.find("Crate")->get<objects::Light>() != nullptr);
    CHECK(goTo(15) == 0); // Which has all of them already
    CHECK(lamp.get<objects::Light>()->intensity == 6.0f);
    CHECK(lamp.getPosition().x == 56.0f);

    CHECK(goTo(4) == 4);
    REQUIRE(played.edits.set({ played.find("Lamp") }, "Light.range", Data(9.0)).isOk());
    CHECK(goTo(15) == 1);
    CHECK(lamp.get<objects::Light>()->range == 9.0f);
    CHECK(goTo(6) == 5);
    play(3); // From there
    CHECK(rewinder.getCount() == 10);
    CHECK(lamp.getPosition().x == 10.0f);
    CHECK(goTo(8) == 0);
    played.edits.undo();
    CHECK(goTo(2) == 4);
    CHECK(lamp.get<objects::Light>()->range != 9.0f);
    played.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the strip under a held game goes back and forth through it")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    World world;
    GameObject& marker = world.add("Marker");
    objects::Rewinder rewinder;
    editor::getWindowMakers().push_back([&rewinder, &world]() { return std::make_unique<StripWindow>(rewinder, world); });
    {
        EditorTester tester;
        world.start();
        for (int i = 0; i < 101; i++)
        {
            marker.setPosition({ (float)i, 0.0f, 0.0f });
            world.fixedUpdate(0.02f);
            rewinder.keep(world, objects::Rewinder::Pace::ALL);
        }
        tester.ask("window open", { { "title", "Strip" } });
        tester.frame(3);
        tester.click(findInStrip(tester, "###back"));
        tester.frame(2);
        CHECK(marker.getPosition().x == 99.0f);
        tester.click(findInStrip(tester, "##moments")); // Its start
        tester.frame(2);
        CHECK(marker.getPosition().x < 5.0f);
        const float early = marker.getPosition().x;
        tester.click(findInStrip(tester, "###forward"));
        tester.frame(2);
        CHECK(marker.getPosition().x == early + 1.0f);
        tester.click(findInStrip(tester, "###newest"));
        tester.frame(2);
        CHECK(marker.getPosition().x == 100.0f);
        CHECK_FALSE(rewinder.isBack());
        CHECK(tester.editor.getCommands().run("play rewind", Data::makeGroup()).isOk() == false); // As the editor's own game doesn't play
        world.stop();
    }
    editor::getWindowMakers().pop_back();
    CHECK(core::getNumFailedAsserts() == 0);
}
