#include <doctest/doctest.h>

#include <string>
#include <vector>

#include <core/Assert.h>
#include <core/Data.h>
#include <objects/Event.h>
#include <objects/EventHistory.h>
#include <objects/Link.h>
#include <objects/Rewinder.h>
#include <objects/UsualEvents.h>
#include <objects/World.h>

// What an EventHistory notes of what happens, which the editor shows
using core::Data;
using objects::Component;
using objects::EventHistory;
using objects::GameObject;
using objects::Link;
using objects::World;
using Entry = EventHistory::Entry;
using Way = Entry::Kind;

namespace
{
    constexpr float STEP = 0.02f;

    struct Rang
    {
        static constexpr const char* TYPE = "TestNoteRang";
        int loud = 3;
        void visit(objects::Properties& values) { values("loud", loud); }
    };

    class Bell : public Component
    {
    public:
        static constexpr const char* TYPE = "TestNoteBell";
        void connect(objects::Events& events) override { events.tells<Rang>(); }
        void ring(int loud) { tell(Rang{ .loud = loud }); }
    };
    const objects::AddComponent<Bell> BELL;

    class Ear : public Component
    {
    public:
        static constexpr const char* TYPE = "TestNoteEar";
        int heard = 0;

        void connect(objects::Events& events) override
        {
            events.on<Rang>([this](const Rang& rang) { heard += rang.loud; });
            events.can("listen", [this]() { heard++; });
        }
        void publish(objects::NamedValues& values) override { values("test_heard", heard); }
        void onKeep(core::Snapshot& snapshot) override { snapshot(heard); }
    };
    const objects::AddComponent<Ear> EAR;

    // One that's noted in for as long as it's there
    struct Noted
    {
        EventHistory history;
        World world;
        Bell& bell = world.add("Bell").add<Bell>();
        Ear& ear = world.add("Ear").add<Ear>();
        Link& link = bell.getObject().add<Link>();

        Noted()
        {
            core::resetFailedAsserts();
            link.event = "TestNoteRang";
            link.does = "TestNoteEar.listen";
            link.to = objects::Reference<GameObject>(ear.getObject());
            objects::setEventHistory(&history);
        }

        ~Noted()
        {
            world.stop();
            objects::setEventHistory(nullptr);
            CHECK(core::getNumFailedAsserts() == 0);
        }

        Noted(const Noted&) = delete;
        Noted& operator=(const Noted&) = delete;

        void step(int count = 1)
        {
            for (int i = 0; i < count; i++)
            {
                world.fixedUpdate(STEP);
                world.update(STEP, 0.5f);
            }
        }

        std::string list() const
        {
            std::string all;
            for (std::size_t i = 0; i < history.getShown(); i++)
            {
                const Entry& entry = history.getEntries()[i];
                all += std::string(entry.kind == Way::TOLD ? "told " + entry.event : entry.kind == Way::DID ? "did " + entry.what : "held " + entry.what) + "; ";
            }
            return all;
        }
    };
}

TEST_CASE("a history has what was told, who heard it, and what links did about it")
{
    Noted noted;
    noted.world.start();
    noted.step(10);
    noted.bell.ring(5);
    const EventHistory& history = noted.history;
    REQUIRE(history.getEntries().size() == 2);
    const Entry& told = history.getEntries().front();
    CHECK(told.kind == Way::TOLD);
    CHECK(told.event == "TestNoteRang");
    CHECK(told.who == "Bell");
    CHECK(told.object == noted.bell.getObject().getId());
    CHECK(told.seconds == doctest::Approx(0.2));
    CHECK(told.carried.get("loud").getWhole() == 5);
    REQUIRE(told.heard.size() == 1);
    CHECK(told.heard.front().type == "TestNoteEar");
    CHECK(noted.list() == "told TestNoteRang; did Ear does TestNoteEar.listen; ");
    CHECK(history.countTold("TestNoteRang").times == 1);
    CHECK(history.countTold("TestNoteRang", noted.bell.getObject().getId()).times == 1);
    CHECK(history.countTold("TestNoteRang", noted.ear.getObject().getId()).times == 0);
    CHECK(history.countHeard("TestNoteRang", noted.ear.getObject().getId(), "TestNoteEar").times == 1);
    CHECK(history.countDone(noted.link.getId()).times == 1);
    CHECK(history.countDone(noted.link.getId()).last == doctest::Approx(0.2));

    const core::Result<Data> read = Data::read(writeEntry(told).write(false));
    REQUIRE(read.isOk());
    const Entry same = objects::readEntry(read.getValue());
    CHECK(same.event == told.event);
    CHECK(same.object == told.object);
    CHECK(same.component == told.component);
    CHECK(same.heard.front().object == told.heard.front().object);
    CHECK(objects::describeCarried(same.carried, [](objects::Id) { return std::string(); }) == "loud 5");
}

TEST_CASE("a history says why a link did nothing")
{
    Noted noted;
    Link& link = noted.link;
    link.every = 2;
    link.once = true;
    noted.world.start();
    noted.step();
    noted.bell.ring(1);
    noted.bell.ring(1);
    noted.bell.ring(1);
    CHECK(noted.list() == "told TestNoteRang; held that was 1 of 2 times; told TestNoteRang; did Ear does TestNoteEar.listen; told TestNoteRang; held it's only for once, and it has; ");
    CHECK(noted.history.countHeld(link.getId()).times == 2);

    noted.history.clear();
    link.once = false;
    link.every = 1;
    link.onlyIf = "test_heard";
    link.check = Link::Check::MORE_THAN;
    link.against = "100";
    noted.bell.ring(6);
    CHECK(noted.list() == "told TestNoteRang; held test_heard is 10; ");

    noted.history.clear();
    link.onlyIf.clear();
    link.does = "TestNoteEar.nothing";
    noted.bell.ring(1);
    CHECK(noted.history.countDone(link.getId()).times == 0);
    CHECK(noted.history.countHeld(link.getId()).times == 1);
    CHECK(noted.history.getEntries().back().kind == Way::HELD);
}

TEST_CASE("a link can be tried without its event")
{
    Noted noted;
    noted.link.wait = 5.0f;
    CHECK_FALSE(noted.link.tryIt().isOk());
    noted.world.start();
    noted.step();
    CHECK(noted.link.tryIt().isOk());
    CHECK(noted.ear.heard == 1);
    CHECK(noted.history.countDone(noted.link.getId()).times == 1);
    noted.link.to = {};
    noted.link.does = "TestNoteEar.nothing";
    CHECK_FALSE(noted.link.tryIt().isOk());
    noted.world.announce("TestNoteRang"); // From nobody, with what it usually carries
    CHECK(noted.ear.heard == 4);
    CHECK(noted.history.countTold("TestNoteRang").times == 1);
}

TEST_CASE("the engine's own events are only noted when something hears them")
{
    Noted noted;
    noted.world.start();
    noted.step();
    GameObject& bell = noted.bell.getObject();
    noted.world.announce(bell, objects::Clicked::TYPE);
    CHECK(noted.history.getEntries().empty());
    noted.history.setStops({ { bell.getId(), objects::Clicked::TYPE } });
    noted.world.announce(bell, objects::Clicked::TYPE);
    CHECK(noted.history.getEntries().size() == 1); // As someone waits for it
    CHECK(noted.history.takeStop().has_value());
    CHECK_FALSE(noted.history.takeStop().has_value());
    noted.history.setStops({});
    noted.bell.getObject().add<Link>().event = objects::Clicked::TYPE;
    noted.step();
    noted.world.announce(bell, objects::Clicked::TYPE);
    CHECK(noted.history.countTold(objects::Clicked::TYPE).times == 2);
}

TEST_CASE("a history stops at events from anyone or from one object, and at links")
{
    Noted noted;
    noted.world.start();
    noted.step();
    noted.history.setStops({ { {}, "TestNoteRang" } });
    noted.bell.ring(1);
    std::optional<Entry> stop = noted.history.takeStop();
    REQUIRE(stop.has_value());
    CHECK(stop->who == "Bell");
    noted.history.setStops({ { noted.ear.getObject().getId(), "TestNoteRang" } });
    noted.bell.ring(1);
    CHECK_FALSE(noted.history.takeStop().has_value());
    noted.history.setStops({ { noted.link.getId(), "" } });
    noted.link.onlyIf = "test_heard";
    noted.link.against = "nothing like it";
    noted.bell.ring(1);
    CHECK_FALSE(noted.history.takeStop().has_value()); // It was held back
    noted.link.onlyIf.clear();
    noted.link.does = "TestNoteEar.nothing";
    noted.bell.ring(1);
    CHECK_FALSE(noted.history.takeStop().has_value()); // And here it couldn't
    noted.link.does = "TestNoteEar.listen";
    noted.bell.ring(1);
    stop = noted.history.takeStop();
    REQUIRE(stop.has_value());
    CHECK(stop->kind == Way::DID);
}

TEST_CASE("a history goes back with a rewinder, and forgets what came after once it plays on")
{
    Noted noted;
    objects::Rewinder rewinder;
    EventHistory& history = noted.history;
    noted.world.start();
    noted.step();
    const auto keep = [&noted, &rewinder, &history]()
    {
        noted.step();
        rewinder.keep(noted.world, objects::Rewinder::Pace::ALL);
        history.noteMoment(rewinder.getLastNumber());
    };
    for (int i = 0; i < 10; i++)
    {
        noted.bell.ring(1);
        keep();
    }
    CHECK(history.countTold("TestNoteRang").times == 10);
    const auto goTo = [&noted, &rewinder, &history](std::size_t which)
    {
        rewinder.goTo(noted.world, which);
        history.goTo(rewinder.getNumber(which));
    };
    goTo(3);
    CHECK(history.countTold("TestNoteRang").times == 4);
    CHECK(history.getShown() == 8);
    CHECK(history.getSeconds() == doctest::Approx(0.1));
    CHECK(noted.ear.heard == 8);
    CHECK(history.getEntries().size() == 20);

    noted.bell.ring(1); // By hand, which is only for as long as this is shown
    CHECK(history.countTold("TestNoteRang").times == 5);
    CHECK(history.getEntries().size() == 22);
    goTo(9);
    CHECK(history.countTold("TestNoteRang").times == 10);
    CHECK(history.getEntries().size() == 20);

    goTo(5);
    noted.bell.ring(1);
    history.playOn();
    keep();
    CHECK(history.getEntries().size() == 14);
    CHECK(history.countTold("TestNoteRang").times == 7);
    CHECK(history.getSeconds() == doctest::Approx(0.16));
    noted.bell.ring(1);
    keep();
    goTo(6);
    CHECK(history.countTold("TestNoteRang").times == 7);
    goTo(7);
    CHECK(history.countTold("TestNoteRang").times == 8);
}

TEST_CASE("a history only counts what's older than the most it keeps")
{
    Noted noted;
    noted.world.start();
    noted.step();
    const int times = (int)EventHistory::MOST;
    for (int i = 0; i < times; i++)
    {
        noted.bell.ring(1);
    }
    CHECK(noted.history.getEntries().size() == EventHistory::MOST);
    CHECK(noted.history.countTold("TestNoteRang").times == times);
    CHECK(noted.history.countDone(noted.link.getId()).times == times);
    CHECK(noted.history.countHeard("TestNoteRang", noted.ear.getObject().getId(), "TestNoteEar").times == times);
}
