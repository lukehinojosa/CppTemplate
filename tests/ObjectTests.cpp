#include <doctest/doctest.h>

#include <cmath>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/Math.h>
#include <engine/Storage.h>
#include <objects/Body.h>
#include <objects/Light.h>
#include <objects/Shape.h>
#include <objects/World.h>

using core::Data;
using engine::Vector3;
using objects::GameObject;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;

    enum class Mood
    {
        CALM,
        CROSS
    };

    // A script with one of everything
    class Tester : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Tester";

        bool isLoud = false;
        int count = 3;
        float speed = 1.5f;
        std::string words = "hello";
        Mood mood = Mood::CALM;
        Vector3 aim = { 1.0f, 2.0f, 3.0f };
        engine::Color color = { 255, 128, 0, 255 };
        std::vector<float> times = { 0.1f, 0.25f };
        objects::Reference<GameObject> target;
        objects::Reference<objects::Light> lamp;
        std::vector<std::string> told;

        void visit(objects::Properties& values) override
        {
            values("isLoud", isLoud);
            values("count", count, { .least = 0, .most = 10 });
            values("speed", speed);
            values("words", words);
            values("mood", mood, { .choices = { "calm", "cross" } });
            values("aim", aim);
            values("color", color);
            values("times", times);
            values("target", target);
            values("lamp", lamp);
        }
        void onStart() override { told.emplace_back("start"); }
        void onStop() override { getStopped()++; }
        void onUpdate(float) override { told.emplace_back("update"); }
        void onTouch(GameObject& other, objects::Touch touch) override { told.push_back((touch == objects::Touch::ENTERED ? "in " : "out ") + other.getName()); }

        static int& getStopped()
        {
            static int stopped = 0;
            return stopped;
        }
    };
    const objects::AddComponent<Tester> TESTER;

    // Takes its own object away, or adds another, while it's being called
    class Meddler : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Meddler";

        void onUpdate(float) override
        {
            getWorld().add("Made").add<Tester>();
            getWorld().remove(getObject());
        }
    };
    const objects::AddComponent<Meddler> MEDDLER;

    bool isNear(Vector3 a, Vector3 b, float within = 1e-4f)
    {
        return distance(a, b) < within;
    }

    void run(World& world, float seconds)
    {
        for (int i = 0; i < (int)std::lround(seconds / STEP); i++)
        {
            world.fixedUpdate(STEP);
        }
        world.update(STEP, 1.0f);
    }
}

TEST_CASE("everything in a world is an Object with an id, a name and a type")
{
    World world;
    GameObject& lamp = world.add("Lamp");
    objects::Light& light = lamp.add<objects::Light>();
    objects::Object& first = lamp;
    objects::Object& second = light;
    CHECK(first.getType() == "GameObject");
    CHECK(second.getType() == "Light");
    CHECK(second.getName() == "Lamp");
    CHECK(first.getId() != second.getId());
    CHECK(world.find(first.getId()) == &first);
    CHECK(world.find(second.getId()) == &second);
    CHECK(second.as<objects::Light>() == &light);
    CHECK(second.as<GameObject>() == nullptr);
    CHECK(objects::readId(objects::writeId(first.getId())) == first.getId());
    CHECK(objects::readId("Lamp").isNone());
}

TEST_CASE("objects go where what they're inside goes")
{
    World world;
    GameObject& boat = world.add("Boat");
    GameObject& mast = world.add("Mast", &boat);
    GameObject& flag = world.add("Flag", &mast);
    boat.setPosition({ 10.0f, 0.0f, 0.0f });
    mast.setPosition({ 0.0f, 0.0f, 2.0f });
    flag.setPosition({ 0.0f, 3.0f, 0.0f });
    CHECK(isNear(flag.getWorldPosition(), { 10.0f, 3.0f, 2.0f }));
    boat.setAngles({ 0.0f, 90.0f, 0.0f });
    CHECK(isNear(flag.getWorldPosition(), { 12.0f, 3.0f, 0.0f }));
    CHECK(isNear(boat.getForward(), { -1.0f, 0.0f, 0.0f }));
    boat.setScale({ 2.0f, 2.0f, 2.0f });
    CHECK(isNear(flag.getWorldPosition(), { 14.0f, 6.0f, 0.0f }));
    CHECK(flag.getPath() == "Boat/Mast/Flag");
    CHECK(world.find("Boat/Mast/Flag") == &flag);
    flag.setWorldPlace({ 1.0f, 2.0f, 3.0f }, engine::identity());
    CHECK(isNear(flag.getWorldPosition(), { 1.0f, 2.0f, 3.0f }));
    CHECK(isNear(flag.getForward(), { 0.0f, 0.0f, -1.0f }));
}

TEST_CASE("moving an object inside another leaves it where it is")
{
    World world;
    GameObject& table = world.add("Table");
    GameObject& cup = world.add("Cup");
    table.setPosition({ 4.0f, 1.0f, 0.0f });
    table.setAngles({ 0.0f, 45.0f, 0.0f });
    table.setScale({ 2.0f, 2.0f, 2.0f });
    cup.setPosition({ 5.0f, 2.0f, 1.0f });
    REQUIRE(world.move(cup, &table));
    CHECK(cup.getParent() == &table);
    CHECK(isNear(cup.getWorldPosition(), { 5.0f, 2.0f, 1.0f }));
    CHECK(isNear(cup.getWorldScale(), { 1.0f, 1.0f, 1.0f }));
    CHECK_FALSE(world.move(table, &cup)); // It'd be inside itself
    CHECK(world.getRoots().size() == 1);
    GameObject& first = world.add("First", &table);
    REQUIRE(world.move(first, &table, World::Keep::WORLD_PLACE, 0));
    CHECK(world.findPlace(first) == 0);
    REQUIRE(world.move(first, &table, World::Keep::WORLD_PLACE, 2));
    CHECK(world.findPlace(first) == 1);
}

TEST_CASE("angles come back as they were given, and match the turn")
{
    for (const Vector3 angles : { Vector3{ 10.0f, 20.0f, 30.0f }, Vector3{ -170.0f, 80.0f, 5.0f }, Vector3{ 45.0f, 90.0f, 0.0f }, Vector3{ 30.0f, -90.0f, 40.0f } })
    {
        const engine::Quaternion turn = engine::fromEuler(engine::toRadians(angles.x), engine::toRadians(angles.y), engine::toRadians(angles.z));
        const Vector3 back = engine::toEuler(turn);
        const engine::Quaternion again = engine::fromEuler(back.x, back.y, back.z);
        CHECK(isNear(rotate({ 1.0f, 2.0f, 3.0f }, turn), rotate({ 1.0f, 2.0f, 3.0f }, again), 0.02f));
    }
    World world;
    GameObject& object = world.add("Wheel");
    object.setAngles({ 0.0f, 270.0f, 0.0f });
    CHECK(object.getAngles().y == 270.0f);
}

TEST_CASE("a scene comes back from its file as it was")
{
    World world;
    GameObject& post = world.add("Post");
    GameObject& lamp = world.add("Lamp", &post);
    lamp.setPosition({ 0.1f, 2.5f, 0.0f });
    objects::Light& light = lamp.add<objects::Light>();
    light.kind = objects::Light::Kind::SPOT;
    light.intensity = 4.0f;
    Tester& tester = post.add<Tester>();
    tester.isLoud = true;
    tester.mood = Mood::CROSS;
    tester.times = { 1.0f, 2.0f, 3.5f };
    tester.target = lamp;
    tester.lamp = light;
    tester.setOn(false);

    const std::string text = world.save().write();
    CHECK(text.find("0.10000000149") == std::string::npos);
    const core::Result<Data> read = Data::read(text);
    REQUIRE(read.isOk());
    World other;
    REQUIRE(other.load(read.getValue()).isOk());
    CHECK(other.save().write() == text);
    Tester* pTester = other.find("Post")->get<Tester>();
    REQUIRE(pTester != nullptr);
    CHECK(pTester->isLoud);
    CHECK_FALSE(pTester->isOn());
    CHECK(pTester->mood == Mood::CROSS);
    CHECK(pTester->times == std::vector<float>{ 1.0f, 2.0f, 3.5f });
    REQUIRE(pTester->target.get(other) != nullptr);
    CHECK(pTester->target.get(other)->getPath() == "Post/Lamp");
    CHECK(pTester->lamp.get(other)->intensity == 4.0f);
    other.remove(*other.find("Post/Lamp"));
    CHECK(pTester->target.get(other) == nullptr);
    CHECK(pTester->lamp.get(other) == nullptr);
}

TEST_CASE("a component whose code is missing keeps its values")
{
    const std::string text = R"({"format": 1, "objects": [{"id": "00000000000a", "name": "Old", "components": [{"type": "Gone", "id": "00000000000b", "values": {"depth": 4}}]}]})";
    World world;
    REQUIRE(world.load(Data::read(text).getValue()).isOk());
    const Data component = world.save().get("objects").at(0).get("components").at(0);
    CHECK(component.get("type").getText() == "Gone");
    CHECK(component.get("values").get("depth").getWhole() == 4);
    CHECK(world.find("Old")->getComponents().front()->isMissing());
}

TEST_CASE("a file that isn't a scene leaves the world alone")
{
    World world;
    world.add("Kept");
    CHECK_FALSE(world.load(Data::makeList()).isOk());
    CHECK_FALSE(world.load(Data::read(R"({"format": 99, "objects": []})").getValue()).isOk());
    CHECK(world.getCount() == 1);
}

TEST_CASE("values that make no sense are refused or kept in range")
{
    World world;
    Tester& tester = world.add("One").add<Tester>();
    Data values = Data::makeGroup();
    values.set("count", 50);
    values.set("speed", "fast");
    values.set("mood", "sleepy");
    values.set("color", "#00ff0080");
    tester.load(values);
    CHECK(tester.count == 10);
    CHECK(tester.speed == 1.5f);
    CHECK(tester.mood == Mood::CALM);
    CHECK((int)tester.color.g == 255);
    CHECK((int)tester.color.a == 128);
}

TEST_CASE("typed values are understood by what they're for")
{
    World world;
    Tester& tester = world.add("One").add<Tester>();
    world.add("Twin");
    world.add("Twin");
    objects::Properties values;
    tester.visit(values);
    const auto type = [&values, &world](const char* pName, const char* pText) { return objects::readTyped(*values.find(pName), pText, world); };
    CHECK(type("isLoud", "yes").getValue().getFlag());
    CHECK(type("speed", "2.5").getValue().getNumber() == 2.5);
    CHECK(type("aim", "0, 1.5, -3").getValue().at(2).getNumber() == -3.0);
    CHECK(type("mood", "cross").isOk());
    CHECK(type("times", "[1, 2]").getValue().getCount() == 2);
    CHECK(type("target", "One").isOk());
    CHECK(type("target", "none").getValue().getText().empty());
    CHECK_FALSE(type("isLoud", "maybe").isOk());
    CHECK_FALSE(type("count", "2.5").isOk());
    CHECK_FALSE(type("speed", "").isOk());
    CHECK_FALSE(type("aim", "1,2").isOk());
    CHECK_FALSE(type("mood", "sleepy").isOk());
    CHECK_FALSE(type("color", "orange").isOk());
    CHECK_FALSE(type("target", "Twin").isOk());
    CHECK_FALSE(type("lamp", "One").isOk()); // It hasn't got one
}

TEST_CASE("a copy has everything the first has, and points at its own parts")
{
    World world;
    GameObject& post = world.add("Post");
    GameObject& lamp = world.add("Lamp", &post);
    GameObject& road = world.add("Road");
    Tester& tester = post.add<Tester>();
    tester.target = lamp;
    GameObject& copy = world.copy(post);
    CHECK(world.getCount() == 5);
    CHECK(world.findPlace(copy) == 1);
    CHECK(world.findPlace(road) == 2);
    REQUIRE(copy.getChildren().size() == 1);
    CHECK(copy.getChildren()[0] != &lamp);
    CHECK(copy.get<Tester>()->target.get(world) == copy.getChildren()[0]);
    CHECK(tester.target.get(world) == &lamp);
}

TEST_CASE("an object is put back as it was, in place")
{
    World world;
    GameObject& post = world.add("Post");
    world.add("Road");
    Tester& tester = post.add<Tester>();
    const Data before = World::describe(post);
    tester.speed = 9.0f;
    post.setName("Pole");
    post.add<objects::Light>();
    CHECK(world.restore(before) == &post);
    CHECK(post.getName() == "Post");
    CHECK(post.get<Tester>() == &tester); // The same one, so nothing that points at it is lost
    CHECK(tester.speed == 1.5f);
    CHECK(post.get<objects::Light>() == nullptr);
    world.remove(post);
    CHECK(world.find("Post") == nullptr);
    REQUIRE(world.restore(before, 0) != nullptr);
    CHECK(world.findPlace(*world.find("Post")) == 0);
    CHECK(world.find("Post")->get<Tester>() != nullptr);
}

TEST_CASE("components start before their first step and stop when they go")
{
    World world;
    GameObject& one = world.add("One");
    Tester& tester = one.add<Tester>();
    world.update(STEP, 0.0f);
    CHECK(tester.told.empty()); // Nothing runs until the world plays
    world.start();
    world.update(STEP, 0.0f);
    CHECK(tester.told == std::vector<std::string>{ "start", "update" });
    one.setActive(false);
    world.update(STEP, 0.0f);
    CHECK(tester.told.size() == 2);
    Tester::getStopped() = 0;
    world.remove(one);
    CHECK(Tester::getStopped() == 1);
    world.stop();
    CHECK(Tester::getStopped() == 1);
}

TEST_CASE("a component can add and remove objects while it's called")
{
    World world;
    world.add("Meddler").add<Meddler>();
    world.start();
    world.update(STEP, 0.0f);
    CHECK(world.find("Meddler") == nullptr);
    REQUIRE(world.find("Made") != nullptr);
    world.update(STEP, 0.0f);
    CHECK(world.find("Made")->get<Tester>()->told.size() >= 2);
}

TEST_CASE("bodies fall onto still ones and come to rest where they're seen")
{
    core::resetFailedAsserts();
    World world;
    GameObject& ground = world.add("Ground");
    ground.setScale({ 20.0f, 1.0f, 20.0f });
    ground.add<objects::Shape>().form = objects::Shape::Form::PLANE;
    ground.add<objects::Body>().kind = objects::Body::Kind::STILL;
    GameObject& crates = world.add("Crates");
    crates.setPosition({ 3.0f, 0.0f, 0.0f });
    GameObject& crate = world.add("Crate", &crates);
    crate.setPosition({ 0.0f, 3.0f, 0.0f });
    crate.add<objects::Shape>();
    crate.add<objects::Body>();
    world.start();
    run(world, 3.0f);
    CHECK(isNear(crate.getWorldPosition(), { 3.0f, 0.5f, 0.0f }, 0.03f));
    ground.setPosition({ 0.0f, -2.0f, 0.0f }); // What rests on it wakes and falls again
    run(world, 3.0f);
    CHECK(crate.getWorldPosition().y == doctest::Approx(-1.5f).epsilon(0.03));
    crate.setPosition({ 0.0f, 5.0f, 1.0f }); // Put somewhere else by hand
    world.fixedUpdate(STEP);
    CHECK(isNear(crate.getWorldPosition(), { 3.0f, 5.0f, 1.0f }, 0.05f));
    world.stop();
    CHECK(world.getPhysics().bodies.empty());
    CHECK(world.getPhysics().colliders.empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a trigger tells both sides what comes and goes")
{
    World world;
    GameObject& gate = world.add("Gate");
    objects::Body& body = gate.add<objects::Body>();
    body.kind = objects::Body::Kind::STILL;
    body.isTrigger = true;
    Tester& tester = gate.add<Tester>();
    GameObject& ball = world.add("Ball");
    ball.setPosition({ 0.0f, 2.0f, 0.0f });
    ball.add<objects::Body>();
    Tester& other = ball.add<Tester>();
    world.start();
    run(world, 2.0f);
    CHECK(std::count(tester.told.begin(), tester.told.end(), "in Ball") == 1);
    CHECK(std::count(tester.told.begin(), tester.told.end(), "out Ball") == 1);
    CHECK(std::count(other.told.begin(), other.told.end(), "in Gate") == 1);
}

TEST_CASE("a scene that's open in the editor is read from there")
{
    World world;
    world.add("Unsaved");
    objects::setOpenScene("assets/nowhere.scene", world.save());
    World other;
    CHECK(other.loadFile("assets/./nowhere.scene").isOk());
    CHECK(other.find("Unsaved") != nullptr);
    objects::setOpenScene("assets/nowhere.scene", {});
    CHECK_FALSE(other.loadFile("assets/nowhere.scene").isOk());
}

TEST_CASE("a trigger is told when what's in it is taken away or turned off")
{
    core::resetFailedAsserts();
    World world;
    GameObject& pad = world.add("Pad");
    objects::Body& trigger = pad.add<objects::Body>();
    trigger.kind = objects::Body::Kind::STILL;
    trigger.isTrigger = true;
    Tester& tester = pad.add<Tester>();
    GameObject& crate = world.add("Crate");
    crate.add<objects::Body>();
    world.start();
    const auto run = [&world, &tester]()
    {
        tester.told.clear();
        for (int i = 0; i < 3; i++)
        {
            world.fixedUpdate(1.0f / 60.0f);
        }
        return tester.told;
    };
    CHECK(run() == std::vector<std::string>{ "start", "in Crate" });
    tester.told.clear();
    crate.setActive(false);
    world.fixedUpdate(1.0f / 60.0f);
    CHECK(std::count(tester.told.begin(), tester.told.end(), "out Crate") == 1);
    crate.setActive(true);
    CHECK(run() == std::vector<std::string>{ "in Crate" });
    tester.told.clear();
    world.remove(crate);
    CHECK(tester.told == std::vector<std::string>{ "out Crate" });
    CHECK(run().empty());
    world.stop();
    CHECK(core::getNumFailedAsserts() == 0);
}
