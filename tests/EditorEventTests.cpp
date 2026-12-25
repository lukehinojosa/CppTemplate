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
        REQUIRE(actions.getCount() == 1);
        CHECK(actions.at(0).get("action").getText() == "TestBell.ring");
        CHECK(tester.ask("event list", { { "search", "nothing" } }).getCount() == 0);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
