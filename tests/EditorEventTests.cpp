#include "EditorTester.h"

#include <objects/World.h>

// Events seen from the editor, and having things in the game do what they can be told to
using core::Data;

namespace
{
    constexpr const char* YARD = "assets/editor_test_yard.scene";

    struct Rang
    {
        static constexpr const char* TYPE = "TestRang";

        int times = 1;

        void visit(objects::Properties& values) { values("times", times); }
    };

    class Bell : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestBell";

        int rung = 0;

        void visit(objects::Properties& values) override { values("rung", rung); }
        void connect(objects::Events& events) override
        {
            events.tells<Rang>("When it's rung");
            events.can("ring", [this]() { tell(Rang{ .times = ++rung }); }, "Once more");
        }
    };
    const objects::AddComponent<Bell> BELL;

    class Ear : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestEar";

        objects::Reference<objects::GameObject> bell;
        int heard = 0;

        void visit(objects::Properties& values) override
        {
            values("bell", bell);
            values("heard", heard);
        }
        void connect(objects::Events& events) override
        {
            events.from(bell).on<Rang>([this](const Rang& rang) { heard += rang.times; }, "Counts them");
        }
    };
    const objects::AddComponent<Ear> EAR;
}

TEST_CASE("the editor lists events with who tells of them and who hears them, and tells things what to do")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        CHECK(tester.ask("event list").getCount() == 0);
        tester.giveSettings();
        REQUIRE(tester.editor.getScene().make(YARD).isOk());
        tester.ask("object add", { { "name", "Bell" }, { "components", "TestBell" } });
        tester.ask("object add", { { "name", "Ear" }, { "components", "TestEar" }, { "parent", "Global" } });
        tester.ask("object add", { { "name", "Near" }, { "components", "TestEar" } });
        tester.ask("object set", { { "object", "Near" }, { "value", "TestEar.bell" }, { "to", "Bell" } });
        const Data all = tester.ask("event list", { { "search", "rang" } });
        REQUIRE(all.getCount() == 1);
        CHECK(all.at(0).get("told_by").getText() == "TestBell");
        CHECK(all.at(0).get("heard_by").getText() == "TestEar x2");
        const Data rang = tester.ask("event get", { { "name", "TestRang" } });
        CHECK(rang.get("name").getText() == "TestRang");
        CHECK(rang.get("carries").at(0).getText() == "times");
        REQUIRE(rang.get("told_by").getCount() == 1);
        CHECK(rang.get("told_by").at(0).get("object").getText() == "Bell");
        CHECK(rang.get("told_by").at(0).get("does").getText() == "When it's rung");
        REQUIRE(rang.get("heard_by").getCount() == 2);
        CHECK(rang.get("heard_by").at(0).get("from").getText() == "Bell");
        CHECK(rang.get("heard_by").at(1).get("object").getText() == "Global:Ear");
        CHECK(rang.get("heard_by").at(1).get("from").getText() == "none");
        const Data actions = tester.ask("event actions", { { "object", "Bell" } });
        REQUIRE(actions.getCount() == 10);
        CHECK(actions.at(0).get("action").getText() == "TestBell.ring");
        CHECK(actions.at(5).get("action").getText() == "goToScene");
        CHECK(actions.at(5).get("takes").getText() == "text");
        CHECK(tester.ask("event list", { { "search", "nothing" } }).getCount() == 0);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("links are made, changed, undone and shown in the editor")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        tester.giveSettings();
        REQUIRE(tester.editor.getScene().make(YARD).isOk());
        tester.ask("object add", { { "name", "Bell" }, { "components", "TestBell" } });
        tester.ask("object add", { { "name", "Bird" }, { "components", "Light" } });
        tester.ask("object add", { { "name", "Clock" }, { "components", "TestBell" }, { "parent", "Global" } });
        const Data first = tester.ask("event link", { { "event", "TestRang" }, { "from", "Bell" }, { "does", "turnOff" }, { "to", "Bird" }, { "wait", 0.5 }, { "every", 2 }, { "onlyIf", "times" }, { "check", "is at least" }, { "against", "3" } });
        CHECK(first.get("object").getText() == "Bell");
        CHECK(first.get("component").getText() == "Link");
        CHECK(first.get("says").getText() == "When TestRang and times is at least 3, every 2 times, 0.5 s later, Bird does turnOff");
        CHECK(first.get("problem").getText().empty());
        const Data anyone = tester.ask("event link", { { "event", "TestRang" }, { "from", "anyone" }, { "does", "Light.toggle" }, { "to", "Bird" } });
        CHECK(anyone.get("object").getText() == "Bird"); // As it comes from no object in particular
        CHECK(anyone.get("says").getText() == "When TestRang anywhere, this does Light.toggle");
        const Data global = tester.ask("event link", { { "event", "TestRang" }, { "from", "Clock" }, { "does", "turnOn" }, { "to", "Bird" } });
        CHECK(global.get("object").getText() == "Bird"); // As something Global can't point at it
        CHECK(global.get("says").getText() == "When TestRang at Clock, this does turnOn");
        CHECK(tester.ask("event link", { { "event", "TestRang" }, { "from", "Bell" }, { "does", "TestBell.ring" } }).get("object").getText() == "Bell");
        CHECK(tester.ask("event links").getCount() == 4);
        CHECK(tester.ask("event links", { { "object", "Bird" } }).getCount() == 3);
        CHECK(tester.ask("event list", { { "search", "TestRang" } }).at(0).get("heard_by").getText() == "Link x4");
        CHECK(tester.ask("event get", { { "name", "TestRang" } }).get("heard_by").at(0).get("does").getText() == first.get("says").getText());

        tester.ask("object set", { { "object", "Bell" }, { "value", "Link.does" }, { "to", "Light.turnUp" } });
        CHECK(tester.ask("event links", { { "object", "Bell" } }).at(0).get("problem").getText() == "Bird can't do Light.turnUp");
        tester.ask("edit undo");
        CHECK(tester.ask("object get", { { "object", "Bell" }, { "value", "Link.does" } }).getText() == "turnOff");
        tester.ask("edit undo"); // The last one that was added
        CHECK(tester.ask("event links").getCount() == 3);
        tester.ask("edit redo");
        tester.ask("component remove", { { "object", "Bell" }, { "component", "Link:2" } });
        CHECK(tester.ask("event links").getCount() == 3);

        // In the Inspector, with what the Bell tells of and a button to link it
        tester.ask("object select", { { "object", "Bell" } });
        tester.frame(2);
        const std::string id = objects::writeId(tester.editor.getEdits().getChosen().front());
        tester.click(tester.find("Inspector", { id, "TestRang", "###link" }));
        tester.frame(2);
        tester.type("Bird toggle");
        tester.key(ImGuiKey_Enter);
        const Data links = tester.ask("event links", { { "object", "Bell" } });
        REQUIRE(links.getCount() == 2);
        CHECK(links.at(1).get("says").getText() == "When TestRang, Bird does toggle");
        CHECK(links.at(1).get("problem").getText().empty());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
