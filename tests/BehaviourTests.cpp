#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Bindings.h>
#include <objects/Body.h>
#include <objects/Bubble.h>
#include <objects/Canvas.h>
#include <objects/Character.h>
#include <objects/Checkpoint.h>
#include <objects/Cue.h>
#include <objects/Door.h>
#include <objects/Element.h>
#include <objects/Goal.h>
#include <objects/Health.h>
#include <objects/InputEvents.h>
#include <objects/Movers.h>
#include <objects/Patrol.h>
#include <objects/Pickup.h>
#include <objects/Shape.h>
#include <objects/Talker.h>
#include <objects/UsualEvents.h>
#include <objects/Walker.h>
#include <objects/World.h>

// What things do without a line of code: doors, pickups, enemies, people who talk, and winning
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::Door;
using objects::GameObject;
using objects::Health;
using objects::Pickup;
using objects::SeenFrom;
using objects::Shape;
using objects::Talker;
using objects::Usable;
using objects::Walker;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;

    // Which of the behaviours' events were told, in order
    class Listener : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestBehaviourListener";

        std::string heard;

        void connect(objects::Events& events) override
        {
            for (const std::string_view name : objects::getBehaviourEvents())
            {
                events.onNamed(name, std::nullopt, [this, name](const objects::Told& /*told*/) { heard += std::string(name) + " "; }, "Notes it");
            }
        }
        std::string take() { return std::exchange(heard, {}); }
    };
    const objects::AddComponent<Listener> LISTENER;

    // A long floor seen from the side, and someone on it
    struct Level
    {
        World world;
        engine::Bindings bindings;
        Listener* pHeard = nullptr;
        Walker* pWalker = nullptr;

        explicit Level(SeenFrom seenFrom = SeenFrom::SIDE)
        {
            core::resetFailedAsserts();
            world.setServices({ .pBindings = &bindings });
            pHeard = &world.add("Listener").add<Listener>();
            if (seenFrom != SeenFrom::ABOVE)
            {
                addBlock("Floor", { 0.0f, -0.5f, 0.0f }, { 60.0f, 1.0f, 60.0f }, seenFrom);
            }
            GameObject& person = world.add("Person");
            person.add<Character>().seenFrom = seenFrom;
            pWalker = &person.add<Walker>();
        }
        ~Level() { CHECK(core::getNumFailedAsserts() == 0); }
        Level(const Level&) = delete;
        Level& operator=(const Level&) = delete;

        void addBlock(const char* pName, Vector3 place, Vector3 size, SeenFrom seenFrom)
        {
            GameObject& block = world.add(pName);
            block.setPosition(place);
            Body& body = block.add<Body>();
            body.kind = Body::Kind::STILL;
            body.seenFrom = seenFrom;
            body.fits = false;
            body.size = size;
        }
        GameObject& addThing(const char* pName, Vector3 place, Vector3 size = { 0.5f, 0.5f, 0.5f })
        {
            GameObject& thing = world.add(pName);
            thing.setPosition(place);
            thing.setScale(size);
            thing.add<Shape>();
            return thing;
        }
        GameObject& getPerson() const { return pWalker->getObject(); }
        float getX() const { return getPerson().getWorldPosition().x; }
        void run(float seconds)
        {
            const int steps = (int)std::lround(seconds / STEP);
            for (int i = 0; i < steps; i++)
            {
                world.fixedUpdate(STEP);
                world.update(STEP, 1.0f);
            }
        }
        void walk(float way, float seconds)
        {
            pWalker->walk({ way, 0.0f });
            run(seconds);
            pWalker->walk({});
        }
        void put(Vector3 place)
        {
            getPerson().setWorldPosition(place);
            run(STEP * 3.0f);
        }
        void use()
        {
            objects::InputFrame frame;
            const std::vector<engine::Press> presses = { { .kind = engine::Press::Kind::KEY, .key = engine::Key::E } };
            frame.presses = presses;
            frame.isHeld = [](const engine::Press& /*press*/) { return false; };
            frame.pBindings = &bindings;
            world.tellInput(frame);
            frame.presses = {};
            world.tellInput(frame);
            run(STEP);
        }
        // Everything that's written on what's shown
        std::string read() const
        {
            std::string all;
            for (const GameObject* pObject : world.list())
            {
                const objects::Text* pText = pObject->get<objects::Text>();
                const objects::Canvas* pCanvas = nullptr;
                // Bounded: each step goes one further out
                for (const GameObject* pAt = pObject; pAt != nullptr && pCanvas == nullptr; pAt = pAt->getParent())
                {
                    pCanvas = pAt->get<objects::Canvas>();
                }
                if (pText != nullptr && pObject->isInUse() && pCanvas != nullptr && pCanvas->isShown && (pText->shownWhile.empty() || world.getValue(pText->shownWhile).getNumber() > 0.0))
                {
                    all += pText->text.empty() ? "" : pText->text + "|";
                }
            }
            return all;
        }
    };
}

TEST_CASE("a pickup is counted once by the player, shown, and gone after its sound")
{
    Level level;
    GameObject& coin = level.addThing("Coin", { 2.0f, 0.6f, 0.0f });
    coin.add<Pickup>();
    GameObject& second = level.addThing("Second", { 20.0f, 0.6f, 0.0f });
    second.add<Pickup>().worth = 4;
    level.world.start();
    level.run(0.1f);
    CHECK(level.world.getValue("coins").getNumber() == 0.0);
    CHECK(level.world.getValue("coins.full").getNumber() == 5.0);
    CHECK(level.read() == "Coins  {coins} / {coins.full}|");
    level.walk(1.0f, 1.5f);
    CHECK(level.world.getValue("coins").getNumber() == 1.0);
    CHECK(level.pHeard->take() == "PickedUp ");
    REQUIRE(level.world.find("Coin") != nullptr);
    CHECK_FALSE(coin.get<Shape>()->isOn());
    level.run(5.0f);
    CHECK(level.world.find("Coin") == nullptr);
    CHECK(level.world.find("Second") != nullptr);
    CHECK(level.world.getValue("coins").getNumber() == 1.0);
}

TEST_CASE("a pickup can come back, and one that heals stays for who needs none")
{
    Level level;
    Pickup& heart = level.addThing("Heart", { 0.0f, 0.6f, 0.0f }).add<Pickup>();
    heart.counts.clear();
    heart.heals = 1.0f;
    heart.comesBack = 1.0f;
    Health& health = level.getPerson().add<Health>();
    level.world.start();
    level.run(0.2f);
    CHECK_FALSE(heart.isTaken());
    CHECK(health.hurt(2.0f));
    CHECK(level.world.getValue("health").getNumber() == 1.0);
    level.run(0.1f);
    CHECK(heart.isTaken());
    CHECK(health.getLeft() == 2.0f);
    level.run(1.2f);
    CHECK(health.isFull());
    CHECK(level.pHeard->take() == "Hurt Healed PickedUp Healed PickedUp ");
}

TEST_CASE("a door opens for who's near and shuts behind them, and stands still in between")
{
    Level level;
    GameObject& object = level.addThing("Door", { 4.0f, 1.0f, 0.0f }, { 0.3f, 2.0f, 1.0f });
    object.add<Body>().kind = Body::Kind::STILL;
    object.get<Body>()->seenFrom = SeenFrom::SIDE;
    Door& door = object.add<Door>();
    level.world.start();
    level.run(0.5f);
    CHECK_FALSE(door.isOpen());
    CHECK(object.getPosition().y == doctest::Approx(1.0f));
    level.walk(1.0f, 4.0f);
    CHECK(level.getX() > 6.0f); // So it was out of the way
    CHECK_FALSE(door.isOpen());
    CHECK(level.pHeard->take() == "Opened Closed ");
    level.run(1.0f);
    CHECK(object.getPosition().y == doctest::Approx(1.0f));
}

TEST_CASE("a door with a lock says what it needs, takes it once, and stays unlocked")
{
    Level level;
    GameObject& object = level.addThing("Door", { 4.0f, 1.0f, 0.0f }, { 0.3f, 2.0f, 1.0f });
    object.add<Body>().kind = Body::Kind::STILL;
    object.get<Body>()->seenFrom = SeenFrom::SIDE;
    Door& door = object.add<Door>();
    door.starts = Usable::Starts::USED;
    door.need.name = "key";
    level.addThing("Key", { -3.0f, 0.6f, 0.0f }).add<Pickup>().counts = "key";
    level.world.start();
    level.run(0.1f);
    CHECK(level.read().empty()); // The only key there is isn't given away
    level.walk(1.0f, 3.0f);
    CHECK(level.getX() < 4.0f);
    CHECK(level.read() == "0 / 1 key|");
    level.use();
    level.use();
    CHECK(level.pHeard->take() == "Refused ");
    CHECK_FALSE(door.isOpen());
    level.put({ -3.0f, 0.0f, 0.0f });
    CHECK(level.world.getValue("key").getNumber() == 1.0);
    level.put({ 3.2f, 0.0f, 0.0f });
    CHECK(level.read().find("E   Open|") != std::string::npos);
    level.use();
    CHECK(door.isOpen());
    CHECK(level.world.getValue("key").getNumber() == 0.0);
    level.put({ -3.0f, 0.0f, 0.0f });
    CHECK_FALSE(door.isOpen());
    level.put({ 3.2f, 0.0f, 0.0f });
    level.use();
    CHECK(door.isOpen());
    CHECK(level.pHeard->take() == "PickedUp Opened Closed Opened ");
}

TEST_CASE("a door swings about its side, and only the nearest of what can be used is")
{
    Level level;
    GameObject& object = level.addThing("Door", { 2.0f, 1.0f, 0.0f }, { 1.0f, 2.0f, 0.1f });
    Door& door = object.add<Door>();
    door.starts = Usable::Starts::USED;
    door.way = Door::Way::SWINGS;
    door.angle = 90.0f;
    Door& further = level.addThing("Further", { 3.4f, 1.0f, 0.0f }, { 1.0f, 2.0f, 0.1f }).add<Door>();
    further.starts = Usable::Starts::USED;
    further.reach = 5.0f;
    level.world.start();
    level.put({ 1.4f, 0.0f, 0.0f });
    level.use();
    level.run(1.0f);
    CHECK(door.isOpen());
    CHECK_FALSE(further.isOpen());
    const Vector3 place = object.getPosition();
    CHECK(place.x == doctest::Approx(1.5f).epsilon(0.01));
    CHECK(std::abs(place.z) == doctest::Approx(0.5f).epsilon(0.01));
    level.use();
    CHECK_FALSE(door.isOpen()); // Used again
}

TEST_CASE("what hurts takes health, waits a moment, pushes, and at none they're back where they started")
{
    Level level;
    Health& health = level.getPerson().add<Health>();
    health.most = 2.0f;
    GameObject& spikes = level.addThing("Spikes", { 3.0f, 0.25f, 0.0f }, { 1.0f, 0.5f, 1.0f });
    spikes.add<objects::Harm>();
    level.world.start();
    level.run(0.1f);
    CHECK(level.read() == "Health  {health} / {health.full}|");
    level.pWalker->walk({ 1.0f, 0.0f });
    level.run(1.3f);
    CHECK(health.getLeft() == 1.0f);
    level.pWalker->walk({});
    level.run(0.3f);
    CHECK(level.getX() < 2.4f);
    CHECK(health.isSafe());
    level.run(1.0f);
    CHECK_FALSE(health.isSafe());
    level.walk(1.0f, 0.6f);
    CHECK(health.getLeft() == 0.0f);
    CHECK_FALSE(level.pWalker->isListening);
    level.run(0.8f);
    CHECK(level.getX() == doctest::Approx(0.0f).epsilon(0.05));
    CHECK(health.isFull());
    CHECK(level.pWalker->isListening);
    CHECK(level.pHeard->take() == "Hurt Hurt Died ");
}

TEST_CASE("a checkpoint is where they go back to, and only the last of them is lit")
{
    Level level;
    GameObject& first = level.addThing("First", { 2.0f, 0.5f, 0.0f }, { 0.2f, 1.0f, 0.2f });
    GameObject& second = level.addThing("Second", { 5.0f, 0.5f, 0.0f }, { 0.2f, 1.0f, 0.2f });
    first.add<objects::Checkpoint>();
    second.add<objects::Checkpoint>();
    level.addThing("Spikes", { 8.0f, 0.25f, 0.0f }, { 1.0f, 0.5f, 1.0f }).add<objects::Harm>();
    level.world.start();
    level.walk(1.0f, 1.0f);
    CHECK(first.get<objects::Checkpoint>()->isLast());
    level.walk(1.0f, 1.4f);
    CHECK_FALSE(first.get<objects::Checkpoint>()->isLast());
    CHECK(first.get<Shape>()->glow.r == 0);
    CHECK(second.get<Shape>()->glow.b == 255);
    CHECK(level.pHeard->take() == "Remembered Remembered ");
    level.put({ 8.0f, 0.0f, 0.0f }); // Without Health one touch is the end of them
    CHECK(level.getX() == doctest::Approx(5.0f).epsilon(0.02));
}

TEST_CASE("someone on patrol goes there and back, turns at an edge, and goes after who they see")
{
    Level level;
    GameObject& guard = level.world.add("Guard");
    guard.setPosition({ 10.0f, 0.0f, 0.0f });
    guard.add<Character>().seenFrom = SeenFrom::SIDE;
    objects::Patrol& patrol = guard.add<objects::Patrol>();
    patrol.travel = { 2.0f, 0.0f, 0.0f };
    patrol.wait = 0.2f;
    patrol.sees = 5.0f;
    level.world.start();
    float least = 100.0f;
    float most = -100.0f;
    for (int i = 0; i < 30; i++)
    {
        level.run(0.1f);
        least = std::min(least, guard.getPosition().x);
        most = std::max(most, guard.getPosition().x);
    }
    CHECK(most == doctest::Approx(12.0f).epsilon(0.03));
    CHECK(least == doctest::Approx(10.0f).epsilon(0.03));
    CHECK_FALSE(patrol.isChasing());
    level.put({ 7.0f, 0.0f, 0.0f });
    CHECK(patrol.isChasing());
    level.run(0.5f);
    CHECK(guard.getPosition().x < 10.5f);
    level.put({ -20.0f, 0.0f, 0.0f });
    CHECK_FALSE(patrol.isChasing());
    CHECK(level.pHeard->take() == "Noticed LostSight ");
}

TEST_CASE("someone on patrol turns back rather than walk off an edge")
{
    Level level;
    level.addBlock("Ledge", { 40.0f, 3.0f, 0.0f }, { 4.0f, 1.0f, 4.0f }, SeenFrom::SIDE);
    GameObject& guard = level.world.add("Guard");
    guard.setPosition({ 40.0f, 3.5f, 0.0f });
    guard.add<Character>().seenFrom = SeenFrom::SIDE;
    Walker& walker = guard.add<Walker>();
    walker.isListening = false;
    walker.view = Walker::View::STAYS;
    guard.add<objects::Patrol>().travel = { 10.0f, 0.0f, 0.0f };
    level.world.start();
    float most = -100.0f;
    for (int i = 0; i < 60; i++)
    {
        level.run(0.1f);
        most = std::max(most, guard.getPosition().x);
        CHECK(guard.getPosition().y > 3.0f);
    }
    CHECK(most > 41.0f);
    CHECK(level.getX() == doctest::Approx(0.0f)); // Whoever is played isn't led along
}

TEST_CASE("an enemy that's landed on is hurt in place of whoever lands, and goes away at none")
{
    Level level;
    GameObject& enemy = level.addThing("Enemy", { 0.0f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f });
    Health& health = enemy.add<Health>();
    health.most = 1.0f;
    health.isHurtFromAbove = true;
    enemy.add<objects::Harm>();
    Health& own = level.getPerson().add<Health>();
    level.getPerson().setPosition({ 0.0f, 3.0f, 0.0f });
    level.world.start();
    level.run(1.0f);
    CHECK(health.getLeft() == 0.0f);
    CHECK(own.isFull());
    CHECK(level.pHeard->take() == "Hurt Died ");
    level.run(6.0f);
    CHECK(level.world.find("Enemy") == nullptr);
    CHECK(own.isFull());
}

TEST_CASE("a move or an event is what sets off harm, to others only when it says so")
{
    Level level;
    objects::Harm& sword = level.world.add("Sword", &level.getPerson()).add<objects::Harm>();
    sword.whom = objects::Harm::Whom::OTHERS;
    sword.reach = 1.0f;
    sword.when = "Clicked";
    Health& crate = level.addThing("Crate", { 1.0f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f }).add<Health>();
    Health& far = level.addThing("Far", { 6.0f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f }).add<Health>();
    level.world.start();
    level.run(0.5f);
    CHECK(crate.isFull());
    sword.strike();
    CHECK(crate.getLeft() == 2.0f);
    CHECK(far.isFull());
}

TEST_CASE("someone says their lines, wants something, and gives something for it")
{
    Level level;
    Talker& talker = level.addThing("Villager", { 2.0f, 0.9f, 0.0f }, { 0.5f, 1.8f, 0.5f }).add<Talker>();
    talker.says = { "Hello.", "Bring me mushrooms!" };
    talker.need = { .name = "mushrooms", .amount = 2 };
    talker.gives = "key";
    talker.thanks = { "Here you go." };
    level.addThing("One", { -3.0f, 0.6f, 0.0f }).add<Pickup>().counts = "mushrooms";
    level.addThing("Two", { -3.0f, 0.6f, 0.0f }).add<Pickup>().counts = "mushrooms";
    level.world.start();
    level.put({ 1.0f, 0.0f, 0.0f });
    CHECK(level.read().find("E   Talk|") != std::string::npos);
    level.use();
    CHECK(level.read().find("Hello.|E|") != std::string::npos);
    level.use();
    CHECK(level.read().find("Bring me mushrooms!|0 / 2 mushrooms   E|") != std::string::npos);
    level.use();
    CHECK_FALSE(talker.isTalking());
    CHECK(level.world.getValue("key").getNumber() == 0.0);
    level.put({ -3.0f, 0.0f, 0.0f });
    level.put({ 1.0f, 0.0f, 0.0f });
    CHECK(level.pHeard->take() == "Said Said PickedUp PickedUp ");
    level.use();
    CHECK(level.read().find("Here you go.|") != std::string::npos);
    CHECK(talker.hasAgreed());
    CHECK(level.world.getValue("key").getNumber() == 1.0);
    CHECK(level.world.getValue("mushrooms").getNumber() == 0.0);
    level.use();
    level.use(); // And only once
    CHECK(level.world.getValue("key").getNumber() == 1.0);
    CHECK(level.pHeard->take() == "Agreed Said Said ");
}

TEST_CASE("the goal waits for what it needs, and is won once with a menu that stops everything else")
{
    Level level;
    objects::Goal& goal = level.addThing("Flag", { 2.0f, 1.0f, 0.0f }, { 0.5f, 2.0f, 0.5f }).add<objects::Goal>();
    goal.need = { .name = "coins", .amount = 1, .isTaken = false };
    goal.goesTo = "assets/next.scene";
    level.addThing("Coin", { -3.0f, 0.6f, 0.0f }).add<Pickup>();
    level.world.start();
    level.put({ 2.0f, 0.0f, 0.0f });
    CHECK_FALSE(goal.isWon());
    CHECK(level.read().find("0 / 1 coins|") != std::string::npos);
    level.put({ -3.0f, 0.0f, 0.0f });
    level.put({ 2.0f, 0.0f, 0.0f });
    CHECK(goal.isWon());
    CHECK(level.read().find("You did it!|") != std::string::npos);
    CHECK(level.world.find("Next") != nullptr);
    CHECK(level.world.getValue("coins").getNumber() == 1.0);
    goal.win();
    CHECK(level.pHeard->take() == "Refused PickedUp Won ");
}

TEST_CASE("a lift goes there and back until it's told to stop, and a sound goes off with what happens")
{
    Level level;
    GameObject& lift = level.addThing("Lift", { 5.0f, 0.0f, 0.0f });
    objects::Mover& mover = lift.add<objects::Mover>();
    mover.seconds = 1.0f;
    mover.wait = 0.5f;
    level.addThing("Fan", { 7.0f, 1.0f, 0.0f }).add<objects::Spinner>().speed = { 0.0f, 90.0f, 0.0f };
    GameObject& coin = level.addThing("Coin", { 0.0f, 0.6f, 0.0f });
    coin.add<Pickup>();
    const std::vector<std::string> cues = objects::listCues(coin);
    CHECK(std::find(cues.begin(), cues.end(), "PickedUp") != cues.end());
    level.world.start();
    level.run(1.2f);
    CHECK(lift.getPosition().y == doctest::Approx(3.0f));
    CHECK(level.world.find("Fan")->getAngles().y == doctest::Approx(108.0f).epsilon(0.03));
    level.run(0.8f);
    mover.isGoing = false;
    const float stopped = lift.getPosition().y;
    CHECK(stopped < 3.0f);
    level.run(1.0f);
    CHECK(lift.getPosition().y == stopped);
}

TEST_CASE("long words are split into lines, but never inside one")
{
    using Lines = std::vector<std::string>;
    CHECK(objects::Bubble::split("Bring me three mushrooms", 10) == Lines{ "Bring me", "three", "mushrooms" });
    CHECK(objects::Bubble::split("One\ntwo", 10) == Lines{ "One", "two" });
    CHECK(objects::Bubble::split("Extraordinarily so", 5) == Lines{ "Extraordinarily", "so" });
    CHECK(objects::Bubble::split("@shop.hello there it is", 5) == Lines{ "@shop.hello there it is" });
    CHECK(objects::Bubble::split("", 5).empty());
}

TEST_CASE("it's all the same seen from above, where nobody lands on anything")
{
    Level level(SeenFrom::ABOVE);
    level.addThing("Coin", { 0.0f, 2.0f, 0.0f }).add<Pickup>().bobs = 0.0f;
    Door& door = level.addThing("Door", { 0.0f, 5.0f, 0.0f }, { 1.0f, 0.3f, 1.0f }).add<Door>();
    level.world.start();
    level.run(0.1f);
    level.pWalker->walk({ 0.0f, -1.0f });
    level.run(1.4f);
    CHECK(level.getPerson().getPosition().y > 2.0f);
    CHECK(level.world.getValue("coins").getNumber() == 1.0);
    level.run(0.4f);
    CHECK(door.isOpen());
}
