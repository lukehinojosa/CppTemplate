#include "EditorTester.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <editor/Stage.h>
#include <editor/Stages.h>
#include <engine/FileChoices.h>
#include <engine/Storage.h>
#include <engine/Texture.h>
#include <objects/Body.h>
#include <objects/Camera.h>
#include <objects/Character.h>
#include <objects/Shape.h>
#include <objects/Sprite.h>
#include <objects/StandIn.h>
#include <objects/Walker.h>
#include <objects/World.h>

using editor::StageView;
using engine::FileChoices;
using objects::GameObject;
using objects::StandIn;
using objects::Walker;
using objects::World;

namespace
{
    constexpr const char* STAGES = EDITOR_STAGES;

    std::string makePicture(const std::string& name)
    {
        const std::string path = std::string(TEST_ASSETS) + "/" + name;
        engine::Image image(32, 64, engine::Color{ 200, 80, 40, 255 });
        std::error_code error;
        std::filesystem::create_directories(TEST_ASSETS, error);
        REQUIRE(image.save(path));
        return path;
    }

    core::Data readStage(const std::string& name)
    {
        const std::vector<StageView> stages = editor::listStages(STAGES, "");
        const StageView* pStage = editor::findStage(stages, name);
        REQUIRE(pStage != nullptr);
        const core::Result<core::Data> data = engine::readData(pStage->file);
        INFO(pStage->file);
        REQUIRE(data.isOk());
        return data.getValue();
    }

    // Loads a stage with a file on it
    void fill(World& world, const std::string& stage, const std::string& path, const FileChoices& choices)
    {
        const core::Result<core::Data> set = editor::setStage(readStage(stage), path, choices);
        INFO(set.getError());
        REQUIRE(set.isOk());
        REQUIRE(world.load(set.getValue()).isOk());
    }

    const GameObject* findPlace(const World& world, StandIn::Role role)
    {
        for (const GameObject* pObject : world.list())
        {
            const StandIn* pStandIn = pObject->get<StandIn>();
            if (pStandIn != nullptr && pStandIn->role == role)
            {
                return pObject;
            }
        }
        return nullptr;
    }

    const objects::Sprite* findSprite(const World& world, const std::string& path)
    {
        for (const GameObject* pObject : world.list())
        {
            const objects::Sprite* pSprite = pObject->get<objects::Sprite>();
            if (pSprite != nullptr && pSprite->file == path)
            {
                return pSprite;
            }
        }
        return nullptr;
    }
}

TEST_CASE("every stage loads, is seen by a camera and has a place for something")
{
    core::resetFailedAsserts();
    const std::vector<StageView> stages = editor::listStages(STAGES, "");
    CHECK(stages.size() == 7);
    for (const StageView& stage : stages)
    {
        INFO(stage.name);
        const core::Result<core::Data> data = engine::readData(stage.file);
        REQUIRE(data.isOk());
        World world;
        REQUIRE(world.load(data.getValue()).isOk());
        CHECK(world.findComponent<objects::Camera>() != nullptr);
        CHECK(world.findComponent<StandIn>() != nullptr);
        CHECK((findPlace(world, StandIn::Role::PLAYER) != nullptr) == (stage.name != "looking"));
        CHECK_FALSE(stage.isOwn);
        CHECK(stage.isInHeadset == (stage.name == "vr"));
    }
    CHECK(editor::findStage(stages, "Top-Down") != nullptr);
    CHECK(editor::findStage(stages, "nowhere") == nullptr);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("somebody takes the player's place on a stage, and walks as it's seen there")
{
    core::resetFailedAsserts();
    const std::string path = makePicture("stage_hero.png");
    FileChoices choices;
    choices.kinds = { "player" };
    choices.view = "side";
    choices.body = "walks";
    choices.feel.walkSpeed = 4.5f;
    REQUIRE(engine::writeText(FileChoices::findFile(path), choices.write().write()));
    for (const std::pair<std::string, objects::SeenFrom>& each : { std::pair<std::string, objects::SeenFrom>("side", objects::SeenFrom::SIDE), { "top-down", objects::SeenFrom::ABOVE }, { "2.5d", objects::SeenFrom::ANYWHERE }, { "3d", objects::SeenFrom::ANYWHERE } })
    {
        INFO(each.first);
        World world;
        fill(world, each.first, path, choices);
        CHECK(findPlace(world, StandIn::Role::PLAYER) == nullptr);
        const Walker* pWalker = editor::findPlayed(world, path);
        REQUIRE(pWalker != nullptr);
        CHECK(pWalker->walkSpeed == doctest::Approx(4.5f));
        const objects::Character* pCharacter = pWalker->getObject().get<objects::Character>();
        REQUIRE(pCharacter != nullptr);
        CHECK(pCharacter->seenFrom == each.second);
        CHECK(pWalker->getObject().get<objects::Sprite>() != nullptr);
    }
    // Somebody that's still grey can be played too
    World grey;
    GameObject& guard = grey.add("Guard");
    guard.add<StandIn>().role = StandIn::Role::LOOKS;
    guard.add<objects::Character>();
    const std::string prefab = std::string(TEST_ASSETS) + "/stage_guard.prefab";
    REQUIRE(engine::writeText(prefab, grey.save().write()));
    World guarded;
    fill(guarded, "side", prefab, { .kinds = { "character" } });
    CHECK(editor::findPlayed(guarded, prefab) != nullptr);

    // Through their own eyes, they're somebody to meet
    World met;
    fill(met, "first-person", path, choices);
    CHECK(findPlace(met, StandIn::Role::PLAYER) != nullptr);
    CHECK(findSprite(met, path) != nullptr);
    CHECK(editor::findPlayed(met, path) == nullptr);
    CHECK(core::getNumFailedAsserts() == 0);
    std::filesystem::remove(path);
    std::filesystem::remove(FileChoices::findFile(path));
}

TEST_CASE("a thing stands beside whoever plays, is held when it's small, and is walked round")
{
    core::resetFailedAsserts();
    const std::string path = makePicture("stage_chest.png");
    FileChoices thing;
    thing.kinds = { "interactable" };
    thing.view = "side";
    thing.body = "still";
    World beside;
    fill(beside, "side", path, thing);
    CHECK(findPlace(beside, StandIn::Role::PLAYER) != nullptr);
    CHECK(findPlace(beside, StandIn::Role::THING) == nullptr);
    REQUIRE(findSprite(beside, path) != nullptr);
    CHECK(editor::findPlayed(beside, path) == nullptr);

    const FileChoices held = { .kinds = { "interactable" }, .view = "first-person" };
    World inHand;
    fill(inHand, "first-person", path, held);
    const objects::Sprite* pHeld = findSprite(inHand, path);
    REQUIRE(pHeld != nullptr);
    REQUIRE(pHeld->getObject().getParent() != nullptr);
    CHECK(pHeld->getObject().getParent()->get<objects::InHand>() != nullptr);
    engine::Box box;
    REQUIRE(pHeld->getObject().findBox(box));
    CHECK((box.highest.y - box.lowest.y) * pHeld->getObject().getScale().y <= 0.6f); // Whatever its own size is

    World looked;
    fill(looked, "looking", path, thing);
    const objects::LookRound* pLook = looked.findComponent<objects::LookRound>();
    REQUIRE(pLook != nullptr);
    REQUIRE(findSprite(looked, path) != nullptr);
    CHECK(pLook->around.id == findSprite(looked, path)->getObject().getId());

    const std::string card = makePicture("stage_card.png");
    World screen;
    fill(screen, "looking", card, { .kinds = { "ui" }, .view = "menu" });
    CHECK(core::getNumFailedAsserts() == 0);
    std::filesystem::remove(path);
    std::filesystem::remove(card);
}

TEST_CASE("the stage is chosen by what a file is, and a sound has none")
{
    CHECK(editor::guessStage({ .kinds = { "player" }, .view = "top-down" }) == "top-down");
    CHECK(editor::guessStage({ .kinds = { "ui" }, .view = "menu" }) == "looking");
    CHECK(editor::guessStage({ .kinds = { "effect" } }) == "looking");
    CHECK_FALSE(editor::setStage(readStage("side"), "assets/step.wav").isOk());
    CHECK(editor::findFallWord(11.0f).name == "floaty");
    CHECK(editor::findFallWord(20.0f).name == "usual");
    CHECK(editor::findFallWord(44.0f).name == "heavy");
    World nowhere;
    nowhere.add("Rock").add<objects::Shape>();
    CHECK_FALSE(editor::setStage(nowhere.save(), "assets/hero.png").isOk());
}

TEST_CASE("a project's own stage is made from another by a command")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    std::error_code error;
    std::filesystem::create_directories(std::string(FOLDER) + "/libs/editor", error);
    std::filesystem::copy(STAGES, std::string(FOLDER) + "/libs/editor/stages", error);
    REQUIRE_FALSE(error);
    editor::EditorTester tester;
    CHECK(tester.ask("stage list").getCount() == 7);
    CHECK_FALSE(tester.ask("stage show").get("open").getFlag(true));
    CHECK(tester.ask("stage new", { { "name", "cave" }, { "from", "side" } }).getText() == "assets/stages/cave.scene");
    const core::Data stages = tester.ask("stage list");
    REQUIRE(stages.getCount() == 8);
    CHECK(stages.at(7).get("name").getText() == "cave");
    CHECK(stages.at(7).get("own").getFlag());
    CHECK(tester.editor.getScene().getPath() == "assets/stages/cave.scene");
    CHECK_FALSE(tester.tryTo("stage new", { { "name", "cave" } }).isOk());
    CHECK_FALSE(tester.tryTo("stage new", { { "name", "a/b" } }).isOk());
    CHECK_FALSE(tester.tryTo("stage open", { { "with", "nobody" } }).isOk());
    CHECK_FALSE(tester.tryTo("stage feel", { { "walks", 2.0 } }).isOk()); // As none is open
    tester.editor.show(*tester.editor.find("Stage"));
    tester.frame(4);
    CHECK(core::getNumFailedAsserts() == 0);
    std::filesystem::remove_all("assets/stages", error);
}
