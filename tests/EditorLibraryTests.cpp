#include "EditorTester.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

#include <core/Assert.h>
#include <editor/Library.h>
#include <editor/ReadyMades.h>
#include <editor/Things.h>
#include <engine/FileChoices.h>
#include <engine/Storage.h>
#include <engine/Texture.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Door.h>
#include <objects/Effect.h>
#include <objects/Goal.h>
#include <objects/Health.h>
#include <objects/Patrol.h>
#include <objects/People.h>
#include <objects/Pickup.h>
#include <objects/Sound.h>
#include <objects/Sprite.h>
#include <objects/StandIn.h>
#include <objects/Talker.h>
#include <objects/Walker.h>
#include <objects/World.h>

#include "../libs/editor/src/CardWindow.h"
#include "../libs/editor/src/LibraryWindow.h"
#include "AsepriteWriter.h"

using core::Data;
using editor::Part;
using editor::Thing;
using objects::GameObject;
using objects::World;

namespace
{
    constexpr const char* OUTSIDE = "editor_library_tests"; // Where people keep what they make

    struct OutsideCleaner
    {
        OutsideCleaner() { clean(); }
        ~OutsideCleaner() { clean(); }
        OutsideCleaner(const OutsideCleaner&) = delete;
        OutsideCleaner& operator=(const OutsideCleaner&) = delete;
        static void clean()
        {
            std::error_code error;
            std::filesystem::remove_all(OUTSIDE, error);
            std::filesystem::remove_all("assets/prefabs/editor_tests", error);
        }
        SceneCleaner scenes;
    };

    std::string findSource(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    std::string findOutside(const std::string& name)
    {
        return std::string(OUTSIDE) + "/" + name;
    }

    // A walk of six frames and a jump of one
    void drawHero(const std::string& path)
    {
        AsepriteWriter::Bytes pixels;
        for (int i = 0; i < 4 * 6; i++)
        {
            pixels.insert(pixels.end(), { 200, 40, 40, 255 });
        }
        AsepriteWriter writer(8, 8, 32);
        for (int i = 0; i < 7; i++)
        {
            writer.startFrame(100);
            if (i == 0)
            {
                writer.addLayer("body", 1);
                writer.addTag("walk", 0, 5, 0);
                writer.addTag("jump", 6, 6, 0);
            }
            writer.addCel(0, i, 1, 4, 6, pixels);
        }
        const AsepriteWriter::Bytes bytes = writer.write();
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);
        std::ofstream(path, std::ios::binary).write((const char*)bytes.data(), (std::streamsize)bytes.size());
    }

    // As once a frame, until everything has been read
    void settle(editor::Editor& editor)
    {
        const auto isWhole = [&editor]()
        {
            const std::vector<Thing>& things = editor.getLibrary().getThings();
            const std::vector<editor::ProjectFiles::Entry>& files = editor.getFiles().getAll();
            const bool isBusy = std::any_of(files.begin(), files.end(), [&editor](const editor::ProjectFiles::Entry& entry) { return editor.getImporter().isBusy(entry.path); });
            return !isBusy && std::all_of(things.begin(), things.end(), [](const Thing& thing) { return thing.isWhole; });
        };
        for (int i = 0; i < 5000 && (i < 5 || !isWhole()); i++)
        {
            editor.getImporter().update(1.0f);
            editor.getLibrary().update();
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        editor.getLibrary().readAll();
        CHECK(isWhole());
    }

    // A command that may need files to be read first
    Data askWhole(editor::EditorTester& tester, const std::string& name, const std::vector<std::pair<std::string, Data>>& values)
    {
        core::Result<Data> done = tester.tryTo(name, values);
        INFO(name << ": " << done.getError());
        REQUIRE(done.isOk());
        const editor::Command* pCommand = tester.editor.getCommands().find(name);
        REQUIRE(pCommand != nullptr);
        if (pCommand->finish == nullptr)
        {
            return done.getValue();
        }
        const Data started = done.getValue();
        for (int i = 0; i < 500; i++)
        {
            const std::optional<core::Result<Data>> finished = pCommand->finish(started);
            if (finished.has_value())
            {
                INFO(finished->getError());
                REQUIRE(finished->isOk());
                return finished->getValue();
            }
            settle(tester.editor);
        }
        FAIL(name << " never finished");
        return {};
    }

    void load(World& world, const std::string& path)
    {
        const core::Result<Data> data = engine::readData(findSource(path));
        REQUIRE(data.isOk());
        REQUIRE(world.load(data.getValue()).isOk());
    }

    const Thing& look(editor::EditorTester& tester, const std::string& name)
    {
        const core::Result<const Thing*> thing = tester.editor.getLibrary().findNamed(name);
        INFO(thing.getError());
        REQUIRE(thing.isOk());
        return *thing.getValue();
    }

    std::size_t at(Part part)
    {
        return (std::size_t)part;
    }
}

TEST_CASE("three people finish one thing without any code")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    drawHero(findOutside("hero.aseprite"));
    REQUIRE(engine::writeText(findOutside("step.wav"), "sound"));

    // A designer starts it, before there's any art
    const std::string made = tester.ask("thing new", { { "name", "shopkeeper" }, { "as", "character" }, { "view", "side" } }).getText();
    CHECK(made.ends_with("/shopkeeper.prefab"));
    CHECK(tester.editor.find("Card")->isOpen());
    CHECK(look(tester, "Shopkeeper").states[at(Part::LOOKS)] == Thing::State::STOOD_IN);
    CHECK(look(tester, "Shopkeeper").needs(editor::Role::ART));
    CHECK(tester.ask("library list", { { "needs", "art" } }).getCount() == 1);
    CHECK(tester.ask("library list", { { "category", "Effects" } }).getCount() == 0);
    const std::string asked = tester.ask("request add", { { "text", "footsteps, twice in each walk" }, { "name", "shopkeeper" }, { "part", "sounds" }, { "at", "walk:2,6" }, { "by", "art" } }).getText();
    CHECK(tester.ask("request list", { { "for", "sound" } }).getCount() == 1);
    CHECK(tester.ask("request list", { { "for", "design" } }).getCount() == 0);
    CHECK(look(tester, "Shopkeeper").isWanted[at(Part::SOUNDS)]);

    // An artist gives it a look from their own folder, which has moves in it
    const Data drawn = askWhole(tester, "thing add", { { "name", "shopkeeper" }, { "part", "looks" }, { "what", findOutside("hero.aseprite") } });
    CHECK(drawn.get("path").getText() == made);
    settle(tester.editor);
    CHECK(look(tester, "Shopkeeper").states[at(Part::LOOKS)] == Thing::State::THERE);
    CHECK_FALSE(look(tester, "Shopkeeper").needs(editor::Role::ART));

    // A step belongs to the walk, though nobody has said yet that they walk about
    askWhole(tester, "thing add", { { "name", "shopkeeper" }, { "part", "sounds" }, { "what", findOutside("step.wav") }, { "when", "" } });
    CHECK(look(tester, "Shopkeeper").lines.size() > 1);
    {
        World world;
        load(world, made);
        REQUIRE(world.findComponent<objects::Sound>() != nullptr);
        CHECK(world.findComponent<objects::Sound>()->when == "footstep");
    }
    CHECK(tester.editor.getLibrary().getRequests().find(asked) != nullptr); // As it was for those two frames
    tester.ask("library undo");
    settle(tester.editor);
    CHECK(tester.editor.getLibrary().getRequests().find(asked) != nullptr);

    // Whoever does the sound adds one where it was asked for, and that's the end of the request
    CHECK_FALSE(tester.tryTo("thing add", { { "name", "shopkeeper" }, { "part", "sounds" }, { "what", "nowhere.wav" } }).isOk());
    askWhole(tester, "thing add", { { "name", "shopkeeper" }, { "part", "sounds" }, { "what", findOutside("step.wav") }, { "at", "walk:2,6" } });
    CHECK(tester.editor.getLibrary().getRequests().find(asked) == nullptr);
    settle(tester.editor);
    {
        World world;
        load(world, made);
        const objects::Sprite* pSprite = world.findComponent<objects::Sprite>();
        const objects::Sound* pSound = world.findComponent<objects::Sound>();
        REQUIRE(pSprite != nullptr);
        REQUIRE(pSound != nullptr);
        CHECK(pSprite->file.ends_with("hero.aseprite"));
        CHECK(pSound->when == "footstep");
        const engine::FileChoices choices = engine::FileChoices::read(findSource(pSprite->file));
        const engine::MoveChoices* pWalk = choices.findMove("walk");
        REQUIRE(pWalk != nullptr);
        REQUIRE(pWalk->marks.has_value());
        REQUIRE(pWalk->marks->size() == 2);
        CHECK(pWalk->marks->front().seconds == doctest::Approx(0.1f));
        CHECK(pWalk->marks->back().seconds == doctest::Approx(0.5f));
    }

    tester.ask("library undo"); // Which it's asked for again after
    CHECK(tester.editor.getLibrary().getRequests().find(asked) != nullptr);
    CHECK_FALSE(look(tester, "Shopkeeper").lines.empty());
    settle(tester.editor);
    askWhole(tester, "thing add", { { "name", "shopkeeper" }, { "part", "sounds" }, { "what", "step.wav" }, { "request", asked }, { "at", "walk:2,6" } });
    CHECK(tester.editor.getLibrary().getRequests().find(asked) == nullptr);
    settle(tester.editor);

    // And the designer has it walk about, be played, and make dust
    askWhole(tester, "thing add", { { "name", "shopkeeper" }, { "part", "controls" }, { "what", "yes" } });
    askWhole(tester, "thing add", { { "name", "shopkeeper" }, { "part", "effects" }, { "what", "dust" }, { "when", "land" } });
    World world;
    load(world, made);
    CHECK(world.findComponent<objects::Walker>() != nullptr);
    CHECK(world.findComponent<objects::Character>() != nullptr);
    REQUIRE(world.findComponent<objects::Effect>() != nullptr);
    CHECK(world.findComponent<objects::Effect>()->when == "land");
    CHECK(tester.ask("thing sort", { { "name", "shopkeeper" }, { "as", "player" } }).get("as").at(0).getText() == "player");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's changed on a card is undone, and a drawing by itself becomes something with parts")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    drawHero(findOutside("hero.aseprite"));
    REQUIRE(engine::writeText(findSource(std::string(TEST_ASSETS) + "/jump.wav"), "sound"));
    const std::string drawing = tester.ask("asset import", { { "file", findOutside("hero.aseprite") }, { "folder", TEST_ASSETS } }).getText();
    settle(tester.editor);
    CHECK(look(tester, "hero").isFile());
    CHECK(look(tester, "hero").kinds == std::vector<std::string>{ "player" });
    const Data added = askWhole(tester, "thing add", { { "name", "hero" }, { "part", "sounds" }, { "what", "jump.wav" } });
    const std::string prefab = added.get("path").getText();
    CHECK(prefab == std::string(TEST_ASSETS) + "/hero.prefab");
    settle(tester.editor);
    CHECK_FALSE(look(tester, "hero").isFile()); // The drawing is one of its parts now, and not listed twice
    {
        World world;
        load(world, prefab);
        REQUIRE(world.findComponent<objects::Sound>() != nullptr);
        CHECK(world.findComponent<objects::Sound>()->when == "jump"); // Guessed from its name
    }
    askWhole(tester, "thing when", { { "name", "hero" }, { "what", "jump" }, { "when", "land" } });
    {
        World world;
        load(world, prefab);
        CHECK(world.findComponent<objects::Sound>()->when == "land");
    }
    askWhole(tester, "thing drop", { { "name", "hero" }, { "what", "jump" } });
    CHECK(look(tester, "hero").states[at(Part::SOUNDS)] == Thing::State::NONE);
    tester.ask("library undo");
    settle(tester.editor);
    CHECK(look(tester, "hero").states[at(Part::SOUNDS)] == Thing::State::THERE);
    tester.ask("library undo");
    tester.ask("library undo");
    settle(tester.editor);
    CHECK(look(tester, "hero").isFile());
    CHECK(look(tester, "hero").path == drawing);
    CHECK_FALSE(tester.tryTo("thing add", { { "name", "nobody" }, { "part", "sounds" }, { "what", "jump.wav" } }).isOk());
    CHECK_FALSE(tester.tryTo("thing add", { { "name", "hero" }, { "part", "hat" }, { "what", "jump.wav" } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a project has categories of its own, which files can be too")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    settle(tester.editor);
    const std::size_t usual = tester.ask("library categories").getCount();
    CHECK(usual == tester.editor.listKinds().size());
    tester.ask("library category", { { "name", "Space Ships" }, { "parts", "looks, controls" }, { "help", "What flies" } });
    CHECK(tester.ask("library categories").getCount() == usual + 1);
    const std::string ship = tester.ask("thing new", { { "name", "rocket" }, { "as", "space ships" } }).getText();
    const Thing rocket = look(tester, "rocket");
    CHECK(rocket.path == ship);
    CHECK(rocket.isWanted[at(Part::CONTROLS)]);
    CHECK_FALSE(rocket.isWanted[at(Part::MOVES)]);
    CHECK_FALSE(tester.tryTo("library category", { { "name", "Characters" }, { "remove", true } }).isOk());
    CHECK_FALSE(tester.tryTo("library category", { { "name", "Boats" }, { "parts", "sails" } }).isOk());
    tester.ask("library category", { { "name", "Space Ships" }, { "remove", true } });
    CHECK(tester.ask("library categories").getCount() == usual);
    CHECK(look(tester, "rocket").path == ship); // Whatever became of its category
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("requests are answered, and kept in the project for everyone")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    const std::string id = tester.ask("request add", { { "text", "something you can cast into water" }, { "by", "art" } }).getText();
    CHECK(tester.ask("request list", { { "for", "code" } }).getCount() == 1); // As anyone could do it
    tester.ask("request answer", { { "request", id }, { "text", "Next week" } });
    CHECK(tester.ask("request list").at(0).get("answer").getText() == "Next week");
    CHECK(std::filesystem::exists(findSource("requests/" + id + ".request")));
    tester.ask("request done", { { "request", id } });
    CHECK_FALSE(std::filesystem::exists(findSource("requests/" + id + ".request")));
    CHECK_FALSE(tester.tryTo("request done", { { "request", id } }).isOk());
    CHECK_FALSE(tester.tryTo("request add", { { "text", "" } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Library and a card show all of it, and take what's dropped on them")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    drawHero(findOutside("hero.aseprite"));
    REQUIRE(engine::writeText(findOutside("land.wav"), "sound"));
    const std::string made = tester.ask("thing new", { { "name", "guard" }, { "as", "character" } }).getText();
    tester.ask("request add", { { "text", "a helmet" }, { "name", "guard" }, { "part", "looks" }, { "by", "design" } });
    tester.ask("request add", { { "text", "anything else" } });
    tester.editor.show(*tester.editor.find("Library"));
    tester.frame(4);
    editor::CardWindow& card = static_cast<editor::CardWindow&>(*tester.editor.find("Card"));
    CHECK(card.getThing() == made);
    CHECK(tester.editor.find("Library")->isOpen());
    REQUIRE(card.take({ findOutside("hero.aseprite"), findOutside("land.wav") }));
    for (int i = 0; i < 8; i++)
    {
        tester.frame(2);
        settle(tester.editor);
        tester.finish();
    }
    const Thing guard = look(tester, "guard");
    CHECK(guard.states[at(Part::LOOKS)] == Thing::State::THERE);
    CHECK(guard.states[at(Part::SOUNDS)] == Thing::State::THERE);
    CHECK(tester.editor.getLibrary().getRequests().getAll().size() == 1); // The helmet is there, or something like it
    tester.editor.startAsking(made, Part::MOVES, "climb");
    tester.frame(4);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("all there is to start from works at once, however the game is seen")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    CHECK(tester.ask("library starts").getCount() == editor::getReadyMades().size());
    for (const editor::ReadyMade& start : editor::getReadyMades())
    {
        for (const std::string view : { "side", "top-down", "2.5d", "3d", "first-person", "" })
        {
            INFO(start.name << " " << view);
            World world;
            GameObject& root = world.add("Thing");
            start.make(root, view);
            REQUIRE(root.get<objects::StandIn>() != nullptr);
            CHECK(root.get<objects::StandIn>()->role == objects::StandIn::Role::LOOKS);
            CHECK(world.save().get("objects").getCount() > 1);
            objects::Reach reach;
            reach.measure(root);
            const engine::Box& box = reach.getBox();
            CHECK((view == "top-down" ? box.highest.y : box.lowest.y) > -0.01f);
            if (const objects::Body* pBody = root.get<objects::Body>())
            {
                CHECK((pBody->seenFrom == objects::SeenFrom::ABOVE) == (view == "top-down"));
            }
            world.start();
            for (int i = 0; i < 20; i++)
            {
                world.fixedUpdate(0.02f);
                world.update(0.02f, 1.0f);
            }
        }
    }
    CHECK(editor::findReadyMade("DOOR") != nullptr);
    CHECK(editor::findReadyMade("doo") == nullptr);
    CHECK_FALSE(tester.tryTo("thing new", { { "name", "thing" }, { "from", "castle" } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a designer makes a small level that can be won, without any code")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    const auto make = [&tester](const char* pName, const char* pFrom) { return tester.ask("thing new", { { "name", pName }, { "view", "side" }, { "from", pFrom } }).getText(); };
    const std::string key = make("Gold Key", "key");
    const std::string door = make("Gate", "door");
    const std::string goal = make("Flag", "goal");
    const std::string enemy = make("Slime", "enemy");
    CHECK(look(tester, "Slime").kinds == std::vector<std::string>{ "character" });
    CHECK(look(tester, "Slime").states[at(Part::LOOKS)] == Thing::State::STOOD_IN);
    CHECK(look(tester, "Slime").states[at(Part::BEHAVIOURS)] == Thing::State::THERE);
    tester.ask("thing set", { { "name", "Gold Key" }, { "what", "Pickup.counts" }, { "to", "gold key" } });
    const Data shown = tester.ask("thing set", { { "name", "gate" }, { "what", "door.needs" }, { "to", "gold key" } });
    CHECK(shown.write().find("gold key") != std::string::npos);
    CHECK_FALSE(tester.tryTo("thing set", { { "name", "gate" }, { "what", "door.hat" }, { "to", "1" } }).isOk());
    CHECK_FALSE(tester.tryTo("thing set", { { "name", "gate" }, { "what", "door.seconds" }, { "to", "soon" } }).isOk());
    CHECK_FALSE(tester.tryTo("thing set", { { "name", "gate" }, { "what", "door" }, { "to", "1" } }).isOk());
    tester.ask("thing set", { { "name", "gate" }, { "what", "door.reach" }, { "to", "3" } });
    tester.ask("library undo");
    const std::string hero = make("Someone", "hero");
    CHECK(look(tester, "Someone").kinds == std::vector<std::string>{ "player" });
    settle(tester.editor);
    (void)tester.editor.getFiles().lookAgain();

    World world;
    GameObject& floor = world.add("Floor");
    floor.setPosition({ 0.0f, -0.5f, 0.0f });
    objects::Body& ground = floor.add<objects::Body>();
    ground.kind = objects::Body::Kind::STILL;
    ground.seenFrom = objects::SeenFrom::SIDE;
    ground.fits = false;
    ground.size = { 60.0f, 1.0f, 1.0f };
    const auto place = [&world](const std::string& path, float x)
    {
        GameObject* pMade = world.addPrefab(path);
        REQUIRE(pMade != nullptr);
        pMade->setPosition({ x, 0.0f, 0.0f });
        return pMade;
    };
    const GameObject* pHero = place(hero, 0.0f);
    place(door, 3.0f);
    place(key, -3.0f);
    place(goal, 7.0f);
    place(enemy, 20.0f);
    world.start();
    const auto walk = [&world, pHero](float way, float seconds)
    {
        pHero->get<objects::Walker>()->walk({ way, 0.0f });
        for (int i = 0; i < (int)(seconds * 50.0f); i++)
        {
            world.fixedUpdate(0.02f);
            world.update(0.02f, 1.0f);
        }
    };
    CHECK(world.findComponent<objects::Door>()->reach == objects::Door().reach);
    walk(1.0f, 3.0f);
    CHECK(pHero->getWorldPosition().x < 3.0f); // It's locked
    CHECK_FALSE(world.findComponent<objects::Goal>()->isWon());
    walk(-1.0f, 3.0f);
    CHECK(world.getValue("gold key").getNumber() == 1.0);
    walk(1.0f, 6.0f);
    CHECK(world.findComponent<objects::Goal>()->isWon());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a behaviour brings what it takes, and sounds go by what happens to it")
{
    const OutsideCleaner cleaner;
    core::resetFailedAsserts();
    editor::EditorTester tester;
    drawHero(findOutside("hero.aseprite"));
    REQUIRE(engine::writeText(findOutside("open.wav"), "sound"));
    const std::string made = tester.ask("thing new", { { "name", "guard" }, { "as", "character" }, { "view", "side" } }).getText();
    askWhole(tester, "thing add", { { "name", "guard" }, { "part", "behaviours" }, { "what", "Patrol" } });
    tester.ask("thing set", { { "name", "guard" }, { "what", "Patrol.travel" }, { "to", "2,0,0" } });
    {
        World world;
        load(world, made);
        REQUIRE(world.findComponent<objects::Patrol>() != nullptr);
        CHECK(world.findComponent<objects::Patrol>()->travel.x == 2.0f);
        REQUIRE(world.findComponent<objects::Walker>() != nullptr);
        CHECK_FALSE(world.findComponent<objects::Walker>()->isListening);
        CHECK(world.findComponent<objects::Character>()->seenFrom == objects::SeenFrom::SIDE);
    }
    const std::string door = tester.ask("thing new", { { "name", "gate" }, { "from", "door" }, { "view", "3d" } }).getText();
    askWhole(tester, "thing add", { { "name", "gate" }, { "part", "sounds" }, { "what", findOutside("open.wav") } });
    askWhole(tester, "thing add", { { "name", "gate" }, { "part", "looks" }, { "what", findOutside("hero.aseprite") } });
    settle(tester.editor);
    World world;
    load(world, door);
    REQUIRE(world.findComponent<objects::Sound>() != nullptr);
    CHECK(world.findComponent<objects::Sound>()->when == "Opened");
    CHECK(world.findComponent<objects::StandIn>() == nullptr);
    CHECK(world.findComponent<objects::Sprite>() != nullptr);
    REQUIRE(world.findComponent<objects::Body>() != nullptr);
    CHECK(world.findComponent<objects::Body>()->fits); // Like its new looks
    CHECK(world.findComponent<objects::Door>()->way == objects::Door::Way::SWINGS);
    const Thing gate = look(tester, "gate");
    CHECK(std::any_of(gate.lines.begin(), gate.lines.end(), [](const editor::ThingLine& line) { return line.about == "When it opens"; }));

    // The card shows it all, with what it's set to
    tester.editor.show(*tester.editor.find("Card"));
    tester.frame(6);
    CHECK(tester.ask("library behaviours").getCount() == editor::listBehaviours().size());
    CHECK(core::getNumFailedAsserts() == 0);
}
