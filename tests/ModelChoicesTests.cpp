#include <doctest/doctest.h>

#include <cmath>
#include <cstdio>
#include <numbers>
#include <string>
#include <vector>

#include <engine/FileChoices.h>
#include <engine/Skeleton.h>
#include <engine/Storage.h>
#include <objects/Model.h>
#include <objects/UsualEvents.h>
#include <objects/World.h>

#include "ModelMoves.h"

// What's changed about a model beside its file, and its animations as they go to others
using engine::BonePlace;
using engine::Skeleton;
using engine::Vector3;

namespace
{
    constexpr float QUARTER = std::numbers::pi_v<float> / 2.0f;
    constexpr Vector3 FORWARD = { 0.0f, 0.0f, 1.0f };

    struct Names
    {
        const char* pHips;
        const char* pSpine;
        const char* pArm;
        const char* pHand;
    };

    constexpr Names PLAIN = { "hips", "spine", "arm_left", "hand_left" };
    constexpr Names OTHER = { "mixamorig:Hips", "mixamorig:Spine", "mixamorig:LeftArm", "mixamorig:LeftHand" };

    // Its arm goes out to the side, or down
    Skeleton makePerson(const Names& names, float size, bool isArmDown)
    {
        Skeleton skeleton;
        const Vector3 along = isArmDown ? Vector3{ 0.0f, -0.6f, 0.0f } : Vector3{ 0.6f, 0.0f, 0.0f };
        const Vector3 shoulder = { 0.2f, 1.5f, 0.0f };
        REQUIRE(skeleton.addBone(names.pHips, -1, { Vector3{ 0.0f, 1.0f, 0.0f } * size }) == 0);
        REQUIRE(skeleton.addBone(names.pSpine, 0, { Vector3{ 0.0f, 1.4f, 0.0f } * size }) == 1);
        REQUIRE(skeleton.addBone(names.pArm, 1, { shoulder * size }) == 2);
        REQUIRE(skeleton.addBone(names.pHand, 2, { (shoulder + along) * size }) == 3);
        return skeleton;
    }

    // Turns its arm up by a quarter while its hips go down
    void addWave(Skeleton& skeleton, const char* pName, float drop)
    {
        std::vector<BonePlace> frames;
        for (const float amount : { 0.0f, 1.0f })
        {
            const engine::Quaternion turn = engine::fromAxisAngle(FORWARD, QUARTER * amount);
            for (int i = 0; i < skeleton.getBoneCount(); i++)
            {
                BonePlace place = skeleton.getRestInModel(i);
                place.position.y -= drop * amount;
                if (i >= 2)
                {
                    const Vector3 shoulder = skeleton.getRestInModel(2).position;
                    place.position = shoulder + rotate(skeleton.getRestInModel(i).position - shoulder, turn) - Vector3{ 0.0f, drop * amount, 0.0f };
                    place.turn = turn * place.turn;
                }
                frames.push_back(place);
            }
        }
        REQUIRE(skeleton.addAnimation(pName, 1.0f, frames) >= 0);
    }

    Vector3 findHand(const Skeleton& skeleton, int animation, float seconds)
    {
        std::vector<BonePlace> pose((std::size_t)skeleton.getBoneCount());
        skeleton.getPose(animation, seconds, pose);
        skeleton.placeInModel(pose);
        return pose[3].position;
    }

    void checkNear(Vector3 a, Vector3 b)
    {
        CAPTURE(a.x);
        CAPTURE(a.y);
        CAPTURE(a.z);
        CHECK(distance(a, b) < 0.002f);
    }

    class Ear : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "TestEar";

        std::vector<std::string> heard;

        void connect(objects::Events& events) override
        {
            events.on<objects::Finished>([this](const objects::Finished& finished) { heard.push_back("finished " + finished.move); });
            events.on<objects::Reached>([this](const objects::Reached& reached) { heard.push_back(reached.mark + " in " + reached.move); });
        }
    };
}

TEST_CASE("What was chosen about a model's surfaces and animations is kept beside it")
{
    engine::FileChoices choices;
    choices.surfaces.push_back({ .name = "bark", .color = engine::Color{ 200, 100, 50, 255 }, .picture = "assets/bark.png", .roughness = 0.4f, .hasHoles = true });
    choices.surfaces.push_back({ .name = "leaf", .bumps = "", .glow = engine::RED, .glowStrength = 3.0f, .isCrisp = false });
    choices.surfaces.push_back({ .name = "as it was" });
    choices.moves.push_back({ .from = "mixamo.com", .name = "walk", .speed = 1.25f, .goesRound = true, .marks = std::vector<engine::AnimationEvent>{ { 0.2f, "footstep" }, { 0.7f, "footstep" } } });
    choices.moves.push_back({ .from = "idle" });
    choices.movesFrom = { "assets/person@walk.fbx" };
    REQUIRE(engine::writeText("test_model.glb.import", choices.write().write()));
    const engine::FileChoices read = engine::FileChoices::read("test_model.glb");
    std::remove("test_model.glb.import");
    REQUIRE(read.surfaces.size() == 2); // Without those that change nothing
    CHECK(engine::writeColor(read.surfaces[0].color.value_or(engine::BLACK)) == "#c86432");
    CHECK(read.surfaces[0].picture == std::optional<std::string>("assets/bark.png"));
    CHECK(read.surfaces[0].roughness.value_or(0.0f) == doctest::Approx(0.4f));
    CHECK_FALSE(read.surfaces[0].metalness.has_value());
    CHECK(read.surfaces[0].hasHoles == std::optional<bool>(true));
    CHECK(read.surfaces[1].bumps == std::optional<std::string>("")); // None, and not whatever the file has
    CHECK(read.surfaces[1].glowStrength.value_or(0.0f) == doctest::Approx(3.0f));
    CHECK(read.surfaces[1].isCrisp == std::optional<bool>(false));
    REQUIRE(read.moves.size() == 1);
    CHECK(read.moves[0].from == "mixamo.com");
    CHECK(read.moves[0].name == "walk");
    CHECK(read.moves[0].speed == doctest::Approx(1.25f));
    CHECK(read.moves[0].goesRound == std::optional<bool>(true));
    REQUIRE(read.moves[0].marks.has_value());
    CHECK(engine::writeMarks(*read.moves[0].marks) == "footstep 0.2, footstep 0.7");
    CHECK(read.movesFrom == choices.movesFrom);
}

TEST_CASE("Marks and colours are read as people write them, or not at all")
{
    REQUIRE(engine::parseMarks("  footstep 0.2,land 1").has_value());
    CHECK(engine::parseMarks("  footstep 0.2,land 1")->size() == 2);
    CHECK(engine::parseMarks("")->empty());
    CHECK_FALSE(engine::parseMarks("footstep").has_value());
    CHECK_FALSE(engine::parseMarks("0.2").has_value());
    CHECK_FALSE(engine::parseMarks("footstep -1").has_value());
    CHECK(engine::parseColor("#ff000080")->a == 128);
    CHECK(engine::writeColor({ 255, 0, 0, 128 }) == "#ff000080");
    CHECK_FALSE(engine::parseColor("red").has_value());
}

TEST_CASE("Walks go round and jumps don't, whatever they're called exactly")
{
    Skeleton skeleton = makePerson(PLAIN, 1.0f, false);
    for (const char* pName : { "Walk", "run_fast", "HeroIdle", "Jump", "sword-attack", "walk start", "thing" })
    {
        addWave(skeleton, pName, 0.0f);
    }
    CHECK(engine::seemsToGoRound(skeleton, 0));
    CHECK(engine::seemsToGoRound(skeleton, 1));
    CHECK(engine::seemsToGoRound(skeleton, 2));
    CHECK_FALSE(engine::seemsToGoRound(skeleton, 3));
    CHECK_FALSE(engine::seemsToGoRound(skeleton, 4));
    CHECK_FALSE(engine::seemsToGoRound(skeleton, 5));
    CHECK_FALSE(engine::seemsToGoRound(skeleton, 6)); // As it ends otherwise than it starts
    std::vector<BonePlace> still;
    for (int i = 0; i < 2 * skeleton.getBoneCount(); i++)
    {
        still.push_back(skeleton.getRestInModel(i % skeleton.getBoneCount()));
    }
    REQUIRE(skeleton.addAnimation("other", 1.0f, still) == 7);
    CHECK(engine::seemsToGoRound(skeleton, 7));
}

TEST_CASE("An animation can go by another name, faster, and with other marks")
{
    Skeleton skeleton = makePerson(PLAIN, 1.0f, false);
    addWave(skeleton, "Take 001", 0.0f);
    addWave(skeleton, "jump", 0.0f);
    const std::vector<engine::MoveChoices> choices = { { .from = "Take 001", .name = "walk", .speed = 2.0f, .goesRound = true, .marks = std::vector<engine::AnimationEvent>{ { 0.5f, "footstep" } } }, { .from = "gone", .name = "x" } };
    engine::changeMoves(choices, skeleton);
    REQUIRE(skeleton.findAnimation("walk") == 0);
    CHECK(skeleton.findAnimation("Take 001") < 0);
    CHECK(skeleton.getFirstName(0) == "Take 001");
    CHECK(skeleton.getSeconds(0) == doctest::Approx(0.5f));
    CHECK(skeleton.goesRound(0));
    REQUIRE(skeleton.getEvents(0).size() == 1);
    CHECK(skeleton.getEvents(0)[0].seconds == doctest::Approx(0.25f)); // At the same moment of it
    CHECK(skeleton.getSeconds(1) == doctest::Approx(1.0f));
}

TEST_CASE("A model does what another can when their bones have the same names")
{
    Skeleton from = makePerson(OTHER, 1.0f, false);
    addWave(from, "wave", 0.1f);
    from.addEvent(0, 0.5f, "up");

    SUBCASE("Just the same on the same bones")
    {
        Skeleton to = makePerson(PLAIN, 1.0f, false);
        REQUIRE(engine::borrowMoves(from, "assets/wave.fbx", to));
        REQUIRE(to.findAnimation("wave") == 0);
        CHECK(to.getSource(0) == "assets/wave.fbx");
        CHECK(to.getEvents(0).size() == 1);
        for (const float seconds : { 0.0f, 0.5f, 1.0f })
        {
            checkNear(findHand(to, 0, seconds), findHand(from, 0, seconds));
        }
    }
    SUBCASE("On bones that other programs name otherwise")
    {
        for (const Names& names : { Names{ "pelvis", "spine", "upperarm_l", "hand_l" }, Names{ "Hips", "Spine", "upper_arm.L", "hand.L" } })
        {
            Skeleton to = makePerson(names, 1.0f, false);
            REQUIRE(engine::borrowMoves(from, "wave", to));
            checkNear(findHand(to, 0, 1.0f), findHand(from, 0, 1.0f));
        }
        Skeleton other = makePerson({ "pelvis", "spine", "upperarm_r", "hand_r" }, 1.0f, false);
        REQUIRE(engine::borrowMoves(from, "wave", other));
        checkNear(findHand(other, 0, 1.0f) - findHand(other, 0, 0.0f), { 0.0f, -0.1f, 0.0f }); // Its right arm isn't its left one
    }
    SUBCASE("At its own size")
    {
        Skeleton to = makePerson(PLAIN, 0.5f, false);
        REQUIRE(engine::borrowMoves(from, "wave", to));
        checkNear(findHand(to, 0, 1.0f), findHand(from, 0, 1.0f) * 0.5f);
    }
    SUBCASE("From arms down as well")
    {
        Skeleton to = makePerson(PLAIN, 1.0f, true);
        REQUIRE(engine::borrowMoves(from, "wave", to));
        checkNear(findHand(to, 0, 0.0f), findHand(from, 0, 0.0f));
        checkNear(findHand(to, 0, 1.0f), findHand(from, 0, 1.0f));
    }
    SUBCASE("Without taking the name of one it has")
    {
        Skeleton to = makePerson(PLAIN, 1.0f, false);
        addWave(to, "wave", 0.0f);
        REQUIRE(engine::borrowMoves(from, "wave", to));
        CHECK(to.findAnimation("wave") == 0);
        CHECK(to.findAnimation("wave 2") == 1);
    }
    SUBCASE("Not when it's something else altogether")
    {
        Skeleton to = makePerson({ "root", "lid", "hinge", "lock" }, 1.0f, false);
        CHECK_FALSE(engine::borrowMoves(from, "wave", to));
        CHECK(to.getAnimationCount() == 0);
    }
}

TEST_CASE("A model in a scene does its usual animation, and tells of marks and the ends of others")
{
    Skeleton skeleton = makePerson(PLAIN, 1.0f, false);
    addWave(skeleton, "idle", 0.0f);
    addWave(skeleton, "jump", 0.0f);
    skeleton.addEvent(1, 0.5f, "land");
    skeleton.setGoesRound(1, false);
    objects::World world;
    objects::GameObject& object = world.add("Hero");
    objects::Model& model = object.add<objects::Model>();
    Ear& ear = object.add<Ear>();
    world.start();
    const auto go = [&model, &skeleton, &world](int steps)
    {
        for (int i = 0; i < steps; i++)
        {
            model.animate(skeleton, 0.1f);
            world.update(0.1f, 1.0f);
        }
    };

    SUBCASE("Back to the usual one")
    {
        model.move = "idle";
        go(25);
        CHECK(model.getPlaying() == "idle");
        CHECK(ear.heard.empty());
        REQUIRE(world.act(object, "Model.play", "jump").isOk());
        go(3);
        CHECK(model.getPlaying() == "jump");
        go(12);
        CHECK(ear.heard == std::vector<std::string>{ "land in jump", "finished jump" });
        CHECK(model.getPlaying() == "idle");
        model.move = "jump";
        go(2);
        CHECK(model.getPlaying() == "jump"); // Changed as it plays, such as in the Inspector
    }
    SUBCASE("Staying at the end without one")
    {
        go(3);
        CHECK(model.getPlaying().empty());
        model.play("jump");
        go(20);
        CHECK(model.isFinished());
        CHECK(model.getPlaying() == "jump");
        CHECK(ear.heard.size() == 2);
        model.play("jump");
        go(3);
        CHECK_FALSE(model.isFinished());
        go(12);
        CHECK(ear.heard.size() == 4);
    }
    world.stop();
}
