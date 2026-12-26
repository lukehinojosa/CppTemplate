#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <string>
#include <vector>

#include <engine/Bindings.h>
#include <engine/InputSystem.h>
#include <engine/Settings.h>
#include <engine/Storage.h>
#include <engine/SwitchProController.h>

using engine::ControlKind;
using engine::Key;
using engine::PadButton;
using engine::Settings;

namespace
{
    constexpr const char* FILE_NAME = "settings_test.json";

    void addAll(Settings& settings)
    {
        settings.addSwitch("subtitles", true);
        settings.addNumber("volume", { 0.0f, 1.0f, 0.05f, true }, 0.8f);
        settings.addChoice("quality", { { "low", "Low" }, { "medium", "Medium" }, { "high", "High" } }, 2);
        settings.addText("player", "", 8);
    }

    void bindAll(engine::Bindings& bindings)
    {
        bindings.bind("jump", { Key::SPACE, Key::W }, { PadButton::FACE_DOWN });
        bindings.bind("run", { Key::LEFT_SHIFT }, { PadButton::FACE_LEFT });
        bindings.bind("brake", { Key::SPACE }, { PadButton::FACE_DOWN }, "driving");
    }

    std::vector<Key> getKeys(const engine::Bindings& bindings, const std::string& action)
    {
        std::vector<Key> keys;
        for (std::size_t place = 0; !bindings.getKeyLabel(action, place).empty(); place++)
        {
            std::string name = bindings.getKeyLabel(action, place);
            name.erase(std::remove(name.begin(), name.end(), ' '), name.end());
            keys.push_back(engine::keyFromName(name));
        }
        return keys;
    }
}

TEST_CASE("Settings start as usual, stay in range, and step along")
{
    Settings settings;
    addAll(settings);
    CHECK(settings.isOn("subtitles"));
    CHECK(settings.getNumber("volume") == doctest::Approx(0.8f));
    CHECK(settings.getChoiceName("quality") == "high");
    CHECK_FALSE(settings.has("monitor"));
    CHECK(settings.getNumber("monitor") == 0.0f);

    settings.setNumber("volume", 7.0f);
    CHECK(settings.getNumber("volume") == 1.0f);
    settings.step("volume", -3);
    CHECK(settings.getNumber("volume") == doctest::Approx(0.85f));
    settings.setNumber("volume", 0.512f); // To the nearest step
    CHECK(settings.getNumber("volume") == doctest::Approx(0.5f));
    settings.step("quality", 1); // Round to the first again
    CHECK(settings.getChoiceName("quality") == "low");
    settings.step("quality", -1);
    CHECK(settings.getChoiceName("quality") == "high");
    settings.step("subtitles", 1);
    CHECK_FALSE(settings.isOn("subtitles"));
    settings.setText("player", "much too long a name");
    CHECK(settings.getText("player") == "much too");
}

TEST_CASE("Only what the player chose is saved, and it's back next time")
{
    REQUIRE(engine::saveText(FILE_NAME, "{ \"from_a_later_version\": 3 }"));
    {
        Settings settings;
        settings.open(FILE_NAME);
        addAll(settings);
        settings.setChoice("quality", "medium");
        settings.setText("player", "\u00c4lva");
        settings.update(0.1f);
        CHECK(engine::loadText(FILE_NAME).find("medium") == std::string::npos); // Not at every step of a slider
        settings.update(0.6f);
        CHECK(engine::loadText(FILE_NAME).find("medium") != std::string::npos);
        CHECK(engine::loadText(FILE_NAME).find("volume") == std::string::npos);
    }
    Settings again;
    again.open(FILE_NAME);
    // With one more option, in another order, and another usual
    again.addChoice("quality", { { "high", "Best" }, { "ultra", "Ultra" }, { "medium", "Middling" } }, 1);
    again.addText("player", "nobody");
    CHECK(again.getChoice("quality") == 2);
    CHECK(again.getText("player") == "\u00c4lva");
    again.reset("quality");
    CHECK(again.getChoiceName("quality") == "ultra");
    REQUIRE(again.save());
    CHECK(engine::loadText(FILE_NAME).find("quality") == std::string::npos);
    CHECK(engine::loadText(FILE_NAME).find("from_a_later_version") != std::string::npos);
}

TEST_CASE("A settings file that can't be read leaves everything as usual")
{
    REQUIRE(engine::saveText(FILE_NAME, "{ \"volume\": "));
    Settings settings;
    addAll(settings);
    settings.open(FILE_NAME);
    CHECK(settings.getNumber("volume") == doctest::Approx(0.8f));
    REQUIRE(engine::saveText(FILE_NAME, "{ \"volume\": \"loud\", \"quality\": \"gone\", \"subtitles\": 1 }"));
    settings.open(FILE_NAME);
    CHECK(settings.getNumber("volume") >= 0.0f);
    CHECK(settings.getNumber("volume") <= 1.0f);
    CHECK(settings.getChoiceName("quality") == "high");
}

TEST_CASE("Changes can be cancelled, and a new usual value doesn't undo a choice")
{
    Settings settings;
    addAll(settings);
    settings.setNumber("volume", 0.3f);
    settings.mark();
    settings.setNumber("volume", 0.6f);
    settings.setOn("subtitles", false);
    const int version = settings.getVersion();
    settings.goBack();
    CHECK(settings.getVersion() > version);
    CHECK(settings.getNumber("volume") == doctest::Approx(0.3f));
    CHECK(settings.isOn("subtitles"));
    CHECK(settings.isUsual("subtitles"));

    settings.setUsual("volume", 0.9f);
    settings.setUsual("quality", 0.0f);
    CHECK(settings.getNumber("volume") == doctest::Approx(0.3f));
    CHECK(settings.getChoiceName("quality") == "low");
    settings.resetAll();
    CHECK(settings.getNumber("volume") == doctest::Approx(0.9f));
}

TEST_CASE("Changing a control swaps with whichever action had it, in its own group")
{
    engine::Bindings bindings;
    bindAll(bindings);
    bindings.change("run", Key::SPACE);
    CHECK(getKeys(bindings, "run") == std::vector<Key>{ Key::SPACE });
    CHECK(getKeys(bindings, "jump") == std::vector<Key>{ Key::LEFT_SHIFT, Key::W });
    CHECK(getKeys(bindings, "brake") == std::vector<Key>{ Key::SPACE }); // Never used while walking
    CHECK_FALSE(bindings.isUsual("jump"));
    bindings.resetAll();
    CHECK(getKeys(bindings, "jump") == std::vector<Key>{ Key::SPACE, Key::W });

    // Both places of one action, the other way round
    bindings.change("jump", Key::W, 0);
    CHECK(getKeys(bindings, "jump") == std::vector<Key>{ Key::W, Key::SPACE });
    // A place that was empty
    bindings.change("run", Key::MOUSE_RIGHT, 1);
    CHECK(getKeys(bindings, "run") == std::vector<Key>{ Key::LEFT_SHIFT, Key::MOUSE_RIGHT });
    // Taken from another without anything to give back
    bindings.change("run", Key::W, 2);
    CHECK(getKeys(bindings, "jump") == std::vector<Key>{ Key::SPACE });
    bindings.change("run", PadButton::FACE_DOWN);
    CHECK(bindings.getPadLabel("jump", engine::PadBrand::XBOX) == "X");
}

TEST_CASE("Changed controls are remembered, and the rest can still change with the game")
{
    Settings settings;
    engine::Bindings bindings;
    bindAll(bindings);
    bindings.remember(settings);
    bindings.change("run", Key::MOUSE_LEFT);
    CHECK(settings.getExtra("controls").get("keyboard").has("run"));
    CHECK_FALSE(settings.getExtra("controls").get("keyboard").has("jump"));

    engine::Bindings later;
    later.bind("run", { Key::R });
    later.bind("jump", { Key::UP });
    later.remember(settings);
    CHECK(getKeys(later, "run") == std::vector<Key>{ Key::MOUSE_LEFT });
    CHECK(getKeys(later, "jump") == std::vector<Key>{ Key::UP });
    later.reset("run");
    CHECK(getKeys(later, "run") == std::vector<Key>{ Key::R });
    CHECK_FALSE(settings.getExtra("controls").get("keyboard").has("run"));
}

TEST_CASE("Controls bound after the player's changes were read still get them")
{
    Settings settings;
    engine::Bindings before;
    bindAll(before);
    before.remember(settings);
    before.change("run", Key::MOUSE_LEFT);

    engine::Bindings bindings;
    bindings.remember(settings);
    bindings.bind("run", { Key::R });
    CHECK(getKeys(bindings, "run") == std::vector<Key>{ Key::MOUSE_LEFT });
    CHECK_FALSE(bindings.isUsual("run"));
    bindings.reset("run");
    CHECK(getKeys(bindings, "run") == std::vector<Key>{ Key::R });

    const engine::InputSystem input;
    bindings.setHeld("run", true);
    CHECK(bindings.isPressed(input, "run"));
    bindings.setHeld("run", true);
    CHECK_FALSE(bindings.isPressed(input, "run"));
    CHECK(bindings.isDown(input, "run"));
    CHECK(bindings.getHeld() == std::vector<std::string>{ "run" });
}

TEST_CASE("Waiting for a control ends by itself, and nothing counts as pressed meanwhile")
{
    engine::Bindings bindings;
    bindAll(bindings);
    const engine::InputSystem input;
    bindings.listen("jump", ControlKind::KEY, 1);
    CHECK(bindings.isListeningFor("jump", ControlKind::KEY, 1));
    CHECK_FALSE(bindings.isListeningFor("jump", ControlKind::PAD, 1));
    int frames = 0;
    for (; bindings.isListening() && frames < 2000; frames++)
    {
        CHECK_FALSE(bindings.updateListening(input, 1.0f / 60.0f));
    }
    CHECK(frames > 200);
    CHECK(frames < 1000);
    CHECK(bindings.isUsual("jump"));
}

TEST_CASE("The Switch Pro Controller is still at no rumble, and shakes harder for more")
{
    using Data = std::array<unsigned char, 4>;
    CHECK(engine::SwitchProController::makeRumble(0.0f, 0.0f) == Data{ 0x00, 0x01, 0x40, 0x40 });
    CHECK(engine::SwitchProController::makeRumble(1.0f, 1.0f) == Data{ 0x00, 0xC9, 0x40, 0x72 });
    CHECK(engine::SwitchProController::makeRumble(5.0f, -5.0f) == engine::SwitchProController::makeRumble(1.0f, 0.0f));
    int last = -1;
    for (int i = 0; i <= 100; i++)
    {
        const Data data = engine::SwitchProController::makeRumble((float)i / 100.0f, 0.0f);
        const int level = (data[3] - 0x40) * 2 + (data[2] >> 7);
        CHECK(level >= last);
        last = level;
    }
}
