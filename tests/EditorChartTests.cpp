#include "EditorTester.h"

#include <core/Data.h>
#include <editor/ChartCounts.h>
#include <editor/CodePlace.h>
#include <editor/EventChart.h>
#include <objects/Link.h>

// The Event System window: which boxes and lines there are, where they go, and making links by dragging
using core::Data;
using editor::ChartPlaces;
using editor::ChartShape;
using editor::EventChart;

namespace
{
    constexpr const char* YARD = "assets/editor_test_yard.scene";

    struct Cheered
    {
        static constexpr const char* TYPE = "TestCheered";

        int loud = 1;

        void visit(objects::Properties& values) { values("loud", loud); }
    };

    struct Pressed
    {
        static constexpr const char* TYPE = "TestPressed";
    };

    class Crowd : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestCrowd";

        void connect(objects::Events& events) override
        {
            events.tells<Cheered>("When they cheer");
            events.can("cheer", [this]() { tell(Cheered{}); });
        }
    };
    const objects::AddComponent<Crowd> CROWD;

    class Button : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestButton";

        void connect(objects::Events& events) override { events.tells<Pressed>(); }
    };
    const objects::AddComponent<Button> BUTTON;

    class Band : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestBand";

        int bows = 0;

        void connect(objects::Events& events) override
        {
            events.on<Cheered>([this]() { bows++; }, "Bow");
        }
    };
    const objects::AddComponent<Band> BAND;

    float guess(std::string_view text) { return (float)text.size() * 7.0f; }

    const Data* findNamed(const Data& boxes, const std::string& name)
    {
        for (std::size_t i = 0; i < boxes.getCount(); i++)
        {
            if (boxes.at(i).get("name").getText() == name)
            {
                return &boxes.at(i);
            }
        }
        return nullptr;
    }

    // A scene with three crowds, a band that hears any of them, a button and a lamp
    void makeYard(editor::EditorTester& tester)
    {
        tester.giveSettings();
        REQUIRE(tester.editor.getScene().make(YARD).isOk());
        tester.ask("object add", { { "name", "Crowd" }, { "components", "TestCrowd" } });
        tester.ask("object add", { { "name", "Crowd 2" }, { "components", "TestCrowd" } });
        tester.ask("object add", { { "name", "Crowd 3" }, { "components", "TestCrowd" } });
        tester.ask("object add", { { "name", "Band" }, { "components", "TestBand" } });
        tester.ask("object add", { { "name", "Button" }, { "components", "TestButton" } });
        tester.ask("object add", { { "name", "Lamp" }, { "components", "Light" } });
    }

    void checkApart(const EventChart& chart, const ChartPlaces& places)
    {
        const std::vector<EventChart::Box>& boxes = chart.getBoxes();
        for (std::size_t i = 0; i < boxes.size(); i++)
        {
            const engine::Vector2 one = places.at(boxes[i].key);
            const engine::Vector2 oneSize = ChartShape::findSize(boxes[i], guess);
            for (std::size_t j = 0; j < i; j++)
            {
                const engine::Vector2 other = places.at(boxes[j].key);
                const engine::Vector2 otherSize = ChartShape::findSize(boxes[j], guess);
                const bool isApart = one.x + oneSize.x <= other.x || other.x + otherSize.x <= one.x || one.y + oneSize.y <= other.y || other.y + otherSize.y <= one.y;
                INFO(boxes[i].title << " and " << boxes[j].title);
                CHECK(isApart);
            }
        }
    }
}

TEST_CASE("the event chart has a box for what's alike, one for each event for anyone, and lines between")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        makeYard(tester);
        const Data chart = tester.ask("event chart");
        const Data* pCrowd = findNamed(chart.get("boxes"), "Crowd");
        const Data* pEvent = findNamed(chart.get("boxes"), "Test cheered");
        REQUIRE(pCrowd != nullptr);
        REQUIRE(pEvent != nullptr);
        CHECK(pCrowd->get("count").getWhole() == 3);
        CHECK(pEvent->get("kind").getText() == "event");
        CHECK(pEvent->get("note").getText() == "Heard by 1");
        CHECK(findNamed(chart.get("boxes"), "Lamp") == nullptr); // It has nothing to do with any event
        const Data* pPressed = findNamed(chart.get("boxes"), "Test pressed");
        REQUIRE(pPressed != nullptr);
        CHECK(pPressed->get("note").getText() == "Nobody listens");
        REQUIRE(chart.get("lines").getCount() == 3);
        CHECK(chart.get("lines").at(0).get("in_code").getFlag());

        // One that's linked is no longer like the others
        tester.ask("event link", { { "event", "TestCheered" }, { "from", "Crowd 2" }, { "does", "turnOff" }, { "to", "Lamp" }, { "wait", 2.0 } });
        const Data linked = tester.ask("event chart");
        CHECK(findNamed(linked.get("boxes"), "Crowd")->get("count").getWhole() == 2);
        REQUIRE(findNamed(linked.get("boxes"), "Crowd 2") != nullptr);
        REQUIRE(findNamed(linked.get("boxes"), "Lamp") != nullptr);
        CHECK(findNamed(linked.get("boxes"), "Lamp")->get("does").at(0).getText() == "turnOff");
        tester.ask("object select", { { "object", "Button" } });
        const Data chosen = tester.ask("event chart", { { "show", "chosen" } });
        CHECK(chosen.get("boxes").getCount() == 2);
        tester.ask("event show", { { "name", "TestCheered" } });
        const Data around = tester.ask("event chart", { { "show", "chosen" } });
        CHECK(findNamed(around.get("boxes"), "Band") != nullptr);
        CHECK(findNamed(around.get("boxes"), "Crowd") != nullptr);
        CHECK(findNamed(around.get("boxes"), "Button") == nullptr);
        tester.ask("object delete", { { "object", "Lamp" } });
        const Data gone = tester.ask("event chart");
        bool isSaid = false;
        for (std::size_t i = 0; i < gone.get("lines").getCount(); i++)
        {
            isSaid = isSaid || !gone.get("lines").at(i).get("problem").getText().empty();
        }
        CHECK(isSaid);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a chart says how often each thing in it happened, with what has gone since")
{
    core::resetFailedAsserts();
    objects::EventHistory history;
    objects::World world;
    std::vector<objects::GameObject*> crowds;
    for (const char* pName : { "Crowd", "Crowd 2", "Crowd 3" })
    {
        crowds.push_back(&world.add(pName));
        crowds.back()->add("TestCrowd");
    }
    world.add("Band").add("TestBand");
    world.add("Lamp").add("Light");
    objects::Link& link = world.find("Band")->add<objects::Link>();
    link.from = objects::Link::From::ANYONE;
    link.event = "TestCheered";
    link.to = objects::Reference<objects::GameObject>(*world.find("Lamp"));
    link.does = "turnOff";
    link.every = 2;
    objects::setEventHistory(&history);
    world.start();
    world.fixedUpdate(0.02f);

    editor::ChartCounts counts;
    const auto isThere = [&world](objects::Id id) { return world.find(id) != nullptr; };
    EventChart chart({ { &world, false } }, {});
    const auto countAll = [&chart, &counts, &world, &history, &isThere]()
    {
        chart = EventChart({ { &world, false } }, {});
        counts.note(chart, isThere);
        counts.count(chart, history);
        REQUIRE(counts.isFor(chart));
    };
    const auto findLine = [&chart, &counts](bool isCode, const std::string& to) -> const editor::ChartCounts::Count&
    {
        const std::vector<EventChart::Line>& lines = chart.getLines();
        const auto it = std::find_if(lines.begin(), lines.end(), [&chart, isCode, &to](const EventChart::Line& line) { return line.isCode() == isCode && chart.getBoxes()[line.to.box].title == to; });
        REQUIRE(it != lines.end());
        return counts.getLine((std::size_t)(it - lines.begin()));
    };
    countAll();
    CHECK(findLine(false, "Lamp").times == 0);
    for (int i = 0; i < 3; i++)
    {
        REQUIRE(world.act(*crowds[(std::size_t)i], "TestCrowd.cheer").isOk());
        world.fixedUpdate(0.02f);
    }
    countAll();
    CHECK(findLine(false, "Lamp").times == 1);
    CHECK(findLine(false, "Lamp").held == 2);
    CHECK(findLine(true, "Band").times == 3);
    CHECK(findLine(true, "Test cheered").times == 3); // From the three, which are one box
    const std::size_t event = (std::size_t)(chart.findBox("event:TestCheered") - chart.getBoxes().data());
    CHECK(counts.getBox(event).times == 3);

    world.remove(*crowds[1]);
    countAll();
    CHECK(findLine(true, "Test cheered").times == 3);
    const editor::ChartCounts::Count& count = counts.getBox((std::size_t)(chart.findBox("event:TestCheered") - chart.getBoxes().data()));
    CHECK(editor::ChartCounts::findGlow(count, count.last) == doctest::Approx(1.0f));
    CHECK(editor::ChartCounts::findGlow(count, count.last + 60.0) == 0.0f);
    CHECK(editor::ChartCounts::findGlow(count, count.last - 1.0) == 0.0f);
    CHECK(editor::ChartCounts::findWay(count, count.last).has_value());
    CHECK_FALSE(editor::ChartCounts::findWay(count, count.last + 1.0).has_value());
    CHECK(editor::describeCount({ .times = 1, .held = 2 }, "Done") == "Done once, and held back 2 times");
    CHECK(editor::describeCount({}, "Done").empty());
    world.stop();
    objects::setEventHistory(nullptr);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("events that announce each other in a circle are pointed out")
{
    core::resetFailedAsserts();
    objects::World world;
    const auto announce = [&world](const std::string& name, const std::string& event, const std::string& next) -> objects::Link&
    {
        objects::Link& link = world.add(name).add<objects::Link>();
        link.from = objects::Link::From::ANYONE;
        link.event = event;
        link.does = "announce";
        link.with = next;
        return link;
    };
    announce("One", "First", "Second");
    announce("Two", "Second", "Third");
    objects::Link& last = announce("Three", "Third", "First");
    announce("Four", "Third", "Fourth");
    const EventChart::Wish wish;
    const auto count = [&world, &wish]()
    {
        const EventChart chart({ { &world, false } }, wish);
        return std::count_if(chart.getLines().begin(), chart.getLines().end(), [](const EventChart::Line& line) { return line.problem.find("circle") != std::string::npos; });
    };
    CHECK(count() == 3);
    last.wait = 1.0f;
    CHECK(count() == 0);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what the player presses is linked to whatever does something about it")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        makeYard(tester);
        tester.ask("event link", { { "event", "KeyPressed" }, { "from", "Lamp" }, { "does", "toggle" }, { "onlyIf", "key" }, { "against", "E" } });
        const Data chart = tester.ask("event chart");
        const Data* pKey = findNamed(chart.get("boxes"), "Key pressed");
        REQUIRE(pKey != nullptr);
        CHECK(pKey->get("note").getText() == "The player. Heard by 1");
        CHECK(findNamed(chart.get("boxes"), "Lamp") != nullptr);
        for (std::size_t i = 0; i < chart.get("lines").getCount(); i++)
        {
            CHECK(chart.get("lines").at(i).get("problem").getText().empty());
        }
        const Data links = tester.ask("event links");
        REQUIRE(links.getCount() == 1);
        CHECK(links.at(0).get("problem").getText().empty());
        const Data event = tester.ask("event get", { { "name", "KeyPressed" } });
        REQUIRE(event.get("carries").getCount() == 1);
        CHECK(event.get("carries").at(0).getText() == "key");
        tester.ask("event show", { { "name", "GamepadPressed" } });
        tester.frame();
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the event chart is laid out with nothing on top of anything else, and keeps places it had")
{
    core::resetFailedAsserts();
    objects::World world;
    std::vector<objects::GameObject*> all;
    for (int i = 0; i < 24; i++)
    {
        all.push_back(&world.add("Thing" + std::string(1, (char)('A' + i))));
        all.back()->add("TestCrowd");
    }
    for (std::size_t i = 0; i < all.size(); i++)
    {
        objects::Link& link = all[i]->add<objects::Link>();
        link.event = "TestCheered";
        link.does = "TestCrowd.cheer";
        link.to = objects::Reference<objects::GameObject>(*all[(i * 7 + 3) % all.size()]);
        link.wait = i % 3 == 0 ? 1.0f : 0.0f;
    }
    const EventChart::Wish wish;
    const EventChart chart({ { &world, false } }, wish);
    REQUIRE(chart.getBoxes().size() == 24);
    ChartPlaces places = editor::arrangeChart(chart, guess);
    checkApart(chart, places);
    const ChartPlaces before = places;
    all.push_back(&world.add("New"));
    objects::Link& link = all.back()->add<objects::Link>();
    link.event = "TestCheered";
    link.from = objects::Link::From::ANYONE;
    link.does = "turnOff";
    for (const char* pName : { "Loose", "Other", "Third" }) // Which have nothing to do with the rest
    {
        objects::Link& loose = world.add(pName).add<objects::Link>();
        loose.event = pName;
        loose.from = objects::Link::From::ANYONE;
        loose.does = "toggle";
    }
    const EventChart larger({ { &world, false } }, wish);
    editor::placeNew(larger, guess, places);
    checkApart(larger, places);
    for (const std::pair<const std::string, engine::Vector2>& place : before)
    {
        CHECK(places.at(place.first).x == place.second.x);
        CHECK(places.at(place.first).y == place.second.y);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("links are made, moved and taken away by dragging in the event chart")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        makeYard(tester);
        tester.ask("event show", { { "name", "Lamp" } });
        tester.frame(4);
        tester.ask("event arrange");
        tester.frame(4);

        // From an event to an object, with what that can do to pick from
        tester.drag(tester.findPort("Button", "TestPressed"), tester.findPort("Lamp", ""));
        tester.frame(2);
        tester.type("turn off");
        tester.key(ImGuiKey_Enter);
        Data links = tester.ask("event links");
        REQUIRE(links.getCount() == 1);
        CHECK(links.at(0).get("object").getText() == "Button");
        CHECK(links.at(0).get("says").getText() == "When TestPressed, Lamp does turnOff");

        // From three at once to something that's there already
        tester.drag(tester.findPort("Crowd", "TestCheered"), tester.findPort("Lamp", "turnOff", false));
        CHECK(tester.ask("event links").getCount() == 4);
        tester.ask("edit undo"); // As that was one change
        CHECK(tester.ask("event links").getCount() == 1);

        // The end of it to an event for anyone
        tester.drag(tester.findPort("Lamp", "turnOff", false), tester.findPort("Test cheered", ""));
        links = tester.ask("event links");
        REQUIRE(links.getCount() == 1);
        CHECK(links.at(0).get("says").getText() == "When TestPressed, this announces TestCheered");

        // To empty space, for something new
        tester.drag(tester.findPort("Test cheered", "TestCheered"), tester.findEmpty());
        tester.frame(2);
        tester.type("lamp toggle");
        tester.key(ImGuiKey_Enter);
        links = tester.ask("event links");
        REQUIRE(links.getCount() == 2);
        CHECK(links.at(1).get("object").getText() == "Lamp");
        CHECK(links.at(1).get("says").getText().starts_with("When TestCheered anywhere"));

        // It's chosen by now, so Delete takes it away, and never an object
        tester.key(ImGuiKey_Delete);
        CHECK(tester.ask("event links").getCount() == 1);
        tester.click(tester.findPort("Lamp", ""));
        tester.key(ImGuiKey_Delete);
        CHECK(tester.tryTo("object get", { { "object", "Lamp" } }).isOk());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("events are made in the event chart, and boxes stay where they're moved to")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        makeYard(tester);
        editor::EventsWindow& window = tester.openChart();
        const ImVec2 before = tester.findPort("Band", "");
        tester.drag(before, { before.x + 60.0f, before.y + 90.0f });
        const ImVec2 after = tester.findPort("Band", "");
        CHECK(after.x == doctest::Approx(before.x + 60.0f).epsilon(0.02));
        CHECK(after.y == doctest::Approx(before.y + 90.0f).epsilon(0.02));
        tester.click(tester.findPort("Test cheered", ""));
        CHECK(tester.editor.getChosenEvent() == "TestCheered");
        tester.frame(2);
        tester.click(tester.find("Inspector", { "###listener" }));
        tester.frame(2);
        tester.type("lamp turnOn");
        tester.key(ImGuiKey_Enter);
        const Data links = tester.ask("event links");
        REQUIRE(links.getCount() == 1);
        CHECK(links.at(0).get("says").getText() == "When TestCheered anywhere, this does turnOn");
        for (const char* pShow : { "What's Chosen", "Everything", "What's Linked" })
        {
            tester.click(tester.find("Event System", { "##show" }));
            tester.frame(2);
            tester.choose(pShow);
            CHECK(tester.isChartInSight());
        }
        Data saved = Data::makeGroup();
        window.onSave(saved);
        CHECK(saved.get("scenes").getCount() == 1);
        window.onLoad(saved);
        const ImVec2 loaded = tester.findPort("Band", "");
        CHECK(loaded.x == doctest::Approx(after.x).epsilon(0.02));
        CHECK_FALSE(tester.tryTo("event show", { { "name", "Nothing like it" } }).isOk());
        CHECK(tester.ask("event show", { { "name", "TestPressed" } }).get("event").getText() == "TestPressed");
        tester.frame(4);
        CHECK(tester.editor.getChosenEvent() == "TestPressed");
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the code where a component hears an event is found by the names that scenes have")
{
    const SceneCleaner cleaner;
    const std::string folder = std::string(FOLDER) + "/src";
    REQUIRE(engine::writeText(folder + "/Events.h", "#pragma once\n\nstruct Opened\n{\n    static constexpr const char* TYPE = \"GateOpened\";\n};\n"));
    REQUIRE(engine::writeText(folder + "/Gate.h", "class Bird;\n\nclass Gate : public objects::Component\n{\npublic:\n    static constexpr const char* TYPE = \"Gate\";\n    void connect(objects::Events& events) override { events.tells<Opened>(); }\n};\n"));
    REQUIRE(engine::writeText(folder + "/Horn.h", "class Horn : public objects::Component\n{\npublic:\n    static constexpr const char* TYPE = \"Horn\";\n    void connect(objects::Events& events) override;\n};\n"));
    REQUIRE(engine::writeText(folder + "/Horn.cpp", "#include \"Horn.h\"\n\nvoid Horn::connect(objects::Events& events)\n{\n    events.on<Opened>([this]() { blow(); });\n}\n"));
    const editor::CodePlace gate = editor::findConnection({ folder }, "Gate", "GateOpened");
    CHECK(gate.path == folder + "/Gate.h");
    CHECK(gate.line == 7);
    const editor::CodePlace horn = editor::findConnection({ folder }, "Horn", "GateOpened");
    CHECK(horn.path == folder + "/Horn.cpp");
    CHECK(horn.line == 5);
    CHECK(editor::findConnection({ folder }, "Horn", "Other").line == 1); // Where it is, at least
    CHECK(editor::findConnection({ folder }, "Nothing", "Other").path.empty());
}
