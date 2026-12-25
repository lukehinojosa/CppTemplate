#include <doctest/doctest.h>

#include <memory>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/SavedValues.h>
#include <objects/Value.h>
#include <objects/World.h>

// What components publish by name, for anything to show and to keep between runs
using core::Data;
using objects::GameObject;
using objects::Value;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;

    enum class Mood
    {
        CALM,
        ANGRY
    };

    class Fighter : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestFighter";

        std::string shownAs = "health";
        int health = 40;
        int most = 50;
        float speed = 1.26f;
        Mood mood = Mood::CALM;
        bool isSaved = false;
        int healthAtStart = 0;
        int changes = 0;

        void visit(objects::Properties& values) override { values("health", health); }
        void publish(objects::NamedValues& values) override
        {
            values(shownAs, health, { .help = "Until it falls", .full = (double)most, .isSaved = isSaved });
            values("speed", speed);
            values("mood", mood, { .choices = { "calm", "angry" } });
        }
        void onStart() override { healthAtStart = health; }
        void onStop() override { health = -1; }
        void onChanged() override { changes++; }
    };
    const objects::AddComponent<Fighter> FIGHTER;

    // Looks for the others' as it starts
    class Watcher : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestWatcher";

        std::int64_t seen = 0;
        void onStart() override { seen = getWorld().getValue("health").getWhole(); }
    };
    const objects::AddComponent<Watcher> WATCHER;

    template<typename T> T& addOne(World& world, const std::string& name) { return *static_cast<T*>(world.add(name).add(T::TYPE)); }

    // Long enough for what's saved to have been looked at
    void play(World& world)
    {
        for (int i = 0; i < 20; i++)
        {
            world.fixedUpdate(STEP);
            world.update(STEP, 1.0f);
        }
    }

    World& prepare(World& world, engine::SavedValues& saved)
    {
        world.setServices({ .pSaved = &saved });
        return world;
    }
}

TEST_CASE("a value is found by its name while something that's in use publishes it")
{
    core::resetFailedAsserts();
    World world;
    Watcher& watcher = addOne<Watcher>(world, "Watcher"); // Before what it looks for
    Fighter& player = addOne<Fighter>(world, "Player");
    CHECK_FALSE(world.findValue("health").has_value()); // Not until it plays
    world.start();
    world.fixedUpdate(STEP);
    CHECK(watcher.seen == 40);
    CHECK(world.getValue("health").getWhole() == 40);
    CHECK(world.findValue("health")->getShare() == doctest::Approx(0.8f));
    CHECK(world.findValue("speed")->getShare() == 0.0f);
    CHECK(world.getValue("mood").getText() == "calm");
    CHECK(world.getValue("nothing").isNothing());
    player.getObject().setActive(false);
    CHECK_FALSE(world.findValue("health").has_value());
    CHECK_FALSE(world.setValue("health", Data(3)));
    player.getObject().setActive(true);
    CHECK(world.setValue("health", Data(3)));
    CHECK(world.setValue("mood", Data("angry")));
    CHECK(player.health == 3);
    CHECK(player.mood == Mood::ANGRY);
    CHECK(player.changes == 2);
    CHECK_FALSE(world.setValue("health", Data("three")));
    CHECK_FALSE(world.setValue("mood", Data("bored")));
    world.remove(player.getObject());
    CHECK_FALSE(world.findValue("health").has_value());
    // One that's made while it plays is there as well
    addOne<Fighter>(world, "Next").health = 7;
    world.fixedUpdate(STEP);
    CHECK(world.getValue("health").getWhole() == 7);
    world.stop();
    CHECK_FALSE(world.findValue("health").has_value());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("text is filled in with values, or is nothing when one isn't there")
{
    core::resetFailedAsserts();
    World world;
    Fighter& player = addOne<Fighter>(world, "Player");
    Value& name = addOne<Value>(world, "Name");
    name.name = "who";
    name.kind = Value::Kind::TEXT;
    name.text = "Ann {health}";
    world.start();
    world.fixedUpdate(STEP);
    CHECK(world.fillText("{health} / {health.full}") == "40 / 50");
    CHECK(world.fillText("At {speed:1} m/s, or {speed}, or {speed:0}") == "At 1.3 m/s, or 1.26, or 1");
    CHECK(world.fillText("{who} is {mood}") == "Ann {health} is calm"); // What a value has in it isn't filled in
    CHECK(world.fillText("Just text") == "Just text");
    CHECK(world.getValue("health.full").getNumber() == 50.0);
    CHECK(world.getValue("coins.full").isNothing());
    CHECK(world.fillText("") == "");
    CHECK(world.fillText("{health} {") == "40 {");
    CHECK_FALSE(world.fillText("{health} {coins}").has_value());
    CHECK_FALSE(world.fillText("{}").has_value());
    player.setOn(false);
    CHECK_FALSE(world.fillText("{health}").has_value());
    CHECK(objects::showValue(Data(true)) == "yes");
    CHECK(objects::showValue(Data(1234567.0)) == "1234567");
    CHECK(objects::showValue(Data(5), 2) == "5.00");
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what's saved is put back before anything starts")
{
    core::resetFailedAsserts();
    engine::SavedValues saved;
    {
        World world;
        Fighter& player = addOne<Fighter>(prepare(world, saved), "Player");
        player.isSaved = true;
        Value& best = addOne<Value>(world, "Best");
        best.name = "best";
        best.isSaved = true;
        world.start();
        play(world);
        CHECK(saved.get("health").getWhole() == 40);
        CHECK_FALSE(saved.getAll().has("speed"));
        player.health = 12;
        CHECK(world.setValue("best", Data(9)));
        CHECK(saved.get("best").getNumber() == 9.0); // At once
        CHECK(saved.get("health").getWhole() == 40);
        world.stop(); // Where it's kept as it was before onStop()
        CHECK(player.health == -1);
        CHECK(saved.get("health").getWhole() == 12);
    }
    {
        World world;
        Fighter& player = addOne<Fighter>(prepare(world, saved), "Player");
        player.isSaved = true;
        Fighter& other = addOne<Fighter>(world, "Other"); // The first is the one that counts
        other.isSaved = true;
        world.start();
        world.fixedUpdate(STEP);
        CHECK(player.healthAtStart == 12);
        CHECK(other.healthAtStart == 40);
        player.health = 5;
        world.remove(player.getObject());
        CHECK(saved.get("health").getWhole() == 5);
        play(world);
        CHECK(saved.get("health").getWhole() == 40);
        world.stop();
    }
    // What's of another kind by now is left out
    saved.set("health", Data("plenty"));
    World world;
    Fighter& player = addOne<Fighter>(prepare(world, saved), "Player");
    player.isSaved = true;
    world.start();
    world.fixedUpdate(STEP);
    CHECK(player.healthAtStart == 40);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the scenes and the Global one all find the same values")
{
    core::resetFailedAsserts();
    World global;
    World level;
    World menu;
    Value& score = addOne<Value>(global, "Score");
    score.name = "score";
    score.number = 2.5;
    addOne<Fighter>(level, "Player");
    addOne<Watcher>(menu, "Menu");
    level.setGlobal(&global);
    menu.setGlobal(&global);
    global.start();
    level.start();
    level.fixedUpdate(STEP);
    CHECK(level.getValue("score").getNumber() == 2.5);
    CHECK(global.getValue("health").getWhole() == 40);
    // A menu over it, while it's paused
    menu.start();
    menu.fixedUpdate(STEP);
    CHECK(menu.getValue("health").getWhole() == 40);
    CHECK(menu.setValue("score", Data(4)));
    CHECK(level.fillText("{score}, {health}") == "4, 40");
    CHECK(level.listValues().size() == 4);
    menu.stop();
    level.stop();
    CHECK_FALSE(global.findValue("health").has_value());
    CHECK(global.getValue("score").getNumber() == 4.0);
    global.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a value can be renamed while it plays, and has to have a name")
{
    core::resetFailedAsserts();
    engine::SavedValues saved;
    saved.set("coins", Data(8));
    World world;
    Value& value = addOne<Value>(prepare(world, saved), "Value");
    value.isSaved = true;
    world.start();
    world.fixedUpdate(STEP);
    CHECK(world.listValues().empty());
    Data changed = Data::makeGroup();
    changed.set("name", Data("coins"));
    value.load(changed);
    CHECK(world.getValue("coins").getNumber() == 8.0);
    changed.set("name", Data("gems"));
    value.load(changed);
    CHECK_FALSE(world.findValue("coins").has_value());
    CHECK(world.getValue("gems").getNumber() == 8.0);
    changed.set("kind", Data("yes or no"));
    changed.set("yes", Data(true));
    value.load(changed);
    CHECK(world.getValue("gems").getFlag());
    world.stop();
    CHECK(saved.get("gems").getFlag());
    CHECK(saved.get("coins").getWhole() == 8);
    CHECK(core::getNumFailedAsserts() == 0);
}
