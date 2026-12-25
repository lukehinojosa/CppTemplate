#include "EditorTester.h"

#include <engine/Headset.h>

using editor::EditorTester;

TEST_CASE("playing in the headset is turned on and off, and remembered")
{
    const SceneCleaner cleaner;
    EditorTester tester;
    const editor::Player& player = tester.editor.getPlayer();
    CHECK_FALSE(player.isVrOn());
    if (!engine::Headset::isBuiltIn())
    {
        CHECK_FALSE(tester.tryTo("play vr").isOk());
        CHECK_FALSE(player.isVrOn());
        return;
    }
    CHECK(tester.ask("play vr").getFlag());
    CHECK(player.isVrOn());
    CHECK(tester.ask("play vr", { { "on", true } }).getFlag());
    CHECK(tester.ask("editor status").get("vr").getFlag());
    CHECK_FALSE(tester.ask("editor status").get("in headset").getFlag());
    tester.frame(2);

    editor::Window* pGame = tester.editor.find("Game");
    REQUIRE(pGame != nullptr);
    core::Data kept = core::Data::makeGroup();
    pGame->onSave(kept);
    CHECK_FALSE(tester.ask("play vr", { { "on", false } }).getFlag());
    pGame->onLoad(kept);
    CHECK(player.isVrOn());
    pGame->onLoad(core::Data::makeGroup());
    CHECK_FALSE(player.isVrOn());
}

TEST_CASE("the Game window shows the eyes that are chosen")
{
    const SceneCleaner cleaner;
    EditorTester tester;
    const editor::Player& player = tester.editor.getPlayer();
    CHECK(player.getShownEyes() == engine::ShownEyes::LEFT);
    CHECK(tester.ask("game show_eyes", { { "eyes", std::string("both") } }).getText() == "both");
    CHECK(player.getShownEyes() == engine::ShownEyes::BOTH);
    CHECK_FALSE(tester.tryTo("game show_eyes", { { "eyes", std::string("middle") } }).isOk());
    CHECK(player.getShownEyes() == engine::ShownEyes::BOTH);

    editor::Window* pGame = tester.editor.find("Game");
    REQUIRE(pGame != nullptr);
    core::Data kept = core::Data::makeGroup();
    pGame->onSave(kept);
    tester.ask("game show_eyes", { { "eyes", std::string("right") } });
    CHECK(player.getShownEyes() == engine::ShownEyes::RIGHT);
    pGame->onLoad(kept);
    CHECK(player.getShownEyes() == engine::ShownEyes::BOTH);
}
