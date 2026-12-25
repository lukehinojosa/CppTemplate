#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <core/Data.h>
#include <engine/Audio.h>
#include <objects/Actions.h>
#include <objects/Body.h>
#include <objects/Link.h>
#include <objects/SceneConflicts.h>
#include <objects/SceneMerge.h>
#include <objects/Value.h>
#include <objects/World.h>

// Links, which have something done about an event without any code, and are kept in scene files
using core::Data;
using objects::Component;
using objects::GameObject;
using objects::Link;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;
    constexpr const char* BOX = "prefab_tests/link_box.prefab";

    struct Pulled
    {
        static constexpr const char* TYPE = "TestPulled";

        int force = 1;
        std::string how = "gently";

        void visit(objects::Properties& values)
        {
            values("force", force);
            values("how", how);
        }
    };

    class Lever : public Component
    {
    public:
        static constexpr const char* TYPE = "TestLever";

        void connect(objects::Events& events) override { events.tells<Pulled>(); }
        void pull(int force = 1) { tell(Pulled{ .force = force, .how = "gently" }); }
    };
    const objects::AddComponent<Lever> LEVER;

    class Lamp : public Component
    {
    public:
        static constexpr const char* TYPE = "TestLamp";

        int flashes = 0;
        float dimmed = 0.0f;
        std::string said;

        void connect(objects::Events& events) override
        {
            events.can("flash", [this]() { flashes++; });
            events.can<float>("dim", [this](float by) { dimmed += by; }, { .help = "Darker", .least = 0.0, .most = 10.0 });
            events.can<std::string>("say", [this](const std::string& what) { said += what + ";"; });
        }
        void onKeep(core::Snapshot& snapshot) override { snapshot(flashes, dimmed, said); }
    };
    const objects::AddComponent<Lamp> LAMP;

    // Has a named value that goes by the event, as a game's rules do
    class Counter : public Component
    {
    public:
        static constexpr const char* TYPE = "TestLinkCounter";

        int pulls = 0;

        void publish(objects::NamedValues& values) override { values("test_pulls", pulls, { .full = 3.0 }); }
        void connect(objects::Events& events) override
        {
            events.on<Pulled>([this]() { pulls++; });
        }
    };
    const objects::AddComponent<Counter> COUNTER;

    template<typename T> T& addOne(World& world, const std::string& name, GameObject* pParent = nullptr) { return world.add(name, pParent).add<T>(); }

    Link& link(GameObject& object, const std::string& event, const std::string& does, const GameObject* pTo = nullptr)
    {
        Link& made = object.add<Link>();
        made.event = event;
        made.does = does;
        made.to = pTo != nullptr ? objects::Reference<GameObject>(*pTo) : objects::Reference<GameObject>();
        return made;
    }

    void step(World& world, int count = 1)
    {
        for (int i = 0; i < count; i++)
        {
            world.fixedUpdate(STEP);
            world.update(STEP, 1.0f);
        }
    }
}

TEST_CASE("a link has an object do something about its own events, another's or anyone's")
{
    core::resetFailedAsserts();
    World world;
    Lever& lever = addOne<Lever>(world, "Lever");
    Lever& other = addOne<Lever>(world, "Other lever");
    Lamp& lamp = addOne<Lamp>(world, "Lamp");
    Lamp& far = addOne<Lamp>(world, "Far lamp");
    Lamp& all = addOne<Lamp>(world, "All");
    link(lever.getObject(), "TestPulled", "TestLamp.flash", &lamp.getObject());
    Link& fromOther = link(far.getObject(), "TestPulled", "TestLamp.flash");
    fromOther.from = Link::From::ANOTHER;
    fromOther.sender = other.getObject();
    link(all.getObject(), "TestPulled", "TestLamp.dim").from = Link::From::ANYONE;
    all.getObject().get<Link>()->with = "{force}";
    link(all.getObject(), "TestPulled", "TestLamp.say").from = Link::From::ANYONE;
    objects::findComponent(all.getObject(), "Link:2")->as<Link>()->with = "{how} {force}";
    world.start();
    step(world);
    lever.pull(2);
    CHECK(lamp.flashes == 1);
    CHECK(far.flashes == 0);
    other.pull(3);
    CHECK(lamp.flashes == 1);
    CHECK(far.flashes == 1);
    CHECK(all.dimmed == doctest::Approx(5.0f));
    CHECK(all.said == "gently 2;gently 3;");
    fromOther.setOn(false);
    other.pull();
    CHECK(far.flashes == 1);
    fromOther.setOn(true);
    fromOther.event = "TestSomethingElse"; // While it plays
    fromOther.onChanged();
    other.pull();
    CHECK(far.flashes == 1);
    fromOther.event = "TestPulled";
    fromOther.onChanged();
    other.pull();
    CHECK(far.flashes == 2);
    world.remove(lamp.getObject());
    lever.pull(); // Which is said in the log
    lever.pull();
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's between an event and what's done about it: a value, how many times, only once, and a wait")
{
    core::resetFailedAsserts();
    World world;
    Lever& lever = addOne<Lever>(world, "Lever");
    Lamp& third = addOne<Lamp>(world, "Third"); // Before what counts them, and it's still right by then
    Lamp& hard = addOne<Lamp>(world, "Hard");
    Lamp& every = addOne<Lamp>(world, "Every");
    Lamp& late = addOne<Lamp>(world, "Late");
    const auto hang = [&lever](Lamp& lamp) -> Link& { return link(lever.getObject(), "TestPulled", "TestLamp.flash", &lamp.getObject()); };
    Link& full = hang(third);
    full.onlyIf = "test_pulls";
    full.against = "{test_pulls.full}";
    Link& strong = hang(hard);
    strong.onlyIf = "force";
    strong.check = Link::Check::AT_LEAST;
    strong.against = "5";
    Link& second = hang(every);
    second.every = 2;
    Link& once = hang(late);
    once.once = true;
    once.wait = 0.1f;
    addOne<Counter>(world, "Counter");
    world.start();
    step(world);
    lever.pull(4);
    lever.pull(5);
    CHECK(third.flashes == 0);
    CHECK(hard.flashes == 1);
    CHECK(every.flashes == 1);
    lever.pull(6);
    CHECK(third.flashes == 1);
    CHECK(hard.flashes == 2);
    lever.pull(1);
    CHECK(third.flashes == 1);
    CHECK(every.flashes == 2);
    step(world, 3);
    CHECK(late.flashes == 0);
    step(world, 3);
    CHECK(late.flashes == 1);
    lever.pull();
    step(world, 10);
    CHECK(late.flashes == 1);
    for (const Link::Check check : { Link::Check::IS_NOT, Link::Check::AT_MOST, Link::Check::LESS_THAN, Link::Check::MORE_THAN })
    {
        strong.check = check;
        hard.flashes = 0;
        lever.pull(5);
        lever.pull(6);
        lever.pull(4);
        CHECK(hard.flashes == (check == Link::Check::IS_NOT || check == Link::Check::AT_MOST ? 2 : 1));
    }
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a link in the Global scene hears whichever scene is there, and a scene's can hear something Global")
{
    core::resetFailedAsserts();
    World global;
    World level;
    level.setGlobal(&global);
    Lever& always = addOne<Lever>(global, "Always");
    Lamp& hud = addOne<Lamp>(global, "Hud");
    link(hud.getObject(), "TestPulled", "TestLamp.flash").from = Link::From::ANYONE;
    Lever& lever = addOne<Lever>(level, "Lever");
    Lamp& lamp = addOne<Lamp>(level, "Lamp");
    Link& far = link(lamp.getObject(), "TestPulled", "TestLamp.flash");
    far.from = Link::From::ANOTHER;
    far.sender = always.getObject();
    link(lever.getObject(), "TestPulled", "TestLamp.say", &hud.getObject()).with = "hello"; // Out of the scene
    global.start();
    level.start();
    step(global);
    step(level);
    lever.pull();
    CHECK(hud.flashes == 1);
    CHECK(hud.said == "hello;");
    CHECK(lamp.flashes == 0);
    always.pull();
    CHECK(hud.flashes == 2);
    CHECK(lamp.flashes == 1);
    level.stop();
    always.pull();
    CHECK(hud.flashes == 3);
    CHECK(lamp.flashes == 1);
    global.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what a link still waits for comes back when the game goes back")
{
    core::resetFailedAsserts();
    World world;
    Lever& lever = addOne<Lever>(world, "Lever");
    Lamp& lamp = addOne<Lamp>(world, "Lamp");
    Link& waits = link(lever.getObject(), "TestPulled", "TestLamp.say", &lamp.getObject());
    waits.with = "{force}";
    waits.wait = 0.1f;
    world.start();
    step(world);
    lever.pull(1);
    step(world, 2);
    lever.pull(2);
    const objects::Moment moment = world.keepMoment();
    step(world, 10);
    CHECK(lamp.said == "1;2;");
    world.goTo(moment);
    CHECK(lamp.said.empty());
    step(world, 4);
    CHECK(lamp.said == "1;");
    step(world, 6);
    CHECK(lamp.said == "1;2;");
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("an object and each of its components can be turned on and off, and an object taken away")
{
    core::resetFailedAsserts();
    World world;
    Lamp& lamp = addOne<Lamp>(world, "Lamp");
    GameObject& object = lamp.getObject();
    CHECK_FALSE(world.act(object, "TestLamp.flash").getValue()); // It doesn't play
    world.start();
    step(world);
    CHECK(world.act(object, "TestLamp.flash").getValue());
    CHECK(world.act(object, "TestLamp.turnOff").getValue());
    CHECK_FALSE(lamp.isOn());
    CHECK_FALSE(world.act(object, "TestLamp.flash").getValue());
    CHECK(world.act(object, "TestLamp.toggle").getValue());
    CHECK(lamp.isOn());
    CHECK(world.act(object, "turnOff").getValue());
    CHECK_FALSE(object.isActive());
    CHECK(world.act(object, "turnOn").getValue());
    CHECK(object.isActive());
    CHECK(world.act(object, "TestLamp.dim", "2.5").getValue());
    CHECK(lamp.dimmed == doctest::Approx(2.5f));
    CHECK(world.act(object, "TestLamp.dim", "100").getValue()); // As far as it goes
    CHECK(lamp.dimmed == doctest::Approx(12.5f));
    CHECK(world.act(object, "TestLamp.dim", "a lot").getError() == "what TestLamp.dim takes has to be a number");
    CHECK(world.act(object, "TestLamp.explode").getError() == "Lamp can't do TestLamp.explode");
    CHECK_FALSE(world.act(lamp, "dim")); // Without what it takes
    CHECK(world.act(lamp, "dim", Data(1.0)));
    const std::vector<objects::Action> all = objects::listActions(object);
    REQUIRE(all.size() == 12);
    CHECK(all[1].name == "TestLamp.dim");
    CHECK(all[1].help == "Darker");
    REQUIRE(all[1].takes.has_value());
    CHECK((all[1].takes->kind == objects::Property::Kind::NUMBER));
    CHECK(all[3].name == "turnOn");
    CHECK(all[3].isUsual);
    CHECK(world.act(object, "remove").getValue());
    CHECK(world.getCount() == 0);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("things that come and go are counted with no code at all")
{
    core::resetFailedAsserts();
    World world;
    GameObject& door = world.add("Door");
    objects::Body& zone = door.add<objects::Body>();
    zone.isTrigger = true;
    zone.kind = objects::Body::Kind::STILL;
    zone.fits = false;
    GameObject& ball = world.add("Ball");
    ball.setPosition({ 0.0f, 3.0f, 0.0f });
    objects::Body& falls = ball.add<objects::Body>();
    falls.fits = false;
    falls.form = objects::Body::Form::BALL;
    GameObject& floor = world.add("Floor");
    floor.setPosition({ 0.0f, -3.0f, 0.0f });
    objects::Body& ground = floor.add<objects::Body>();
    ground.kind = objects::Body::Kind::STILL;
    ground.fits = false;
    ground.size = { 10.0f, 1.0f, 10.0f };
    const auto count = [&world](const std::string& name) -> objects::Value&
    {
        objects::Value& value = addOne<objects::Value>(world, name);
        value.name = name;
        return value;
    };
    objects::Value& came = count("came");
    objects::Value& went = count("went");
    objects::Value& speed = count("speed");
    link(door, "Entered", "Value.add", &came.getObject()).with = "2";
    link(door, "Left", "Value.add", &went.getObject()).with = "1";
    Link& knock = link(ball, "Knocked", "Value.set", &speed.getObject());
    knock.with = "{speed}";
    knock.once = true;
    world.start();
    step(world, 150);
    CHECK(came.number == doctest::Approx(2.0));
    CHECK(went.number == doctest::Approx(1.0));
    CHECK(speed.number > 5.0);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("links are kept in scene files, and a copy or an instance of a prefab links its own parts")
{
    core::resetFailedAsserts();
    World world;
    GameObject& box = world.add("Box");
    Lever& lever = addOne<Lever>(world, "Lever", &box);
    Lamp& lamp = addOne<Lamp>(world, "Lamp", &box);
    Link& made = link(lever.getObject(), "TestPulled", "TestLamp.dim", &lamp.getObject());
    made.with = "{force}";
    made.onlyIf = "force";
    made.check = Link::Check::MORE_THAN;
    made.against = "1";
    made.every = 2;
    made.wait = 0.5f;
    const Data values = made.save();
    CHECK(values.get("from").getText() == "this object");
    CHECK(values.get("check").getText() == "is more than");
    CHECK(values.get("to").getText() == objects::writeId(lamp.getObject().getId()));

    const auto findLink = [](const World& in, const std::string& path) -> Link& { return *in.find(path)->get<Link>(); };
    world.copy(box).setName("Copy");
    CHECK(findLink(world, "Copy/Lever").findTarget() == world.find("Copy/Lamp"));
    CHECK(made.findTarget() == world.find("Box/Lamp"));
    World again;
    REQUIRE(again.load(world.save()).isOk());
    CHECK(findLink(again, "Box/Lever").save().write() == values.write());

    objects::setOpenScene(BOX, world.makePrefab(box));
    World level;
    level.addPrefab(BOX)->setName("One");
    level.addPrefab(BOX)->setName("Two");
    level.find("Two/Lever")->get<Link>()->every = 5;
    link(*level.find("Two/Lever"), "TestPulled", "TestLamp.flash", level.find("One/Lamp"));
    World loaded;
    REQUIRE(loaded.load(level.save()).isOk());
    CHECK(findLink(loaded, "One/Lever").findTarget() == loaded.find("One/Lamp"));
    CHECK(findLink(loaded, "One/Lever").every == 2);
    CHECK(findLink(loaded, "Two/Lever").findTarget() == loaded.find("Two/Lamp"));
    CHECK(findLink(loaded, "Two/Lever").every == 5);
    REQUIRE(objects::findComponent(*loaded.find("Two/Lever"), "Link:2") != nullptr);
    CHECK(objects::findComponent(*loaded.find("Two/Lever"), "Link:2")->as<Link>()->findTarget() == loaded.find("One/Lamp"));
    objects::setOpenScene(BOX, {});
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("links that two people added to the same object are both there once that's merged")
{
    core::resetFailedAsserts();
    World world;
    GameObject& lever = addOne<Lever>(world, "Lever").getObject();
    link(lever, "TestPulled", "turnOff");
    const Data base = world.save();
    const auto change = [&base](const std::string& does, int every)
    {
        World side;
        REQUIRE(side.load(base).isOk());
        GameObject& object = *side.find("Lever");
        link(object, "TestPulled", does);
        Link& first = *object.get<Link>();
        first.every = every;
        first.once = every == 1;
        return side.save();
    };
    const Data merged = objects::mergeScenes({ base, change("toggle", 3), change("remove", 1), "main", "other" }, [](const std::string&) { return Data(); });
    CHECK(objects::readConflicts(merged).list.empty());
    World after;
    REQUIRE(after.load(merged).isOk());
    const GameObject& object = *after.find("Lever");
    std::vector<std::string> does;
    for (const std::unique_ptr<Component>& pComponent : object.getComponents())
    {
        if (const Link* pLink = pComponent->as<Link>())
        {
            does.push_back(pLink->does);
        }
    }
    std::sort(does.begin(), does.end());
    CHECK((does == std::vector<std::string>{ "remove", "toggle", "turnOff" }));
    CHECK(object.get<Link>()->every == 3);
    CHECK(object.get<Link>()->once);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a link says what it does and what's wrong with it")
{
    core::resetFailedAsserts();
    World world;
    GameObject& lever = addOne<Lever>(world, "Lever").getObject();
    GameObject& lamp = addOne<Lamp>(world, "Lamp").getObject();
    Link& made = link(lever, "", "", &lamp);
    CHECK(made.findProblem() == "It has no event yet");
    made.event = "TestPulled";
    CHECK(made.findProblem() == "It has nothing to do yet");
    made.does = "TestLamp.dim";
    CHECK(made.findProblem() == "What TestLamp.dim is given has to be a number");
    made.with = "{force}";
    CHECK(made.findProblem().empty());
    CHECK(made.describe() == "When TestPulled, Lamp does TestLamp.dim with {force}");
    made.onlyIf = "force";
    made.check = Link::Check::AT_LEAST;
    made.against = "2";
    made.every = 3;
    made.once = true;
    made.wait = 1.5f;
    CHECK(made.describe() == "When TestPulled and force is at least 2, every 3 times, only once, 1.5 s later, Lamp does TestLamp.dim with {force}");
    made.does = "TestLamp.explode";
    CHECK(made.findProblem() == "Lamp can't do TestLamp.explode");
    made.event = "Clicked";
    CHECK(made.findProblem() == "Nothing on Lever tells of Clicked, so it has to be from another object or anyone");
    made.from = Link::From::ANOTHER;
    CHECK(made.findProblem() == "It has no object for the event to come from");
    made.sender = lamp;
    world.remove(lamp);
    CHECK(made.findProblem() == "The object the event comes from has gone");
    made.from = Link::From::ANYONE;
    CHECK(made.findProblem() == "The object that does it has gone");
    const std::vector<objects::Connection> all = objects::listAllTold();
    CHECK(std::any_of(all.begin(), all.end(), [](const objects::Connection& each) { return each.name == "Clicked"; }));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("an event that only has a name is announced and heard with no code at all")
{
    core::resetFailedAsserts();
    World world;
    Lever& lever = addOne<Lever>(world, "Lever");
    Lamp& lamp = addOne<Lamp>(world, "Lamp");
    Counter& counter = addOne<Counter>(world, "Counter");
    Link& opens = link(lever.getObject(), "TestPulled", "announce");
    CHECK(opens.findProblem() == "It has no event to announce yet");
    opens.with = "GateOpened";
    CHECK(opens.describe() == "When TestPulled, this announces GateOpened");
    CHECK(opens.findProblem().empty());
    Link& flashes = link(lamp.getObject(), "GateOpened", "TestLamp.flash");
    flashes.from = Link::From::ANYONE;
    CHECK(flashes.findProblem().empty());
    const std::vector<std::string> names = objects::listAnnounced(world);
    CHECK(names == std::vector<std::string>{ "GateOpened" });
    world.start();
    step(world);
    lever.pull(3);
    CHECK(lamp.flashes == 1);
    // One by the name of an event in code is that one, with its usual values
    CHECK(counter.pulls == 1);
    CHECK(world.act(lamp.getObject(), "announce", "TestPulled").getValue());
    CHECK(counter.pulls == 2);
    CHECK(lamp.flashes == 1); // As it's from the Lamp, and only the Lever's own is heard there
    world.stop();
    link(lamp.getObject(), "GateOpened", "announce").with = "GateOpened";
    lamp.getObject().get<Link>()->from = Link::From::ANYONE;
    CHECK_FALSE(lamp.getObject().getComponents().back()->as<Link>()->findProblem().empty());
    CHECK(core::getNumFailedAsserts() == 0);
}
