#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <creatures/Animals.h>
#include <creatures/Creature.h>
#include <creatures/Crowd.h>
#include <creatures/Design.h>
#include <creatures/LimbShape.h>
#include <creatures/Mover.h>
#include <creatures/Rig.h>
#include <creatures/Skin.h>
#include <creatures/Steps.h>

#include "CreatureWorld.h"

using creatures::Creature;
using creatures::Design;
using engine::Vector3;

namespace
{
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
    constexpr Vector3 AHEAD = { 0.0f, 0.0f, 1.0f };

    Vector3 getWay(const Design& design)
    {
        return design.style.isSideways ? Vector3{ 1.0f, 0.0f, 0.0f } : AHEAD;
    }

    bool isSound(const Creature& creature)
    {
        const auto isFinite = [](const engine::BonePlace& place)
        { return std::isfinite(dot(place.position, place.position)) && std::isfinite(place.turn.w + place.turn.x + place.turn.y + place.turn.z); };
        return std::all_of(creature.getPlaces().begin(), creature.getPlaces().end(), isFinite);
    }
}

TEST_CASE("Every animal makes sense, and reads back from its file the same")
{
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        CHECK(design.name == name);
        REQUIRE(design.check().isOk());
        const core::Result<Design> again = creatures::readDesign(creatures::writeDesign(design));
        REQUIRE(again.isOk());
        const Design& read = again.getValue();
        CHECK(read.spine.size() == design.spine.size());
        CHECK(read.limbs.size() == design.limbs.size());
        CHECK(read.details.size() == design.details.size());
        CHECK(read.style.gaits.size() == design.style.gaits.size());
        CHECK(read.style.swing == doctest::Approx(design.style.swing));
        CHECK(read.getHipHeight() == doctest::Approx(design.getHipHeight()));
        CHECK(distance(read.limbs.back().joints.back(), design.limbs.back().joints.back()) < 1e-4f);
    }
}

TEST_CASE("Designs that don't make sense are turned away in words")
{
    Design design = creatures::makeAnimal("dog");
    design.spine.resize(1);
    CHECK_FALSE(design.check().isOk());
    design = creatures::makeAnimal("dog");
    design.limbs[0].spinePoint = 99;
    CHECK_FALSE(design.check().isOk());
    CHECK_FALSE(design.check().getError().empty());
    design = creatures::makeAnimal("dog");
    design.limbs[0].radii.pop_back();
    CHECK_FALSE(creatures::readDesign(creatures::writeDesign(design)).isOk());
}

TEST_CASE("Limbs get their tips to any place in reach and keep their lengths")
{
    for (const std::string& name : creatures::getAnimalNames())
    {
        for (const creatures::LimbDesign& limb : creatures::makeAnimal(name).limbs)
        {
            if (limb.kind != creatures::LimbKind::LEG && limb.kind != creatures::LimbKind::ARM)
            {
                continue;
            }
            CAPTURE(name);
            CAPTURE(limb.name);
            const creatures::LimbShape shape(limb.joints, limb.hip, limb.mostBend);
            std::vector<Vector3> joints(limb.joints.size());
            std::vector<engine::Quaternion> turns(joints.size() - 1);
            const float most = shape.getEasyReach();
            const float least = shape.getLeastReach();
            int misses = 0;
            for (int i = 0; i < 200; i++)
            {
                const float round = (float)i * 2.4f;
                const float height = 1.0f - 2.0f * ((float)i + 0.5f) / 200.0f;
                const float wide = std::sqrt(1.0f - height * height);
                const float far = engine::lerp(least * 1.02f, most * 0.99f, (float)(i % 7) / 6.0f);
                const Vector3 place = limb.joints.front() + Vector3{ wide * std::cos(round), height, wide * std::sin(round) } * far;
                const bool isThere = shape.solve(limb.joints.front(), engine::identity(), place, joints, turns);
                misses += isThere && distance(joints.back(), place) < most * 0.002f ? 0 : 1;
                for (std::size_t j = 1; j < joints.size(); j++)
                {
                    CHECK(distance(joints[j], joints[j - 1]) == doctest::Approx(distance(limb.joints[j], limb.joints[j - 1])).epsilon(0.001));
                }
            }
            CHECK(misses == 0);
        }
    }
}

TEST_CASE("Limbs come to full stretch gently")
{
    const creatures::LimbDesign leg = creatures::makeAnimal("person").limbs.front();
    const creatures::LimbShape shape(leg.joints, leg.hip, leg.mostBend);
    std::vector<Vector3> joints(leg.joints.size());
    std::vector<engine::Quaternion> turns(joints.size() - 1);
    Vector3 before{};
    float most = 0.0f;
    for (int i = 0; i <= 400; i++)
    {
        const float far = shape.getLength() * (0.8f + 0.4f * (float)i / 400.0f);
        const bool isThere = shape.solve({}, engine::identity(), { 0.0f, -far, 0.0f }, joints, turns);
        CHECK((isThere || far > shape.getEasyReach()));
        most = i > 0 ? std::max(most, distance(joints[1], before)) : 0.0f;
        before = joints[1];
    }
    CHECK(most < shape.getLength() * 0.02f);
}

TEST_CASE("Feet stay put on the ground at every animal's every gait")
{
    const CreatureWorld world = makeFlatWorld();
    for (const std::string& name : creatures::getAnimalNames())
    {
        const Design design = creatures::makeAnimal(name);
        for (const float speed : { 0.1f, 0.3f, 0.6f, 1.0f, 1.8f, 3.0f })
        {
            CAPTURE(name);
            CAPTURE(speed);
            core::resetFailedAsserts();
            CreatureWalker walker(design, world);
            walker.mover.place({});
            const Vector3 wanted = getWay(design) * (speed * walker.getUnit());
            walker.walk(wanted, 60.0f * std::sqrt(design.getHipHeight() / 9.81f) + 1.0f);
            // Ants step too quickly for the usual frames to show
            const float beat = std::sqrt(design.getHipHeight() / 9.81f);
            walker.walk(wanted, beat * 8.0f, UP, std::min(1.0f / 60.0f, beat / 4.0f));
            const FootReport report = walker.walk(wanted, 4.0f, UP, std::min(1.0f / 60.0f, beat / 4.0f));
            CHECK(length(walker.mover.getVelocity()) == doctest::Approx(length(wanted)).epsilon(0.03));
            CHECK(report.slid < 0.004f);
            CHECK(report.sank < 0.005f);
            CHECK(report.missed < 0.03f);
            CHECK(report.footfalls > 0);
            CHECK(report.down == doctest::Approx(walker.creature.getSteps().getGroundShare()).epsilon(0.12));
            // Slow ones always have something to stand on
            CHECK((report.noneDown == 0.0f || speed > 0.5f));
            CHECK(isSound(walker.creature));
            CHECK(core::getNumFailedAsserts() == 0);
        }
    }
}

TEST_CASE("A dog walks, trots and then gallops")
{
    const CreatureWorld world = makeFlatWorld();
    const Design design = creatures::makeAnimal("dog");
    CreatureWalker walker(design, world);
    walker.mover.place({});
    walker.walk(AHEAD * (0.3f * walker.getUnit()), 3.0f);
    CHECK(walker.creature.getSteps().getGait().name == "walk");
    walker.walk(AHEAD * (0.9f * walker.getUnit()), 4.0f);
    CHECK(walker.creature.getSteps().getGait().name == "trot");
    // Feet across from each other come down together
    const std::span<const creatures::Steps::Leg> legs = walker.creature.getSteps().getLegs();
    for (const creatures::Steps::Leg& leg : legs)
    {
        for (const creatures::Steps::Leg& other : legs)
        {
            const bool isAcross = leg.pair != other.pair && leg.side != other.side;
            CHECK((!isAcross || std::abs(std::remainder(leg.start - other.start, 1.0f)) < 0.05f));
        }
    }
    walker.walk(AHEAD * (2.0f * walker.getUnit()), 4.0f);
    CHECK(walker.creature.getSteps().getGait().name == "gallop");
}

TEST_CASE("Small creatures step quicker than big ones")
{
    const CreatureWorld world = makeFlatWorld();
    const std::array<float, 3> sizes = { 0.15f, 1.0f, 20.0f };
    std::array<int, 3> falls{};
    for (std::size_t i = 0; i < falls.size(); i++)
    {
        const Design design = creatures::scaleDesign(creatures::makeAnimal("cat"), sizes[i]);
        CreatureWalker walker(design, world);
        walker.mover.place({});
        const Vector3 wanted = AHEAD * (0.8f * walker.getUnit());
        walker.walk(wanted, 10.0f);
        const FootReport report = walker.walk(wanted, 10.0f);
        falls[i] = report.footfalls;
        CHECK(report.slid < 0.004f);
        CHECK((i < 2 || report.noneDown == 0.0f)); // A giant never leaves the ground
    }
    CHECK(falls[0] > falls[1] * 2);
    CHECK(falls[1] > falls[2] * 2);
}

TEST_CASE("Creatures step up and down, and stop in front of walls")
{
    for (const std::string name : { "person", "dog", "horse", "spider", "centaur" })
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        const float height = design.getHipHeight();
        CreatureWorld world = makeFlatWorld();
        for (int i = 0; i < 6; i++)
        {
            const float z = height * (6.0f + 1.5f * (float)i);
            const float end = z + height * (i == 5 ? 9.5f : 1.5f);
            world.boxes.push_back({ { -100.0f, -1.0f, z }, { 100.0f, height * 0.16f * (float)(i + 1), end } });
        }
        core::resetFailedAsserts();
        CreatureWalker walker(design, world);
        walker.mover.place({});
        const float speed = 0.5f * walker.getUnit();
        const FootReport report = walker.walk(AHEAD * speed, 22.0f * height / speed);
        CHECK(report.slid < 0.02f);
        CHECK(report.sank < 0.03f);
        CHECK(report.missed < 0.05f);
        CHECK(walker.mover.getPlace().position.z > height * 15.0f);
        CHECK(core::getNumFailedAsserts() == 0);

        world.boxes.push_back({ { -100.0f, 0.0f, height * 60.0f }, { 100.0f, height * 20.0f, height * 61.0f } });
        if (!design.style.isClinging)
        {
            // Too far down for a step, so it has to be put there
            walker.mover.place({ { 0.0f, 0.0f, height * 30.0f } });
            walker.walk(AHEAD * walker.getUnit(), 50.0f * height / walker.getUnit());
            CHECK(walker.mover.isBlocked());
            CHECK(walker.mover.getPlace().position.z < height * 60.0f);
            CHECK(walker.mover.getPlace().position.y < height * 0.1f);
        }
    }
}

TEST_CASE("Creatures stop at a cliff, or leap over a gap")
{
    const Design design = creatures::makeAnimal("cat");
    const float height = design.getHipHeight();
    for (const bool isGap : { false, true })
    {
        CAPTURE(isGap);
        CreatureWorld world;
        world.boxes.push_back({ { -10.0f, -10.0f, -10.0f }, { 10.0f, 0.0f, height * 12.0f } });
        if (isGap)
        {
            world.boxes.push_back({ { -10.0f, -10.0f, height * 14.5f }, { 10.0f, 0.0f, 1000.0f } });
        }
        core::resetFailedAsserts();
        CreatureWalker walker(design, world);
        walker.mover.place({});
        bool wasInAir = false;
        for (int i = 0; i < 400; i++)
        {
            walker.step(AHEAD * walker.getUnit());
            wasInAir = wasInAir || walker.mover.getMotion().isInAir;
        }
        CHECK(wasInAir == isGap);
        CHECK(walker.mover.getPlace().position.y == doctest::Approx(0.0f).epsilon(0.01).scale(1.0));
        CHECK((walker.mover.getPlace().position.z > height * 14.5f) == isGap);
        CHECK(isSound(walker.creature));
        CHECK(core::getNumFailedAsserts() == 0);
    }
}

TEST_CASE("A jump crouches first, and the feet land where the ground is")
{
    const CreatureWorld world = makeFlatWorld();
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        const float height = design.getHipHeight();
        core::resetFailedAsserts();
        CreatureWalker walker(design, world);
        walker.mover.place({});
        walker.walk({}, 0.5f);
        REQUIRE(walker.mover.jump(AHEAD * (height * 3.0f)));
        CHECK_FALSE(walker.mover.jump(AHEAD * height));
        const float standing = walker.creature.getPlaces()[0].position.y;
        float lowest = standing;
        float highest = 0.0f;
        bool wasFlying = false;
        for (int i = 0; i < 600 && walker.mover.isJumping(); i++)
        {
            walker.step({}, UP, 1.0f / 240.0f);
            wasFlying = wasFlying || walker.mover.getMotion().isInAir;
            lowest = wasFlying ? lowest : std::min(lowest, walker.creature.getPlaces()[0].position.y);
            highest = std::max(highest, walker.mover.getPlace().position.y);
        }
        CHECK(wasFlying);
        CHECK(lowest < standing - height * 0.12f);
        CHECK(highest > height * 0.2f);
        CHECK(distance(walker.mover.getPlace().position, AHEAD * (height * 3.0f)) < height * 0.2f);
        walker.walk({}, 3.0f);
        const FootReport after = walker.walk({}, 1.0f);
        CHECK(after.sank < 0.005f);
        CHECK(after.slid < 0.001f);
        for (const Creature::Foot& foot : walker.creature.getFeet())
        {
            CHECK_FALSE(foot.isFlying);
        }
        CHECK(isSound(walker.creature));
        CHECK(core::getNumFailedAsserts() == 0);
    }
}

TEST_CASE("A jump doesn't go through a wall")
{
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        const float height = design.getHipHeight();
        CreatureWorld world = makeFlatWorld();
        const float wall = height * 6.0f;
        world.boxes.push_back({ { -500.0f, -1.0f, wall }, { 500.0f, height * 60.0f, wall + height * 4.0f } });
        CreatureWalker walker(design, world);
        walker.mover.place({ AHEAD * (height * 3.5f), engine::identity() });
        walker.walk({}, 0.2f);
        REQUIRE(walker.mover.jump(AHEAD * (height * 8.0f)));
        for (int i = 0; i < 1200 && walker.mover.isJumping(); i++)
        {
            walker.step({}, UP, 1.0f / 240.0f);
            CHECK(walker.mover.getPlace().position.z < wall + height * 0.05f);
        }
        CHECK_FALSE(walker.mover.isJumping());
    }
}

TEST_CASE("Going round in circles only leans a body a little")
{
    const CreatureWorld world = makeFlatWorld();
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        CreatureWalker walker(design, world);
        walker.mover.place({});
        float steepest = 0.0f;
        for (int i = 0; i < 900; i++)
        {
            walker.step(rotate(walker.mover.getPlace().getForward(), engine::fromAxisAngle(UP, 0.4f)) * (0.5f * walker.getUnit()));
            const auto places = walker.creature.getPlaces();
            const std::size_t last = design.spine.size() - 2;
            const engine::Vector3 now = places[last].position - places[0].position;
            const engine::Vector3 rest = design.spine[last].place - design.spine[0].place;
            const float pitch = std::abs(now.y - rest.y) / length(rest);
            steepest = i < 300 || design.style.isLong ? steepest : std::max(steepest, pitch);
        }
        CHECK(steepest < 0.15f);
    }
}

TEST_CASE("Those that cling go from the floor to the ceiling, heads and tails out of both")
{
    for (const char* name : { "lizard", "spider", "ant" })
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        const float height = design.getHipHeight();
        const float wall = height * 12.0f;
        const float ceiling = height * 24.0f;
        CreatureWorld world = makeFlatWorld();
        world.boxes.push_back({ { -100.0f, -1.0f, wall }, { 100.0f, 100.0f, wall + 1.0f } });
        world.boxes.push_back({ { -100.0f, ceiling, -100.0f }, { 100.0f, ceiling + 1.0f, 100.0f } });
        CreatureWalker walker(design, world);
        walker.mover.place({});
        float deepest = 0.0f;
        const float frame = std::sqrt(height / 9.81f) / 20.0f; // Small ones go a long way for their size in a usual frame
        for (int i = 0; i < 6000 && walker.mover.getPlace().getUp().y > -0.98f; i++)
        {
            walker.step(walker.mover.getPlace().getForward() * (0.4f * walker.getUnit()), UP, frame);
            for (const engine::BonePlace& bone : walker.creature.getPlaces())
            {
                const engine::Vector3 place = engine::transform(bone.position, walker.creature.getTransform());
                deepest = std::max({ deepest, -place.y, place.y - ceiling, place.z - wall });
            }
        }
        CHECK(walker.mover.getPlace().getUp().y < -0.9f);
        CHECK(deepest < height * 0.55f);
    }
}

TEST_CASE("Longer falls end in deeper crouches")
{
    const Design design = creatures::makeAnimal("cat");
    const float height = design.getHipHeight();
    const CreatureWorld world = makeFlatWorld();
    const std::array<float, 2> starts = { 1.5f, 10.0f };
    std::array<float, 2> lowest = { 1.0f, 1.0f };
    for (std::size_t i = 0; i < lowest.size(); i++)
    {
        CreatureWalker walker(design, world);
        walker.mover.place({ { 0.0f, height * starts[i], 0.0f } });
        for (int step = 0; step < 240; step++)
        {
            walker.step({});
            lowest[i] = walker.mover.isJumping() ? lowest[i] : std::min(lowest[i], walker.creature.getPlaces()[0].position.y / height);
        }
    }
    CHECK(lowest[1] < lowest[0] - 0.05f);
}

TEST_CASE("Those that cling walk up walls, over the top and down the far side")
{
    for (const std::string name : { "spider", "ant", "centipede" })
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        const float height = design.getHipHeight();
        CreatureWorld world = makeFlatWorld();
        const float block = height * 30.0f;
        world.boxes.push_back({ { -block * 10.0f, 0.0f, block }, { block * 10.0f, block, block * 2.0f } });
        core::resetFailedAsserts();
        CreatureWalker walker(design, world);
        walker.mover.place({});
        bool wasUpright = false;
        bool wasOnTop = false;
        int lost = 0;
        int missed = 0;
        const float speed = 0.8f * walker.getUnit();
        const int steps = (int)(5.0f * block / speed * 60.0f);
        for (int i = 0; i < steps; i++)
        {
            walker.step(walker.mover.getPlace().getForward() * speed);
            const creatures::Frame& place = walker.mover.getPlace();
            wasUpright = wasUpright || (place.getUp().z < -0.95f && place.position.y > block * 0.3f);
            wasOnTop = wasOnTop || (place.getUp().y > 0.95f && place.position.y > block * 0.95f);
            lost += walker.mover.isJumping() ? 1 : 0;
            for (const Creature::Foot& foot : walker.creature.getFeet())
            {
                missed += foot.hasGround ? 0 : 1;
            }
        }
        CHECK(wasUpright);
        CHECK(wasOnTop);
        CHECK(lost == 0);
        CHECK((float)missed < (float)steps * (float)walker.creature.getFeet().size() * 0.02f);
        CHECK(walker.mover.getPlace().position.z > block * 1.95f);
        CHECK(isSound(walker.creature));
        CHECK(core::getNumFailedAsserts() == 0);
    }
}

TEST_CASE("Creatures walk all the way round a small planet")
{
    for (const std::string name : { "dog", "spider", "bird" })
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        const float radius = design.getHipHeight() * 12.0f;
        CreatureWorld world;
        world.balls.push_back({ {}, radius });
        core::resetFailedAsserts();
        CreatureWalker walker(design, world);
        walker.mover.place({ { 0.0f, radius, 0.0f } });
        bool wasUnderneath = false;
        float worst = 0.0f;
        const float speed = 0.5f * walker.getUnit();
        const int steps = (int)(6.4f * radius / speed * 60.0f);
        std::vector<Vector3> before(walker.creature.getFeet().size());
        std::vector<bool> wasDown(before.size(), false);
        for (int i = 0; i < steps; i++)
        {
            const creatures::Frame& place = walker.mover.getPlace();
            walker.step(place.getForward() * speed, normalize(place.position));
            for (std::size_t f = 0; f < before.size(); f++)
            {
                const Creature::Foot& foot = walker.creature.getFeet()[f];
                worst = wasDown[f] && !foot.isUp ? std::max(worst, distance(foot.place.position + foot.slip.now, before[f])) : worst;
                wasDown[f] = !foot.isUp;
                before[f] = foot.place.position + foot.slip.now;
            }
            wasUnderneath = wasUnderneath || place.position.y < -radius * 0.95f;
            CHECK(length(place.position) == doctest::Approx(radius).epsilon(0.03));
        }
        CHECK(wasUnderneath);
        CHECK(walker.mover.getPlace().position.y > 0.0f);
        CHECK(worst < design.getHipHeight() * 0.01f);
        CHECK(core::getNumFailedAsserts() == 0);
    }
}

TEST_CASE("More legs leave everything else where it was on the body")
{
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const Design plain = creatures::makeAnimal(name);
        const Design longer = creatures::addLegs(plain, 2);
        REQUIRE(longer.limbs.size() == plain.limbs.size() + 2);
        for (std::size_t i = 0; i < plain.limbs.size(); i++)
        {
            const engine::Vector3 before = plain.limbs[i].joints.front() - plain.spine[(std::size_t)plain.limbs[i].spinePoint].place;
            const engine::Vector3 after = longer.limbs[i].joints.front() - longer.spine[(std::size_t)longer.limbs[i].spinePoint].place;
            CHECK(distance(before, after) < 0.001f);
        }
        for (std::size_t i = 0; i < plain.details.size(); i++)
        {
            const auto isIts = [&plain, i](const creatures::LimbDesign& limb) { return limb.name == plain.details[i].limb; };
            const auto it = std::find_if(plain.limbs.begin(), plain.limbs.end(), isIts);
            if (it != plain.limbs.end())
            {
                const std::size_t limb = (std::size_t)(it - plain.limbs.begin());
                CHECK(distance(plain.details[i].place - it->joints.front(), longer.details[i].place - longer.limbs[limb].joints.front()) < 0.001f);
            }
        }
    }
}

TEST_CASE("A creature with a leg missing, or more of them, still walks")
{
    const CreatureWorld world = makeFlatWorld();
    const Design dog = creatures::makeAnimal("dog");
    const Design ant = creatures::makeAnimal("ant");
    const std::array<Design, 4> designs = { creatures::removeLeg(dog, dog.limbs.front().name, 1), creatures::addLegs(dog, 1),
                                            creatures::addLegs(creatures::makeAnimal("spider"), 3), creatures::removeLeg(ant, ant.limbs.front().name, -1) };
    const std::array<std::size_t, 4> feet = { 3, 6, 14, 5 };
    for (std::size_t i = 0; i < designs.size(); i++)
    {
        CAPTURE(i);
        REQUIRE(designs[i].check().isOk());
        core::resetFailedAsserts();
        CreatureWalker walker(designs[i], world);
        REQUIRE(walker.creature.getFeet().size() == feet[i]);
        walker.mover.place({});
        const Vector3 wanted = AHEAD * (0.35f * walker.getUnit());
        walker.walk(wanted, 3.0f);
        const FootReport report = walker.walk(wanted, 5.0f);
        CHECK(report.slid < 0.004f);
        CHECK(report.missed < 0.03f);
        CHECK(report.noneDown == 0.0f);
        CHECK(core::getNumFailedAsserts() == 0);
    }
}

TEST_CASE("A leg can stop walking to hold something, and the rest carry on")
{
    const CreatureWorld world = makeFlatWorld();
    const Design design = creatures::makeAnimal("ant");
    const float height = design.getHipHeight();
    core::resetFailedAsserts();
    CreatureWalker walker(design, world);
    walker.mover.place({});
    const Vector3 wanted = AHEAD * (0.5f * walker.getUnit());
    walker.walk(wanted, 1.0f);
    const int leg = walker.creature.findLimb(design.limbs.front().name, 1);
    REQUIRE(leg >= 0);
    CHECK(walker.creature.findLimb("wheel") == -1);
    walker.creature.carry(leg, { 0.0f, height * 0.4f, 0.0f });
    CHECK(walker.creature.isBusy(leg));
    CHECK(walker.creature.getSteps().countWalking() == 5);
    const FootReport report = walker.walk(wanted, 2.0f);
    CHECK(report.noneDown == 0.0f);
    CHECK(walker.creature.getTip(leg).y > height * 0.2f);
    walker.creature.release(leg);
    walker.walk(wanted, 1.0f);
    CHECK_FALSE(walker.creature.isBusy(leg));
    CHECK(walker.creature.getSteps().countWalking() == 6);
    const FootReport after = walker.walk(wanted, 2.0f);
    CHECK(after.slid < 0.004f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Arms reach for what they're given, and strikes land once")
{
    const CreatureWorld world = makeFlatWorld();
    CreatureWalker walker(creatures::makeAnimal("person"), world);
    walker.mover.place({});
    walker.walk({}, 0.5f);
    Creature& person = walker.creature;
    const int arm = person.findLimb("arm", 1);
    REQUIRE(arm >= 0);
    const Vector3 place = { 0.25f, 1.3f, 0.4f };
    person.reach(arm, place);
    walker.walk({}, 2.0f);
    CHECK(distance(person.getTip(arm), place) < 0.02f);
    CHECK_FALSE(person.isStretched(arm));
    person.reach(arm, { 0.0f, 1.0f, 9.0f });
    walker.walk({}, 2.0f);
    CHECK(person.isStretched(arm));

    const int other = person.findLimb("arm", -1);
    REQUIRE(other != arm);
    const Vector3 target = { -0.2f, 1.2f, 0.45f };
    person.strike(other, target);
    int hits = 0;
    float nearest = 1.0f;
    for (int i = 0; i < 180; i++)
    {
        walker.step({});
        hits += person.hasStruck(other) ? 1 : 0;
        nearest = std::min(nearest, distance(person.getTip(other), target));
    }
    CHECK(hits == 1);
    CHECK(nearest < 0.06f);
    CHECK_FALSE(person.isBusy(other));
    CHECK(person.isBusy(arm));
}

TEST_CASE("Heads turn to look, and back again")
{
    const CreatureWorld world = makeFlatWorld();
    CreatureWalker walker(creatures::makeAnimal("dog"), world);
    walker.mover.place({});
    walker.walk({}, 0.5f);
    const int neck = walker.creature.findLimb("neck");
    REQUIRE(neck >= 0);
    const float before = walker.creature.getTip(neck).x;
    walker.creature.lookAt({ 5.0f, 0.5f, 2.0f });
    walker.walk({}, 2.0f);
    const float during = walker.creature.getTip(neck).x;
    walker.creature.lookAhead();
    walker.walk({}, 2.0f);
    CHECK(during > before + 0.05f);
    CHECK(walker.creature.getTip(neck).x == doctest::Approx(before).epsilon(0.02).scale(1.0));
}

TEST_CASE("Creatures keep going through uneven frames and being put elsewhere")
{
    const CreatureWorld world = makeFlatWorld();
    const Vector3 elsewhere = { 50.0f, 0.0f, 50.0f };
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        CreatureWalker walker(design, world);
        walker.mover.place({});
        core::resetFailedAsserts();
        const Vector3 wanted = AHEAD * (1.5f * walker.getUnit());
        for (int i = 0; i < 300; i++)
        {
            walker.step(wanted, UP, i % 50 == 0 ? 0.5f : i % 3 == 0 ? 0.002f : 0.03f);
        }
        walker.mover.place({ elsewhere, engine::fromAxisAngle(UP, 2.0f) });
        walker.walk({}, 1.0f);
        CHECK(isSound(walker.creature));
        for (const Creature::Foot& foot : walker.creature.getFeet())
        {
            CHECK(distance(foot.place.position, elsewhere) < design.getHipHeight() * 30.0f);
        }
        CHECK(core::getNumFailedAsserts() == 0);
    }
}

TEST_CASE("A crowd moves the same as each of them would alone")
{
    const CreatureWorld world = makeFlatWorld();
    const creatures::FindGround finder = world.getFinder();
    const Design design = creatures::makeAnimal("dog");
    constexpr std::size_t COUNT = 40;
    std::vector<Creature> many(COUNT, Creature(design));
    std::vector<creatures::Mover> movers(COUNT, creatures::Mover(design));
    std::vector<creatures::Member> members(COUNT);
    for (std::size_t i = 0; i < COUNT; i++)
    {
        movers[i].place({ { (float)i * 2.0f, 0.0f, 0.0f } });
        members[i].pCreature = &many[i];
        members[i].pMover = &movers[i];
        members[i].wanted = AHEAD * 1.5f;
    }
    Creature alone(design);
    creatures::Mover mover(design);
    mover.place({});
    for (int i = 0; i < 240; i++)
    {
        creatures::updateCrowd(members, {}, finder, 1.0f / 60.0f);
        mover.update(AHEAD * 1.5f, UP, finder, 1.0f / 60.0f);
        alone.setCare(many[0].getCare());
        alone.update(mover.getMotion(), finder, 1.0f / 60.0f);
    }
    CHECK(many[0].getCare() == creatures::Care::FULL);
    CHECK(many[COUNT - 1].getCare() == creatures::Care::LITTLE);
    CHECK(distance(many[0].getPlaces()[4].position, alone.getPlaces()[4].position) < 1e-5f);
    for (const creatures::Mover& one : movers)
    {
        CHECK(one.getPlace().position.z == doctest::Approx(mover.getPlace().position.z).epsilon(0.05));
    }
}

TEST_CASE("Every animal's skin is whole and faces outwards")
{
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        const int bones = Creature(design).getSkeleton().getBoneCount();
        for (const float rounder : { 0.0f, 1.0f })
        {
            const std::vector<creatures::Skin::Part> parts = creatures::Skin::build(design, rounder);
            REQUIRE_FALSE(parts.empty());
            for (const creatures::Skin::Part& part : parts)
            {
                const engine::MeshData& shape = part.shape;
                CHECK(shape.positions.size() < 65536);
                CHECK(part.bones.size() <= engine::MOST_BONES);
                CHECK(std::all_of(part.bones.begin(), part.bones.end(), [bones](std::size_t bone) { return (int)bone < bones; }));
                REQUIRE(shape.bones.size() == shape.positions.size());
                float inside = 0.0f;
                float wrong = 0.0f;
                for (std::size_t i = 0; i < shape.indices.size(); i += 3)
                {
                    const Vector3 a = shape.positions[shape.indices[i]];
                    const Vector3 b = shape.positions[shape.indices[i + 1]];
                    const Vector3 c = shape.positions[shape.indices[i + 2]];
                    inside += dot(a, cross(b, c)); // Above 0 in all when it faces outwards
                    wrong += dot(cross(b - a, c - a), shape.normals[shape.indices[i]]) < 0.0f ? 1.0f : 0.0f;
                }
                CHECK(inside > 0.0f);
                CHECK(wrong < (float)shape.indices.size() / 3.0f * 0.02f);
                for (const std::array<float, 4>& shares : shape.boneShares)
                {
                    CHECK(shares[0] + shares[1] + shares[2] + shares[3] == doctest::Approx(1.0f));
                }
            }
        }
    }
}

TEST_CASE("A model's own bones can be walked by a creature")
{
    engine::Skeleton skeleton;
    REQUIRE(skeleton.addBone("root", -1, {}) == 0);
    REQUIRE(skeleton.addBone("hips", 0, { { 0.0f, 1.0f, -0.5f } }) == 1);
    REQUIRE(skeleton.addBone("chest", 1, { { 0.0f, 1.0f, 0.5f } }) == 2);
    creatures::RigNames names;
    names.spine = { "hips", "chest" };
    names.style = creatures::getStyle("dog");
    for (const float z : { -0.5f, 0.5f })
    {
        for (const float x : { 0.2f, -0.2f })
        {
            const std::string side = std::string(z < 0.0f ? "back" : "front") + (x > 0.0f ? "_left" : "_right");
            const int thigh = skeleton.addBone("thigh_" + side, z < 0.0f ? 1 : 2, { { x, 1.0f, z }, engine::fromEuler(1.2f, 0.0f, 0.3f) });
            const int shin = skeleton.addBone("shin_" + side, thigh, { { x, 0.55f, z + 0.08f }, engine::fromEuler(0.4f, 0.0f, 0.3f) });
            REQUIRE(skeleton.addBone("foot_" + side, shin, { { x, 0.1f, z } }) >= 0);
            names.limbs.push_back({ "thigh_" + side, "foot_" + side, creatures::LimbKind::LEG, creatures::HipKind::BALL, { 0.2f, 0.1f } });
        }
    }
    creatures::Rig rig(skeleton, names);
    REQUIRE(rig.isWhole());
    const CreatureWorld world = makeFlatWorld();
    CreatureWalker walker(rig.getDesign(), world);
    walker.mover.place({});
    engine::Animator animator(skeleton);
    for (int i = 0; i < 240; i++)
    {
        walker.step(AHEAD * 1.5f);
        rig.apply(walker.creature, animator);
        animator.update(1.0 / 60.0);
    }
    for (const Creature::Foot& foot : walker.creature.getFeet())
    {
        const std::string& name = names.limbs[(std::size_t)foot.limb].last;
        const Vector3 place = engine::transform({}, animator.getBone(skeleton.findBone(name)) * rig.getTransform(walker.creature));
        CHECK(distance(place, walker.creature.getTip(foot.limb)) < 0.01f);
    }
    names.limbs[0].last = "tail";
    CHECK_FALSE(creatures::Rig(skeleton, names).isWhole());
}
