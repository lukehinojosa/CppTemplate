#include <doctest/doctest.h>

#include <array>
#include <cmath>
#include <numbers>
#include <vector>

#include <engine/Animator.h>
#include <engine/Feet.h>
#include <engine/Skeleton.h>

using engine::BonePlace;
using engine::Vector3;

namespace
{
    constexpr float PI = std::numbers::pi_v<float>;
    constexpr int HIPS = 0;
    constexpr int THIGH = 1;
    constexpr int SHIN = 2;
    constexpr int FOOT = 3;
    constexpr int SPINE = 4;
    constexpr int ARM = 5;
    constexpr int OTHER_FOOT = 8;

    void addFrame(std::vector<BonePlace>& frames, const engine::Skeleton& skeleton, float armTurn, float hipHeight)
    {
        for (int i = 0; i < skeleton.getBoneCount(); i++)
        {
            BonePlace place = skeleton.getRestInModel(i);
            place.position.y += hipHeight;
            if (i == ARM)
            {
                place.turn = engine::fromAxisAngle({ 0.0f, 0.0f, 1.0f }, armTurn);
            }
            frames.push_back(place);
        }
    }

    void addPose(engine::Skeleton& skeleton, const char* pName, float seconds, float armTurn, float hipHeight)
    {
        std::vector<BonePlace> frames;
        addFrame(frames, skeleton, armTurn, hipHeight);
        addFrame(frames, skeleton, armTurn, hipHeight);
        REQUIRE(skeleton.addAnimation(pName, 1.0f / seconds, frames) >= 0);
    }

    // Two straight legs 1 long, their knees half way, and an arm
    engine::Skeleton makePerson()
    {
        engine::Skeleton skeleton;
        REQUIRE(skeleton.addBone("hips", -1, { { 0.0f, 1.1f, 0.0f } }) == HIPS);
        REQUIRE(skeleton.addBone("thigh", HIPS, { { 0.1f, 1.1f, 0.0f } }) == THIGH);
        REQUIRE(skeleton.addBone("shin", THIGH, { { 0.1f, 0.6f, 0.0f } }) == SHIN);
        REQUIRE(skeleton.addBone("foot", SHIN, { { 0.1f, 0.1f, 0.0f } }) == FOOT);
        REQUIRE(skeleton.addBone("spine", HIPS, { { 0.0f, 1.3f, 0.0f } }) == SPINE);
        REQUIRE(skeleton.addBone("arm", SPINE, { { 0.2f, 1.5f, 0.0f } }) == ARM);
        REQUIRE(skeleton.addBone("thigh2", HIPS, { { -0.1f, 1.1f, 0.0f } }) == 6);
        REQUIRE(skeleton.addBone("shin2", 6, { { -0.1f, 0.6f, 0.0f } }) == 7);
        REQUIRE(skeleton.addBone("foot2", 7, { { -0.1f, 0.1f, 0.0f } }) == OTHER_FOOT);
        addPose(skeleton, "idle", 2.0f, 0.0f, 0.0f);
        addPose(skeleton, "walk", 1.0f, 0.0f, 0.1f);
        addPose(skeleton, "run", 0.5f, 0.0f, 0.2f);
        addPose(skeleton, "wave", 1.0f, PI / 2.0f, 0.0f);
        // Its arm starts somewhere else and turns a quarter from there
        std::vector<BonePlace> frames;
        addFrame(frames, skeleton, 1.0f, 0.0f);
        addFrame(frames, skeleton, 1.0f + PI / 2.0f, 0.0f);
        REQUIRE(skeleton.addAnimation("swing", 1.0f, frames) >= 0);
        skeleton.addEvent(1, 0.25f, "footstep");
        skeleton.addEvent(1, 0.75f, "footstep");
        skeleton.addEvent(2, 0.125f, "footstep");
        skeleton.addEvent(2, 0.375f, "footstep");
        return skeleton;
    }

    const engine::MoveSet GAITS = { "gaits", { { "idle", {} }, { "walk", { 0.0f, 1.5f } }, { "run", { 0.0f, 4.5f } } } };

    float getArm(const engine::Animator& animator)
    {
        const Vector3 along = rotate({ 1.0f, 0.0f, 0.0f }, animator.getBonePlace(ARM).turn);
        return std::atan2(along.y, along.x);
    }

    void checkNear(Vector3 a, Vector3 b, float most = 0.002f)
    {
        CAPTURE(a.x);
        CAPTURE(a.y);
        CAPTURE(a.z);
        CHECK(distance(a, b) < most);
    }
}

TEST_CASE("Moving animations blend by speed")
{
    const engine::Skeleton skeleton = makePerson();
    const std::array<std::array<float, 2>, 6> expected = { { { 0.0f, 0.0f }, { 0.75f, 0.05f }, { 1.5f, 0.1f }, { 3.0f, 0.15f }, { 4.5f, 0.2f }, { 9.0f, 0.2f } } };
    for (const std::array<float, 2>& speed : expected)
    {
        engine::Animator animator(skeleton);
        animator.setMove(speed[0]);
        animator.play(GAITS, 0.0f);
        CAPTURE(speed[0]);
        CHECK(animator.getBonePlace(HIPS).position.y == doctest::Approx(1.1f + speed[1]).epsilon(0.002));
    }
}

TEST_CASE("Footsteps come once each, at the right pace for the speed")
{
    const engine::Skeleton skeleton = makePerson();
    // At 3 it's halfway, so a whole stride takes 0.75 seconds and has two
    const std::array<std::array<float, 2>, 4> expected = { { { 1.5f, 20.0f }, { 3.0f, 26.7f }, { 4.5f, 40.0f }, { 9.0f, 80.0f } } };
    for (const std::array<float, 2>& speed : expected)
    {
        engine::Animator animator(skeleton);
        animator.setMove(speed[0]);
        animator.play(GAITS, 0.0f);
        int steps = 0;
        for (int i = 0; i < 600; i++)
        {
            animator.update(1.0 / 60.0);
            steps += animator.hasHappened("footstep") ? 1 : 0;
            CHECK(animator.getEvents().size() <= 1);
        }
        CAPTURE(speed[0]);
        CHECK(std::abs((float)steps - speed[1]) <= 1.0f);
    }
    engine::Animator still(skeleton);
    still.play(GAITS);
    still.update(5.0);
    CHECK_FALSE(still.hasHappened("footstep"));
}

TEST_CASE("Events at the start and the end happen too")
{
    engine::Skeleton skeleton = makePerson();
    skeleton.addEvent(3, 0.0f, "start");
    skeleton.addEvent(3, 1.0f, "end");
    engine::Animator animator(skeleton);
    animator.play("wave", engine::Playback::ONCE);
    animator.update(0.1);
    CHECK(animator.hasHappened("start"));
    animator.update(0.1);
    CHECK_FALSE(animator.hasHappened("start"));
    animator.update(3.0);
    CHECK(animator.hasHappened("end"));
    animator.update(0.1);
    CHECK_FALSE(animator.hasHappened("end"));
}

TEST_CASE("A wave goes over a walk, then makes way for it again")
{
    const engine::Skeleton skeleton = makePerson();
    engine::Animator animator(skeleton);
    animator.play("walk", engine::Playback::LOOP, 0.0f);
    engine::LayerSettings settings;
    settings.fromBone = "spine";
    animator.playOver("wave", settings);
    CHECK(animator.isPlayingOver());
    animator.update(0.1);
    CHECK(getArm(animator) == doctest::Approx(PI / 4.0f).epsilon(0.01));
    animator.update(0.3);
    CHECK(getArm(animator) == doctest::Approx(PI / 2.0f).epsilon(0.01));
    CHECK(animator.getBonePlace(HIPS).position.y == doctest::Approx(1.2f)); // Still the walk's
    checkNear(animator.getBonePlace(FOOT).position, { 0.1f, 0.2f, 0.0f });
    animator.update(0.7);
    CHECK_FALSE(animator.isPlayingOver());
    animator.update(0.3);
    CHECK(getArm(animator) == doctest::Approx(0.0f).scale(1.0));
}

TEST_CASE("An added animation counts from its own start, and half strength does half")
{
    const engine::Skeleton skeleton = makePerson();
    engine::Animator animator(skeleton);
    animator.play("idle", engine::Playback::LOOP, 0.0f);
    engine::LayerSettings settings;
    settings.kind = engine::LayerKind::ADD;
    settings.fadeSeconds = 0.0f;
    animator.playOver("swing", settings, 2);
    animator.update(0.5);
    CHECK(getArm(animator) == doctest::Approx(PI / 4.0f).epsilon(0.01));
    animator.setLayerStrength(2, 0.5f);
    animator.update(0.0);
    CHECK(getArm(animator) == doctest::Approx(PI / 8.0f).epsilon(0.01));
}

TEST_CASE("Limbs reach places and bend the way they should")
{
    const engine::Skeleton skeleton = makePerson();
    engine::Animator animator(skeleton);
    const std::array<Vector3, 4> places = { Vector3{ 0.1f, 0.4f, 0.0f }, { 0.3f, 0.3f, 0.4f }, { 0.1f, 0.3f, -0.4f }, { -0.4f, 0.8f, 0.2f } };
    for (const Vector3& place : places)
    {
        animator.update(0.0);
        animator.reach(FOOT, place, 1.0f, { 0.0f, 0.0f, 1.0f });
        checkNear(animator.getBonePlace(FOOT).position, place);
        CHECK(distance(animator.getBonePlace(THIGH).position, animator.getBonePlace(SHIN).position) == doctest::Approx(0.5f));
        CHECK(distance(animator.getBonePlace(SHIN).position, animator.getBonePlace(FOOT).position) == doctest::Approx(0.5f));
        // The knee is in front of a line from the hip to the foot, and the foot still points forward
        const Vector3 middle = lerp(animator.getBonePlace(THIGH).position, animator.getBonePlace(FOOT).position, 0.5f);
        CHECK(animator.getBonePlace(SHIN).position.z > middle.z);
        checkNear(rotate({ 0.0f, 0.0f, 1.0f }, animator.getBonePlace(FOOT).turn), { 0.0f, 0.0f, 1.0f });
    }
    // Further than it can get, it stretches out towards it
    animator.update(0.0);
    animator.reach(FOOT, { 3.1f, 1.1f, 0.0f });
    checkNear(animator.getBonePlace(FOOT).position, { 1.1f, 1.1f, 0.0f }, 0.01f);
}

TEST_CASE("Looking at something turns only so far")
{
    const engine::Skeleton skeleton = makePerson();
    engine::Animator animator(skeleton);
    animator.lookAt(SPINE, { 5.0f, 1.3f, 5.0f }, 2.0f);
    checkNear(rotate({ 0.0f, 0.0f, 1.0f }, animator.getBonePlace(SPINE).turn), normalize(Vector3{ 1.0f, 0.0f, 1.0f }));
    animator.update(0.0);
    animator.lookAt(SPINE, { 5.0f, 1.3f, 0.0f }, PI / 6.0f);
    checkNear(rotate({ 0.0f, 0.0f, 1.0f }, animator.getBonePlace(SPINE).turn), { 0.5f, 0.0f, std::cos(PI / 6.0f) });
}

TEST_CASE("Feet stand on uneven ground, whichever way up it is")
{
    const engine::Skeleton skeleton = makePerson();
    const std::array<engine::Quaternion, 3> turns = { engine::identity(), engine::fromEuler(0.0f, 2.0f, 0.0f), engine::fromEuler(2.2f, 0.4f, 1.0f) };
    for (const engine::Quaternion& turn : turns)
    {
        const engine::Matrix transform = engine::makeScale({ 2.0f, 2.0f, 2.0f }) * engine::makeRotation(turn) * engine::makeTranslation({ 3.0f, 4.0f, 5.0f });
        const engine::Matrix back = engine::makeTranslation({ -3.0f, -4.0f, -5.0f }) * engine::makeRotation(inverse(turn));
        // A step 0.2 down under the second foot, and a slope under the first
        const Vector3 slope = normalize(Vector3{ 0.0f, 1.0f, 0.2f });
        const auto find = [&back, &turn, slope](Vector3 from, Vector3) -> engine::RayHit
        {
            Vector3 ground = engine::transform(from, back);
            const bool isFirst = ground.x > 0.0f;
            ground.y = isFirst ? 0.0f : -0.2f;
            const Vector3 point = rotate(ground, turn) + Vector3{ 3.0f, 4.0f, 5.0f };
            return { true, 1.0f, point, rotate(isFirst ? slope : Vector3{ 0.0f, 1.0f, 0.0f }, turn) };
        };
        engine::Animator animator(skeleton);
        engine::Feet feet(skeleton, { "foot", "foot2" });
        for (int i = 0; i < 120; i++)
        {
            animator.update(1.0 / 60.0);
            feet.update(animator, transform, find, 1.0f / 60.0f);
        }
        checkNear(animator.getBonePlace(FOOT).position, { 0.1f, 0.1f, 0.0f }, 0.005f);
        checkNear(animator.getBonePlace(OTHER_FOOT).position, { -0.1f, 0.0f, 0.0f }, 0.005f);
        CHECK(animator.getBonePlace(HIPS).position.y == doctest::Approx(1.0f).epsilon(0.002));
        checkNear(rotate({ 0.0f, 1.0f, 0.0f }, animator.getBonePlace(FOOT).turn), slope, 0.01f);
        feet.setOn(false);
        animator.update(1.0);
        feet.update(animator, transform, find, 1.0f);
        CHECK(animator.getBonePlace(HIPS).position.y == doctest::Approx(1.1f));
    }
}

TEST_CASE("An animator carries on when its model is loaded again with other bones")
{
    engine::Skeleton skeleton = makePerson();
    engine::Animator animator(skeleton);
    animator.play("walk", engine::Playback::LOOP, 0.0f);
    animator.playOver("wave", { .fromBone = "spine", .playback = engine::Playback::LOOP });
    animator.update(0.4);
    engine::Skeleton changed;
    REQUIRE(changed.addBone("spine", -1, { { 0.0f, 1.0f, 0.0f } }) == 0);
    addPose(changed, "walk", 1.0f, 0.0f, 0.5f);
    skeleton = changed;
    animator.update(0.1);
    REQUIRE(animator.getMoves().size() == 1);
    CHECK(animator.getPlaying() == "walk");
    CHECK(animator.getTime() == doctest::Approx(0.5f));
    CHECK(animator.getBonePlace(0).position.y == doctest::Approx(1.5f));
}
