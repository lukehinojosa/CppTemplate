#include <doctest/doctest.h>

#include <chrono>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#include <editor/Commands.h>
#include <editor/Connection.h>
#include <editor/Listener.h>
#include <editor/PlainText.h>
#include <engine/Storage.h>
#include <engine/Texture.h>

using core::Data;
using Outcome = core::Result<Data>;
using Kind = editor::Argument::Kind;
using Words = std::vector<std::string>;

namespace
{
    constexpr const char* FOLDER = "command_tests";

    // Leaves nothing behind
    struct Cleaner
    {
        Cleaner() { clean(); }
        ~Cleaner() { clean(); }
        static void clean()
        {
            std::error_code error;
            std::filesystem::remove_all(FOLDER, error);
        }
    };

    editor::Commands makeCommands()
    {
        const auto echo = [](const Data& given) -> Outcome { return given; };
        editor::Commands commands;
        commands.add({ .name = "lamp set",
                       .help = "Changes a lamp",
                       .run = echo,
                       .arguments = { { "name", "which" },
                                      { "light", "how bright", false, Kind::NUMBER },
                                      { "count", "how many", false, Kind::WHOLE },
                                      { "on", "whether it's lit", false, Kind::FLAG },
                                      { "picture", "of it", false, Kind::PATH },
                                      { "color", "its color", false, Kind::TEXT, { "red", "blue" } } } });
        commands.add({ .name = "lamp list", .help = "Lists them", .run = echo });
        commands.add({ .name = "door open", .help = "Opens the door", .run = echo });
        return commands;
    }

    Data makeQuestion(const Words& words)
    {
        Data question = Data::makeGroup();
        for (const std::string& word : words)
        {
            question["words"].add(word);
        }
        return question;
    }

    // A listener that's on once this is made, with the way to it
    struct Open
    {
        Open()
        {
            listener.start(FOLDER);
            for (int i = 0; i < 1000 && !editor::readDoor(FOLDER).isOk(); i++)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
            door = editor::readDoor(FOLDER).getValue();
        }
        ~Open() { listener.stop(); }

        const Cleaner cleaner;
        editor::Listener listener;
        editor::Door door;
    };
}

TEST_CASE("what's typed is read by order and by name, as what each value should be")
{
    const editor::Commands commands = makeCommands();
    const std::string folder = std::filesystem::current_path().generic_string();
    const core::Result<editor::Order> read = commands.read({ "lamp", "set", "Tall one", "--count=3", "2.5", "--on", "--picture", "sub/../a.png", "--color", "blue" }, folder);
    REQUIRE(read.isOk());
    const Data& given = read.getValue().given;
    CHECK(read.getValue().command == "lamp set");
    CHECK(given.get("name").getText() == "Tall one");
    CHECK(given.get("light").getNumber() == doctest::Approx(2.5));
    CHECK(given.get("count").getWhole() == 3);
    CHECK(given.get("on").getFlag());
    CHECK(given.get("picture").getText() == folder + "/a.png");
    CHECK(given.get("color").getText() == "blue");
    CHECK(commands.run("lamp set", given).isOk());

    CHECK_FALSE(commands.read({ "lamp", "set", "a", "--on", "no" }, folder).getValue().given.get("on").getFlag(true));
    CHECK(commands.read({ "lamp", "set", "a", "-5" }, folder).getValue().given.get("light").getNumber() == doctest::Approx(-5.0));
    CHECK(commands.read({ "lamp", "set", "a", "--on", "--count", "2" }, folder).getValue().given.get("on").getFlag());
}

TEST_CASE("mistakes in what's typed are found before anything is done")
{
    const editor::Commands commands = makeCommands();
    const std::vector<std::pair<Words, std::string>> mistakes = {
        { { "lamp", "set" }, "needs name" },
        { { "lamp", "set", "a", "--size", "3" }, "nothing called size" },
        { { "lamp", "set", "a", "bright" }, "light has to be a number" },
        { { "lamp", "set", "a", "--count", "1.5" }, "count has to be a whole number" },
        { { "lamp", "set", "a", "--on=maybe" }, "on has to be yes or no" },
        { { "lamp", "set", "a", "--color", "green" }, "one of: red, blue" },
        { { "lamp", "set", "a", "--light" }, "light needs a value" },
        { { "lamp", "list", "all" }, "no use for" },
        { { "lamp", "brake" }, "lamp has set, list" },
        { { "window" }, "lamp, door" },
        { { "help", "window" }, "called window" },
    };
    for (const auto& [words, expected] : mistakes)
    {
        const core::Result<editor::Order> read = commands.read(words, "");
        CHECK_FALSE(read.isOk());
        CHECK_MESSAGE(read.getError().find(expected) != std::string::npos, read.getError());
    }
}

TEST_CASE("help is given for everything, a group or one command")
{
    const editor::Commands commands = makeCommands();
    CHECK(commands.read({}, "").getValue().list.getCount() == 3);
    CHECK(commands.read({ "help" }, "").getValue().list.getCount() == 3);
    CHECK(commands.read({ "lamp" }, "").getValue().list.getCount() == 2);
    CHECK(commands.read({ "help", "lamp" }, "").getValue().list.getCount() == 2);
    for (const Words& words : { Words{ "help", "lamp", "set" }, Words{ "lamp", "set", "--help" } })
    {
        const editor::Order order = commands.read(words, "").getValue();
        CHECK(order.command.empty());
        CHECK(order.help.find("lamp set <name> [light]") == 0);
        CHECK(order.help.find("one of: red, blue") != std::string::npos);
        REQUIRE(order.list.getCount() == 1);
        CHECK(order.list.at(0).get("arguments").getCount() == 6);
        CHECK(order.list.at(0).get("arguments").at(5).get("choices").getCount() == 2);
    }
}

TEST_CASE("answers are written for people to read")
{
    Data group = Data::makeGroup();
    group.set("name", "Tall");
    group.set("on", true);
    CHECK(editor::writePlainly(group) == "name: Tall\non: yes\n");
    Data table = Data::makeList();
    table.add(group);
    group.set("name", "Low");
    group.set("on", false);
    table.add(group);
    CHECK(editor::writePlainly(table) == "Tall  yes\nLow   no\n");
    Data list = Data::makeList();
    CHECK(editor::writePlainly(list).empty());
    list.add("one");
    list.add(2);
    CHECK(editor::writePlainly(list) == "one\n2\n");
    CHECK(editor::writePlainly(Data("text\n")) == "text\n");
    CHECK(editor::writePlainly({}).empty());
}

TEST_CASE("a question reaches the editor's main thread, and its answer comes back")
{
    Open open;
    editor::Answer answer;
    std::thread asker([&answer, &open]() { answer = editor::ask(open.door, makeQuestion({ "lamp", "set", "two words" }), 5.0); });
    std::vector<editor::Listener::Request> requests;
    for (int i = 0; i < 1000 && requests.empty(); i++)
    {
        requests = open.listener.take();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    if (!requests.empty())
    {
        open.listener.answer(requests[0].id, editor::Listener::FAILED, "it broke");
    }
    asker.join();
    REQUIRE(requests.size() == 1);
    CHECK(requests[0].words == Words{ "lamp", "set", "two words" });
    CHECK(answer.trouble == editor::Trouble::NONE);
    CHECK(answer.data.get("code").getWhole() == editor::Listener::FAILED);
    CHECK(answer.data.get("error").getText() == "it broke");
    CHECK(open.listener.take().empty());
}

TEST_CASE("the editor's status is answered even while it's busy")
{
    Open open;
    Data status = Data::makeGroup();
    status.set("state", "Playing");
    open.listener.setStatus(status);
    const Data quick = editor::ask(open.door, makeQuestion({ "editor", "status" }), 5.0).data.get("value");
    CHECK(quick.get("state").getText() == "Playing");
    CHECK_FALSE(quick.get("busy").getFlag(true));
    std::this_thread::sleep_for(std::chrono::milliseconds(700));
    const Data slow = editor::ask(open.door, makeQuestion({ "editor", "status" }), 5.0).data.get("value");
    CHECK(slow.get("busy").getFlag());
    CHECK(slow.get("busy_seconds").getNumber() >= 0.5);
    CHECK(open.listener.take().empty());
}

TEST_CASE("only those with the key are listened to, and nobody once it's closed")
{
    editor::Door door;
    {
        Open open;
        door = open.door;
        CHECK(door.key.size() == 32);
        CHECK(editor::ask({ door.port, "guess" }, makeQuestion({ "lamp", "list" }), 5.0).trouble == editor::Trouble::LEFT);
        CHECK(open.listener.take().empty());
        CHECK(editor::ask(door, makeQuestion({ "lamp", "list" }), 0.2).trouble == editor::Trouble::LATE);
        CHECK(open.listener.take().size() == 1);

        editor::Listener second; // Which leaves the first one be
        second.start(FOLDER);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        CHECK(editor::ask(door, makeQuestion({ "editor", "status" }), 5.0).trouble == editor::Trouble::NONE);
        second.stop();
        CHECK(editor::readDoor(FOLDER).getValue().key == door.key);
    }
    CHECK_FALSE(editor::readDoor(FOLDER).isOk());
    const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    CHECK(editor::ask(door, makeQuestion({ "editor", "status" }), 5.0).trouble == editor::Trouble::NOBODY);
    CHECK(std::chrono::steady_clock::now() - start < std::chrono::seconds(1));
}

TEST_CASE("a way in left by an editor that crashed is replaced")
{
    const Cleaner cleaner;
    REQUIRE(editor::writeDoor(FOLDER, { 9, "old" }));
    editor::Listener listener;
    listener.start(FOLDER);
    for (int i = 0; i < 1000 && editor::readDoor(FOLDER).getValue().key == "old"; i++)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    CHECK(editor::readDoor(FOLDER).getValue().key != "old");
    listener.stop();
    REQUIRE(engine::writeText(std::string(FOLDER) + "/connection.json", "{ \"port\": 700000 }"));
    CHECK_FALSE(editor::readDoor(FOLDER).isOk());
}

TEST_CASE("part of a picture stops at its edges")
{
    engine::Image image(8, 6, { 0, 0, 0, 255 });
    image.setPixel(5, 4, { 255, 0, 0, 255 });
    const engine::Image part = image.getPart(4, 3, 100, 2);
    CHECK(part.getWidth() == 4);
    CHECK(part.getHeight() == 2);
    CHECK(part.getPixel(1, 1).r == 255);
    CHECK(part.getPixel(0, 0).r == 0);
    CHECK(image.getPart(20, 20, 5, 5).isEmpty());
}
