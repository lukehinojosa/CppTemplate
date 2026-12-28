#include "EditorTester.h"

#include <doctest/doctest.h>

#include <chrono>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#include <core/Assert.h>
#include <core/Config.h>
#include <editor/Builder.h>
#include <editor/CodePlace.h>
#include <editor/NewComponent.h>
#include <editor/ReleaseMaker.h>
#include <editor/ProjectSettings.h>
#include <editor/SettingsFile.h>
#include <engine/StartSettings.h>
#include <engine/Storage.h>

using core::Data;
using editor::Builder;
using editor::ProjectSettings;
using editor::SettingsFile;

namespace editor
{
    // What only the tests of building need to get at
    struct BuildTester : EditorTester
    {
        void setCMake()
        {
            editor.mWorkplace.cmake = TEST_CMAKE;
            editor.mWorkplace.buildFolder = "editor_scene_tests/no_build_here";
            editor.mWorkplace.ending = ".dll";
        }

        // Until nothing is being built any more
        void build()
        {
            for (int i = 0; i < 2000 && (i == 0 || editor.getBuilder().isBuilding()); i++)
            {
                frame();
                editor.updateBuild();
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        }

        [[nodiscard]] bool hasFailed() const { return editor.mBuild.hasFailed; }
        void setSettings() { editor.mSettings.setProject(FOLDER, "test"); }
        void updateBuild() { editor.updateBuild(); }
        void setProjectFile(const std::string& path) { editor.mProjects.front().file = path; }
    };
}

namespace
{
    constexpr const char* YAML = "# Everything is here\n"
                                 "volume: 1.0 # of it all\n"
                                 "\n"
                                 "graphics:\n"
                                 "  quality: high # low, medium or high\n"
                                 "  rays: false\n"
                                 "\n"
                                 "sounds:\n"
                                 "  step: { volume: 0.7, vary: 0.15 } # quick\n"
                                 "  words: \"a: b # c\"\n"
                                 "list:\n"
                                 "  - one: 1\n"
                                 "  - two\n"
                                 "long: |\n"
                                 "  not: this\n"
                                 "colors: { sun: \"#FFD23F\" }\n";

    Builder::State finish(Builder& builder, editor::LogKeeper& log)
    {
        Builder::State state = Builder::State::BUILDING;
        for (int i = 0; i < 2000 && state == Builder::State::BUILDING; i++)
        {
            state = builder.update(log);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        return state;
    }

    void writeFile(const std::string& path, const std::string& text)
    {
        REQUIRE(engine::writeText(path, text));
    }

    std::string findText(const SettingsFile& file, const std::string& key)
    {
        const SettingsFile::Entry* pEntry = file.find(key);
        return pEntry != nullptr ? pEntry->text : "nothing";
    }
}

TEST_CASE("a builder runs its steps in turn, and stops at one that fails or when it's told")
{
    core::resetFailedAsserts();
    editor::Workplace workplace;
    workplace.folder = "here";
    workplace.engine = "here/editor_engine.dll";
    editor::LogKeeper log;
    Builder builder;
    REQUIRE(builder.start(workplace, { { TEST_CMAKE, "-E", "echo", "[1/2] one" }, { TEST_CMAKE, "-E", "echo", "[4/7] two" } }));
    CHECK(finish(builder, log) == Builder::State::BUILT);
    CHECK(builder.getProgress() == "4 of 7");
    CHECK(builder.update(log) == Builder::State::IDLE);

    const std::string mistake = "LINK : fatal error LNK1168: cannot open editor_engine.dll for writing";
    REQUIRE(builder.start(workplace, { { TEST_CMAKE, "-E", "echo", mistake }, { TEST_CMAKE, "-E", "false" }, { TEST_CMAKE, "-E", "echo", "[1/1] never" } }));
    CHECK(finish(builder, log) == Builder::State::FAILED);
    CHECK(builder.isEngineInTheWay());
    REQUIRE(builder.getMistakes().size() == 2);
    CHECK(builder.getMistakes().front() == mistake);
    CHECK(builder.getProgress().empty());

    REQUIRE(builder.start(workplace, { { TEST_CMAKE, "-E", "sleep", "60" } }));
    CHECK_FALSE(builder.isEngineInTheWay());
    builder.stop();
    CHECK_FALSE(builder.isBuilding());
    CHECK(builder.update(log) == Builder::State::IDLE);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the place of a mistake is found in what any compiler says")
{
    const auto check = [](const std::string& line, const std::string& path, int number)
    {
        INFO(line);
        const editor::CodePlace place = editor::findCodePlace(line);
        CHECK(place.path == path);
        CHECK(place.line == number);
    };
    check("BUILD: src\\Door.cpp(12): error C2065: 'x': undeclared identifier", "src\\Door.cpp", 12);
    check("src/Door.cpp:12:3: error: 'x' was not declared in this scope", "src/Door.cpp", 12);
    check("CMake Error at examples/yard/CMakeLists.txt:7 (message):", "examples/yard/CMakeLists.txt", 7);
    check("EDITOR: opened Yard", "", 0);
    check("16:24:41 it's 12:30", "", 0);
    const std::vector<std::string> clion = editor::makeCodeArguments("C:/CLion/bin/clion64.exe", "a.cpp", 5);
    CHECK(clion == std::vector<std::string>{ "C:/CLion/bin/clion64.exe", "--line", "5", "a.cpp" });
    const std::vector<std::string> code = editor::makeCodeArguments("/usr/bin/code", "a.cpp", 5);
    CHECK(code == std::vector<std::string>{ "/usr/bin/code", "-g", "a.cpp:5" });
}

TEST_CASE("a new component's code is written and added to what's built")
{
    const SceneCleaner cleaner;
    CHECK(editor::isComponentName("DoorBell2"));
    CHECK_FALSE(editor::isComponentName("doorBell"));
    CHECK_FALSE(editor::isComponentName("Door Bell"));
    CHECK_FALSE(editor::isComponentName("../Door"));
    const std::string list = std::string(FOLDER) + "/CMakeLists.txt";
    writeFile(list, "template_add_game(test\n    src/main.cpp\n)\ntarget_link_libraries(test PRIVATE engine objects)\n");
    const editor::Project project = { .name = "Test", .target = "test", .folder = FOLDER };
    const core::Result<std::string> written = editor::writeComponent(project, "DoorBell");
    REQUIRE(written.isOk());
    CHECK(written.getValue() == "src/DoorBell.cpp");
    CHECK(engine::readText(list) == "template_add_game(test\n    src/main.cpp\n    src/DoorBell.cpp\n)\ntarget_link_libraries(test PRIVATE engine objects)\n");
    const std::string code = engine::readText(std::string(FOLDER) + "/src/DoorBell.cpp");
    CHECK(code.find("class DoorBell : public objects::Component") != std::string::npos);
    CHECK(code.find("objects::AddComponent<DoorBell> ADDED;") != std::string::npos);
    CHECK(code.find("NAME") == std::string::npos);
    CHECK_FALSE(editor::writeComponent(project, "DoorBell").isOk());
    writeFile(list, "add_executable(test src/main.cpp)\n# objects");
    CHECK_FALSE(editor::writeComponent(project, "Lift").isOk());
    CHECK_FALSE(std::filesystem::exists(std::string(FOLDER) + "/src/Lift.cpp"));
}

TEST_CASE("the project is built once whenever its code is saved, if that's switched on")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    editor::BuildTester tester;
    tester.setCMake();
    const auto save = [&tester](const std::string& path, int seconds)
    {
        writeFile(std::string(FOLDER) + "/" + path, "code");
        std::filesystem::last_write_time(std::string(FOLDER) + "/" + path, std::filesystem::file_time_type::clock::now() + std::chrono::seconds(seconds));
        (void)tester.editor.getFiles().lookAgain();
        tester.updateBuild();
        CHECK_FALSE(tester.editor.getBuilder().isBuilding()); // It may still be being written
        (void)tester.editor.getFiles().lookAgain();
        tester.updateBuild();
    };
    save("src/main.cpp", 0);
    CHECK(tester.editor.getBuilder().isBuilding());
    tester.build();
    CHECK(tester.hasFailed()); // As there's nothing to build here
    tester.build();
    CHECK_FALSE(tester.editor.getBuilder().isBuilding()); // Not again and again
    save("CMakeLists.txt", 2);
    CHECK(tester.editor.getBuilder().isBuilding());
    tester.build();
    CHECK(tester.ask("project autobuild", { { "on", Data(false) } }).getFlag(true) == false);
    save("src/main.cpp", 4);
    CHECK_FALSE(tester.editor.getBuilder().isBuilding());
    CHECK(tester.ask("project autobuild").getFlag());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a settings file is read, whatever its values are written like")
{
    core::resetFailedAsserts();
    SettingsFile file;
    file.read(YAML);
    CHECK(findText(file, "volume") == "1.0");
    CHECK(file.find("volume")->help == "of it all");
    CHECK(findText(file, "graphics.quality") == "high");
    CHECK(findText(file, "sounds.step.vary") == "0.15");
    CHECK(findText(file, "sounds.words") == "a: b # c");
    CHECK(findText(file, "colors.sun") == "#FFD23F");
    CHECK(findText(file, "long.not") == "nothing");
    CHECK(findText(file, "list.one") == "nothing");
    CHECK(file.getAll().size() == 7);
    CHECK(SettingsFile::readValue(*file.find("graphics.rays")).getFlag(true) == false);
    CHECK(SettingsFile::readValue(*file.find("sounds.step.volume")).getNumber() == doctest::Approx(0.7));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("changing a settings file leaves the rest as it was, and it reads back the same")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    SettingsFile file;
    file.read(YAML);
    REQUIRE(file.set("graphics.quality", Data("low")).isOk());
    REQUIRE(file.set("sounds.step.volume", Data(0.25)).isOk());
    REQUIRE(file.set("sounds.words", Data("say \"hi\"")).isOk());
    REQUIRE(file.set("graphics.resolution", Data(0.5), "half").isOk());
    REQUIRE(file.set("window.title", Data("Boats: 2")).isOk());
    REQUIRE(file.set("quite.deep.down", Data(1)).isOk()); // Sections inside sections, which weren't there
    REQUIRE(file.set("quite.deep.up", Data(2)).isOk());
    CHECK(file.getText().find("  quality: low # low, medium or high\n  rays: false\n  resolution: 0.5 # half\n\nsounds:\n") != std::string::npos);
    CHECK(file.getText().find("  step: { volume: 0.25, vary: 0.15 } # quick\n") != std::string::npos);
    CHECK(file.getText().ends_with("\nwindow:\n  title: \"Boats: 2\"\n\nquite:\n  deep:\n    down: 1\n    up: 2\n"));

    const std::string path = std::string(FOLDER) + "/changed.yaml";
    writeFile(path, file.getText());
    core::Config config;
    REQUIRE(config.load(path));
    CHECK(config.get<std::string>("window.title", "") == "Boats: 2");
    CHECK(config.get<std::string>("sounds.words", "") == "say \"hi\"");
    CHECK(config.get("sounds.step.volume", 0.0f) == 0.25f);

    REQUIRE(file.remove("graphics.resolution").isOk());
    CHECK(file.find("graphics.resolution") == nullptr);
    CHECK_FALSE(file.remove("sounds.step.volume").isOk());
    CHECK_FALSE(file.remove("nothing").isOk());
    file.read("a: 1\r\nb:\r\n  c: 2");
    REQUIRE(file.set("b.d", Data(true)).isOk());
    CHECK(file.getText() == "a: 1\r\nb:\r\n  c: 2\r\n  d: true\r\n");
    file.read("");
    REQUIRE(file.set("vr.enabled", Data(false)).isOk());
    CHECK(file.getText() == "vr:\n  enabled: false\n");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a game starts with what its settings file has, and otherwise with its own")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    const std::string path = std::string(FOLDER) + "/start.yaml";
    writeFile(path, "graphics:\n  quality: low\n  rays: true\n  upscaler: fsr\nvr:\n  standing: true\n  foveation: high\nphysics:\n  fixed_hz: 90\nwindow:\n  title: Boats\n");
    core::Config config;
    REQUIRE(config.load(path));
    engine::GameConfig settings;
    settings.vrFrameRate = 72.0f;
    settings.width = 900;
    engine::readStartSettings(config, settings);
    CHECK(settings.quality.level == engine::QualityLevel::LOW);
    CHECK(settings.quality.shadowPages == engine::makeQuality(engine::QualityLevel::LOW).shadowPages);
    CHECK(settings.quality.rays.bounces == engine::Bounces::FINE);
    CHECK(settings.quality.upscaler == engine::Upscaler::FSR);
    CHECK(settings.quality.foveation == engine::Foveation::HIGH);
    CHECK(settings.vrOrigin == engine::HeadsetOrigin::STANDING);
    CHECK(settings.fixedHz == 90.0);
    CHECK(settings.title == "Boats");
    CHECK(settings.vrFrameRate == 72.0f);
    CHECK(settings.width == 900);
    CHECK(engine::findStartSetting("graphics.quality") != nullptr);
    CHECK(engine::findStartSetting("graphics.nonsense") == nullptr);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("bounced light can be had without other rays, or in another way than with them")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    const std::string path = std::string(FOLDER) + "/start.yaml";
    const auto readRays = [&path](const std::string& text)
    {
        writeFile(path, "graphics:\n" + text);
        core::Config config;
        CHECK(config.load(path));
        engine::GameConfig settings;
        engine::readStartSettings(config, settings);
        return settings.quality.rays;
    };
    CHECK(readRays("  bounced_light: quick\n") == engine::RayParts{ .bounces = engine::Bounces::QUICK });
    CHECK(readRays("  bounced_light: quick\n  rays: true\n") == engine::RayParts{ .hasShadows = true, .hasReflections = true, .bounces = engine::Bounces::QUICK });
    CHECK(readRays("  bounced_light: none\n  rays: true\n").bounces == engine::Bounces::NONE);
    CHECK(readRays("  bounced_light: none\n") == engine::RayParts{});
    CHECK(readRays("  rays: false\n") == engine::RayParts{ .bounces = engine::Bounces::AUTOMATIC });
    CHECK(readRays("  quality: low\n").bounces == engine::Bounces::AUTOMATIC);
    for (const engine::Bounces each : { engine::Bounces::NONE, engine::Bounces::AUTOMATIC, engine::Bounces::QUICK, engine::Bounces::FINE })
    {
        CHECK(engine::findBounces(engine::getName(each), engine::Bounces::NONE) == each);
    }
    CHECK(engine::findBounces("nonsense", engine::Bounces::FINE) == engine::Bounces::FINE);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a project's settings are listed, changed, added and put back")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    const std::string path = std::string(FOLDER) + "/config/test.yaml";
    const std::string copy = "config/test.yaml";
    writeFile(path, YAML);
    writeFile(std::string(FOLDER) + "/config/a_theme.yaml", "ink: \"#ffffff\"\n");
    ProjectSettings settings;
    settings.setProject(FOLDER, "test");
    REQUIRE(settings.getFiles() == std::vector<std::string>{ "test.yaml", "a_theme.yaml" });
    CHECK(settings.getValues("test.yaml").size() == 7);
    const auto find = [](const std::vector<ProjectSettings::Value>& values, const std::string& key)
    {
        const auto it = std::find_if(values.begin(), values.end(), [&key](const ProjectSettings::Value& value) { return value.key == key; });
        REQUIRE(it != values.end());
        return *it;
    };
    const ProjectSettings::Value quality = find(settings.getValues("test.yaml"), "graphics.quality");
    CHECK(quality.kind == objects::Property::Kind::CHOICE);
    CHECK(quality.canGo);
    CHECK(quality.help == "low, medium or high");
    CHECK(find(settings.getValues("a_theme.yaml"), "ink").kind == objects::Property::Kind::COLOR);
    CHECK(settings.getMissing("a_theme.yaml").empty());
    CHECK(find(settings.getMissing("test.yaml"), "audio.master_volume").value.getNumber() == 1.0);
    CHECK(settings.findFileWith("ink") == "a_theme.yaml");

    CHECK_FALSE(settings.set("test.yaml", "graphics.quality", Data("awful")).isOk());
    CHECK_FALSE(settings.set("test.yaml", "graphics.nonsense", Data(1)).isOk());
    CHECK_FALSE(settings.remove("test.yaml", "volume").isOk());
    REQUIRE(settings.set("test.yaml", "window.width", Data(900)).isOk());
    CHECK(engine::readText(path) == engine::readText(copy));
    CHECK(engine::readText(path).find("  width: 900 # ") != std::string::npos);
    REQUIRE(settings.remove("test.yaml", "window.width").isOk());
    CHECK(find(settings.getMissing("test.yaml"), "window.width").value.getWhole() == 1280);

    // What the Scene window has from them
    REQUIRE(settings.set("test.yaml", "graphics.quality", Data("medium")).isOk());
    CHECK(settings.getBounces() == engine::Bounces::NONE);
    REQUIRE(settings.set("test.yaml", "graphics.quality", Data("high")).isOk());
    CHECK(settings.getBounces() == engine::Bounces::AUTOMATIC);
    REQUIRE(settings.set("test.yaml", "graphics.bounced_light", Data("quick")).isOk());
    CHECK(settings.getBounces() == engine::Bounces::QUICK);
    REQUIRE(settings.remove("test.yaml", "graphics.bounced_light").isOk());

    // Controls, whose sections aren't there yet
    REQUIRE(settings.addControl("open_door").isOk());
    CHECK_FALSE(settings.addControl("open_door").isOk());
    CHECK_FALSE(settings.addControl("open door").isOk());
    CHECK(engine::readText(path).find("controls:\n  keyboard:\n    open_door: \"\"\n  gamepad:\n    open_door: \"\"\n") != std::string::npos);
    CHECK_FALSE(settings.set("test.yaml", "controls.keyboard.open_door", Data("E, Spce")).isOk());
    REQUIRE(settings.set("test.yaml", "controls.keyboard.open_door", Data("E, Space")).isOk());
    CHECK(find(settings.getValues("test.yaml"), "controls.keyboard.open_door").isControl);
    CHECK(settings.getControls().getKeys("open_door") == std::vector<engine::Key>{ engine::Key::E, engine::Key::SPACE });
    REQUIRE(settings.remove("test.yaml", "controls.keyboard.open_door").isOk());

    writeFile(path, "volume: 0.25\n");
    std::filesystem::last_write_time(path, std::filesystem::file_time_type::clock::now() + std::chrono::seconds(2));
    settings.update(2.0f);
    CHECK(settings.getValues("test.yaml").size() == 1);
    std::filesystem::remove(copy);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("settings are changed with commands and in their window")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    const std::string path = std::string(FOLDER) + "/config/test.yaml";
    const std::string file = std::string(FOLDER) + "/test.project";
    writeFile(path, "graphics:\n  quality: high\n  rays: false\n");
    writeFile(file, "{ \"name\": \"Test\", \"target\": \"test\", \"more\": 5 }");
    editor::BuildTester tester;
    tester.setSettings();
    tester.setProjectFile(file);
    CHECK(tester.ask("settings list", { { "search", Data("graphics.q") } }).getCount() == 1);
    tester.ask("settings set", { { "name", Data("graphics.quality") }, { "value", Data("medium") } });
    CHECK_FALSE(tester.tryTo("settings set", { { "name", Data("graphics.rays") }, { "value", Data("maybe") } }).isOk());
    tester.ask("settings set", { { "name", Data("project.name") }, { "value", Data("Boats") } });
    CHECK_FALSE(tester.tryTo("settings set", { { "name", Data("project.name") }, { "value", Data("Boats\";") } }).isOk());
    CHECK_FALSE(tester.tryTo("settings set", { { "name", Data("project.version") }, { "value", Data("1..2") } }).isOk());
    tester.ask("settings set", { { "name", Data("project.version") }, { "value", Data("2.1") } });
    const core::Result<editor::Project> project = editor::readProject(file);
    REQUIRE(project.isOk());
    CHECK(project.getValue().name == "Boats");
    CHECK(project.getValue().version == "2.1");
    CHECK(engine::readText(file).find("\"more\": 5") != std::string::npos);

    tester.editor.show(*tester.editor.find("Project Settings"));
    tester.frame(3);
    tester.click(tester.find("Project Settings", { "graphics.rays", "##value" }));
    CHECK(engine::readText(path) == "graphics:\n  quality: medium\n  rays: true\n");
    std::filesystem::remove("config/test.yaml");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("builds for players are made in a build folder of their own, set up the first time")
{
    const SceneCleaner cleaner;
    editor::Workplace workplace;
    workplace.folder = FOLDER;
    workplace.cmake = "cmake";
    workplace.ninja = "ninja";
    const editor::Project project = { .name = "Test", .target = "test", .folder = FOLDER };
    const editor::ReleaseMaker::Platform* pWeb = editor::ReleaseMaker::find("web");
    const editor::ReleaseMaker::Platform* pQuest = editor::ReleaseMaker::find("quest");
    REQUIRE(pWeb != nullptr);
    REQUIRE(pQuest != nullptr);
    CHECK(editor::ReleaseMaker::find("toaster") == nullptr);
    const std::vector<Builder::Step> first = editor::ReleaseMaker::plan(workplace, project, *pWeb);
    REQUIRE(first.size() == 2);
    CHECK(first[0] == Builder::Step{ "cmake", "-S", FOLDER, "--preset", "web", "-DCMAKE_MAKE_PROGRAM=ninja" });
    writeFile(std::string(FOLDER) + "/build/web/build.ninja", "");
    writeFile(std::string(FOLDER) + "/build/android-opengl/build.ninja", "");
    const std::vector<Builder::Step> next = editor::ReleaseMaker::plan(workplace, project, *pWeb);
    REQUIRE(next.size() == 1);
    REQUIRE(next[0].size() > 4);
    CHECK(next[0][2] == std::string(FOLDER) + "/build/web");
    CHECK(next[0][4] == "test_package");
    CHECK(editor::ReleaseMaker::plan(workplace, project, *pQuest).front()[4] == "test_apk");

    editor::ReleaseMaker maker;
    CHECK(maker.getMade().empty());
    workplace.cmake.clear();
    CHECK_FALSE(maker.start(workplace, project, *pWeb));
}
