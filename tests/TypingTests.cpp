#include <doctest/doctest.h>

#include <string>

#include <engine/Bindings.h>
#include <engine/InputSystem.h>
#include <engine/Settings.h>
#include <ui/Canvas.h>
#include <ui/ControlsLink.h>
#include <ui/SettingsLink.h>
#include <ui/TextEdit.h>

using engine::Settings;
using engine::Vector2;

namespace
{
    constexpr float DT = 1.0f / 60.0f;
    constexpr Vector2 SCREEN = { 1280.0f, 720.0f };

    struct Page
    {
        ui::Theme theme;
        ui::Canvas canvas{ theme };
        ui::Id panel = ui::ROOT;

        Page()
        {
            theme.setMotion(0.0f);
            panel = canvas.addPanel();
            canvas.setSize(panel, { 400.0f, 0.0f });
        }

        void run(const ui::Input& input = {}) { canvas.update(input, DT, SCREEN, 1.0f); }

        void type(const ui::Typing& typing)
        {
            ui::Input input;
            input.typing = typing;
            run(input);
        }

        void type(const std::string& letters)
        {
            ui::Typing typing;
            for (const char letter : letters)
            {
                REQUIRE(typing.letters.push(letter));
            }
            type(typing);
        }

        void point(Vector2 place, bool isDown)
        {
            ui::Input input;
            input.pointer = place;
            input.isPointing = true;
            input.isPointerDown = isDown;
            run(input);
        }

        void click(ui::Id id)
        {
            const Vector2 place = ui::getCenter(canvas.getArea(id));
            point(place, false);
            point(place, true);
            point(place, false);
        }
    };

    void addAll(Settings& settings)
    {
        settings.addSwitch("subtitles", true);
        settings.addNumber("volume", { 0.0f, 1.0f, 0.05f, true }, 0.8f);
        settings.addChoice("quality", { { "low", "Low" }, { "medium", "Medium" }, { "high", "High" } }, 2);
        settings.addChoice("only", { { "one", "One" } }, 0);
        settings.addText("player", "", 8);
    }
}

TEST_CASE("Text is edited by letters, words and selections, whatever the alphabet")
{
    ui::TextEdit edit;
    edit.start("\u00c4lva of \u017bory");
    CHECK(edit.getCaret() == edit.getText().size());
    CHECK(edit.erase(-1));
    CHECK(edit.getText() == "\u00c4lva of \u017bor");
    CHECK(edit.erase(-1, true));
    CHECK(edit.getText() == "\u00c4lva of ");
    CHECK(edit.erase(-1, true)); // The spaces as well
    CHECK(edit.getText() == "\u00c4lva ");
    edit.moveTo(0, false);
    CHECK_FALSE(edit.erase(-1));
    CHECK(edit.erase(1)); // Both bytes of it
    CHECK(edit.getText() == "lva ");
    edit.selectAll();
    CHECK(edit.getSelected() == "lva ");
    CHECK(edit.insert("B\no\tb"));
    CHECK(edit.getText() == "Bob");
    CHECK_FALSE(edit.hasSelection());
    edit.moveTo(1, false);
    edit.moveTo(3, true);
    CHECK(edit.getSelected() == "ob");
    ui::Typing left;
    left.across = -1;
    CHECK_FALSE(edit.use(left)); // To the start of what was selected
    CHECK(edit.getCaret() == 1);
}

TEST_CASE("Text stops at the most letters, counting letters rather than bytes")
{
    ui::TextEdit edit;
    edit.start("\u017b\u00f3\u0142w and more", 4);
    CHECK(edit.getText() == "\u017b\u00f3\u0142w");
    CHECK_FALSE(edit.insert("x"));
    edit.moveTo(1, false); // In the middle of a letter, which isn't a place
    CHECK(edit.getCaret() == 0);
    edit.moveTo(2, true);
    CHECK(edit.insert("Z"));
    CHECK(edit.getText() == "Z\u00f3\u0142w");
    // Broken text, as the clipboard may hold
    edit.start("a\xff\x80z");
    CHECK(edit.getCaret() == edit.getText().size());
}

TEST_CASE("A text box is typed in once it's chosen, until Enter, Escape or a click elsewhere")
{
    Page page;
    ui::Canvas& canvas = page.canvas;
    const ui::Id name = canvas.addTextBox(page.panel, "Name", "", 8, "Type one");
    const ui::Id button = canvas.addButton(page.panel, "Go");
    page.run();
    page.type("nothing");
    CHECK(canvas.getTyped(name).empty());

    page.click(name);
    CHECK(canvas.isTyping());
    page.type("Al");
    CHECK(canvas.isChanged(name));
    page.type("va the great");
    CHECK(canvas.getTyped(name) == "Alva the");
    page.run();
    CHECK_FALSE(canvas.isChanged(name));

    // Menus are moved around with keys that type letters too, so those do nothing meanwhile
    ui::Input other;
    other.isGoingBack = true;
    other.isAccepting = true;
    page.run(other);
    CHECK_FALSE(canvas.isGoingBack());
    CHECK(canvas.isTyping());

    ui::Typing enter;
    enter.isDone = true;
    page.type(enter);
    CHECK(canvas.isClicked(name));
    CHECK_FALSE(canvas.isTyping());

    page.click(name);
    CHECK(canvas.isTyping());
    page.click(button);
    CHECK_FALSE(canvas.isTyping());
    CHECK(canvas.isClicked(button));
    page.click(name);
    canvas.hide();
    CHECK_FALSE(canvas.isTyping());
}

TEST_CASE("A menu takes no notice of the player while it waits")
{
    Page page;
    const ui::Id button = page.canvas.addButton(page.panel, "Go");
    page.run();
    page.canvas.setWaiting(true);
    ui::Input accept;
    accept.isAccepting = true;
    accept.isGoingBack = true;
    page.canvas.setFirst(button);
    page.run(accept);
    CHECK_FALSE(page.canvas.isClicked(button));
    CHECK_FALSE(page.canvas.isGoingBack());
    page.canvas.setWaiting(false);
    page.run();
    page.run(accept);
    CHECK(page.canvas.isClicked(button));
}

TEST_CASE("Settings show in whatever elements they're connected to, and all stay in step")
{
    Page page;
    ui::Canvas& canvas = page.canvas;
    Settings settings;
    addAll(settings);
    ui::SettingsLink link(canvas, settings);
    const ui::Id subtitles = link.add(page.panel, "subtitles", "Subtitles");
    const ui::Id volume = link.add(page.panel, "volume", "Volume");
    const ui::Id quality = link.add(page.panel, "quality", "Quality");
    const ui::Id player = link.add(page.panel, "player", "Player");
    CHECK(link.add(page.panel, "only", "Only") == ui::ROOT);
    CHECK(link.add(page.panel, "missing", "Missing") == ui::ROOT);
    CHECK(canvas.getKind(subtitles) == ui::Element::Kind::SWITCH);
    CHECK(canvas.getKind(volume) == ui::Element::Kind::SLIDER);
    CHECK(canvas.getKind(quality) == ui::Element::Kind::PICKER);
    CHECK(canvas.getKind(player) == ui::Element::Kind::TEXT_BOX);
    CHECK(canvas.getValue(volume) == doctest::Approx(80.0f));

    // The same ones again, laid out otherwise
    const ui::Id low = canvas.addButton(page.panel, "Low");
    const ui::Id more = canvas.addButton(page.panel, "+");
    const ui::Id bar = canvas.addBar(page.panel, 0.0f);
    const ui::Id gone = canvas.addButton(page.panel, "Not here");
    const ui::Id reset = canvas.addButton(page.panel, "Reset");
    link.connectOption(low, "quality", "low");
    link.connectStep(more, "volume", 2);
    link.connect(bar, "volume");
    link.connect(gone, "missing");
    link.connectReset(reset);
    const auto click = [&page, &link](ui::Id id)
    {
        page.click(id);
        link.update();
        page.run();
    };
    page.run();
    link.update();
    CHECK_FALSE(canvas.isVisible(gone));
    CHECK(canvas.getValue(bar) == doctest::Approx(0.8f));

    click(low);
    CHECK(settings.getChoiceName("quality") == "low");
    CHECK(canvas.isOn(low));
    CHECK(canvas.getChoice(quality) == 0);
    click(more);
    CHECK(canvas.getValue(volume) == doctest::Approx(90.0f));
    CHECK(canvas.getValue(bar) == doctest::Approx(0.9f));
    CHECK(link.describe("volume") == "90%");
    click(subtitles);
    CHECK_FALSE(settings.isOn("subtitles"));
    link.setWords("Yes", "No");
    CHECK(link.describe("subtitles") == "No");
    click(reset);
    CHECK(canvas.isOn(subtitles));
    CHECK_FALSE(canvas.isOn(low));
    CHECK(canvas.getChoice(quality) == 2);
}

TEST_CASE("Buttons show controls, and wait for a new one when they're clicked")
{
    Page page;
    engine::Bindings bindings;
    bindings.bind("jump", { engine::Key::SPACE }, { engine::PadButton::FACE_DOWN });
    ui::ControlsLink link(page.canvas, bindings);
    const engine::InputSystem input;
    const ui::Id key = page.canvas.addButton(page.panel, "");
    const ui::Id second = page.canvas.addButton(page.panel, "");
    link.connect(key, "jump", engine::ControlKind::KEY);
    link.connect(second, "jump", engine::ControlKind::KEY, 1);
    page.run();
    link.update(input, DT);
    page.click(key);
    link.update(input, DT);
    CHECK(bindings.isListeningFor("jump", engine::ControlKind::KEY));
    CHECK(page.canvas.isOn(key));
    page.click(second); // It's waiting, so this does nothing
    link.update(input, DT);
    CHECK_FALSE(page.canvas.isOn(second));
    bindings.change("jump", engine::Key::K);
    bindings.stopListening();
    link.update(input, DT);
    CHECK_FALSE(page.canvas.isOn(key));
}
