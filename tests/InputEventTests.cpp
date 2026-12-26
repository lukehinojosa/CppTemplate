#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <string>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <engine/Bindings.h>
#include <objects/Actions.h>
#include <objects/InputEvents.h>
#include <objects/Link.h>
#include <objects/UsualEvents.h>
#include <objects/World.h>

// What the player presses, as events that any component or link can hear
using engine::Key;
using engine::Press;
using objects::Component;
using objects::GameObject;
using objects::InputFrame;
using objects::Link;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;

    class Listener : public Component
    {
    public:
        static constexpr const char* TYPE = "TestInputListener";

        std::string heard;

        void connect(objects::Events& events) override
        {
            events.on<objects::KeyPressed>([this](const objects::KeyPressed& pressed) { heard += "+" + engine::keyName(pressed.key) + " "; });
            events.on<objects::KeyReleased>([this](const objects::KeyReleased& released) { heard += "-" + engine::keyName(released.key) + " "; });
            events.on<objects::MousePressed>([this](const objects::MousePressed& pressed) { heard += "mouse " + std::to_string((int)pressed.button) + " at " + std::to_string((int)pressed.position.x) + " "; });
            events.on<objects::MouseReleased>([this]() { heard += "mouse up "; });
            events.on<objects::GamepadPressed>([this](const objects::GamepadPressed& pressed) { heard += "+" + engine::padButtonName(pressed.button) + std::to_string(pressed.gamepad) + " "; });
            events.on<objects::GamepadReleased>([this](const objects::GamepadReleased& released) { heard += "-" + engine::padButtonName(released.button) + std::to_string(released.gamepad) + " "; });
            events.on<objects::GamepadConnected>([this](const objects::GamepadConnected& connected) { heard += "in" + std::to_string(connected.gamepad) + " "; });
            events.on<objects::GamepadDisconnected>([this](const objects::GamepadDisconnected& gone) { heard += "out" + std::to_string(gone.gamepad) + " "; });
        }
    };
    const objects::AddComponent<Listener> LISTENER;

    class ControlListener : public Component
    {
    public:
        static constexpr const char* TYPE = "TestControlListener";

        std::string heard;

        void connect(objects::Events& events) override
        {
            events.on<objects::ControlPressed>([this](const objects::ControlPressed& pressed) { heard += "+" + pressed.control + std::to_string(pressed.gamepad) + " "; });
            events.on<objects::ControlReleased>([this](const objects::ControlReleased& released) { heard += "-" + released.control + std::to_string(released.gamepad) + " "; });
        }
    };
    const objects::AddComponent<ControlListener> CONTROL_LISTENER;

    class Door : public Component
    {
    public:
        static constexpr const char* TYPE = "TestInputDoor";

        int opened = 0;
        std::string said;

        void connect(objects::Events& events) override
        {
            events.can("open", [this]() { opened++; });
            events.can<std::string>("say", [this](const std::string& what) { said += what + ";"; });
        }
    };
    const objects::AddComponent<Door> DOOR;

    Press key(Key which)
    {
        return { .kind = Press::Kind::KEY, .key = which };
    }

    // One frame, with these going down in it and those still being down
    void press(World& world, const std::vector<Press>& presses, bool areHeld = true, bool isTaken = false, const std::vector<int>& gamepads = {})
    {
        InputFrame frame;
        frame.presses = presses;
        frame.isHeld = [areHeld](const Press& /*press*/) { return areHeld; };
        frame.gamepads = gamepads;
        frame.isTaken = isTaken;
        world.tellInput(frame);
    }

    std::string takeHeard(Listener& listener)
    {
        return std::exchange(listener.heard, {});
    }
}

TEST_CASE("components hear of keys, the mouse and gamepads, and each that went down comes up once")
{
    core::resetFailedAsserts();
    World world;
    Listener& listener = world.add("Listener").add<Listener>();
    press(world, { key(Key::E) });
    CHECK(listener.heard.empty()); // It isn't playing yet
    world.start();
    world.fixedUpdate(STEP);
    press(world, { key(Key::E), key(Key::SPACE) });
    CHECK(takeHeard(listener) == "+E +Space ");
    press(world, {});
    CHECK(takeHeard(listener).empty());
    press(world, {}, false);
    CHECK(takeHeard(listener) == "-E -Space ");
    press(world, {}, false);
    CHECK(takeHeard(listener).empty());
    press(world, { key(Key::E) }, false); // Down and up within a frame
    press(world, { key(Key::E) }, true); // The same, and down again
    press(world, {}, false);
    CHECK(takeHeard(listener) == "+E -E +E -E ");
    press(world, { { .kind = Press::Kind::MOUSE, .mouseButton = engine::MouseButton::RIGHT, .position = { 40.0f, 5.0f } } });
    press(world, {}, false);
    CHECK(takeHeard(listener) == "mouse 1 at 40 mouse up ");
    const Press button = { .kind = Press::Kind::PAD, .padButton = engine::PadButton::FACE_DOWN, .pad = 2 };
    press(world, { button }, true, false, { 0, 2 });
    CHECK(takeHeard(listener) == "in0 in2 +A2 ");
    press(world, {}, false, false, { 0 });
    CHECK(takeHeard(listener) == "out2 -A2 ");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("nothing is pressed while a menu or a text box has the keys, but what was down still comes up")
{
    core::resetFailedAsserts();
    World world;
    Listener& listener = world.add("Listener").add<Listener>();
    world.start();
    world.fixedUpdate(STEP);
    press(world, { key(Key::W) });
    press(world, { key(Key::E) }, true, true);
    CHECK(takeHeard(listener) == "+W ");
    press(world, {}, false, true);
    CHECK(takeHeard(listener) == "-W ");
    press(world, {}, true, false);
    CHECK(takeHeard(listener).empty()); // As E never went down for the game
    world.stop();
    world.start();
    world.fixedUpdate(STEP);
    press(world, {}, false);
    CHECK(takeHeard(listener).empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the scene on top hears the player as well as the Global one")
{
    core::resetFailedAsserts();
    World global;
    World level;
    level.setGlobal(&global);
    Listener& above = global.add("Above").add<Listener>();
    Listener& below = level.add("Below").add<Listener>();
    global.start();
    level.start();
    global.fixedUpdate(STEP);
    level.fixedUpdate(STEP);
    press(global, { key(Key::E) });
    CHECK(above.heard == "+E ");
    CHECK(below.heard == "+E ");
    level.stop();
    global.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a link does something about a key, whichever object it's from")
{
    core::resetFailedAsserts();
    World world;
    GameObject& object = world.add("Door");
    Door& door = object.add<Door>();
    Link& link = object.add<Link>();
    link.event = "KeyPressed";
    link.does = "TestInputDoor.open";
    link.onlyIf = "key";
    CHECK(link.findProblem() == "The key of KeyPressed is never \"yes\"");
    link.against = "E";
    CHECK(link.findProblem().empty());
    CHECK(link.describe() == "When KeyPressed and key is E, this does TestInputDoor.open");
    CHECK(link.findFrom() == Link::From::ANYONE);
    Link& other = object.add<Link>();
    other.event = "GamepadPressed";
    other.does = "TestInputDoor.say";
    other.with = "{button}";
    CHECK(other.findProblem().empty());
    world.start();
    world.fixedUpdate(STEP);
    press(world, { key(Key::F), key(Key::E), { .kind = Press::Kind::PAD, .padButton = engine::PadButton::RIGHT_BUMPER, .pad = 0 } });
    CHECK(door.opened == 1);
    CHECK(door.said == "RB;");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a key turns the object its link is on off and on again, but no others there go on")
{
    core::resetFailedAsserts();
    World world;
    GameObject& group = world.add("Group");
    GameObject& object = world.add("Lamp", &group);
    Door& door = object.add<Door>();
    Link& toggle = object.add<Link>();
    toggle.event = "KeyPressed";
    toggle.does = "toggle";
    Link& open = object.add<Link>();
    open.event = "KeyPressed";
    open.does = "TestInputDoor.open";
    object.setActive(false); // From the start, so even that link has to start by itself
    world.start();
    world.fixedUpdate(STEP);
    press(world, { key(Key::E) });
    CHECK(object.isActive());
    CHECK(door.opened == 0);
    world.fixedUpdate(STEP);
    press(world, { key(Key::E) });
    CHECK_FALSE(object.isActive());
    press(world, { key(Key::E) });
    CHECK(object.isActive());
    group.setActive(false);
    press(world, { key(Key::E) });
    CHECK(object.isActive()); // As all of it is off
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a link's values say what there is to press")
{
    Link link;
    link.event = "KeyPressed";
    link.onlyIf = "key";
    objects::Properties values;
    link.visit(values);
    const auto find = [&values](std::string_view name) -> const objects::Property&
    {
        const auto it = std::find_if(values.getAll().begin(), values.getAll().end(), [name](const objects::Property& each) { return each.name == name; });
        REQUIRE(it != values.getAll().end());
        return *it;
    };
    const std::vector<std::string> keys = find("against").hints.suggest();
    for (const char* pKey : { "E", "Space", "Left", "F1" })
    {
        CAPTURE(pKey);
        CHECK(std::find(keys.begin(), keys.end(), pKey) != keys.end());
    }
    CHECK(std::find(keys.begin(), keys.end(), "?") == keys.end());
    CHECK_FALSE(find("from").hints.isUsed);
    CHECK_FALSE(find("sender").hints.isUsed);
    const std::vector<std::string> events = find("event").hints.suggest();
    CHECK(std::find(events.begin(), events.end(), "GamepadPressed") != events.end());
}

TEST_CASE("every event of the player is known by its name, with what it carries as text")
{
    const std::vector<objects::Connection> all = objects::listInputEvents();
    CHECK(all.size() == 10);
    CHECK(objects::isInputEvent("KeyPressed"));
    CHECK_FALSE(objects::isInputEvent("Clicked"));
    CHECK(objects::isUsualEvent("KeyPressed"));
    for (const objects::Connection& each : all)
    {
        const std::string name(each.name);
        CAPTURE(name);
        REQUIRE(each.make != nullptr);
        const objects::Told told = each.make();
        const core::Data saved = told.save(told.pEvent);
        for (const objects::Property& value : each.values)
        {
            CHECK(saved.has(value.name));
        }
    }
    objects::KeyPressed pressed;
    objects::Properties values;
    pressed.visit(values);
    values.getAll().front().write(core::Data("F1"));
    CHECK(pressed.key == Key::F1);
    values.getAll().front().write(core::Data("nothing like it"));
    CHECK(pressed.key == Key::F1);
    CHECK(values.getAll().front().read().getText() == "F1");
}

TEST_CASE("a control is heard of by its name, whatever it's on, and comes up with the last of that")
{
    core::resetFailedAsserts();
    engine::Bindings bindings;
    bindings.bind("jump", { Key::SPACE, Key::W, Key::MOUSE_RIGHT }, { engine::PadButton::FACE_DOWN });
    bindings.bind("wave", { Key::E });
    World world;
    world.setServices({ .pBindings = &bindings });
    ControlListener& listener = world.add("Listener").add<ControlListener>();
    world.start();
    world.fixedUpdate(STEP);
    const auto frame = [&world, &bindings](const std::vector<Press>& presses, const std::vector<Key>& held, bool isTaken = false)
    {
        InputFrame input;
        input.presses = presses;
        input.isHeld = [&held](const Press& press) { return std::find(held.begin(), held.end(), press.key) != held.end(); };
        input.isTaken = isTaken;
        input.pBindings = &bindings;
        world.tellInput(input);
    };
    frame({ key(Key::SPACE) }, {});
    frame({ key(Key::W) }, { Key::SPACE });
    CHECK(std::exchange(listener.heard, {}) == "+jump-1 ");
    frame({}, { Key::W });
    CHECK(listener.heard.empty());
    bindings.change("jump", Key::UP, 1); // While it's down
    frame({}, {});
    CHECK(std::exchange(listener.heard, {}) == "-jump-1 ");
    frame({ key(Key::W) }, {});
    frame({ { .kind = Press::Kind::MOUSE, .mouseButton = engine::MouseButton::RIGHT } }, {});
    frame({ { .kind = Press::Kind::PAD, .padButton = engine::PadButton::FACE_DOWN, .pad = 1 } }, {});
    CHECK(std::exchange(listener.heard, {}) == "+jump-1 -jump-1 +jump1 ");
    frame({}, {});
    CHECK(std::exchange(listener.heard, {}) == "-jump1 ");

    // On the screen, or while a menu has it
    bindings.setHeld("wave", true);
    frame({}, {});
    frame({ key(Key::E) }, {});
    frame({}, {});
    CHECK(std::exchange(listener.heard, {}) == "+wave-1 ");
    bindings.setHeld("wave", false);
    frame({}, {});
    CHECK(std::exchange(listener.heard, {}) == "-wave-1 ");
    bindings.setHeld("wave", true);
    frame({ key(Key::SPACE) }, {}, true);
    frame({}, {}); // The menu closed with it still held
    bindings.setHeld("wave", false);
    frame({}, {});
    CHECK(listener.heard.empty());
    bindings.listen("wave", engine::ControlKind::KEY);
    frame({ key(Key::SPACE) }, {});
    CHECK(listener.heard.empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a link follows a control to another key, and knows which controls there are")
{
    core::resetFailedAsserts();
    engine::Bindings bindings;
    bindings.bind("open", { Key::E });
    World world;
    world.setServices({ .pBindings = &bindings });
    GameObject& object = world.add("Door");
    Door& door = object.add<Door>();
    Link& link = object.add<Link>();
    link.event = "ControlPressed";
    link.onlyIf = "control";
    link.against = "open";
    link.does = "TestInputDoor.open";
    CHECK(link.findProblem().empty());
    CHECK(world.listControls() == std::vector<std::string>{ "open" });
    CHECK(link.describe().find(" and control is open") != std::string::npos);
    link.against = "opne";
    CHECK(link.findProblem() == "The control of ControlPressed is never \"opne\"");
    link.against = "open";
    world.start();
    world.fixedUpdate(STEP);
    const auto pressKey = [&world, &bindings](Key which)
    {
        const std::vector<Press> presses = { key(which) };
        InputFrame input;
        input.presses = presses;
        input.isHeld = [](const Press& /*press*/) { return false; };
        input.pBindings = &bindings;
        world.tellInput(input);
    };
    pressKey(Key::E);
    CHECK(door.opened == 1);
    bindings.change("open", Key::Q);
    pressKey(Key::E);
    CHECK(door.opened == 1);
    pressKey(Key::Q);
    CHECK(door.opened == 2);
    CHECK(core::getNumFailedAsserts() == 0);
}
