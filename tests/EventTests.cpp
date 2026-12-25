#include <doctest/doctest.h>

#include <memory>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <objects/World.h>

// Events that components tell of, for anyone or from only one of them, and what they can be told to do
using objects::Component;
using objects::Connection;
using objects::Events;
using objects::GameObject;
using objects::Reference;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;

    struct Opened
    {
        static constexpr const char* TYPE = "TestOpened";

        int width = 0;
        std::string how;

        void visit(objects::Properties& values)
        {
            values("width", width);
            values("how", how);
        }
    };

    struct Shut // Carries nothing
    {
        static constexpr const char* TYPE = "TestShut";
    };

    class Gate : public Component
    {
    public:
        static constexpr const char* TYPE = "TestGate";

        bool tellsAtStart = false;
        bool goesAfter = false;

        void onStart() override
        {
            if (tellsAtStart)
            {
                open(1);
            }
        }
        void connect(Events& events) override
        {
            events.tells<Opened>("Each time");
            events.tells<Shut>();
            events.can("open", [this]() { open(2); }, "Wide");
            events.can("shut", [this]() { tell(Shut{}); });
        }
        void open(int width)
        {
            tell(Opened{ .width = width, .how = "slowly" });
            if (goesAfter)
            {
                getWorld().remove(getObject());
            }
        }
    };
    const objects::AddComponent<Gate> GATE;

    class Guard : public Component
    {
    public:
        static constexpr const char* TYPE = "TestGuard";

        Reference<GameObject> gate;
        std::vector<std::string>* pLog = nullptr;
        bool opensAgain = false; // As soon as it's heard, so it goes on for ever
        bool removesOthers = false;
        int heard = 0;
        int fromIts = 0;
        int shut = 0;

        void visit(objects::Properties& values) override { values("gate", gate); }
        void onKeep(core::Snapshot& snapshot) override { snapshot(heard, fromIts, shut); }
        void connect(Events& events) override
        {
            events.on<Opened>([this](const Opened& opened, GameObject* pFrom) { hear(opened, pFrom); }, "Looks up");
            events.from(gate).on<Opened>([this](const Opened& opened) { fromIts += opened.width; });
            events.on<Shut>([this]() { shut++; });
            events.tells<Opened>();
        }

    private:
        void hear(const Opened& opened, const GameObject* pFrom)
        {
            heard++;
            if (pLog != nullptr)
            {
                pLog->push_back(getName() + " " + (pFrom != nullptr ? pFrom->getName() : "nobody") + " " + std::to_string(opened.width) + " " + opened.how);
            }
            if (opensAgain)
            {
                tell(Opened{ .width = opened.width + 1, .how = "again" });
            }
            if (removesOthers)
            {
                for (GameObject* pOther : getWorld().findAll("Other"))
                {
                    getWorld().remove(*pOther);
                }
            }
        }
    };
    const objects::AddComponent<Guard> GUARD;

    template<typename T> T& addOne(World& world, const std::string& name) { return world.add(name).add<T>(); }

    void step(World& world)
    {
        world.fixedUpdate(STEP);
        world.update(STEP, 1.0f);
    }
}

TEST_CASE("an event is heard by all that listen for it, and by those that listen to only one")
{
    core::resetFailedAsserts();
    World world;
    std::vector<std::string> log;
    Gate& gate = addOne<Gate>(world, "Gate");
    Gate& other = addOne<Gate>(world, "Other gate");
    Guard& anyone = addOne<Guard>(world, "Anyone");
    Guard& one = addOne<Guard>(world, "One");
    anyone.pLog = &log;
    one.gate = gate.getObject();
    gate.open(5); // Nothing's playing
    world.start();
    step(world);
    CHECK(anyone.heard == 0);
    gate.open(3);
    other.open(4);
    world.tell(Opened{ .width = 7, .how = "itself" });
    CHECK((log == std::vector<std::string>{ "Anyone Gate 3 slowly", "Anyone Other gate 4 slowly", "Anyone nobody 7 itself" }));
    CHECK(one.heard == 3);
    CHECK(one.fromIts == 3);
    CHECK(anyone.fromIts == 0); // It hasn't any
    one.gate = other.getObject(); // From now on
    gate.open(3);
    other.open(4);
    CHECK(one.fromIts == 7);
    CHECK(one.shut == 0);
    world.stop();
    gate.open(3);
    CHECK(anyone.heard == 5);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's off or has gone hears nothing, and what's told of as things start is heard by all of them")
{
    core::resetFailedAsserts();
    World world;
    Guard& before = addOne<Guard>(world, "Before");
    Gate& gate = addOne<Gate>(world, "Gate");
    gate.tellsAtStart = true;
    Guard& after = addOne<Guard>(world, "After");
    world.start();
    step(world);
    CHECK(before.heard == 1);
    CHECK(after.heard == 1);
    Guard& late = addOne<Guard>(world, "Late");
    gate.open(2); // Before it has started
    step(world);
    CHECK(late.heard == 0);
    CHECK(before.heard == 2);
    before.setOn(false);
    after.getObject().setActive(false);
    gate.open(2);
    CHECK(before.heard == 2);
    CHECK(after.heard == 2);
    CHECK(late.heard == 1);
    before.setOn(true);
    world.remove(after.getObject());
    gate.open(2);
    CHECK(before.heard == 3);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("things can go while an event is passed on, and it's still known where it came from")
{
    core::resetFailedAsserts();
    World world;
    std::vector<std::string> log;
    Gate& gate = addOne<Gate>(world, "Gate");
    gate.goesAfter = true;
    Guard& first = addOne<Guard>(world, "First");
    first.removesOthers = true;
    addOne<Guard>(world, "Other");
    addOne<Guard>(world, "Other");
    Guard& last = addOne<Guard>(world, "Last");
    last.pLog = &log;
    world.start();
    step(world);
    gate.open(1);
    CHECK(world.getCount() == 2);
    CHECK((log == std::vector<std::string>{ "Last Gate 1 slowly" }));
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("everyone hears an event before the next, and those that set each other off are stopped")
{
    core::resetFailedAsserts();
    World world;
    std::vector<std::string> log;
    Gate& gate = addOne<Gate>(world, "Gate");
    Guard& first = addOne<Guard>(world, "First");
    Guard& second = addOne<Guard>(world, "Second");
    first.pLog = &log;
    second.pLog = &log;
    first.opensAgain = true;
    world.start();
    step(world);
    gate.open(1);
    REQUIRE(log.size() == 66); // Once, and then 32 times
    CHECK(log[0] == "First Gate 1 slowly");
    CHECK(log[1] == "Second Gate 1 slowly");
    CHECK(log[2] == "First First 2 again");
    CHECK(log[3] == "Second First 2 again");
    CHECK(log.back() == "Second First 33 again");
    first.opensAgain = false;
    gate.open(1); // It still works after
    CHECK(log.size() == 68);
    first.opensAgain = true;
    second.opensAgain = true; // Now there are twice as many each time
    log.clear();
    gate.open(1);
    CHECK(log.size() < 30000);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("events go between a scene and the Global one, but not to a scene under it")
{
    core::resetFailedAsserts();
    World global;
    World under;
    World level;
    under.setGlobal(&global);
    level.setGlobal(&global);
    Gate& globalGate = addOne<Gate>(global, "Global gate");
    Guard& globalGuard = addOne<Guard>(global, "Global guard");
    Guard& underGuard = addOne<Guard>(under, "Under guard");
    Gate& gate = addOne<Gate>(level, "Gate");
    gate.tellsAtStart = true;
    Guard& guard = addOne<Guard>(level, "Guard");
    guard.gate = globalGate.getObject();
    global.start();
    step(global);
    under.start();
    step(under);
    level.start();
    step(level);
    CHECK(globalGuard.heard == 1);
    CHECK(guard.heard == 1);
    globalGate.open(5);
    CHECK(globalGuard.heard == 2);
    CHECK(guard.heard == 2);
    CHECK(guard.fromIts == 5);
    CHECK(underGuard.heard == 0);
    level.stop();
    globalGate.open(5);
    CHECK(underGuard.heard == 1); // It's on top again
    CHECK(guard.heard == 2);
    under.stop();
    globalGate.open(5);
    CHECK(globalGuard.heard == 4);
    global.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("listening is still right after going back, and going back tells of nothing")
{
    core::resetFailedAsserts();
    World world;
    Gate& gate = addOne<Gate>(world, "Gate");
    gate.tellsAtStart = true;
    addOne<Guard>(world, "Stays");
    Guard& goes = addOne<Guard>(world, "Goes");
    goes.gate = gate.getObject();
    world.start();
    step(world);
    const objects::Moment moment = world.keepMoment();
    world.remove(goes.getObject());
    world.remove(gate.getObject());
    addOne<Guard>(world, "New");
    step(world);
    world.goTo(moment);
    const Guard& stays = *world.find("Stays")->get<Guard>();
    const Guard& back = *world.find("Goes")->get<Guard>(); // Another one by now
    CHECK(world.find("New") == nullptr);
    CHECK(stays.heard == 1); // Though the gate has started again
    CHECK(back.heard == 1);
    world.find("Gate")->get<Gate>()->open(2);
    CHECK(stays.heard == 2);
    CHECK(back.heard == 2);
    CHECK(back.fromIts == 3);
    world.goTo(moment);
    CHECK(stays.heard == 1);
    world.find("Gate")->get<Gate>()->open(2);
    CHECK(stays.heard == 2);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a component lists its events and what it can do, and does it when told")
{
    core::resetFailedAsserts();
    World world;
    Gate& gate = addOne<Gate>(world, "Gate");
    Guard& guard = addOne<Guard>(world, "Guard");
    guard.gate = gate.getObject();
    Events events(gate);
    gate.connect(events);
    REQUIRE(events.getAll().size() == 4);
    const Connection& opened = events.getAll().front();
    CHECK((opened.kind == Connection::Kind::TELLS));
    CHECK(std::string(opened.name) == "TestOpened");
    CHECK(std::string(opened.help) == "Each time");
    REQUIRE(opened.values.size() == 2);
    CHECK(std::string(opened.values[1].name) == "how");
    CHECK((opened.values[1].kind == objects::Property::Kind::TEXT));
    CHECK(events.getAll()[1].values.empty());
    CHECK((events.find(Connection::Kind::DOES, "open") != nullptr));
    CHECK((events.find(Connection::Kind::HEARS, "open") == nullptr));
    Events heard(guard);
    guard.connect(heard);
    CHECK(!heard.getAll()[0].isFromOne);
    CHECK(heard.getAll()[1].isFromOne);
    CHECK((heard.getAll()[1].from == gate.getObject().getId()));
    CHECK(guard.heard == 0); // Listing does nothing

    CHECK(!world.act(gate, "open")); // Not before it starts
    world.start();
    step(world);
    CHECK(world.act(gate, "open"));
    CHECK(world.act(gate, "shut"));
    CHECK(!world.act(gate, "explode"));
    CHECK(guard.fromIts == 2);
    CHECK(guard.shut == 1);
    gate.goesAfter = true;
    CHECK(world.act(gate, "open"));
    CHECK(world.getCount() == 1);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}
