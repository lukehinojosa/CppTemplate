#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <deque>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Light.h>
#include <objects/Rewinder.h>
#include <objects/Shape.h>
#include <objects/World.h>

// Going back to how a game was a moment ago, and playing on from there
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::GameObject;
using objects::Light;
using objects::Moment;
using objects::Reference;
using objects::Rewinder;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;

    struct Pocket
    {
        std::string name;
        std::vector<int> coins;

        void keep(core::Snapshot& snapshot) { snapshot(name, coins); }
    };

    // Drops a ball now and then, taking the oldest away, and keeps count of those that have come into its trigger
    class Dropping : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestDropping";

        void publish(objects::NamedValues& values) override { values("dropped", mDropped); }
        void onKeep(core::Snapshot& snapshot) override { snapshot(mSteps, mAll, mInside, mEntered); }
        void onStart() override { mStarts++; }
        void onStop() override { mStops++; }
        void onTouch(GameObject& /*other*/, objects::Touch touch) override
        {
            mInside += touch == objects::Touch::ENTERED ? 1 : -1;
            mEntered += touch == objects::Touch::ENTERED ? 1 : 0;
        }

        void onFixedUpdate(float /*dt*/) override
        {
            if (mSteps++ % 25 != 0)
            {
                return;
            }
            GameObject& ball = getWorld().add("Ball " + std::to_string(mDropped++));
            ball.setPosition({ 0.1f * (float)(mDropped % 3), 3.0f, 0.0f });
            Body& body = ball.add<Body>();
            body.fits = false;
            body.form = Body::Form::BALL;
            body.size = { 0.4f, 0.4f, 0.4f };
            ball.add<Light>();
            mAll.emplace_back(ball);
            if (mAll.size() > 4)
            {
                getWorld().remove(*mAll.front().get(getWorld()));
                mAll.pop_front();
            }
        }

        int mSteps = 0;
        int mDropped = 0;
        int mInside = 0;
        int mEntered = 0;
        int mStarts = 0; // Not kept, to see what happens
        int mStops = 0;
        std::deque<Reference<GameObject>> mAll;
    };

    const objects::AddComponent<Dropping> DROPPING;

    void addBox(World& world, const char* pName, Vector3 place, Vector3 size, Body::Kind kind)
    {
        GameObject& object = world.add(pName);
        object.setPosition(place);
        Body& body = object.add<Body>();
        body.kind = kind;
        body.fits = false;
        body.size = size;
    }

    // Balls that fall through a trigger onto the ground, a pile of crates, and someone beside them
    void fill(World& world)
    {
        addBox(world, "Ground", { 0.0f, -0.5f, 0.0f }, { 40.0f, 1.0f, 40.0f }, Body::Kind::STILL);
        addBox(world, "Trigger", { 0.0f, 1.5f, 0.0f }, { 2.0f, 0.5f, 2.0f }, Body::Kind::STILL);
        GameObject& trigger = *world.find("Trigger");
        trigger.get<Body>()->isTrigger = true;
        trigger.add<Dropping>();
        addBox(world, "Low", { 3.0f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f }, Body::Kind::MOVES);
        addBox(world, "High", { 3.4f, 1.6f, 0.1f }, { 1.0f, 1.0f, 1.0f }, Body::Kind::MOVES);
        GameObject& someone = world.add("Someone");
        someone.setPosition({ -3.0f, 0.0f, 0.0f });
        someone.add<Character>().walk({ 1.5f, 0.0f, 0.0f });
    }

    void step(World& world, int count = 1)
    {
        for (int i = 0; i < count; i++)
        {
            world.fixedUpdate(STEP);
            world.update(STEP, 0.5f);
        }
    }

    // Where everything is, and how much there is of it
    std::string describe(const World& world)
    {
        std::string text;
        for (const GameObject* pObject : world.list())
        {
            const Vector3 place = pObject->getWorldPosition();
            std::array<char, 200> line{};
            const int length = std::snprintf(line.data(), line.size(), "%s %.4f %.4f %.4f\n", pObject->getPath().c_str(), (double)place.x, (double)place.y, (double)place.z);
            text += length > 0 ? line.data() : "";
        }
        return text;
    }
}

TEST_CASE("a snapshot puts back all kinds of things as they were")
{
    core::resetFailedAsserts();
    int number = 5;
    std::string text = "five";
    Vector3 place = { 1.0f, 2.0f, 3.0f };
    std::vector<bool> flags = { true, false, true };
    std::deque<int> queue = { 4, 5, 6 };
    std::array<Pocket, 2> pockets = { { { "left", { 1, 2 } }, { "right", {} } } };
    core::Snapshot kept;
    kept(number, text, place, flags, queue, pockets);
    CHECK_FALSE(kept.isPuttingBack());

    number = 0;
    text = "something much longer than it was, so it has room of its own";
    place = {};
    flags.clear();
    queue = { 1 };
    pockets[0].coins = { 9, 9, 9 };
    pockets[1].name = "gone";
    core::Snapshot back(kept.getFilled());
    back(number, text, place, flags, queue, pockets);
    CHECK(back.isDone());
    CHECK(number == 5);
    CHECK(text == "five");
    CHECK(place.z == 3.0f);
    CHECK(flags == std::vector<bool>{ true, false, true });
    CHECK(queue == std::deque<int>{ 4, 5, 6 });
    CHECK(pockets[0].coins == std::vector<int>{ 1, 2 });
    CHECK(pockets[1].name == "right");

    std::vector<double> wrong = { 1.0 };
    core::Snapshot other(kept.getFilled().first(6));
    other(number, wrong); // Which isn't what was kept
    CHECK_FALSE(other.isDone());
    CHECK(number == 5);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a world that has gone back goes on just as it did before")
{
    core::resetFailedAsserts();
    World world;
    fill(world);
    world.start();
    step(world, 130);
    const Moment moment = world.keepMoment();
    const std::string then = describe(world);
    const Dropping& dropping = *world.findComponent<Dropping>();
    const int inside = dropping.mInside;
    const int entered = dropping.mEntered;
    CHECK(entered > 2);
    step(world, 90); // In which balls come and go
    const std::string later = describe(world);
    const int enteredLater = dropping.mEntered;
    REQUIRE(later != then);

    for (int i = 0; i < 2; i++)
    {
        world.goTo(moment);
        CHECK(describe(world) == then);
        CHECK(dropping.mInside == inside);
        CHECK(dropping.mEntered == entered);
        CHECK(dropping.mStarts == 1);
        CHECK(dropping.mStops == 0);
        CHECK(world.getPlayedSeconds() == doctest::Approx(130.0 * (double)STEP));
        CHECK(world.getValue("dropped").getWhole() == 6);
        step(world, 90);
        CHECK(describe(world) == later);
        CHECK(dropping.mEntered == enteredLater);
    }
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what has gone since is there again, and what has come is not")
{
    core::resetFailedAsserts();
    World world;
    GameObject& barn = world.add("Barn");
    GameObject& lamp = world.add("Lamp", &barn);
    Light& light = lamp.add<Light>();
    light.intensity = 3.0f;
    lamp.add<Dropping>();
    addBox(world, "Crate", { 5.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, Body::Kind::CARRIED);
    const objects::Id id = lamp.getId();
    const objects::Id lightId = light.getId();
    world.start();
    step(world);
    const Moment moment = world.keepMoment();

    world.remove(barn);
    GameObject& crate = *world.find("Crate");
    crate.remove(*crate.get<Body>());
    crate.setName("Box");
    crate.add<Light>();
    world.add("New", &crate);
    REQUIRE(world.move(crate, nullptr, World::Keep::WORLD_PLACE, 0));
    step(world, 3);
    CHECK(world.find("Barn") == nullptr);

    world.goTo(moment);
    CHECK(world.getRoots()[0]->getName() == "Barn");
    const GameObject* pLamp = world.find("Barn/Lamp");
    REQUIRE(pLamp != nullptr);
    CHECK(pLamp->getId() == id);
    REQUIRE(pLamp->get<Light>() != nullptr);
    CHECK(pLamp->get<Light>()->getId() == lightId);
    CHECK(pLamp->get<Light>()->intensity == 3.0f);
    REQUIRE(pLamp->get<Dropping>() != nullptr);
    CHECK(pLamp->get<Dropping>()->mStarts == 1); // As it's a new one, which has to start
    CHECK(pLamp->get<Dropping>()->mSteps == 1);
    CHECK(world.find("New") == nullptr);
    CHECK(world.find("Box") == nullptr);
    REQUIRE(world.find("Crate") != nullptr);
    CHECK(world.find("Crate")->get<Light>() == nullptr);
    REQUIRE(world.find("Crate")->get<Body>() != nullptr);
    CHECK(world.find("Crate")->get<Body>()->getRigidBody() != nullptr);
    CHECK(world.getPhysics().bodies.size() == 2); // With the ball that has been dropped
    step(world, 3);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("values that were changed are told so, and those that weren't are left alone")
{
    core::resetFailedAsserts();
    World world;
    addBox(world, "Ground", { 0.0f, -0.5f, 0.0f }, { 10.0f, 1.0f, 10.0f }, Body::Kind::STILL);
    addBox(world, "Crate", { 0.0f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f }, Body::Kind::MOVES);
    Body& ground = *world.find("Ground")->get<Body>();
    Body& crate = *world.find("Crate")->get<Body>();
    world.start();
    step(world, 5);
    const Moment moment = world.keepMoment();
    const cyclone::Collider* pCollider = crate.getCollider();
    ground.size = { 1.0f, 0.2f, 1.0f };
    ground.onChanged();
    world.find("Crate")->setActive(false);
    step(world, 5);
    CHECK(world.getPhysics().bodies.empty());

    world.goTo(moment);
    CHECK(crate.getCollider() == pCollider);
    CHECK(world.getPhysics().bodies.size() == 1);
    CHECK(ground.size.y == 1.0f);
    CHECK(world.getPhysics().castRay({ 4, 5, 4 }, { 0, -1, 0 }, 10).isHit()); // Which the smaller one doesn't reach
    step(world, 50);
    CHECK(world.find("Crate")->getPosition().y == doctest::Approx(0.5f).epsilon(0.02));
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a rewinder has the last while, and forgets what came after when it's played on")
{
    core::resetFailedAsserts();
    World world;
    fill(world);
    Rewinder rewinder;
    rewinder.keep(world, Rewinder::Pace::ALL);
    CHECK(rewinder.getCount() == 0); // As it doesn't play
    world.start();
    const int steps = (int)std::lround(Rewinder::MOST_SECONDS / (double)STEP) + 200;
    for (int i = 0; i < steps; i++)
    {
        step(world);
        rewinder.keep(world, Rewinder::Pace::ALL);
        rewinder.keep(world, Rewinder::Pace::ALL); // Which is the same moment
    }
    const std::string newest = describe(world);
    CHECK(rewinder.getCount() == (std::size_t)(steps - 200 + 1));
    CHECK(rewinder.getSecondsBack(0) == doctest::Approx(Rewinder::MOST_SECONDS));
    CHECK_FALSE(rewinder.isBack());
    const std::size_t each = rewinder.countBytes() / rewinder.getCount();
    CHECK(each > 0);
    CHECK(each < 20000);

    const std::size_t second = rewinder.find(1.0);
    CHECK(rewinder.getSecondsBack(second) == doctest::Approx(1.0));
    CHECK(rewinder.find(1000.0) == 0);
    CHECK(rewinder.find(0.0) == rewinder.getCount() - 1);
    rewinder.goTo(world, second);
    CHECK(rewinder.isBack());
    CHECK(rewinder.getShown() == second);
    CHECK(describe(world) != newest);
    rewinder.goTo(world, rewinder.getCount() - 1);
    CHECK_FALSE(rewinder.isBack());
    CHECK(describe(world) == newest);

    rewinder.goTo(world, second);
    step(world);
    rewinder.keep(world, Rewinder::Pace::ALL);
    CHECK_FALSE(rewinder.isBack());
    CHECK(rewinder.getCount() == second + 2);
    CHECK(rewinder.isOf(world));
    world.stop();
    world.start();
    CHECK_FALSE(rewinder.isOf(world));
    step(world);
    rewinder.keep(world, Rewinder::Pace::ALL);
    CHECK(rewinder.getCount() == 1);
    CHECK(rewinder.countBytes() > 0);
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Global scene goes back along with the one that's played")
{
    core::resetFailedAsserts();
    World global;
    GameObject& score = global.add("Score");
    score.add<Dropping>();
    World world;
    GameObject& marker = world.add("Marker");
    world.setGlobal(&global);
    global.start();
    world.start();
    Rewinder rewinder;
    for (int i = 0; i < 60; i++)
    {
        global.fixedUpdate(STEP);
        global.update(STEP, 0.5f);
        marker.setPosition({ (float)i, 0.0f, 0.0f });
        step(world);
        rewinder.keep(world, Rewinder::Pace::ALL);
    }
    CHECK(global.findComponent<Dropping>()->mDropped == 3);
    rewinder.goTo(world, 10);
    CHECK(marker.getPosition().x == 10.0f);
    CHECK(global.findComponent<Dropping>()->mDropped == 1);
    CHECK(global.getCount() == 2);
    world.stop();
    global.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}
