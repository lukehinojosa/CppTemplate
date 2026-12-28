#include "EditorTester.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/ColorTable.h>
#include <engine/SceneShader.h>
#include <engine/ScreenShader.h>
#include <engine/Storage.h>
#include <objects/Camera.h>
#include <objects/CameraShader.h>
#include <objects/ComputeShader.h>
#include <objects/Shape.h>

#include "../libs/editor/src/StarterShaders.h"

using core::Data;
using editor::EditorTester;
using engine::ScreenShader;
using objects::CameraShader;

namespace
{
    constexpr const char* SEA = "assets/editor_tests/sea.frag.hlsl";

    std::string findFile(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    std::size_t count(EditorTester& tester, const std::string& part)
    {
        const std::vector<editor::ProjectFiles::Entry>& all = tester.editor.getFiles().getAll();
        return (std::size_t)std::count_if(all.begin(), all.end(), [&part](const editor::ProjectFiles::Entry& entry) { return entry.path.find(part) != std::string::npos; });
    }
}

TEST_CASE("every ready-made shader has values with help, and comes converted")
{
    core::resetFailedAsserts();
    CHECK(editor::findStarterShader("nothing") == nullptr);
    for (const editor::StarterShader& starter : editor::listStarterShaders())
    {
        const std::string name(starter.name);
        INFO(name);
        const std::string stage = starter.isForCamera() ? "frag" : "comp";
        const std::vector<editor::NewFile> files = editor::writeStarter(starter, "assets/shaders/mine" + starter.getEnding());
        REQUIRE(files.size() == 3);
        CHECK(files[1].path == "assets/shaders/generated/mine." + stage);
        CHECK(files[1].text.starts_with("// Made from mine." + stage + ".hlsl"));
        CHECK(files[2].text.starts_with("// Made from mine." + stage + ".hlsl"));
        CHECK(files[2].text.find("gpu-shader " + stage) != std::string::npos);
        CHECK(engine::SceneShader::findKind(files[0].text) == starter.kind);
        const ScreenShader::Settings settings = ScreenShader::readSettings(files[0].text);
        CHECK_FALSE(settings.empty());
        for (const ScreenShader::Setting& setting : settings)
        {
            INFO(setting.name);
            CHECK_FALSE(setting.help.empty());
            CHECK(files[2].text.find(" " + setting.name + " ") != std::string::npos);
        }
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a new camera shader goes on the scene's camera, and can be taken back")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.ask("scene new", { { "name", "editor_test_yard" } });
    objects::World& world = tester.editor.getScene().getWorld();
    objects::GameObject* pCamera = &world.findComponent<objects::Camera>()->getObject();
    tester.ask("camera choose");
    CHECK(tester.editor.getScene().getEdits().isChosen(pCamera->getId()));
    tester.ask("shader new", { { "name", SEA }, { "like", "waves" }, { "use", true } });
    REQUIRE(pCamera->get<CameraShader>() != nullptr);
    CHECK(pCamera->get<CameraShader>()->file == SEA);
    CHECK(pCamera->get<CameraShader>()->getNumber("speed") == doctest::Approx(0.4f));
    CHECK(count(tester, "sea.frag") == 1); // What was converted isn't listed
    CHECK(count(tester, "generated") == 0);
    tester.ask("object set", { { "object", "Camera" }, { "value", "CameraShader.speed" }, { "to", "2" } });
    CHECK(pCamera->get<CameraShader>()->getNumber("speed") == doctest::Approx(2.0f));
    tester.ask("edit undo");
    tester.ask("edit undo");
    CHECK(world.findComponent<CameraShader>() == nullptr);
    tester.ask("edit redo");
    REQUIRE(world.findComponent<CameraShader>() != nullptr);
    CHECK(world.findComponent<CameraShader>()->file == SEA);

    const editor::Command* pNew = tester.editor.getCommands().find("shader new");
    REQUIRE(pNew != nullptr);
    Data given = Data::makeGroup();
    given.set("name", SEA);
    CHECK_FALSE(pNew->run(given).isOk()); // It's there already
    given.set("name", "other");
    given.set("like", "nothing");
    CHECK_FALSE(pNew->run(given).isOk());
    tester.frame(3);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what was converted of a camera shader goes where it goes")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.ask("scene new", { { "name", "editor_test_yard" } });
    tester.ask("shader new", { { "name", SEA } });
    const std::string moved = "assets/editor_tests/deep/ocean.frag.hlsl";
    tester.ask("asset move", { { "path", SEA }, { "to", moved } });
    CHECK(std::filesystem::exists(findFile("assets/editor_tests/deep/generated/ocean.frag.gpu")));
    CHECK_FALSE(std::filesystem::exists(findFile("assets/editor_tests/generated/sea.frag.gpu")));
    const std::size_t before = tester.editor.getScene().getWorld().getObjects().size();
    CHECK(tester.editor.getScene().getEdits().showFile(moved, {}).isOk()); // As while it's dragged over the scene
    CHECK(tester.editor.getScene().getWorld().getObjects().size() == before);
    tester.ask("asset place", { { "path", moved } });
    CHECK(tester.editor.getScene().getWorld().findComponent<CameraShader>() != nullptr);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a new compute shader makes an object, set up as its file says, which one undo takes back")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.ask("scene new", { { "name", "editor_test_yard" } });
    objects::World& world = tester.editor.getScene().getWorld();
    const std::size_t before = world.getObjects().size();
    tester.ask("shader new", { { "name", "assets/editor_tests/birds" }, { "like", "flock" }, { "use", true } });
    const objects::ComputeShader* pBirds = world.findComponent<objects::ComputeShader>();
    REQUIRE(pBirds != nullptr);
    CHECK(pBirds->file == "assets/editor_tests/birds.comp.hlsl");
    CHECK(pBirds->getObject().getName() == "birds");
    CHECK(pBirds->count == 3000);
    CHECK_FALSE(pBirds->isGlowing);
    CHECK(pBirds->getObject().get<objects::Shape>() == nullptr);
    CHECK(count(tester, "birds.comp") == 1); // What was converted isn't listed
    tester.ask("object set", { { "object", "birds" }, { "value", "ComputeShader.speed" }, { "to", "4" } });
    CHECK(world.findComponent<objects::ComputeShader>()->getNumber("speed") == doctest::Approx(4.0f));
    tester.ask("edit undo");
    tester.ask("edit undo");
    CHECK(world.getObjects().size() == before);

    tester.ask("shader new", { { "name", "assets/editor_tests/cells.comp.hlsl" }, { "like", "life" }, { "use", true } });
    const objects::ComputeShader* pCells = world.findComponent<objects::ComputeShader>();
    REQUIRE(pCells != nullptr);
    CHECK(pCells->width == 128);
    REQUIRE(pCells->getObject().get<objects::Shape>() != nullptr); // Or there would be nothing to paint on
    CHECK(pCells->getObject().get<objects::Shape>()->form == objects::Shape::Form::PLANE);
    tester.frame(3);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a component that was added by hand is given a compute shader in one step")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.ask("scene new", { { "name", "editor_test_yard" } });
    tester.ask("shader new", { { "name", "assets/editor_tests/water" }, { "like", "ripples" } });
    objects::World& world = tester.editor.getScene().getWorld();
    editor::Edits& edits = tester.editor.getScene().getEdits();
    const editor::Edits::Ids ids = { world.add("Pond").getId() };
    CHECK(edits.addComponent(ids, objects::ComputeShader::TYPE, Data::makeGroup()).isOk());
    CHECK(edits.useShader(ids, "assets/editor_tests/water.comp.hlsl").isOk());
    CHECK_FALSE(world.findComponent<objects::ComputeShader>()->isGlowing);
    CHECK(edits.find(ids.front())->get<objects::Shape>() != nullptr);
    tester.ask("edit undo");
    CHECK(world.findComponent<objects::ComputeShader>()->file.empty());
    CHECK(edits.find(ids.front())->get<objects::Shape>() == nullptr);

    const editor::Command* pNew = tester.editor.getCommands().find("shader new");
    REQUIRE(pNew != nullptr);
    Data given = Data::makeGroup();
    given.set("name", "sky.comp.hlsl");
    given.set("like", "waves");
    CHECK_FALSE(pNew->run(given).isOk()); // That one is for a camera
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a new table of colours leaves them as they are")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.ask("colors new", { { "name", "assets/editor_tests/evening" } });
    const engine::Image table = engine::readColorTable(findFile("assets/editor_tests/evening.png"));
    REQUIRE(table.getHeight() == 32);
    CHECK(table.getPixel(31, 0).r == 255);
    CHECK(core::getNumFailedAsserts() == 0);
}
