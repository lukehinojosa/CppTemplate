#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <core/Assert.h>
#include <editor/Builder.h>
#include <editor/Commands.h>
#include <editor/GameCode.h>
#include <editor/Layouts.h>
#include <editor/LogKeeper.h>
#include <editor/Player.h>
#include <editor/Projects.h>
#include <editor/Window.h>
#include <engine/ChildProgram.h>
#include <engine/Storage.h>

using core::Data;
using Outcome = core::Result<Data>;

namespace
{
    constexpr const char* FOLDER = "editor_tests/layouts";

    // Leaves nothing behind
    struct Cleaner
    {
        Cleaner() { clean(); }
        ~Cleaner() { clean(); }
        static void clean()
        {
            std::error_code error;
            std::filesystem::remove_all("editor_tests", error);
        }
    };

    class TestWindow : public editor::Window
    {
    public:
        TestWindow() : Window("Test", "Tests/Test") {}
        void onDraw() override {}
    };

    editor::Command makeGreeting()
    {
        const auto greet = [](const Data& given) -> Outcome { return Data("Hello " + given.get("name").getText("you")); };
        return { .name = "test greet", .help = "Says hello", .run = greet, .arguments = { { "name", "whose" }, { "loud", "whether to shout", false } } };
    }
}

TEST_CASE("an editor's commands are run by name with what they need")
{
    editor::Commands commands;
    commands.add(makeGreeting());
    Data given = Data::makeGroup();
    given.set("name", "Ada");
    const Outcome result = commands.run("test greet", given);
    REQUIRE(result.isOk());
    CHECK(result.getValue().getText() == "Hello Ada");
    REQUIRE(commands.find("test greet") != nullptr);
    CHECK(commands.find("test") == nullptr);
}

TEST_CASE("an editor's command says why it can't run")
{
    editor::Commands commands;
    commands.add(makeGreeting());
    CHECK(commands.run("test wave").getError().find("test wave") != std::string::npos);
    CHECK(commands.run("test greet").getError().find("name") != std::string::npos);
    Data given = Data::makeGroup();
    given.set("name", "Ada");
    given.set("nmae", "Ada");
    CHECK(commands.run("test greet", given).getError().find("nmae") != std::string::npos);
    CHECK_FALSE(commands.run("test greet", Data("Ada")).isOk());

    editor::Command never = makeGreeting();
    never.name = "test never";
    never.arguments.clear();
    never.canRun = []() { return false; };
    commands.add(never);
    CHECK_FALSE(commands.run("test never").isOk());
}

TEST_CASE("an editor's command can't take another's name")
{
    core::resetFailedAsserts();
    editor::Commands commands;
    commands.add(makeGreeting());
    commands.add(makeGreeting());
    editor::Command single = makeGreeting();
    single.name = "greet";
    commands.add(single);
    CHECK(commands.getAll().size() == 1);
    CHECK(core::getNumFailedAsserts() == 2);
    core::resetFailedAsserts();
}

TEST_CASE("an editor's layouts are kept by name")
{
    const Cleaner cleaner;
    const editor::Layouts layouts(FOLDER);
    CHECK(layouts.getNames().empty());
    Data layout = Data::makeGroup();
    layout.set("places", "[Window][Game]\nPos=1,2\n");
    REQUIRE(layouts.save("Wide one", layout).isOk());
    REQUIRE(layouts.save("another", layout).isOk());
    CHECK(layouts.getNames().size() == 2);

    layout.set("places", "changed");
    REQUIRE(layouts.save("another", layout).isOk());
    const Outcome read = layouts.load("another");
    REQUIRE(read.isOk());
    CHECK(read.getValue().get("places").getText() == "changed");
    CHECK(layouts.load("Wide one").getValue().get("places").getText() == "[Window][Game]\nPos=1,2\n");

    CHECK(layouts.remove("another").isOk());
    CHECK_FALSE(layouts.load("another").isOk());
    CHECK_FALSE(layouts.remove("another").isOk());
}

TEST_CASE("an editor's layouts can't be called something that leads elsewhere")
{
    for (const char* pName : { "", "../secret", "a/b", "a\\b", "C:x", "dots.json", " " })
    {
        CAPTURE(pName);
        CHECK_FALSE(editor::Layouts::isNameFine(pName));
        CHECK_FALSE(editor::Layouts(FOLDER).load(pName).isOk());
    }
    CHECK(editor::Layouts::isNameFine("My layout_2-b"));
}

TEST_CASE("Windows outside the editor's own stay where they were on the desk")
{
    const std::string places = "[Window][Scene]\nPos=0,50\nSize=300,200\nDockId=0x00000001,0\n\n"
                               "[Window][Game]\nViewportPos=1300,-20\nViewportId=0x1234\nSize=300,200\nDockId=0x00000005,0\n\n"
                               "[Docking][Data]\nDockNode  ID=0x00000004 Pos=60,70 Size=300,200\nDockNode  ID=0x00000005 Pos=1300,-20 Size=300,200\n"
                               "DockSpace ID=0x00000001 Window=0x1 Pos=0,50 Size=1920,936 CentralNode=1\n";
    const std::string moved = editor::moveOutside(places, 100, -30);
    CHECK(moved.find("ViewportPos=1400,-50\n") != std::string::npos);
    CHECK(moved.find("ID=0x00000005 Pos=1400,-50 Size=300,200\n") != std::string::npos);
    CHECK(moved.find("ID=0x00000004 Pos=60,70 ") != std::string::npos);
    CHECK(moved.find("[Window][Scene]\nPos=0,50\n") != std::string::npos);
    CHECK(moved.find("Pos=0,50 Size=1920,936") != std::string::npos);
    CHECK(editor::moveOutside(moved, -100, 30) == places);
    CHECK(editor::moveOutside("", 5, 5).empty());
}

TEST_CASE("an editor keeps the log from every thread and drops the oldest")
{
    editor::LogKeeper log;
    std::thread other([&log]() { log.onLine(engine::LogLevel::WARNING, "from elsewhere"); });
    other.join();
    log.onLine(engine::LogLevel::INFO, "GAME: hello");
    log.onLine(engine::LogLevel::INFO, "FILEIO: [a.png] File loaded successfully");
    CHECK(log.getLines().empty());
    log.update();
    REQUIRE(log.getLines().size() == 3);
    CHECK(log.getCount(engine::LogLevel::WARNING) == 1);
    CHECK(log.getCount(engine::LogLevel::INFO) == 1);
    CHECK(log.getCount(engine::LogLevel::DETAIL) == 1); // What raylib says about each file

    for (std::size_t i = 0; i < editor::LogKeeper::MOST_LINES; i++)
    {
        log.onLine(engine::LogLevel::INFO, "again");
        if (i % 1000 == 0)
        {
            log.update();
        }
    }
    log.update();
    CHECK(log.getLines().size() == editor::LogKeeper::MOST_LINES);
    CHECK(log.getDropped() == 3);
    CHECK(log.getCount(engine::LogLevel::WARNING) == 0);
    log.clear();
    CHECK(log.getLines().empty());
    CHECK(log.getDropped() == 3 + (std::int64_t)editor::LogKeeper::MOST_LINES);
}

TEST_CASE("an editor's console hears of failed checks")
{
    core::resetFailedAsserts();
    editor::LogKeeper log;
    log.update();
    const bool isRight = CORE_ASSERT(log.getVersion() == -5);
    CHECK_FALSE(isRight);
    log.update();
    log.update();
    CHECK(log.getCount(engine::LogLevel::FAILURE) == 1);
    CHECK(log.getLines().back().text.find("getVersion") != std::string::npos);
    core::resetFailedAsserts();
}

TEST_CASE("windows are added to the editor by being in one of its files")
{
    const std::size_t before = editor::getWindowMakers().size();
    const editor::AddWindow<TestWindow> added;
    REQUIRE(editor::getWindowMakers().size() == before + 1);
    const std::unique_ptr<editor::Window> pWindow = editor::getWindowMakers().back()();
    CHECK(pWindow->getTitle() == "Test");
    CHECK(pWindow->getPlace() == "Tests/Test");
    editor::getWindowMakers().pop_back();
}

TEST_CASE("an editor's player does nothing without a game started")
{
    editor::Player player;
    player.setPaused(true);
    player.step();
    player.stop();
    CHECK(player.getState() == editor::Player::State::STOPPED);
    CHECK_FALSE(player.isPlaying());
    CHECK_FALSE(player.isPaused());
}

TEST_CASE("an editor forgets the commands of a game that's closed")
{
    editor::Commands commands;
    commands.add(makeGreeting());
    editor::Command other = makeGreeting();
    other.name = "music play";
    commands.add(other);
    commands.shorten(1);
    CHECK(commands.find("music play") == nullptr);
    CHECK(commands.find("test greet") != nullptr);
    commands.add(other); // As the same game may be opened again
    CHECK(commands.getAll().size() == 2);
}

TEST_CASE("an editor finds every project in a folder")
{
    const Cleaner cleaner;
    REQUIRE(engine::writeText("editor_tests/games/boats/boats.project", "{ \"name\": \"Small Boats\", \"target\": \"boats\" }"));
    REQUIRE(engine::writeText("editor_tests/ants.project", "{}"));
    REQUIRE(engine::writeText("editor_tests/broken.project", "{ oops"));
    REQUIRE(engine::writeText("editor_tests/build/old.project", "{}"));
    REQUIRE(engine::writeText("editor_tests/.hidden/hidden.project", "{}"));
    const std::vector<editor::Project> projects = editor::findProjects("editor_tests");
    REQUIRE(projects.size() == 2);
    CHECK(projects[0].name == "Small Boats");
    CHECK(projects[0].folder == "editor_tests/games/boats");
    CHECK(projects[1].target == "ants"); // From the file's name when it doesn't say
    CHECK(editor::findProject(projects, "boats") == &projects[0]);
    CHECK(editor::findProject(projects, "Small Boats") == &projects[0]);
    CHECK(editor::findProject(projects, "cars") == nullptr);
    editor::Workplace workplace;
    workplace.gamesFolder = "out/games";
    workplace.ending = ".dll";
    CHECK(editor::getLibrary(workplace, projects[0]) == "out/games/boats.dll");
}

TEST_CASE("an editor reads where everything is, or says what's missing")
{
    const Cleaner cleaner;
    const std::string path = "editor_tests/editor.json";
    CHECK_FALSE(editor::readWorkplace(path).isOk());
    REQUIRE(engine::writeText(path, "{ \"folder\": \"here\" }"));
    CHECK_FALSE(editor::readWorkplace(path).isOk());
    REQUIRE(engine::writeText(path, "{ \"folder\": \"here\", \"games\": \"there\", \"variables\": { \"LIB\": \"C:\\\\a;b\" } }"));
    const core::Result<editor::Workplace> read = editor::readWorkplace(path);
    REQUIRE(read.isOk());
    REQUIRE(read.getValue().variables.size() == 1);
    CHECK(read.getValue().variables[0].name == "LIB");
    CHECK(read.getValue().variables[0].value == "C:\\a;b");
}

TEST_CASE("an editor tells a build's mistakes from the rest of what it says")
{
    using editor::Builder;
    const Builder::Line step = Builder::read("[12/40] Building CXX object error.cpp.obj");
    CHECK(step.step == 12);
    CHECK(step.steps == 40);
    CHECK(step.level == engine::LogLevel::DETAIL);
    CHECK(Builder::read("a.cpp(12): error C2065: 'x': undeclared identifier").level == engine::LogLevel::FAILURE);
    CHECK(Builder::read("a.cpp:12:3: error: 'x' was not declared in this scope").level == engine::LogLevel::FAILURE);
    CHECK(Builder::read("LINK : fatal error LNK1168: cannot open it for writing").level == engine::LogLevel::FAILURE);
    CHECK(Builder::read("a.cpp(12): warning C4100: 'x': unreferenced").level == engine::LogLevel::WARNING);
    CHECK(Builder::read("ninja: no work to do.").level == engine::LogLevel::DETAIL);
    CHECK(Builder::read("[90/40] not a step").steps == 0);
    CHECK(Builder::shorten("C:\\game\\a.cpp(1): see C:/game/b.h", "C:/game") == "a.cpp(1): see b.h");
}

TEST_CASE("a game's code that isn't there can't be opened")
{
    const Cleaner cleaner;
    editor::GameCode code;
    code.open("editor_tests/loaded", "");
    CHECK_FALSE(code.load("editor_tests/nothing.dll").isOk());
    CHECK_FALSE(code.isLoaded());
    CHECK(code.getWindowMakers().empty());
    REQUIRE(engine::writeText("editor_tests/text.dll", "not a library"));
    CHECK_FALSE(code.load("editor_tests/text.dll").isOk());
    CHECK_FALSE(code.isLoaded());
}

TEST_CASE("a game built before the engine is known to be old")
{
    const Cleaner cleaner;
    REQUIRE(engine::writeText("editor_tests/engine.dll", "engine"));
    REQUIRE(engine::writeText("editor_tests/game.dll", "game"));
    const std::filesystem::file_time_type now = std::filesystem::file_time_type::clock::now();
    std::filesystem::last_write_time("editor_tests/engine.dll", now);
    editor::GameCode code;
    code.open("editor_tests/loaded", "editor_tests/engine.dll");
    std::filesystem::last_write_time("editor_tests/game.dll", now - std::chrono::hours(1));
    CHECK(code.isOld("editor_tests/game.dll"));
    std::filesystem::last_write_time("editor_tests/game.dll", now + std::chrono::hours(1));
    CHECK_FALSE(code.isOld("editor_tests/game.dll"));
    CHECK_FALSE(code.isOld("editor_tests/nothing.dll"));
}

TEST_CASE("another program's lines and how it ended can be read while it runs")
{
    const auto finish = [](engine::ChildProgram& program)
    {
        std::vector<std::string> all;
        for (int i = 0; i < 2000 && program.isRunning(); i++)
        {
            for (std::string& line : program.readLines())
            {
                all.push_back(std::move(line));
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        return all;
    };
    engine::ChildProgram program;
    REQUIRE(program.start({ TEST_CMAKE, "-E", "echo", "two words" }, {}));
    CHECK(finish(program) == std::vector<std::string>{ "two words" });
    CHECK_FALSE(program.isRunning());
    CHECK(program.getExitCode() == 0);

    REQUIRE(program.start({ TEST_CMAKE, "-E", "environment" }, { { "EDITOR_TEST", "is set" } }));
    const std::vector<std::string> variables = finish(program);
    CHECK(std::find(variables.begin(), variables.end(), "EDITOR_TEST=is set") != variables.end());

    REQUIRE(program.start({ TEST_CMAKE, "-E", "false" }, {}));
    CHECK(finish(program).empty());
    CHECK(program.getExitCode() != 0);
    CHECK_FALSE(program.start({ "editor_tests/no_such_program" }, {}));
}

TEST_CASE("a player steps as often as it's told")
{
    editor::Player player;
    player.step(5); // Which does nothing while it's stopped
    CHECK_FALSE(player.isStepping());
    CHECK_FALSE(player.isPlaying());
}

TEST_CASE("text is written whole to a folder that isn't there yet")
{
    const Cleaner cleaner;
    const std::string path = "editor_tests/deeper/still/file.json";
    REQUIRE(engine::writeText(path, "{ \"a\": 1 }"));
    REQUIRE(engine::writeText(path, "{ \"a\": 2 }"));
    CHECK(engine::readData(path).getValue().get("a").getWhole() == 2);
    CHECK_FALSE(std::filesystem::exists(path + ".new"));
}
