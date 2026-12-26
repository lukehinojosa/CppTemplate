#include "EditorTester.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <editor/ProjectFiles.h>
#include <engine/Storage.h>
#include <objects/Light.h>
#include <objects/Shape.h>

using core::Data;
using editor::Edits;
using editor::ProjectFiles;
using objects::GameObject;
using objects::World;

namespace
{
    std::string findSource(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    void writeFile(const std::string& path, const std::string& text)
    {
        REQUIRE(engine::writeText(path, text));
    }

    std::string findAsset(const std::string& name)
    {
        return std::string(TEST_ASSETS) + "/" + name;
    }

    [[nodiscard]] bool isThere(const std::string& path)
    {
        std::error_code error;
        return std::filesystem::exists(path, error);
    }

    // A scene with a lamp on a post in it, open in the editor
    GameObject& openPost(editor::EditorTester& tester)
    {
        REQUIRE(tester.editor.getScene().make(findAsset("yard.scene")).isOk());
        Edits& edits = tester.editor.getEdits();
        const objects::Id post = edits.add({ .name = "Post", .components = { "Shape" } })->getId();
        edits.add({ .name = "Lamp", .parent = post, .components = { "Light" } });
        edits.choose({ post });
        return *edits.find(post);
    }
}

TEST_CASE("names and paths that lead elsewhere or don't work everywhere are refused")
{
    CHECK(ProjectFiles::tidy("assets\\props\\a.glb") == "assets/props/a.glb");
    CHECK(ProjectFiles::tidy("assets/./props/") == "assets/props");
    CHECK(ProjectFiles::tidy("assets/../../other").empty());
    CHECK(ProjectFiles::tidy("C:/Windows").empty());
    CHECK(ProjectFiles::tidy("/etc").empty());
    CHECK(ProjectFiles::isNameFine("cat.moves.json"));
    CHECK(ProjectFiles::isNameFine("person@walk.fbx"));
    CHECK_FALSE(ProjectFiles::isNameFine(".."));
    CHECK_FALSE(ProjectFiles::isNameFine("what?.png"));
    CHECK_FALSE(ProjectFiles::isNameFine("a.png "));
    CHECK(ProjectFiles::findFolder("assets/props/a.glb") == "assets/props");
}

TEST_CASE("files are listed, copied to the built games, and noticed when they change")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    writeFile(findSource(findAsset("b.txt")), "one");
    writeFile(findSource(findAsset("A.txt")), "one");
    writeFile(findSource(findAsset("deep/c.txt")), "one");
    writeFile(findSource("src/main.cpp"), "int main() {}");
    writeFile(findSource(".hidden/d.txt"), "one");
    ProjectFiles files(std::string(FOLDER) + "/.editor/trash");
    files.setProject(FOLDER);
    const std::vector<ProjectFiles::Entry> list = files.list(TEST_ASSETS);
    REQUIRE(list.size() == 3);
    CHECK(list[0].path == findAsset("deep"));
    CHECK(list[1].path == findAsset("A.txt"));
    CHECK(files.find("src/main.cpp") != nullptr);
    CHECK(files.find(".hidden") == nullptr);
    CHECK(engine::readText(findAsset("deep/c.txt")) == "one");
    CHECK(files.lookAgain().empty());

    writeFile(findSource(findAsset("b.txt")), "two!");
    std::filesystem::last_write_time(findSource(findAsset("b.txt")), std::filesystem::file_time_type::clock::now() + std::chrono::seconds(2));
    CHECK(files.lookAgain().empty()); // It may still be being written
    CHECK(files.lookAgain() == std::vector<std::string>{ findAsset("b.txt") });
    CHECK(files.lookAgain().empty());
    CHECK(engine::readText(findAsset("b.txt")) == "two!");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("another project's file by the same name makes way for the one of the project that's opened")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    writeFile(findSource(findAsset("crate.prefab")), "mine");
    writeFile(findAsset("crate.prefab"), "else"); // Newer, and as long
    ProjectFiles files(std::string(FOLDER) + "/trash");
    files.setProject(FOLDER);
    CHECK(engine::readText(findAsset("crate.prefab")) == "mine");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("files can be copied, imported and deleted, but only assets")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    writeFile(findSource(findAsset("a.txt")), "one");
    writeFile(findSource("src/main.cpp"), "int main() {}");
    writeFile(std::string(FOLDER) + "/outside/new one!.txt", "new");
    ProjectFiles files(std::string(FOLDER) + "/.editor/trash");
    CHECK_FALSE(files.makeFolder(findAsset("props")).isOk()); // There's no project
    files.setProject(FOLDER);
    CHECK(files.copy(findAsset("a.txt")).getValue() == findAsset("a 2.txt"));
    CHECK(files.copy(findAsset("a.txt")).getValue() == findAsset("a 3.txt"));
    CHECK(engine::readText(findAsset("a 3.txt")) == "one");
    CHECK(files.makeFolder(findAsset("props")).isOk());
    CHECK_FALSE(files.makeFolder(findAsset("props")).isOk());
    CHECK_FALSE(files.makeFolder("src/props").isOk());
    CHECK_FALSE(files.remove("src/main.cpp").isOk());
    CHECK_FALSE(files.remove("assets").isOk());
    CHECK_FALSE(files.copy(findAsset("none.txt")).isOk());

    const std::string outside = std::string(FOLDER) + "/outside/new one!.txt";
    CHECK(files.import(outside, findAsset("props"), false).getValue() == findAsset("props/new one-.txt"));
    writeFile(outside, "newer");
    CHECK_FALSE(files.import(outside, findAsset("props"), false).isOk());
    CHECK(files.import(outside, findAsset("props"), true).isOk());
    CHECK(engine::readText(findAsset("props/new one-.txt")) == "newer");
    CHECK_FALSE(files.import(findSource(findAsset("a.txt")), findAsset("props"), false).isOk()); // It's in there already

    CHECK(files.remove(findAsset("props")).isOk());
    CHECK(files.remove(findAsset("a.txt")).isOk());
    CHECK_FALSE(isThere(findSource(findAsset("props"))));
    CHECK_FALSE(isThere(findAsset("a.txt")));
    CHECK(engine::readText(std::string(FOLDER) + "/.editor/trash/2/" + findAsset("a.txt")) == "one");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("moving a file changes what names it, and says what it couldn't change")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    const std::string from = findAsset("a.glb");
    writeFile(findSource(from), "model");
    writeFile(findSource(findAsset("a.glb.txt")), "other");
    writeFile(findSource(findAsset("one.scene")), "{ \"format\": 1,\n  \"objects\": [],\n  \"file\": \"" + from + "\", \"other\": \"" + from + ".txt\" }\n");
    writeFile(findSource("src/main.cpp"), "// First\nload(\"" + from + "\");\nload(\"" + from + ".txt\");\n");
    writeFile(findSource("config/a.yaml"), "file: " + from + "\n");
    ProjectFiles files(std::string(FOLDER) + "/.editor/trash");
    files.setProject(FOLDER);
    CHECK(files.findUses({ from }).size() == 3);
    const std::string to = findAsset("props/b.glb");
    const core::Result<std::vector<ProjectFiles::Use>> moved = files.move(from, to);
    REQUIRE(moved.isOk());
    REQUIRE(moved.getValue().size() == 2);
    CHECK(moved.getValue()[1].path == "src/main.cpp");
    CHECK(moved.getValue()[1].line == 2);
    CHECK(engine::readText(to) == "model");
    CHECK_FALSE(isThere(from));
    CHECK(engine::readText(findSource(findAsset("one.scene"))).find("\"" + to + "\", \"other\": \"" + from + ".txt\"") != std::string::npos);

    // With a whole folder, what's inside it moves as well
    REQUIRE(files.move(findAsset("props"), findAsset("Props")).isOk()); // Only capitals, which are the same to Windows
    CHECK(files.find(findAsset("Props/b.glb")) != nullptr);
    CHECK(files.findUses({ findAsset("Props") }).size() == 1);
    CHECK_FALSE(files.move(findAsset("Props"), findAsset("Props/inside")).isOk());
    CHECK_FALSE(files.move(findAsset("a.glb.txt"), findAsset("one.scene")).isOk());
    CHECK_FALSE(files.move(findAsset("a.glb.txt"), "src/a.txt").isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a prefab is made, placed, changed, applied and taken back with commands")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        openPost(tester);
        const std::string path = findAsset("post.prefab");
        const std::string plain = scene.getWorld().save().write();
        CHECK(tester.ask("prefab make", { { "path", TEST_ASSETS } }).getText() == findAsset("Post.prefab"));
        CHECK_FALSE(tester.tryTo("prefab make", { { "path", findAsset("Post") } }).isOk());
        tester.ask("asset rename", { { "path", findAsset("Post.prefab") }, { "name", "post" } });
        CHECK(isThere(path));
        CHECK(scene.getWorld().find("Post")->getPrefab() == path);
        CHECK(tester.editor.getEdits().undo() == "Make Post a prefab");
        CHECK(scene.getWorld().save().write() == plain);
        CHECK(tester.editor.getEdits().redo() == "Make Post a prefab");

        const std::string placed = tester.ask("asset place", { { "path", path }, { "at", "3,0,0" } }).get("id").getText();
        GameObject* pPlaced = scene.getWorld().findAll(placed).front();
        CHECK(pPlaced->getWorldPosition().x == 3.0f);
        CHECK(pPlaced->getWorldPosition().y == 0.5f); // A box, whose middle is its place
        CHECK(scene.getWorld().findAll("Post/Lamp").size() == 2);

        // Changing one, then having that in both
        tester.ask("object set", { { "object", placed }, { "value", "Shape.roughness" }, { "to", "0.25" } });
        tester.ask("object set", { { "object", placed }, { "value", "Shape.metalness" }, { "to", "0.75" } });
        CHECK(tester.ask("prefab changes", { { "object", placed } }).at(0).get("changes").getCount() == 1);
        tester.ask("prefab apply", { { "object", placed }, { "value", "Shape.roughness" } });
        const auto getShape = [&scene](std::size_t number) { return scene.getWorld().getRoots()[scene.getWorld().getRoots().size() - number]->get<objects::Shape>(); };
        CHECK(getShape(2)->roughness == 0.25f);
        CHECK(getShape(2)->metalness == 0.0f);
        CHECK(tester.ask("prefab changes", { { "object", placed } }).at(0).get("changes").getCount() == 1);
        tester.ask("prefab revert", { { "object", placed }, { "value", "Shape.metalness" } });
        CHECK(getShape(1)->metalness == 0.0f);
        CHECK_FALSE(tester.ask("prefab changes", { { "object", placed } }).at(0).has("changes"));

        // What came before an apply can still be undone, for the one it was from
        while (!tester.editor.getEdits().undo().empty())
        {
        }
        CHECK(scene.getWorld().find("Post") == nullptr);
        while (!tester.editor.getEdits().redo().empty())
        {
        }
        CHECK(getShape(2)->roughness == 0.25f);
        CHECK(getShape(1)->roughness == 0.25f);
        CHECK(scene.getWorld().findAll("Post/Lamp").size() == 2);

        tester.ask("prefab unpack", { { "object", placed } });
        CHECK_FALSE(tester.tryTo("prefab changes", { { "object", placed } }).isOk());
        CHECK_FALSE(tester.tryTo("prefab apply", { { "object", "Ground" } }).isOk());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a prefab opens in place of the scene, and stays one object")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        openPost(tester);
        const std::string path = tester.ask("prefab make", { { "path", TEST_ASSETS } }).getText();
        CHECK_FALSE(tester.tryTo("asset open", { { "path", path } }).isOk()); // The scene isn't saved
        tester.ask("scene save");
        tester.ask("asset open", { { "path", path } });
        CHECK(scene.isPrefab());
        CHECK(listNames(scene.getWorld()) == "Post Post/Lamp");
        tester.ask("object add", { { "name", "Sign" } });
        CHECK(listNames(scene.getWorld()) == "Post Post/Lamp Post/Sign"); // Inside, as there's only one outermost
        tester.ask("object move", { { "object", "Post/Lamp" } });
        CHECK(scene.getWorld().getRoots().size() == 1);
        CHECK_FALSE(tester.tryTo("object delete", { { "object", "Post" } }).isOk());
        CHECK_FALSE(tester.tryTo("object copy", { { "object", "Post" } }).isOk());
        CHECK_FALSE(tester.tryTo("asset place", { { "path", path } }).isOk()); // Itself
        tester.frame(3);
        tester.ask("scene save");
        tester.ask("prefab close");
        CHECK(scene.getPath() == findAsset("yard.scene"));
        CHECK(scene.getWorld().find("Post/Sign") != nullptr);
        tester.ask("prefab open", { { "object", "Post/Sign" } });
        CHECK(scene.getPath() == path);
        CHECK_FALSE(tester.tryTo("prefab open", { { "object", "Post" } }).isOk());
        tester.ask("prefab close");

        // Something else changing it, such as a version from someone else
        World other;
        REQUIRE(other.loadFile(path).isOk());
        other.find("Post/Sign")->setName("Arrow");
        writeFile(findSource(path), other.save().write());
        std::filesystem::last_write_time(findSource(path), std::filesystem::file_time_type::clock::now() + std::chrono::seconds(2));
        (void)tester.editor.getFiles().lookAgain();
        scene.noteChanged(tester.editor.getFiles().lookAgain());
        CHECK(scene.getWorld().find("Post/Arrow") != nullptr);
        CHECK(scene.isSaved());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("files that are used aren't deleted by accident, and moving them carries the open scene along")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        openPost(tester);
        const std::string path = tester.ask("prefab make", { { "path", TEST_ASSETS } }).getText();
        CHECK_FALSE(tester.tryTo("asset delete", { { "path", path } }).isOk()); // Used, though that isn't saved
        CHECK_FALSE(tester.tryTo("asset delete", { { "path", TEST_ASSETS } }).isOk());
        tester.ask("asset folder", { { "path", findAsset("props") } });
        tester.ask("asset move", { { "path", path }, { "to", findAsset("props") } });
        CHECK(scene.getWorld().find("Post")->getPrefab() == findAsset("props/Post.prefab"));
        CHECK_FALSE(scene.getWorld().find("Post")->isPrefabMissing());
        CHECK_FALSE(scene.isSaved());
        tester.ask("scene save");
        tester.ask("asset rename", { { "path", findAsset("yard.scene") }, { "name", "garden" } });
        CHECK(scene.getPath() == findAsset("garden.scene"));
        CHECK(scene.isSaved());
        tester.ask("asset delete", { { "path", findAsset("props") }, { "anyway", true } });
        scene.getWorld().readPrefabsAgain();
        CHECK(scene.getWorld().find("Post/Lamp") != nullptr); // It stays as long as it's open
        CHECK(tester.ask("asset list").getCount() >= 2);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("files are opened, renamed, copied and deleted in the Project window")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        openPost(tester);
        tester.ask("asset folder", { { "path", findAsset("props") } });
        const std::string path = tester.ask("prefab make", { { "path", findAsset("props") } }).getText();
        tester.frame(3);
        tester.ask("asset show", { { "path", findAsset("props") } });
        CHECK(tester.getShownFolder() == TEST_ASSETS);
        tester.doubleClick(tester.findFile(findAsset("props")));
        CHECK(tester.getShownFolder() == findAsset("props"));

        tester.click(tester.findFile(path));
        CHECK(tester.getChosenFiles() == std::vector<std::string>{ path });
        tester.key(ImGuiKey_F2);
        tester.type("Pole");
        tester.key(ImGuiKey_Enter);
        CHECK(tester.getChosenFiles() == std::vector<std::string>{ findAsset("props/Pole.prefab") });
        CHECK(scene.getWorld().find("Post")->getPrefab() == findAsset("props/Pole.prefab"));

        // Its keys mean files, rather than what's chosen in the scene
        const std::size_t count = scene.getWorld().getCount();
        tester.click(tester.findFile(findAsset("props/Pole.prefab")));
        tester.key(ImGuiKey_D, ImGuiMod_Ctrl);
        CHECK(tester.getChosenFiles() == std::vector<std::string>{ findAsset("props/Pole 2.prefab") });
        CHECK(scene.getWorld().getCount() == count);
        tester.key(ImGuiKey_Delete);
        CHECK(isThere(findSource(findAsset("props/Pole 2.prefab")))); // It asks first
        tester.key(ImGuiKey_Enter);
        CHECK_FALSE(isThere(findSource(findAsset("props/Pole 2.prefab"))));
        CHECK(scene.getWorld().getCount() == count);
        tester.click(tester.findFile(findAsset("props/Pole.prefab")));
        tester.key(ImGuiKey_Delete);
        tester.key(ImGuiKey_Escape);
        CHECK(isThere(findSource(findAsset("props/Pole.prefab"))));

        tester.ask("scene save");
        tester.doubleClick(tester.findFile(findAsset("props/Pole.prefab")));
        CHECK(scene.isPrefab());
        tester.click(tester.findFile(findAsset("props/Pole.prefab")));
        tester.key(ImGuiKey_Backspace);
        CHECK(tester.getShownFolder() == TEST_ASSETS);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("files are dragged into the scene, the Hierarchy and folders, and objects out to make prefabs")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        openPost(tester);
        for (GameObject* pObject : scene.getWorld().list()) // Only the post, for the rows to be known
        {
            if (pObject->getPath() == pObject->getName() && pObject->getName() != "Post")
            {
                tester.ask("object delete", { { "object", pObject->getName() } });
            }
        }
        tester.ask("scene save");
        tester.ask("asset folder", { { "path", findAsset("props") } });
        tester.ask("asset show", { { "path", findAsset("props") } });
        tester.updateProjectWindow();

        // From the Hierarchy onto a folder
        tester.drag(tester.findRow(0), tester.findFile(findAsset("props")));
        const std::string path = findAsset("props/Post.prefab");
        REQUIRE(isThere(path));
        CHECK(scene.getWorld().find("Post")->getPrefab() == path);
        CHECK(tester.getShownFolder() == findAsset("props"));

        // Over the scene and away again, which leaves nothing
        const std::string before = scene.getWorld().save().write();
        const engine::Rectangle picture = tester.findPicture();
        const ImVec2 ground = { picture.x + picture.width * 0.3f, picture.y + picture.height * 0.7f };
        const ImVec2 file = tester.findFile(path);
        tester.moveMouse(file);
        tester.press(true);
        tester.moveMouse({ file.x + 20.0f, file.y });
        tester.moveMouse(ground);
        tester.frame(2);
        CHECK(scene.getWorld().getRoots().size() == 2);
        CHECK(scene.getWorld().getCount() == 4);
        tester.moveMouse(file);
        tester.frame(2);
        CHECK(scene.getWorld().save().write() == before);
        tester.press(false);
        CHECK(scene.getWorld().save().write() == before);

        // Let go there, which is one change, standing on the ground
        tester.frame(30); // So that it isn't a double click
        tester.drag(tester.findFile(path), ground);
        REQUIRE(scene.getWorld().getRoots().size() == 2);
        const GameObject* pAdded = scene.getWorld().getRoots().back();
        CHECK(pAdded->getPrefab() == path);
        CHECK(pAdded->getWorldPosition().y == doctest::Approx(0.5f));
        CHECK(tester.editor.getEdits().getChosen() == Edits::Ids{ pAdded->getId() });
        CHECK(tester.editor.getEdits().undo() == "Add Post");
        CHECK(scene.getWorld().save().write() == before);

        // Into another object
        tester.ask("object add", { { "name", "Fence" } });
        tester.frame(2);
        tester.drag(tester.findFile(path), tester.findRow(2));
        CHECK(listNames(scene.getWorld()) == "Post Post/Lamp Fence Fence/Post Fence/Post/Lamp");

        // Between folders
        tester.ask("asset folder", { { "path", findAsset("props/deep") } });
        tester.drag(tester.findFile(path), tester.findFile(findAsset("props/deep")));
        CHECK(scene.getWorld().find("Fence/Post")->getPrefab() == findAsset("props/deep/Post.prefab"));
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("files from other programs are taken into the folder that's shown, asking before any are replaced")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        const std::string outside = std::string(FOLDER) + "/outside/tune.wav";
        writeFile(outside, "one");
        tester.ask("asset folder", { { "path", findAsset("sounds") } });
        tester.ask("asset show", { { "path", findAsset("sounds") } });
        tester.doubleClick(tester.findFile(findAsset("sounds")));
        tester.getProjectWindow().take({ outside });
        CHECK(engine::readText(findSource(findAsset("sounds/tune.wav"))) == "one");
        writeFile(outside, "two");
        tester.getProjectWindow().take({ outside });
        tester.frame(3);
        CHECK(engine::readText(findSource(findAsset("sounds/tune.wav"))) == "one");
        tester.key(ImGuiKey_Enter);
        CHECK(engine::readText(findSource(findAsset("sounds/tune.wav"))) == "two");
        CHECK(engine::readText(findAsset("sounds/tune.wav")) == "two");
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Inspector says what differs from a prefab, and takes a file that's dragged onto a value")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        openPost(tester);
        const std::string path = tester.ask("prefab make", { { "path", TEST_ASSETS } }).getText();
        tester.ask("object set", { { "object", "Post" }, { "value", "Shape.roughness" }, { "to", "0.25" } });
        tester.frame(3);
        const std::string id = objects::writeId(scene.getWorld().find("Post")->getId());
        const std::string shape = objects::writeId(scene.getWorld().find("Post")->get<objects::Shape>()->getId());
        tester.click(tester.find("Inspector", { id, "Revert" }));
        tester.frame(2);
        CHECK(scene.getWorld().find("Post")->get<objects::Shape>()->roughness != 0.25f);
        CHECK(tester.editor.getEdits().undo() == "Revert Post");

        writeFile(findSource(findAsset("tune.wav")), "one");
        (void)tester.editor.getFiles().lookAgain();
        tester.ask("asset place", { { "path", findAsset("tune.wav") } });
        CHECK(tester.ask("object get", { { "object", "tune" }, { "value", "Sound.file" } }).getText() == findAsset("tune.wav"));
        CHECK_FALSE(tester.tryTo("asset place", { { "path", findAsset("none.txt") } }).isOk());
        CHECK(tester.ask("object set", { { "object", "tune" }, { "value", "name" }, { "to", "Tune" } }).getText() == "Tune");
        tester.ask("object add", { { "name", "Radio" } });
        tester.ask("component add", { { "object", "Radio" }, { "component", "Sound" } });
        tester.ask("asset show", { { "path", findAsset("tune.wav") } });
        tester.updateProjectWindow();
        const GameObject* pRadio = scene.getWorld().find("Radio");
        const std::string sound = objects::writeId(pRadio->getComponents().front()->getId());
        const ImVec2 value = tester.find("Inspector", { objects::writeId(pRadio->getId()), sound, "file", "##value" });
        tester.drag(tester.findFile(findAsset("tune.wav")), value);
        CHECK(tester.ask("object get", { { "object", "Radio" }, { "value", "Sound.file" } }).getText() == findAsset("tune.wav"));
        tester.drag(tester.findFile(path), value); // Not a sound
        CHECK(tester.ask("object get", { { "object", "Radio" }, { "value", "Sound.file" } }).getText() == findAsset("tune.wav"));
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
