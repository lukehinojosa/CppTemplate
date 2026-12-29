#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <string>
#include <utility>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Conversions.h>
#include <engine/Floating.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/UsualEvents.h>
#include <objects/Walker.h>
#include <objects/Water.h>
#include <objects/World.h>

// Things that float, sink and drift, and people who wade and swim. The water lies flat here, as there's no graphics card.
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::GameObject;
using objects::Walker;
using objects::Water;
using objects::World;

namespace
{
    constexpr float STEP = 1.0f / 60.0f;

    class Listener : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestWaterListener";

        std::string heard;
        int strokes = 0;
        int steps = 0;
        int unders = 0;
        float under = 0.0f; // Seconds
        float speed = 0.0f;

        void connect(objects::Events& events) override
        {
            events.on<objects::EnteredWater>([this](const objects::EnteredWater& entered, const GameObject* /*pFrom*/)
                                             {
                                                 heard += "in ";
                                                 speed = entered.speed;
                                             });
            events.on<objects::LeftWater>([this](const objects::LeftWater& /*left*/, const GameObject* /*pFrom*/) { heard += "out "; });
            events.on<objects::WentUnder>([this](const objects::WentUnder& /*went*/, const GameObject* /*pFrom*/) { unders++; });
            events.on<objects::CameUp>([this](const objects::CameUp& came, const GameObject* /*pFrom*/) { under = came.seconds; });
            events.on<objects::Reached>([this](const objects::Reached& reached, const GameObject* /*pFrom*/)
            {
                strokes += reached.mark == "stroke" ? 1 : 0;
                steps += reached.mark == "footstep" ? 1 : 0;
            });
        }
    };
    const objects::AddComponent<Listener> LISTENER;

    // A still pool as high as nought
    struct Pool
    {
        World world;
        Water* pWater = nullptr;
        Listener* pHeard = nullptr;

        explicit Pool(float depth = 10.0f)
        {
            core::resetFailedAsserts();
            pWater = &world.add("Pool").add<Water>();
            pWater->isSea = false;
            pWater->depth = depth;
            pHeard = &world.add("Listener").add<Listener>();
        }
        Pool(const Pool&) = delete;
        Pool& operator=(const Pool&) = delete;
        ~Pool() { CHECK(core::getNumFailedAsserts() == 0); }

        Body& drop(Body::Form form, Vector3 size, float mass, float height)
        {
            GameObject& object = world.add("Thing");
            object.setPosition({ 0.0f, height, 0.0f });
            Body& body = object.add<Body>();
            body.form = form;
            body.fits = false;
            body.size = size;
            body.mass = mass;
            return body;
        }
        void floor(float height)
        {
            GameObject& object = world.add("Floor");
            object.setPosition({ 0.0f, height - 0.5f, 0.0f });
            Body& body = object.add<Body>();
            body.kind = Body::Kind::STILL;
            body.fits = false;
            body.size = { 40.0f, 1.0f, 40.0f };
        }
        void run(float seconds)
        {
            world.isPlaying() ? void() : world.start();
            for (int i = 0; i < (int)std::lround(seconds / STEP); i++)
            {
                world.fixedUpdate(STEP);
                world.update(STEP, 1.0f);
            }
        }
    };

    float findHeight(const Body& body)
    {
        return body.getObject().getWorldPosition().y;
    }
}

TEST_CASE("things float as deep in the water as they're heavy")
{
    const std::pair<float, float> each[] = { { 250.0f, 0.25f }, { 500.0f, 0.0f }, { 800.0f, -0.3f } };
    for (const std::pair<float, float>& one : each)
    {
        Pool pool;
        const Body& crate = pool.drop(Body::Form::BOX, { 1.0f, 1.0f, 1.0f }, one.first, 1.0f);
        pool.run(20.0f);
        CHECK(crate.getUnderWater() == doctest::Approx(one.first / 1000.0f).epsilon(0.03));
        // It may have come to lie on an edge, which is as true to life
        CHECK(std::abs(findHeight(crate) - one.second) < 0.12f);
        CHECK(length(crate.getVelocity()) < 0.05f);
        CHECK_FALSE(crate.getRigidBody()->isAwake());
    }
    Pool pool;
    const Body& ball = pool.drop(Body::Form::BALL, { 0.4f, 0.4f, 0.4f }, 0.3f, 2.0f);
    pool.run(6.0f);
    CHECK(findHeight(ball) > 0.15f);
    CHECK(findHeight(ball) < 0.21f);
}

TEST_CASE("the lightest things stay calm in water, however they fall in")
{
    for (const float mass : { 0.05f, 1.0f, 20.0f })
    {
        for (const Body::Form form : { Body::Form::BOX, Body::Form::BALL, Body::Form::CAPSULE, Body::Form::CYLINDER })
        {
            Pool pool;
            Body& thing = pool.drop(form, { 0.8f, 0.8f, 0.8f }, mass, 3.0f);
            thing.getObject().setTurn(engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, 0.7f));
            float highest = -10.0f;
            pool.run(1.5f);
            for (int i = 0; i < 40; i++)
            {
                pool.run(0.1f);
                highest = std::max(highest, findHeight(thing));
            }
            CAPTURE(mass);
            CAPTURE((int)form);
            CHECK(highest < 0.9f);
            CHECK(findHeight(thing) > 0.25f);
        }
    }
}

TEST_CASE("what's heavier than water sinks, slower than it would fall")
{
    Pool pool(30.0f);
    Body& stone = pool.drop(Body::Form::BALL, { 0.5f, 0.5f, 0.5f }, 170.0f, 0.5f);
    Body& hollow = pool.drop(Body::Form::BALL, { 0.5f, 0.5f, 0.5f }, 20.0f, 0.5f);
    hollow.getObject().setPosition({ 5.0f, 0.5f, 0.0f });
    hollow.floats = false;
    pool.run(2.0f);
    CHECK(findHeight(stone) < -2.0f);
    CHECK(findHeight(stone) > -9.0f);
    CHECK(stone.getVelocity().y > -5.0f);
    CHECK(findHeight(hollow) < -15.0f); // As if there were none
    CHECK(hollow.getUnderWater() == doctest::Approx(1.0f));
}

TEST_CASE("a plank that falls in on its end lies down flat")
{
    Pool pool;
    Body& plank = pool.drop(Body::Form::BOX, { 0.4f, 2.4f, 0.08f }, 40.0f, 1.5f);
    plank.getObject().setTurn(engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, 0.15f));
    pool.run(10.0f);
    const Vector3 along = rotate({ 0.0f, 1.0f, 0.0f }, plank.getObject().getWorldTurn());
    const Vector3 through = rotate({ 0.0f, 0.0f, 1.0f }, plank.getObject().getWorldTurn());
    CHECK(std::abs(along.y) < 0.1f);
    CHECK(std::abs(through.y) > 0.95f);
}

TEST_CASE("water takes what floats along, down its slope and with its flow")
{
    cyclone::RigidBody body;
    cyclone::BoxCollider box(cyclone::Vector3((cyclone::real)0.25, (cyclone::real)0.25, (cyclone::real)0.25));
    box.pBody = &body;
    body.setMass(60);
    cyclone::Matrix3 inertia;
    inertia.setBlockInertiaTensor(box.halfSize, 60);
    body.setInertiaTensor(inertia);
    engine::Floating floating;
    const auto run = [&body, &box, &floating](const engine::WaterAround& water, float seconds)
    {
        for (int i = 0; i < (int)std::lround(seconds / STEP); i++)
        {
            body.setAwake();
            body.integrate((cyclone::real)STEP);
            box.updateInternals();
            floating.step(box, body, water, STEP);
        }
    };
    run({ .flow = { 1.0f, 0.0f } }, 6.0f);
    CHECK((float)body.getLinearVelocity().x > 0.75f);
    CHECK((float)body.getLinearVelocity().x < 1.01f);
    run({ .flow = {} }, 10.0f);
    CHECK((float)body.getLinearVelocity().x < 0.2f);
    const float before = (float)body.getLinearVelocity().x;
    run({ .slope = { 0.2f, 0.0f } }, 0.5f);
    CHECK((float)body.getLinearVelocity().x < before - 0.2f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("going into water and coming out of it is told once each")
{
    Pool pool;
    Body& ball = pool.drop(Body::Form::BALL, { 0.4f, 0.4f, 0.4f }, 8.0f, 2.0f);
    pool.run(4.0f);
    CHECK(pool.pHeard->heard == "in ");
    CHECK(pool.pHeard->speed > 4.0f);
    CHECK(pool.pHeard->speed < 8.0f);
    ball.getObject().setWorldPosition({ 0.0f, 100.0f, 0.0f });
    pool.run(1.0f);
    CHECK(pool.pHeard->heard == "in out ");
    CHECK(ball.getUnderWater() <= 0.0f);
}

TEST_CASE("wading is slower the deeper it is, and where it's too deep they swim")
{
    const auto findSpeed = [](float depth)
    {
        Pool pool(20.0f);
        pool.floor(-depth);
        GameObject& person = pool.world.add("Person");
        person.setPosition({ 0.0f, -depth + 0.01f, 0.0f });
        Character& character = person.add<Character>();
        pool.run(0.5f);
        character.walk({ 3.0f, 0.0f, 0.0f });
        pool.run(1.5f);
        CHECK(character.isSwimming() == (depth > 1.4f));
        return character.getVelocity().x;
    };
    CHECK(findSpeed(0.0f) == doctest::Approx(3.0f).epsilon(0.02));
    const float knees = findSpeed(0.45f);
    const float hips = findSpeed(0.9f);
    CHECK(knees < 2.5f);
    CHECK(knees > 2.0f);
    CHECK(hips == doctest::Approx(1.35f).epsilon(0.03));
    CHECK(findSpeed(5.0f) == doctest::Approx(1.35f).epsilon(0.05));
}

TEST_CASE("a swimmer keeps their head over the water, dips under when they fall in, and can kick up")
{
    Pool pool;
    GameObject& person = pool.world.add("Person");
    person.setPosition({ 0.0f, 4.0f, 0.0f });
    Character& character = person.add<Character>();
    Walker& walker = person.add<Walker>();
    walker.isListening = false;
    pool.run(0.3f);
    CHECK(walker.getDoing() == "fall");
    float lowest = 0.0f;
    for (int i = 0; i < 20; i++)
    {
        pool.run(0.1f);
        lowest = std::min(lowest, person.getWorldPosition().y + character.getHeight());
    }
    CHECK(lowest < 0.0f);
    CHECK(lowest > -2.5f);
    pool.run(5.0f);
    CHECK(character.isSwimming());
    CHECK(walker.getDoing() == "swim");
    const float head = person.getWorldPosition().y + character.getHeight();
    CHECK(head > 0.3f);
    CHECK(head < 0.5f);
    character.jump();
    pool.run(0.2f);
    CHECK(person.getWorldPosition().y + character.getHeight() > head + 0.2f);
    character.swims = false;
    character.onChanged();
    pool.run(6.0f);
    CHECK(person.getWorldPosition().y < -4.0f);
    CHECK_FALSE(character.isSwimming());
}

TEST_CASE("a swimmer dives, stays down and comes back up")
{
    Pool pool;
    pool.floor(-8.0f);
    GameObject& person = pool.world.add("Person");
    person.setPosition({ 0.0f, -1.3f, 0.0f });
    Character& character = person.add<Character>();
    Walker& walker = person.add<Walker>();
    walker.isListening = false;
    pool.run(2.0f);
    CHECK(walker.getDoing() == "swim");
    CHECK(pool.pHeard->unders == 0);
    walker.dive(-1.0f);
    pool.run(2.0f);
    CHECK(character.isUnder());
    CHECK(character.isSwimming());
    CHECK(walker.getDoing() == "dive");
    CHECK(pool.pHeard->unders == 1);
    const float deep = person.getWorldPosition().y;
    CHECK(deep < -3.0f);
    CHECK(deep > -5.0f);
    walker.dive(0.0f);
    pool.run(3.0f);
    CHECK(person.getWorldPosition().y > deep - 0.3f); // They glide a little, and drift up slowly
    CHECK(person.getWorldPosition().y < deep + 0.5f);
    walker.dive(-1.0f);
    pool.run(6.0f);
    CHECK(person.getWorldPosition().y == doctest::Approx(-8.0f).epsilon(0.01)); // On the bottom
    CHECK(walker.getDoing() == "dive");
    walker.dive(1.0f);
    pool.run(8.0f);
    CHECK_FALSE(character.isUnder());
    CHECK(walker.getDoing() == "swim");
    CHECK(pool.pHeard->unders == 1);
    CHECK(pool.pHeard->under > 10.0f);
    walker.dive(0.0f);
    pool.run(3.0f);
    const float head = person.getWorldPosition().y + character.getHeight();
    CHECK(head > 0.3f);
    CHECK(head < 0.5f);
}

TEST_CASE("a diver that's left alone drifts back up, and swims along as deep as they are")
{
    Pool pool;
    GameObject& person = pool.world.add("Person");
    person.setPosition({ 0.0f, -1.3f, 0.0f });
    Character& character = person.add<Character>();
    pool.run(1.0f);
    character.swim(-3.0f);
    pool.run(1.0f);
    character.swim(0.0f);
    character.walk({ 3.0f, 0.0f, 0.0f });
    const float deep = person.getWorldPosition().y;
    pool.run(3.0f);
    CHECK(character.isUnder());
    CHECK(std::abs(person.getWorldPosition().y - deep) < 0.6f);
    CHECK(character.getVelocity().x == doctest::Approx(1.35f).epsilon(0.05));
    character.walk({});
    pool.run(20.0f);
    CHECK_FALSE(character.isUnder());
    CHECK(character.isSwimming());
    character.swims = false;
    character.onChanged();
    character.swim(3.0f);
    pool.run(6.0f);
    CHECK(person.getWorldPosition().y < -4.0f); // Those who don't swim can't go up either
}

TEST_CASE("diving is put back as it was")
{
    Pool pool;
    GameObject& person = pool.world.add("Person");
    person.setPosition({ 0.0f, -1.3f, 0.0f });
    Character& character = person.add<Character>();
    pool.run(1.0f);
    character.swim(-3.0f);
    pool.run(1.0f);
    core::Snapshot kept;
    character.onKeep(kept);
    const float deep = person.getWorldPosition().y;
    character.swim(3.0f);
    pool.run(4.0f);
    CHECK_FALSE(character.isUnder());
    core::Snapshot back(kept.getFilled());
    character.onKeep(back);
    CHECK(back.isDone());
    person.setWorldPosition({ 0.0f, deep, 0.0f });
    CHECK(character.isUnder());
}

TEST_CASE("someone walks into the water, wades, swims and gets out again")
{
    Pool pool;
    GameObject& person = pool.world.add("Person");
    GameObject& slope = pool.world.add("Beach");
    slope.setTurn(engine::fromAxisAngle({ 0.0f, 0.0f, 1.0f }, -0.2f));
    slope.setPosition({ 0.0f, -0.51f, 0.0f });
    Body& beach = slope.add<Body>();
    beach.kind = Body::Kind::STILL;
    beach.fits = false;
    beach.size = { 60.0f, 1.0f, 10.0f };
    person.setPosition({ -4.0f, 0.9f, 0.0f });
    person.add<Character>();
    Walker& walker = person.add<Walker>();
    walker.isListening = false;
    walker.head({ 1.0f, 0.0f, 0.0f });
    std::string done;
    const auto note = [&pool, &walker, &done](float seconds)
    {
        for (int i = 0; i < (int)(seconds / 0.1f); i++)
        {
            pool.run(0.1f);
            done += done.ends_with(walker.getDoing() + " ") ? "" : walker.getDoing() + " ";
        }
    };
    note(12.0f);
    walker.head({ -1.0f, 0.0f, 0.0f });
    note(14.0f);
    CHECK(done.find("walk wade swim wade walk") != std::string::npos);
    CAPTURE(done);
    CHECK(pool.pHeard->strokes > 3);
    CHECK(pool.pHeard->steps > 6);
    CHECK(person.getWorldPosition().y > 0.0f);
    CHECK(pool.pHeard->heard == "in out ");
}
