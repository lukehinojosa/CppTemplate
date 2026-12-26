#include <doctest/doctest.h>

#include <chrono>
#include <functional>
#include <optional>
#include <string>
#include <thread>

#include <engine/Game.h>
#include <engine/GameWatcher.h>
#include <engine/Storage.h>
#include <objects/EventHistory.h>
#include <objects/HandChange.h>
#include <objects/Light.h>
#include <objects/Link.h>
#include <remote/Answerer.h>
#include <remote/RemoteGame.h>
#include <remote/WorldMirror.h>
#include <remote/WorldTeller.h>

#include "EditorTester.h"

using core::Data;
using objects::GameObject;
using objects::HandChange;
using objects::Id;
using objects::Light;
using objects::World;

namespace
{
    constexpr double PLENTY = 10.0; // Seconds, so nothing is left for later
    constexpr const char* DOOR = "remote_test";

    bool isNoneChanged(Id)
    {
        return false;
    }

    // Everything about each object, in order
    std::string describeAll(const World& world)
    {
        std::string text;
        for (GameObject* pObject : world.list())
        {
            text += World::describe(*pObject).write(false) + "\n";
        }
        return text;
    }

    // A world and one that's told of it, without anything in between
    struct Pair
    {
        World world;
        remote::WorldTeller teller;
        remote::WorldMirror mirror;

        Data tell(double seconds = PLENTY)
        {
            Data message = Data::makeGroup();
            teller.tell(&world, {}, seconds, message);
            const core::Result<Data> read = Data::read(message.write(false)); // As it goes over the wire
            REQUIRE(read.isOk());
            mirror.read(read.getValue(), isNoneChanged);
            return message;
        }

        void checkSame()
        {
            REQUIRE(mirror.getWorld() != nullptr);
            CHECK(describeAll(*mirror.getWorld()) == describeAll(world));
        }
    };

    // Only there to have a world, as nothing here opens a window
    class PlainGame : public engine::Game
    {
    public:
        PlainGame() : Game(engine::GameConfig{ .title = "Remote Test" }) {}
        objects::World* getWorld() override { return pWorld; }
        objects::World* getGlobalWorld() override { return pGlobal; }

        World* pWorld = nullptr;
        World* pGlobal = nullptr;
    };

    // Both ends, connected as a game and an editor are
    struct Ends
    {
        World level;
        World global;
        PlainGame game;
        engine::RunningGame running{ game };
        remote::Answerer answerer{ DOOR };
        std::string path = engine::getSharedFolder() + remote::getDoorName(DOOR);

        Ends()
        {
            level.setFile("assets/remote_test.scene");
            level.add("Lamp").add<Light>().intensity = 2.0f;
            level.add("Box").setPosition({ 1.0f, 2.0f, 3.0f });
            global.add("Score");
            game.pWorld = &level;
            game.pGlobal = &global;
            level.start();
            global.start();
        }

        ~Ends()
        {
            answerer.onEnd();
            level.stop();
            global.stop();
            engine::removeText(remote::getDoorName(DOOR));
        }

        // Frames of both until something is so
        [[nodiscard]] bool wait(const std::function<void()>& update, const std::function<bool()>& isSo)
        {
            for (int i = 0; i < 3000; i++)
            {
                answerer.onFrame(running);
                update();
                if (isSo())
                {
                    return true;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            return false;
        }
    };

    struct RemotePair : Ends
    {
        remote::RemoteGame remote;

        RemotePair()
        {
            REQUIRE(remote.open());
            REQUIRE(remote::writeDoorFile(path, remote.getDoor()));
            REQUIRE(settle([this]() { return remote.isWhole() && !remote.getStatus().title.empty(); }));
        }
        ~RemotePair() { remote.close(); }

        [[nodiscard]] bool settle(const std::function<bool()>& isSo)
        {
            return wait([this]() { remote.update(); }, isSo);
        }
        [[nodiscard]] bool settle()
        {
            return settle([this]() { return !remote.isBusy(); });
        }
    };
}

TEST_SUITE_BEGIN("Remote");

TEST_CASE("A world is told of whole, and then only what changes")
{
    Pair pair;
    GameObject& barn = pair.world.add("Barn");
    GameObject& lamp = pair.world.add("Lamp", &barn);
    lamp.add<Light>().intensity = 3.0f;
    pair.world.add("Post").setPosition({ 1.0f, 0.5f, -2.0f });
    pair.tell();
    pair.checkSame();

    const Data nothing = pair.tell();
    CHECK(!nothing.has("objects"));
    CHECK(!nothing.has("places"));
    CHECK(!nothing.has("gone"));

    lamp.setPosition({ 0.1f, 4.0f, 0.0f });
    lamp.setAngles({ 10.0f, 20.0f, 30.0f });
    barn.setActive(false);
    const Data moved = pair.tell();
    CHECK(moved.get("places").getCount() == 2);
    const GameObject* pLamp = pair.mirror.getWorld()->find("Barn/Lamp");
    REQUIRE(pLamp != nullptr);
    CHECK(pLamp->getPosition().y == doctest::Approx(4.0f));
    CHECK(pLamp->getAngles().y == doctest::Approx(20.0f));
    CHECK(!pair.mirror.getWorld()->find("Barn")->isActive());

    lamp.get<Light>()->intensity = 7.0f;
    const Data changed = pair.tell();
    CHECK(changed.get("objects").getCount() == 1);
    CHECK(pLamp->get<Light>()->intensity == doctest::Approx(7.0f));
}

TEST_CASE("Objects that come, go and change places are told of")
{
    Pair pair;
    GameObject& first = pair.world.add("First");
    GameObject& second = pair.world.add("Second");
    GameObject& inside = pair.world.add("Inside", &second);
    pair.world.add("Third");
    pair.tell();

    pair.world.remove(first); // The others only shift, which nobody has to be told
    const Data shifted = pair.tell();
    CHECK(shifted.get("gone").getCount() == 1);
    CHECK(!shifted.has("objects"));
    pair.checkSame();

    REQUIRE(pair.world.move(second, nullptr, World::Keep::WORLD_PLACE, World::AT_END));
    pair.world.add("Fourth", &inside);
    pair.tell();
    pair.checkSame();

    REQUIRE(pair.world.move(inside, nullptr)); // What it was inside goes, but it stays, along with what's inside it
    pair.world.remove(second);
    pair.tell();
    pair.checkSame();
    CHECK(pair.world.getCount() == 3);

    pair.world.clear();
    pair.tell();
    CHECK(pair.mirror.getWorld()->getCount() == 0);
}

TEST_CASE("A large world is told of bit by bit")
{
    Pair pair;
    GameObject* pParent = nullptr;
    for (int i = 0; i < 300; i++)
    {
        pParent = &pair.world.add("Object " + std::to_string(i), i % 5 != 0 ? pParent : nullptr);
        pParent->add<Light>();
    }
    constexpr double HARDLY = 1.0e-6;
    pair.tell(HARDLY);
    CHECK(pair.teller.isBehind());
    CHECK(pair.mirror.getWorld()->getCount() < 300);
    int times = 1;
    while (pair.teller.isBehind() && times < 1000)
    {
        pair.tell(HARDLY);
        times++;
    }
    CHECK(times < 1000);
    pair.checkSame();
}

TEST_CASE("Another scene is another world here")
{
    Pair pair;
    pair.world.add("Old");
    pair.world.setFile("assets/one.scene");
    pair.tell();
    const World* pBefore = pair.mirror.getWorld();
    CHECK(pBefore->getFile() == "assets/one.scene");
    pair.world.clear();
    pair.world.add("New");
    pair.world.setFile("assets/two.scene");
    pair.tell();
    CHECK(pair.mirror.getWorld() != pBefore);
    CHECK(pair.mirror.getWorld()->getFile() == "assets/two.scene");
    pair.checkSame();

    Data message = Data::makeGroup();
    pair.teller.tell(nullptr, {}, PLENTY, message);
    pair.mirror.read(message, isNoneChanged);
    CHECK(pair.mirror.getWorld() == nullptr);
}

TEST_CASE("Changes made by hand can be sent")
{
    HandChange change;
    change.kind = HandChange::Kind::VALUE;
    change.object = Id{ 0x123 };
    change.component = Id{ 0x456 };
    change.value = "area";
    change.data = Data::makeList();
    change.data.add(1.5);
    change.data.add(2.5);
    change.parts = { false, true };
    const HandChange read = objects::readChange(objects::writeChange(change));
    CHECK(read.kind == change.kind);
    CHECK(read.object == change.object);
    CHECK(read.component == change.component);
    CHECK(read.value == "area");
    CHECK(read.data.write(false) == change.data.write(false));
    CHECK(read.parts == change.parts);

    CHECK(objects::readChange(Data()).object.isNone());
    Data odd = objects::writeChange(change);
    odd.set("kind", "something else");
    CHECK(objects::readChange(odd).object.isNone());
    odd.set("kind", "added"); // Without anything to add
    CHECK(objects::readChange(odd).object.isNone());
}

TEST_CASE("A running game can be shown, changed and held")
{
    RemotePair ends;
    CHECK(ends.remote.getStatus().title == "Remote Test");
    REQUIRE(ends.remote.getWorld() != nullptr);
    REQUIRE(ends.remote.getGlobalWorld() != nullptr);
    CHECK(describeAll(*ends.remote.getWorld()) == describeAll(ends.level));
    CHECK(ends.remote.getWorld()->getGlobal() == ends.remote.getGlobalWorld());

    ends.remote.setHeld(true);
    REQUIRE(ends.settle());
    CHECK(ends.running.isHeld());
    CHECK(ends.remote.getStatus().isHeld);
    ends.remote.step(3);
    CHECK(ends.remote.isBusy());
    REQUIRE(ends.settle([&ends]() { return ends.running.getStepsDue() == 3; }));
    ends.remote.setHeld(false);
    REQUIRE(ends.settle());
    CHECK(!ends.running.isHeld());

    ends.answerer.onLine(engine::LogLevel::WARNING, "something odd");
    std::string lines;
    REQUIRE(ends.settle([&ends, &lines]()
    {
        for (const remote::RemoteGame::Line& line : ends.remote.takeLines())
        {
            lines += line.text + "\n";
        }
        return lines.find("something odd") != std::string::npos;
    }));

    ends.remote.setHeld(true);
    REQUIRE(ends.settle());
    ends.remote.close();
    REQUIRE(ends.settle([&ends]() { return !ends.answerer.isConnected(); }));
    CHECK(!ends.running.isHeld()); // Or its player would be stuck
}

TEST_CASE("Only who has the key gets in")
{
    Ends ends;
    remote::RemoteGame remote;
    REQUIRE(remote.open());
    remote::Door wrong = remote.getDoor();
    wrong.key = remote::makeKey();
    REQUIRE(remote::writeDoorFile(ends.path, wrong));
    REQUIRE(ends.wait([&remote]() { remote.update(); }, [&ends]() { return ends.answerer.isConnected(); }));
    REQUIRE(ends.wait([&remote]() { remote.update(); }, [&ends]() { return !ends.answerer.isConnected(); }));
    CHECK(remote.getState() == remote::RemoteGame::State::WAITING);
    remote.close();
}

TEST_CASE("The Editor changes the objects of a game that runs by itself")
{
    const SceneCleaner cleaner;
    Ends ends;
    editor::EditorTester tester;
    editor::Player& player = tester.editor.getPlayer();
    const auto update = [&player]() { player.update({}); };
    REQUIRE(player.connect());
    CHECK(player.getState() == editor::Player::State::STARTING);
    REQUIRE(remote::writeDoorFile(ends.path, player.getRemote().getDoor()));
    REQUIRE(ends.wait(update, [&player]() { return player.getState() == editor::Player::State::PLAYING; }));
    const auto settle = [&ends, &update, &player]() { return ends.wait(update, [&player]() { return !player.getRemote().isBusy(); }); };
    const Light* pLight = ends.level.find("Lamp")->get<Light>();

    tester.ask("object set", { { "object", "Lamp" }, { "value", "Light.intensity" }, { "to", "5" } });
    REQUIRE(settle());
    CHECK(pLight->intensity == doctest::Approx(5.0f));
    tester.ask("edit undo");
    REQUIRE(settle());
    CHECK(pLight->intensity == doctest::Approx(2.0f));
    tester.ask("edit redo");
    REQUIRE(settle());
    CHECK(pLight->intensity == doctest::Approx(5.0f));

    ends.level.find("Box")->setPosition({ 1.0f, 9.0f, 3.0f }); // The game moves it one way, and someone here the other
    tester.ask("object set", { { "object", "Box" }, { "value", "position.x" }, { "to", "-4" } });
    REQUIRE(settle());
    CHECK(ends.level.find("Box")->getPosition().x == doctest::Approx(-4.0f));
    CHECK(ends.level.find("Box")->getPosition().y == doctest::Approx(9.0f));
    REQUIRE(ends.wait(update, [&player]() { return player.getWorld()->find("Box")->getPosition().y == 9.0f; }));

    tester.ask("object delete", { { "object", "Box" } });
    REQUIRE(settle());
    CHECK(ends.level.find("Box") == nullptr);
    tester.ask("edit undo");
    REQUIRE(settle());
    REQUIRE(ends.level.find("Box") != nullptr);
    CHECK(ends.level.find("Box")->getPosition().x == doctest::Approx(-4.0f));

    tester.ask("play pause", { { "on", true } });
    REQUIRE(settle());
    CHECK(ends.running.isHeld());
    CHECK(tester.ask("editor status").get("connected").get("game").getText() == "Remote Test");
    CHECK(!tester.tryTo("capture game").isOk());
    CHECK(!tester.tryTo("play rewind", { { "to", 1.0 } }).isOk());
    tester.frame(3);

    tester.ask("play stop");
    CHECK(!player.isRemote());
    CHECK(player.getWorld() == nullptr);
    tester.frame(3);
    CHECK(tester.editor.listPlayChanges().size() >= 2); // Which can still be kept
}

TEST_CASE("The Event System window shows what happens in a game, pauses it and has things happen")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    {
        Ends ends;
        ends.level.find("Box")->add("TestCrowd");
        objects::Link& link = ends.level.find("Box")->add<objects::Link>();
        link.event = "TestCheered";
        link.to = objects::Reference<GameObject>(*ends.level.find("Lamp"));
        link.does = "turnOff";
        ends.level.fixedUpdate(0.02f); // Which starts them
        editor::EditorTester tester;
        editor::Player& player = tester.editor.getPlayer();
        const auto update = [&player]() { player.update({}); };
        const auto cheer = [&ends]() { REQUIRE(ends.level.act(*ends.level.find("Box"), "TestCrowd.cheer").isOk()); };
        REQUIRE(player.connect());
        REQUIRE(remote::writeDoorFile(ends.path, player.getRemote().getDoor()));
        REQUIRE(ends.wait(update, [&player]() { return player.getState() == editor::Player::State::PLAYING; }));
        const objects::EventHistory& history = player.getHistory();
        const auto waitFor = [&ends, &update, &history](int times) { REQUIRE(ends.wait(update, [&history, times]() { return history.countTold("TestCheered").times == times; })); };

        CHECK(ends.level.find("Lamp")->isActive());
        cheer();
        waitFor(1);
        CHECK_FALSE(ends.level.find("Lamp")->isActive());
        tester.updateChart();
        CHECK(tester.getCounts().getLine(0).times == 1);
        CHECK(tester.getHistoryRows().size() == 1);
        const Data told = tester.ask("event history");
        REQUIRE(told.getCount() == 1);
        CHECK(told.at(0).get("from").getText() == "Box");
        CHECK(told.at(0).get("carried").getText() == "loud 1");
        CHECK(told.at(0).get("came_of_it").getText() == "Lamp does turnOff");
        CHECK(tester.ask("event history", { { "search", "nowhere" } }).getCount() == 0);
        CHECK(tester.ask("event chart").get("lines").at(0).get("times").getWhole() == 1);

        cheer(); // The same again is the same row
        waitFor(2);
        tester.updateChart();
        REQUIRE(tester.getHistoryRows().size() == 1);
        CHECK(tester.getHistoryRows().front().times == 2);
        tester.click(tester.findHistoryRow(0));
        CHECK(tester.editor.getChosenEdits().getChosen() == editor::Edits::Ids{ ends.level.find("Box")->getId() });

        tester.click(tester.findLine(0), 1);
        tester.choose("Pause the Game When It Happens");
        CHECK(tester.ask("event pause").getCount() == 1);
        tester.click(tester.findLine(0), 1);
        tester.choose("Try It");
        REQUIRE(ends.wait(update, [&player]() { return player.isPaused(); }));
        CHECK(ends.running.isHeld());
        CHECK(history.countTold("TestCheered").times == 2); // Only what the link does was tried
        CHECK(history.countDone(link.getId()).times == 3);
        tester.click(tester.findLine(0), 1);
        tester.choose("Pause the Game When It Happens");
        CHECK(tester.ask("event pause").getCount() == 0);

        tester.ask("play pause", { { "on", false } });
        REQUIRE(ends.wait(update, [&player]() { return !player.isPaused(); }));
        tester.ask("event pause", { { "event", "TestCheered" }, { "from", "Box" } });
        tester.click(tester.findPort("Box", "TestCheered"), 1);
        tester.choose("Make It Happen");
        REQUIRE(ends.wait(update, [&player]() { return player.isPaused(); }));
        waitFor(3);
        CHECK_FALSE(tester.tryTo("event rewind", { { "number", 1 } }).isOk()); // Only for a game that's in the editor
        CHECK(tester.ask("event pause", { { "event", "TestCheered" }, { "from", "Box" }, { "off", true } }).getCount() == 0);
        tester.ask("event tell", { { "event", "TestCheered" } }); // By nobody, so the link isn't meant
        tester.ask("event act", { { "object", "Box" }, { "action", "TestCrowd.cheer" } });
        waitFor(5);
        CHECK(history.countDone(link.getId()).times == 5);
        CHECK_FALSE(tester.tryTo("event try", { { "object", "Lamp" } }).isOk());
        tester.updateChart();
        tester.ask("play stop");
        tester.updateChart();
        CHECK(tester.getHistoryRows().empty());
        CHECK(player.getHistory().getEntries().empty());
        CHECK_FALSE(tester.tryTo("event tell", { { "event", "TestCheered" } }).isOk());
    }
    CHECK(objects::getEventHistory() == nullptr);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("The Editor lets go when the game closes")
{
    const SceneCleaner cleaner;
    Ends ends;
    editor::EditorTester tester;
    editor::Player& player = tester.editor.getPlayer();
    const auto update = [&player]() { player.update({}); };
    REQUIRE(player.connect());
    REQUIRE(remote::writeDoorFile(ends.path, player.getRemote().getDoor()));
    REQUIRE(ends.wait(update, [&player]() { return player.getState() == editor::Player::State::PLAYING; }));
    tester.frame(2);
    ends.answerer.onEnd();
    for (int i = 0; i < 1000 && player.isPlaying(); i++)
    {
        update();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    CHECK(!player.isPlaying());
    CHECK(!player.getRemote().getTrouble().empty());
    tester.frame(3);
}

TEST_SUITE_END();
