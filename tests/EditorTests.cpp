#include <doctest/doctest.h>

#include <filesystem>
#include <memory>
#include <string>
#include <thread>

#include <core/Assert.h>
#include <editor/Commands.h>
#include <editor/Layouts.h>
#include <editor/LogKeeper.h>
#include <editor/Player.h>
#include <editor/Window.h>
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

TEST_CASE("text is written whole to a folder that isn't there yet")
{
    const Cleaner cleaner;
    const std::string path = "editor_tests/deeper/still/file.json";
    REQUIRE(engine::writeText(path, "{ \"a\": 1 }"));
    REQUIRE(engine::writeText(path, "{ \"a\": 2 }"));
    CHECK(engine::readData(path).getValue().get("a").getWhole() == 2);
    CHECK_FALSE(std::filesystem::exists(path + ".new"));
}
