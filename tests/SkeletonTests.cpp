#include <doctest/doctest.h>

#include <array>
#include <numbers>
#include <string>
#include <vector>

#include <engine/Animator.h>
#include <engine/Skeleton.h>

namespace
{
    constexpr float HALF_TURN = std::numbers::pi_v<float>;

    engine::BonePlace at(float x, float y, float turn = 0.0f)
    {
        return { { x, y, 0.0f }, engine::fromAxisAngle({ 0.0f, 0.0f, 1.0f }, turn) };
    }

    // An upper arm from the origin along x, and a lower arm hanging on it 2 further along
    engine::Skeleton makeArm()
    {
        engine::Skeleton skeleton;
        REQUIRE(skeleton.addBone("upper", -1, at(0.0f, 0.0f)) == 0);
        REQUIRE(skeleton.addBone("lower", 0, at(2.0f, 0.0f)) == 1);
        // Straight, then the whole arm turned to point up
        const std::array<engine::BonePlace, 4> raise = { at(0.0f, 0.0f), at(2.0f, 0.0f), at(0.0f, 0.0f, HALF_TURN / 2.0f),
                                                         at(0.0f, 2.0f, HALF_TURN / 2.0f) };
        REQUIRE(skeleton.addAnimation("raise", 1.0f, raise) == 0);
        const std::array<engine::BonePlace, 4> hold = { at(0.0f, 0.0f, HALF_TURN / 2.0f), at(0.0f, 2.0f, HALF_TURN / 2.0f),
                                                        at(0.0f, 0.0f, HALF_TURN / 2.0f), at(0.0f, 2.0f, HALF_TURN / 2.0f) };
        REQUIRE(skeleton.addAnimation("hold", 1.0f, hold) == 1);
        return skeleton;
    }

    void checkPoint(engine::Vector3 point, float x, float y)
    {
        CHECK(point.x == doctest::Approx(x).epsilon(0.001).scale(1.0));
        CHECK(point.y == doctest::Approx(y).epsilon(0.001).scale(1.0));
        CHECK(point.z == doctest::Approx(0.0f).epsilon(0.001).scale(1.0));
    }
}

TEST_CASE("Skeletons find bones and animations by name")
{
    const engine::Skeleton skeleton = makeArm();
    CHECK(skeleton.findBone("lower") == 1);
    CHECK(skeleton.findBone("tail") == -1);
    CHECK(skeleton.findAnimation("hold") == 1);
    CHECK(skeleton.findAnimation("sit") == -1);
    CHECK(skeleton.getAnimationName(0) == "raise");
    CHECK(skeleton.getSeconds(0) == doctest::Approx(1.0f));
}

TEST_CASE("Skeletons turn away bones and animations that don't fit")
{
    engine::Skeleton skeleton;
    CHECK(skeleton.addBone("early", 0, at(0.0f, 0.0f)) == -1);
    REQUIRE(skeleton.addBone("first", -1, at(0.0f, 0.0f)) == 0);
    REQUIRE(skeleton.addBone("second", 0, at(0.0f, 0.0f)) == 1);
    const std::array<engine::BonePlace, 3> uneven{};
    CHECK(skeleton.addAnimation("uneven", 60.0f, uneven) == -1);
    CHECK(skeleton.addAnimation("empty", 60.0f, {}) == -1);
    CHECK(skeleton.getAnimationCount() == 0);
}

TEST_CASE("A model at rest isn't moved by its bones")
{
    engine::Skeleton skeleton;
    const engine::Quaternion turn = engine::fromEuler(0.4f, -1.1f, 0.7f);
    REQUIRE(skeleton.addBone("root", -1, { { 1.0f, 2.0f, 3.0f }, turn, { 0.01f, 0.01f, 0.01f } }) == 0);
    REQUIRE(skeleton.addBone("tip", 0, { { -2.0f, 0.5f, 1.0f }, engine::fromEuler(1.0f, 0.2f, 0.0f), { 0.02f, 0.02f, 0.02f } }) == 1);
    const engine::Animator animator(skeleton);
    REQUIRE(animator.getMoves().size() == 2);
    for (const engine::Matrix& move : animator.getMoves())
    {
        const engine::Vector3 point = engine::transform({ 5.0f, -4.0f, 2.0f }, move);
        CHECK(point.x == doctest::Approx(5.0f).epsilon(0.001));
        CHECK(point.y == doctest::Approx(-4.0f).epsilon(0.001));
        CHECK(point.z == doctest::Approx(2.0f).epsilon(0.001));
    }
}

TEST_CASE("Limbs keep their length between two frames")
{
    const engine::Skeleton skeleton = makeArm();
    engine::Animator animator(skeleton);
    animator.play("raise", engine::Playback::ONCE, 0.0f);
    animator.setTime(0.5f);
    const float reach = std::numbers::sqrt2_v<float>; // Half way up, and still 2 long
    checkPoint(engine::transform({}, animator.getBone(1)), reach, reach);
    // What's a bit further along the lower arm goes with it
    checkPoint(engine::transform({ 4.0f, 0.0f, 0.0f }, animator.getMoves()[1]), reach * 2.0f, reach * 2.0f);
}

TEST_CASE("Animations start over, or stop at their end")
{
    const engine::Skeleton skeleton = makeArm();
    engine::Animator animator(skeleton);
    animator.play("raise", engine::Playback::LOOP, 0.0f);
    animator.update(1.25);
    CHECK(animator.getTime() == doctest::Approx(0.25f));
    CHECK(!animator.isFinished());

    animator.play("hold", engine::Playback::ONCE, 0.0f);
    animator.update(0.5);
    CHECK(!animator.isFinished());
    animator.update(5.0);
    CHECK(animator.isFinished());
    CHECK(animator.getTime() == doctest::Approx(1.0f));
    animator.play("hold", engine::Playback::ONCE);
    CHECK(!animator.isFinished());
    CHECK(animator.getTime() == 0.0f);
}

TEST_CASE("Animations can go backwards or stand still")
{
    const engine::Skeleton skeleton = makeArm();
    engine::Animator animator(skeleton);
    animator.play("raise", engine::Playback::LOOP, 0.0f);
    animator.setSpeed(-1.0f);
    animator.update(0.25);
    CHECK(animator.getTime() == doctest::Approx(0.75f));
    animator.setSpeed(0.0f);
    animator.update(10.0);
    CHECK(animator.getTime() == doctest::Approx(0.75f));
}

TEST_CASE("Asking for what's already playing changes nothing, and neither does a name that isn't there")
{
    const engine::Skeleton skeleton = makeArm();
    engine::Animator animator(skeleton);
    animator.play("raise");
    animator.update(0.5);
    animator.play("raise");
    animator.play("dance");
    CHECK(animator.getPlaying() == "raise");
    CHECK(animator.getTime() == doctest::Approx(0.5f));
}

TEST_CASE("One animation fades into the next without a jump")
{
    const engine::Skeleton skeleton = makeArm();
    engine::Animator animator(skeleton);
    checkPoint(engine::transform({}, animator.getBone(1)), 2.0f, 0.0f);
    animator.play("hold", engine::Playback::LOOP, 0.5f);
    checkPoint(engine::transform({}, animator.getBone(1)), 2.0f, 0.0f);
    animator.update(0.25);
    const float reach = std::numbers::sqrt2_v<float>;
    checkPoint(engine::transform({}, animator.getBone(1)), reach, reach);
    animator.update(0.3);
    checkPoint(engine::transform({}, animator.getBone(1)), 0.0f, 2.0f);
}

TEST_CASE("An animator without a model does nothing")
{
    engine::Animator animator;
    animator.update(0.1);
    CHECK(animator.getPlaying().empty());
    CHECK(animator.getMoves().empty());
}
