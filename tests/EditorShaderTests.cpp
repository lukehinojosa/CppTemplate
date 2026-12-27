#include "EditorTester.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/ColorTable.h>
#include <engine/ScreenShader.h>
#include <engine/Storage.h>
#include <objects/Camera.h>
#include <objects/CameraShader.h>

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

TEST_CASE("every ready-made camera shader has values with help, and comes converted")
{
    core::resetFailedAsserts();
    CHECK(editor::findStarterShader("nothing") == nullptr);
    for (const editor::StarterShader& starter : editor::listStarterShaders())
    {
        const std::string name(starter.name);
        INFO(name);
        const std::vector<editor::NewFile> files = editor::writeStarter(starter, "assets/shaders/mine.frag.hlsl");
        REQUIRE(files.size() == 3);
        CHECK(files[1].path == "assets/shaders/generated/mine.frag");
        CHECK(files[1].text.starts_with("// Made from mine.frag.hlsl"));
        CHECK(files[2].text.starts_with("// Made from mine.frag.hlsl"));
        CHECK(files[2].text.find("gpu-shader frag") != std::string::npos);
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
