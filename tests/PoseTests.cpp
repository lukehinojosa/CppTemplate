#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <vector>

#include <engine/Animator.h>
#include <engine/BoneMap.h>
#include <engine/Feet.h>
#include <engine/PoseSwitch.h>
#include <engine/Skeleton.h>

using engine::BonePlace;
using engine::Vector3;

namespace
{
    constexpr float PI = std::numbers::pi_v<float>;

    // Hips, and a leg swinging back along the ground and forward above it
    engine::Skeleton makeWalker(float stride)
    {
        engine::Skeleton skeleton;
        REQUIRE(skeleton.addBone("hips", -1, { { 0.0f, 1.0f, 0.0f } }) == 0);
        REQUIRE(skeleton.addBone("thigh", 0, { { 0.0f, 1.0f, 0.0f } }) == 1);
        REQUIRE(skeleton.addBone("shin", 1, { { 0.0f, 0.55f, 0.3f } }) == 2);
        REQUIRE(skeleton.addBone("foot", 2, { { 0.0f, 0.1f, 0.0f } }) == 3);
        std::vector<BonePlace> frames;
        for (int i = 0; i <= 60; i++)
        {
            const float part = (float)i / 60.0f;
            const bool isDown = part < 0.5f;
            const float z = isDown ? stride * (0.5f - part * 2.0f) : stride * ((part - 0.5f) * 2.0f - 0.5f);
            const float y = isDown ? 0.1f : 0.1f + 0.2f * std::sin((part - 0.5f) * 2.0f * PI);
            frames.push_back({ { 0.0f, 1.0f, 0.0f } });
            frames.push_back({ { 0.0f, 1.0f, 0.0f } });
            frames.push_back({ { 0.0f, 0.55f, 0.3f + z / 2.0f } });
            frames.push_back({ { 0.0f, y, z } });
        }
        REQUIRE(skeleton.addAnimation("walk", 60.0f, frames) == 0);
        return skeleton;
    }
}

TEST_CASE("Reaching eases up to the full length and never passes it")
{
    CHECK(engine::easeReach(0.5f, 1.0f, 0.1f) == 0.5f);
    CHECK(engine::easeReach(0.9f, 1.0f, 0.1f) == doctest::Approx(0.9f));
    float before = 0.0f;
    for (int i = 0; i < 100; i++)
    {
        const float now = engine::easeReach(0.02f * (float)i, 1.0f, 0.1f);
        CHECK(now >= before);
        CHECK(now < 1.0f);
        before = now;
    }
    CHECK(before > 0.99f);
}

TEST_CASE("Switching keeps both the place and the speed")
{
    constexpr float STEP = 1.0f / 120.0f;
    constexpr float SECONDS = 0.4f;
    // One sliding along at 1 m/s and turning, to one standing somewhere else
    const auto move = [](float time) { return BonePlace{ { time, 0.0f, 0.0f }, engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, time * 2.0f) }; };
    const std::array<BonePlace, 1> last = { move(0.5f) };
    const std::array<BonePlace, 1> before = { move(0.5f - STEP) };
    const std::array<BonePlace, 1> still = { BonePlace{ { 0.8f, 0.2f, 0.0f } } };
    engine::PoseSwitch change;
    change.reserve(1);
    change.start(last, before, STEP, SECONDS);
    change.aim(still);
    change.aimNext(still, STEP);
    std::array<BonePlace, 1> pose = still;
    change.apply(0.0f, pose);
    CHECK(distance(pose[0].position, last[0].position) < 1e-4f);
    CHECK(pose[0].turn.y == doctest::Approx(last[0].turn.y).epsilon(0.001));
    pose = still;
    change.apply(STEP, pose);
    CHECK((pose[0].position.x - last[0].position.x) / STEP == doctest::Approx(1.0f).epsilon(0.15));
    pose = still;
    change.apply(SECONDS * 0.999f, pose);
    CHECK(distance(pose[0].position, still[0].position) < 1e-4f);
}

TEST_CASE("An animator follows a pose it's given, and goes back to its animations smoothly")
{
    const engine::Skeleton skeleton = makeWalker(0.4f);
    engine::Animator animator(skeleton);
    animator.play("walk", engine::Playback::LOOP, 0.0f);
    animator.update(0.1);
    Vector3 before = engine::transform({}, animator.getBone(3));
    float jump = 0.0f;
    const std::array<BonePlace, 4> pose = { BonePlace{ { 0.0f, 1.0f, 0.0f } }, BonePlace{ { 0.0f, 1.0f, 0.0f } }, BonePlace{ { 0.0f, 0.6f, 0.2f } }, BonePlace{ { 0.0f, 0.4f, 0.3f } } };
    for (int i = 0; i < 120; i++)
    {
        if (i < 60)
        {
            animator.follow(pose, 0.3f);
        }
        else
        {
            animator.play("walk", engine::Playback::LOOP, 0.3f);
        }
        CHECK(animator.isFollowing() == (i < 60));
        animator.update(1.0 / 60.0);
        const Vector3 now = engine::transform({}, animator.getBone(3));
        jump = std::max(jump, distance(now, before));
        before = now;
        if (i == 59)
        {
            CHECK(distance(now, { 0.0f, 0.4f, 0.3f }) < 1e-3f);
        }
    }
    CHECK(jump < 0.06f);
    CHECK(animator.getPlaying() == "walk");
}

TEST_CASE("Feet on the ground don't slide when a walk is too fast or slow for the animation")
{
    const engine::Skeleton skeleton = makeWalker(0.5f);
    const auto findGround = [](Vector3 from, Vector3 to) -> engine::RayHit
    {
        if (from.y < 0.0f || to.y > 0.0f)
        {
            return {};
        }
        return { true, from.y, { from.x, 0.0f, from.z }, { 0.0f, 1.0f, 0.0f } };
    };
    for (const bool isHeld : { true, false })
    {
        CAPTURE(isHeld);
        engine::FootSettings settings;
        settings.holdWithin = isHeld ? 0.2f : 0.0f;
        engine::Animator animator(skeleton);
        engine::Feet feet(skeleton, { "foot" }, settings);
        animator.play("walk", engine::Playback::LOOP, 0.0f);
        float worst = 0.0f;
        float jump = 0.0f;
        Vector3 before{};
        for (int i = 0; i < 600; i++)
        {
            animator.update(1.0 / 120.0);
            // The animation goes at 1 m/s, and this at 1.2
            const engine::Matrix transform = engine::makeTranslation({ 0.0f, 0.0f, 0.01f * (float)i });
            feet.update(animator, transform, findGround, 1.0f / 120.0f);
            const Vector3 now = engine::transform({}, animator.getBone(3) * transform);
            const float part = animator.getTime();
            worst = i > 130 && part > 0.1f && part < 0.45f ? std::max(worst, distance(now, before)) : worst;
            jump = i > 130 ? std::max(jump, distance(now, before)) : 0.0f;
            before = now;
        }
        CAPTURE(worst);
        CHECK((worst < 0.0003f) == isHeld);
        CHECK(jump < 0.05f);
    }
}

TEST_CASE("Animations can be shared between bodies made differently")
{
    const auto turn = [](float angle) { return engine::fromAxisAngle({ 0.0f, 0.0f, 1.0f }, angle); };
    engine::Skeleton person;
    REQUIRE(person.addBone("waist", -1, { { 0.0f, 1.0f, 0.0f } }) == 0);
    REQUIRE(person.addBone("arm", 0, { { 0.0f, 1.5f, 0.0f }, turn(0.3f) }) == 1);
    REQUIRE(person.addBone("hand", 1, { { 0.5f, 1.5f, 0.0f }, turn(0.3f) }) == 2);
    // Twice as big, its arm hanging down at rest rather than held out
    engine::Skeleton giant;
    REQUIRE(giant.addBone("body", -1, {}) == 0);
    REQUIRE(giant.addBone("waist", 0, { { 0.0f, 4.0f, 0.0f } }) == 1);
    REQUIRE(giant.addBone("limb", 1, { { 0.0f, 5.0f, 0.0f } }) == 2);
    REQUIRE(giant.addBone("paw", 2, { { 0.0f, 4.0f, 0.0f } }) == 3);
    const std::array<engine::BoneMap::Pair, 3> pairs = { { { "waist", "waist" }, { "arm", "limb" }, { "hand", "paw" } } };
    const engine::BoneMap map(person, giant, pairs);
    CHECK(map.isWhole());

    // The arm goes from straight out to straight up
    const engine::Quaternion raised = turn(0.3f + PI / 2.0f);
    const std::vector<BonePlace> from = { person.getRestInModel(0), { { 0.0f, 1.5f, 0.0f }, raised }, { { 0.0f, 2.0f, 0.0f }, raised } };
    std::vector<BonePlace> to = { giant.getRestInModel(0), giant.getRestInModel(1), giant.getRestInModel(2), giant.getRestInModel(3) };
    map.apply(from, to);
    CHECK(distance(to[3].position, { 0.0f, 6.0f, 0.0f }) < 1e-3f);
    CHECK(distance(to[1].position, { 0.0f, 4.0f, 0.0f }) < 1e-6f);

    // Turning the giant takes its arm along
    const engine::Quaternion over = engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, PI / 2.0f);
    to = { giant.getRestInModel(0), { { 0.0f, 4.0f, 0.0f }, over }, { { 0.0f, 4.0f, 1.0f }, over }, { { 0.0f, 4.0f, 0.0f }, over } };
    map.apply(from, to);
    CHECK(distance(to[3].position, { 0.0f, 4.0f, 2.0f }) < 1e-3f);

    const std::array<engine::BoneMap::Pair, 2> wrong = { { { "waist", "waist" }, { "arm", "wing" } } };
    CHECK_FALSE(engine::BoneMap(person, giant, wrong).isWhole());
}
