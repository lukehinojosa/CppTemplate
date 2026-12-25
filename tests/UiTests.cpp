#include <doctest/doctest.h>

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <core/Config.h>
#include <ui/Canvas.h>
#include <ui/Motion.h>
#include <ui/Space.h>
#include <ui/Text.h>
#include <ui/Theme.h>

using engine::Color;
using engine::Rectangle;
using engine::Vector2;

namespace
{
    constexpr float DT = 1.0f / 60.0f;
    constexpr Vector2 SCREEN = { 2560.0f, 1440.0f };
    constexpr float SCALE = 2.0f; // So pixels and GUI units differ

    // No font is loaded without a window, so letters are roughly half as wide as they're tall
    struct Menu
    {
        ui::Theme theme;
        ui::Canvas canvas{ theme };

        Menu() { theme.setMotion(0.0f); }

        void run(const ui::Input& input = {}) { canvas.update(input, DT, SCREEN, SCALE); }

        static ui::Input pointAt(Vector2 place, bool isDown)
        {
            ui::Input input;
            input.pointer = place * SCALE;
            input.isPointing = true;
            input.isPointerDown = isDown;
            return input;
        }

        Vector2 middleOf(ui::Id id) const { return ui::getCenter(canvas.getArea(id)); }

        void push(Vector2 way)
        {
            ui::Input input;
            input.way = way;
            run(input);
            run();
        }

        void accept()
        {
            ui::Input input;
            input.isAccepting = true;
            run(input);
        }
    };

    bool isSame(Color a, Color b)
    {
        return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
    }
}

TEST_SUITE("ui")
{
    TEST_CASE("easing starts at 0 and ends at 1")
    {
        for (const ui::Ease kind : { ui::Ease::LINEAR, ui::Ease::IN, ui::Ease::OUT, ui::Ease::IN_OUT, ui::Ease::BACK, ui::Ease::BOUNCE, ui::Ease::SPRING })
        {
            CHECK(ui::ease(kind, 0.0f) == doctest::Approx(0.0f).epsilon(0.001));
            CHECK(ui::ease(kind, 1.0f) == doctest::Approx(1.0f).epsilon(0.001));
            CHECK(ui::ease(kind, 0.999f) == doctest::Approx(1.0f).epsilon(0.02));
        }
        CHECK(ui::ease(ui::Ease::BACK, 0.7f) > 1.0f);
    }

    TEST_CASE("an entrance ends with the element in its place")
    {
        for (int kind = 0; kind <= (int)ui::Entrance::SPIN; kind++)
        {
            const ui::Pose pose = ui::getEntrancePose({ (ui::Entrance)kind }, 1.0f);
            CHECK(pose.scale == 1.0f);
            CHECK(pose.opacity == 1.0f);
            CHECK(engine::length(pose.shift) == 0.0f);
        }
        CHECK(ui::getEntrancePose({ ui::Entrance::FADE }, 0.0f).opacity == 0.0f);
    }

    TEST_CASE("a spot on a turned element can be found again")
    {
        const ui::Space outer = ui::makeSpace({ { 5.0f, -3.0f }, 1.4f, 30.0f, 0.5f }, { 100.0f, 50.0f });
        const ui::Space space = ui::nest(outer, ui::makeSpace({ { -20.0f, 8.0f }, 0.7f, -75.0f, 0.5f }, { 40.0f, 90.0f }));
        const Vector2 spot = { 12.0f, 34.0f };
        const Vector2 back = ui::fromScreen(space, ui::toScreen(space, spot));
        CHECK(back.x == doctest::Approx(spot.x).epsilon(0.001));
        CHECK(back.y == doctest::Approx(spot.y).epsilon(0.001));
        CHECK(space.opacity == doctest::Approx(0.25f));
        CHECK(ui::getScale(space) == doctest::Approx(0.98f));
    }

    TEST_CASE("text is read letter by letter and broken between words")
    {
        const char* pText = "a\xC3\xA9\xE2\x82\xAC";
        CHECK(ui::readLetter(pText) == 'a');
        CHECK(ui::toUpper(ui::readLetter(pText)) == 0xC9);
        CHECK(ui::readLetter(pText) == 0x20AC);
        CHECK(ui::readLetter(pText) == 0);

        const engine::Font3D none;
        ui::TextSpec spec;
        spec.size = 10.0f; // So each letter takes 5
        ui::TextLine line;
        const char* pNext = "one two three\nfour";
        REQUIRE(ui::readLine(none, spec, pNext, 38.0f, line));
        CHECK(std::string(line.pStart, line.pEnd) == "one two");
        REQUIRE(ui::readLine(none, spec, pNext, 38.0f, line));
        CHECK(std::string(line.pStart, line.pEnd) == "three");
        REQUIRE(ui::readLine(none, spec, pNext, 38.0f, line));
        CHECK(std::string(line.pStart, line.pEnd) == "four");
        CHECK_FALSE(ui::readLine(none, spec, pNext, 38.0f, line));
        CHECK(ui::measureText(none, spec, "one\nfour").x == doctest::Approx(20.0f));
        // A word too long for the line still gets one
        CHECK(ui::measureText(none, spec, "unbreakable", 20.0f).y == doctest::Approx(spec.size * spec.lineHeight));
    }

    TEST_CASE("colours in a theme")
    {
        const ui::Theme theme;
        Color color{};
        REQUIRE(theme.readColor("#12345678", color));
        CHECK(isSame(color, { 0x12, 0x34, 0x56, 0x78 }));
        REQUIRE(theme.readColor("#FF0000 50%", color));
        CHECK(isSame(color, { 255, 0, 0, 128 }));
        REQUIRE(theme.readColor("accent", color));
        CHECK(isSame(color, theme.getColor("accent")));
        CHECK_FALSE(theme.readColor("#12345", color));
        CHECK_FALSE(theme.readColor("#12345G", color));
        CHECK_FALSE(theme.readColor("nothing", color));
        CHECK_FALSE(theme.readColor("", color));
        // A see-through colour brings none of its own when it's mixed
        CHECK(isSame(ui::mix(engine::BLANK, engine::WHITE, 0.5f), { 255, 255, 255, 128 }));
    }

    TEST_CASE("a theme file changes what it mentions and keeps the rest")
    {
        const char* pPath = "ui_test_theme.yaml";
        std::FILE* pFile = std::fopen(pPath, "wb");
        REQUIRE(pFile != nullptr);
        std::fputs("base: arcade\ncolors:\n  accent: \"#102030\"\n  mine: accent 50%\nmotion: 0.5\nstyles:\n"
                   "  button:\n    fill: mine\n    corners: 1, 2, 3, 4\n    padding: 7\n    hover: { fill: \"#FFFFFF\" }\n"
                   "    enter: { kind: drop, seconds: 2 }\n    idle: sway\n"
                   "  special:\n    like: primary\n    text_size: 33\n",
                   pFile);
        std::fclose(pFile);
        core::Config settings;
        const bool isRead = settings.load(pPath);
        std::remove(pPath);
        if (!isRead)
        {
            return; // Built without settings files
        }
        ui::Theme theme;
        const int button = theme.findStyle("button");
        theme.load(settings);
        CHECK(theme.getMotion() == 0.5f);
        CHECK(isSame(theme.getColor("second"), { 0x10, 0x20, 0x30, 255 }));
        const ui::Style& style = theme.getStyle(button);
        CHECK(isSame(style.normal.fill, { 0x10, 0x20, 0x30, 128 }));
        CHECK(isSame(style.normal.fillEnd, style.normal.fill));
        CHECK(isSame(style.hover.fill, engine::WHITE));
        CHECK(style.pressed.corners.bottomLeft == 4.0f);
        CHECK(style.padding.y == 7.0f);
        CHECK(style.enter.kind == ui::Entrance::DROP);
        CHECK(style.enter.seconds == 2.0f);
        CHECK(style.idle.kind == ui::Idle::SWAY);
        CHECK(style.normal.borderWidth == ui::Theme(ui::Base::ARCADE).getStyle(ui::Part::BUTTON).normal.borderWidth);
        CHECK(theme.getStyle(theme.findStyle("special")).text.size == 33.0f);
        CHECK(isSame(theme.getStyle(theme.findStyle("special")).normal.fill, theme.getColor("accent")));
    }

    TEST_CASE("boxes hand out their room")
    {
        Menu menu;
        ui::Canvas& canvas = menu.canvas;
        const ui::Id panel = canvas.addPanel();
        canvas.setAnchor(panel, ui::Anchor::BOTTOM_RIGHT, { 10.0f, 20.0f });
        canvas.setSize(panel, { 300.0f, 0.0f });
        const ui::Id first = canvas.addButton(panel, "One");
        const ui::Id row = canvas.addRow(panel);
        const ui::Id left = canvas.addButton(row, "A");
        const ui::Id right = canvas.addButton(row, "B");
        canvas.setShare(left, 1.0f);
        canvas.setShare(right, 3.0f);
        menu.run();

        const Rectangle outer = canvas.getArea(panel);
        CHECK(outer.x + outer.width == doctest::Approx(1270.0f));
        CHECK(outer.y + outer.height == doctest::Approx(700.0f));
        const ui::Style& style = menu.theme.getStyle(ui::Part::PANEL);
        CHECK(canvas.getArea(first).width == doctest::Approx(300.0f - 2.0f * style.padding.x));
        CHECK(canvas.getArea(row).y == doctest::Approx(canvas.getArea(first).y + canvas.getArea(first).height + style.gap));
        const Rectangle a = canvas.getArea(left);
        const Rectangle b = canvas.getArea(right);
        CHECK(b.x + b.width == doctest::Approx(canvas.getArea(row).x + canvas.getArea(row).width));
        const float least = menu.theme.getStyle(ui::Part::BUTTON).text.size * 0.5f + 2.0f * menu.theme.getStyle(ui::Part::BUTTON).padding.x;
        CHECK((b.width - least) == doctest::Approx(3.0f * (a.width - least)));

        // Something gone leaves its room to the rest
        const float before = outer.height;
        canvas.setVisible(row, false);
        menu.run();
        menu.run();
        CHECK(canvas.getArea(panel).height < before);
    }

    TEST_CASE("clicking needs a press and a release on the same thing")
    {
        Menu menu;
        ui::Canvas& canvas = menu.canvas;
        const ui::Id panel = canvas.addPanel();
        const ui::Id button = canvas.addButton(panel, "One");
        const ui::Id other = canvas.addButton(panel, "Two");
        menu.run(Menu::pointAt({ 1.0f, 1.0f }, true)); // Held since before it was there
        const Vector2 place = menu.middleOf(button);
        menu.run(Menu::pointAt(place, true));
        menu.run(Menu::pointAt(place, false));
        CHECK_FALSE(canvas.isClicked(button));

        menu.run(Menu::pointAt(place, true));
        CHECK_FALSE(canvas.isClicked(button));
        CHECK(canvas.isUsingPointer());
        menu.run(Menu::pointAt(place, false));
        CHECK(canvas.isClicked(button));
        menu.run(Menu::pointAt(place, false));
        CHECK_FALSE(canvas.isClicked(button));

        menu.run(Menu::pointAt(place, true));
        menu.run(Menu::pointAt(menu.middleOf(other), true));
        menu.run(Menu::pointAt(menu.middleOf(other), false));
        CHECK_FALSE(canvas.isClicked(button));
        CHECK_FALSE(canvas.isClicked(other));

        // A lifted finger points at nothing, yet it was on the button
        menu.run(Menu::pointAt(place, true));
        menu.run();
        CHECK(canvas.isClicked(button));

        canvas.setEnabled(button, false);
        menu.run();
        menu.run(Menu::pointAt(place, true));
        menu.run(Menu::pointAt(place, false));
        CHECK_FALSE(canvas.isClicked(button));
    }

    TEST_CASE("sliders, switches and pickers change")
    {
        Menu menu;
        ui::Canvas& canvas = menu.canvas;
        const ui::Id panel = canvas.addPanel();
        canvas.setSize(panel, { 400.0f, 0.0f });
        const ui::Id slider = canvas.addSlider(panel, "Speed", { .low = 1.0f, .high = 5.0f, .step = 1.0f }, 2.4f);
        const ui::Id toggle = canvas.addSwitch(panel, "Sound", false);
        const ui::Id picker = canvas.addPicker(panel, "Size", { "S", "M", "L" }, 2);
        menu.run();
        CHECK(canvas.getValue(slider) == 2.0f);

        const Rectangle area = canvas.getArea(slider);
        menu.run(Menu::pointAt({ area.x + area.width - 1.0f, area.y + area.height / 2.0f }, true));
        CHECK(canvas.isChanged(slider));
        CHECK(canvas.getValue(slider) == 5.0f);
        menu.run(Menu::pointAt({ -500.0f, area.y }, true)); // Still held, so it follows however far that is
        CHECK(canvas.getValue(slider) == 1.0f);
        menu.run(Menu::pointAt({ 0.0f, 0.0f }, false));

        menu.run(Menu::pointAt(menu.middleOf(toggle), true));
        menu.run(Menu::pointAt(menu.middleOf(toggle), false));
        CHECK(canvas.isChanged(toggle));
        CHECK(canvas.isOn(toggle));

        const Rectangle choice = canvas.getArea(picker);
        const Vector2 next = { choice.x + choice.width - 14.0f, choice.y + choice.height / 2.0f };
        menu.run(Menu::pointAt(next, true));
        menu.run(Menu::pointAt(next, false));
        CHECK(canvas.getChoice(picker) == 0);
        const Vector2 back = { choice.x + choice.width * 0.55f, next.y };
        menu.run(Menu::pointAt(back, true));
        menu.run(Menu::pointAt(back, false));
        CHECK(canvas.getChoice(picker) == 2);

        canvas.setValue(slider, 3.0f);
        menu.run();
        CHECK_FALSE(canvas.isChanged(slider)); // Only the player's changes count
    }

    TEST_CASE("the keyboard can do everything")
    {
        Menu menu;
        ui::Canvas& canvas = menu.canvas;
        const ui::Id panel = canvas.addPanel();
        const ui::Id slider = canvas.addSlider(panel, "Speed", { .low = 0.0f, .high = 4.0f, .step = 1.0f }, 2.0f);
        const ui::Id off = canvas.addButton(panel, "Off");
        const ui::Id play = canvas.addButton(panel, "Play");
        const ui::Id quit = canvas.addButton(panel, "Quit");
        canvas.setEnabled(off, false);
        canvas.setFirst(play);
        menu.run();
        menu.accept();
        CHECK(canvas.isClicked(play)); // Without choosing anything first

        menu.push({ 0.0f, 1.0f }); // Only shows where it is
        menu.accept();
        CHECK(canvas.isClicked(play));
        menu.push({ 0.0f, 1.0f });
        menu.accept();
        CHECK(canvas.isClicked(quit));
        menu.push({ 0.0f, 1.0f }); // Round to the top
        menu.push({ 1.0f, 0.0f });
        CHECK(canvas.getValue(slider) == 3.0f);
        menu.push({ 0.0f, 1.0f }); // Past the one that's off
        menu.accept();
        CHECK(canvas.isClicked(play));
        menu.push({ 1.0f, 0.0f }); // Nothing beside it
        menu.accept();
        CHECK(canvas.isClicked(play));

        canvas.setUsesKeys(false);
        menu.accept();
        CHECK_FALSE(canvas.isClicked(play));
    }

    TEST_CASE("a list scrolls and only shows what's inside it")
    {
        Menu menu;
        ui::Canvas& canvas = menu.canvas;
        const ui::Id panel = canvas.addPanel();
        const ui::Id list = canvas.addList(panel, 100.0f);
        const ui::Id first = canvas.addButton(list, "First");
        for (int i = 0; i < 8; i++)
        {
            canvas.addButton(list, "Another");
        }
        const ui::Id last = canvas.addButton(list, "Last");
        menu.run();
        const float top = canvas.getArea(list).y;
        CHECK(canvas.getArea(first).y == doctest::Approx(top));

        // What's scrolled out of it can't be clicked
        const Vector2 below = menu.middleOf(last);
        menu.run(Menu::pointAt(below, true));
        menu.run(Menu::pointAt(below, false));
        CHECK_FALSE(canvas.isClicked(last));

        ui::Input wheel = Menu::pointAt(menu.middleOf(list), false);
        wheel.scroll = -1000.0f;
        menu.run(wheel);
        for (int i = 0; i < 120; i++)
        {
            menu.run(Menu::pointAt(menu.middleOf(list), false));
        }
        const Rectangle end = canvas.getArea(last);
        CHECK(end.y + end.height == doctest::Approx(top + 100.0f).epsilon(0.01));

        // Dragging moves it instead of clicking what's under the finger
        const Vector2 start = menu.middleOf(last);
        menu.run(Menu::pointAt(start, true));
        menu.run(Menu::pointAt({ start.x, start.y + 40.0f }, true));
        menu.run(Menu::pointAt({ start.x, start.y + 40.0f }, false));
        CHECK_FALSE(canvas.isClicked(last));
        CHECK(canvas.getArea(last).y > end.y + 20.0f);
    }

    TEST_CASE("a panel that's too tall stays on the screen and scrolls, even from its sliders")
    {
        Menu menu;
        ui::Canvas& canvas = menu.canvas;
        const ui::Id panel = canvas.addPanel();
        canvas.setAnchor(panel, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
        const ui::Id first = canvas.addSlider(panel, "First", { 0.0f, 100.0f, 1.0f, 0, "%" }, 50.0f);
        menu.run();
        const float alone = canvas.getArea(panel).height;
        for (int i = 0; i < 40; i++)
        {
            canvas.addSlider(panel, "Another", { 0.0f, 100.0f, 1.0f, 0, "%" }, 50.0f);
        }
        const ui::Id last = canvas.addButton(panel, "Last");
        menu.run();
        const Rectangle area = canvas.getArea(panel);
        CHECK(alone < 200.0f);
        CHECK(area.y + area.height <= SCREEN.y / SCALE - 20.0f + 0.01f);
        CHECK(canvas.getArea(last).y > SCREEN.y / SCALE);

        // Up or down scrolls and leaves the slider alone
        const Rectangle row = canvas.getArea(first);
        const Vector2 start = { row.x + row.width - 20.0f, row.y + row.height * 0.5f };
        menu.run(Menu::pointAt(start, true));
        menu.run(Menu::pointAt({ start.x - 5.0f, start.y - 30.0f }, true));
        menu.run(Menu::pointAt({ start.x - 5.0f, start.y - 30.0f }, false));
        menu.run();
        CHECK(canvas.getValue(first) == 50.0f);
        CHECK(canvas.getArea(first).y == doctest::Approx(row.y - 30.0f));

        // Sideways moves it, and so does only pressing it
        menu.run(Menu::pointAt({ start.x, start.y + 30.0f }, true));
        menu.run(Menu::pointAt({ start.x, start.y + 70.0f }, true));
        menu.run(Menu::pointAt({ start.x, start.y + 70.0f }, false));
        menu.run(Menu::pointAt(start, true));
        CHECK(canvas.getValue(first) == 50.0f);
        menu.run(Menu::pointAt({ start.x + 12.0f, start.y + 3.0f }, true));
        CHECK(canvas.getValue(first) > 80.0f);
        menu.run(Menu::pointAt({ start.x + 12.0f, start.y + 3.0f }, false));
        menu.run(Menu::pointAt({ start.x - 60.0f, start.y }, true));
        menu.run(Menu::pointAt({ start.x - 60.0f, start.y }, false));
        CHECK(canvas.getValue(first) < 80.0f);
        CHECK(canvas.getArea(first).y == doctest::Approx(row.y));
    }

    TEST_CASE("elements can be put in another order and go without the others noticing")
    {
        core::resetFailedAsserts();
        Menu menu;
        ui::Canvas& canvas = menu.canvas;
        const ui::Id panel = canvas.addPanel();
        const ui::Id gone = canvas.addText(panel, "Gone");
        const ui::Id low = canvas.addSlider(panel, "Low", {}, 0.5f);
        const ui::Id play = canvas.addButton(panel, "Play");
        menu.run();
        const float before = canvas.getArea(play).y;
        menu.run(Menu::pointAt(menu.middleOf(play), false));
        menu.run(Menu::pointAt(menu.middleOf(play), true)); // Held while everything moves
        const ui::Id row = canvas.addRow(ui::ROOT);
        const std::vector<ui::Canvas::Spot> order = { { panel }, { row, panel }, { play, row }, { low, panel } };
        canvas.rearrange(order);
        CHECK(canvas.getKind(3) == ui::Element::Kind::BUTTON);
        CHECK(canvas.getKind(4) == ui::Element::Kind::SLIDER);
        CHECK(canvas.getValue(4) == doctest::Approx(0.5f));
        menu.run(Menu::pointAt({ 60.0f, before }, true));
        CHECK(canvas.getArea(3).y < before);
        CHECK(canvas.getArea(4).y > canvas.getArea(3).y);
        menu.run(Menu::pointAt(menu.middleOf(3), true));
        menu.run(Menu::pointAt(menu.middleOf(3), false));
        CHECK(canvas.isClicked(3));
        menu.run();
        menu.run();
        CHECK(canvas.findSeen(menu.middleOf(3) * SCALE) == 3);
        CHECK(canvas.getSeenArea(3).width == doctest::Approx(canvas.getArea(3).width * SCALE));
        canvas.rearrange({});
        menu.run(Menu::pointAt({ 60.0f, before }, true));
        CHECK(canvas.findSeen({ 60.0f, before }) == ui::ROOT);
        CHECK(gone != ui::ROOT);
        CHECK(core::getNumFailedAsserts() == 0);
    }

    TEST_CASE("a canvas comes and goes with its animations")
    {
        Menu menu;
        menu.theme.setMotion(1.0f);
        ui::Canvas& canvas = menu.canvas;
        const ui::Id panel = canvas.addPanel();
        const ui::Id button = canvas.addButton(panel, "One");
        menu.run();
        canvas.hide();
        CHECK_FALSE(canvas.isGone());
        for (int i = 0; i < 60; i++)
        {
            menu.run();
        }
        CHECK(canvas.isGone());
        menu.accept();
        CHECK_FALSE(canvas.isClicked(button));
        canvas.show();
        menu.run();
        CHECK_FALSE(canvas.isGone());

        canvas.animate(button, ui::Property::SCALE, 2.0f, 0.5f);
        canvas.animate(button, ui::Property::SCALE, 0.5f, 0.1f); // Takes over
        canvas.play(button, ui::Effect::SHAKE);
        for (int i = 0; i < 60; i++)
        {
            menu.run();
        }
        const int failed = core::getNumFailedAsserts();
        menu.run(Menu::pointAt(menu.middleOf(button), false));
        CHECK(canvas.isHovered(button));
        // Half as large now, so its old edge is empty
        const Rectangle area = canvas.getArea(button);
        menu.run(Menu::pointAt({ area.x + 1.0f, area.y + 1.0f }, false));
        CHECK_FALSE(canvas.isHovered(button));
        CHECK(core::getNumFailedAsserts() == failed);
    }
}
