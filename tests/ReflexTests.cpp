#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include <creatures/Animals.h>
#include <creatures/Crowd.h>
#include <creatures/Reflexes.h>

#include "CreatureWorld.h"

using engine::Vector3;

namespace
{
    constexpr float FRAME = 1.0f / 60.0f;
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };

    // One creature on flat ground, with a physics world
    struct Stage
    {
        CreatureWorld ground = makeFlatWorld();
        creatures::FindGround finder = ground.getFinder();
        cyclone::World world;
        cyclone::PlaneCollider floor;
        creatures::Creature creature;
        creatures::Mover mover;
        creatures::Reflexes reflexes;
        std::vector<creatures::Member> members;
        float height;
        float speed; // A hip height each beat

        explicit Stage(const creatures::Design& design)
            : creature(design), mover(design), reflexes(design), height(design.getHipHeight()), speed(std::sqrt(height * 9.81f))
        {
            world.colliders.push_back(&floor);
            creatures::quicken(world);
            mover.place(creatures::makeFrame({}, UP, { 0.0f, 0.0f, 1.0f }));
            creatures::Member member;
            member.pCreature = &creature;
            member.pMover = &mover;
            member.pReflexes = &reflexes;
            members.push_back(member);
        }

        void step(Vector3 wanted = {})
        {
            members[0].wanted = wanted;
            creatures::updateCrowd(members, {}, finder, FRAME);
            creatures::updateReflexes(members, world, finder, FRAME);
        }

        void run(float seconds, Vector3 wanted = {})
        {
            for (int i = 0; i < (int)(seconds / FRAME); i++)
            {
                step(wanted);
            }
        }

        // With a speed for its size, from the side
        void knock(float relative, Vector3 way = { 1.0f, 0.0f, 0.0f })
        {
            const Vector3 place = creature.getPlace().toWorld({ 0.0f, height, 0.0f }) - way * height;
            reflexes.knock(world, members[0], place, way * (relative * speed * reflexes.getMass()));
        }

        Vector3 findBone(std::size_t bone) const { return engine::transform(creature.getPlaces()[bone].position, creature.getTransform()); }
    };

#ifdef NDEBUG
    constexpr int BATTERING = 900; // Frames
#else
    constexpr int BATTERING = 150; // Debug builds are far slower
#endif

    // All of them, with the tiny ones made big enough for physics to tell them from a speck of dust
    std::vector<creatures::Design> getAnimals()
    {
        std::vector<creatures::Design> animals;
        for (const std::string& name : creatures::getAnimalNames())
        {
            const creatures::Design design = creatures::makeAnimal(name);
            animals.push_back(creatures::scaleDesign(design, std::max(0.1f / design.getHipHeight(), 1.0f)));
        }
        return animals;
    }
}

TEST_CASE("Every animal falls over from a hard knock, lies still and gets up as it was")
{
    for (const creatures::Design& design : getAnimals())
    {
        CAPTURE(design.name);
        Stage stage(design);
        stage.run(1.0f);
        const float stood = stage.findBone(0).y;
        stage.knock(1.2f);
        REQUIRE(stage.reflexes.isDown());
        float lowest = 1.0e9f;
        std::vector<Vector3> before(stage.creature.getPlaces().size());
        float jump = 0.0f;
        float all = 0.0f;
        while (!stage.reflexes.isSteady() && all < 20.0f)
        {
            for (std::size_t i = 0; i < before.size(); i++)
            {
                before[i] = stage.findBone(i);
            }
            stage.step();
            all += FRAME;
            for (std::size_t i = 0; i < before.size(); i++)
            {
                const Vector3 now = stage.findBone(i);
                REQUIRE(std::isfinite(dot(now, now)));
                lowest = std::min(lowest, now.y / stage.height);
                jump = std::max(jump, distance(now, before[i]) / FRAME / stage.speed);
            }
        }
        stage.run(1.0f);
        CHECK(stage.reflexes.isSteady());
        CHECK(stage.findBone(0).y == doctest::Approx(stood).epsilon(0.05));
        CHECK(lowest > -0.06f);
        CHECK(jump < 8.0f);
        CHECK(stage.world.bodies.empty());
    }
}

TEST_CASE("A light knock makes it step to catch itself, without falling")
{
    for (const creatures::Design& design : getAnimals())
    {
        CAPTURE(design.name);
        Stage stage(design);
        stage.run(1.0f);
        stage.knock(0.3f);
        REQUIRE(stage.reflexes.getFooting() == creatures::Footing::STUMBLING);
        int footfalls = 0;
        float moved = 0.0f;
        for (int i = 0; i < 240; i++)
        {
            stage.step();
            footfalls += (int)stage.creature.getFootfalls().size();
            moved = std::max(moved, stage.creature.getPlace().position.x / stage.height);
            CHECK_FALSE(stage.reflexes.isDown());
        }
        CHECK(moved > 0.1f);
        CHECK(moved < 1.0f);
        CHECK(footfalls >= 1);
        CHECK(stage.reflexes.isSteady());
    }
}

TEST_CASE("Something limp stays down until it's told to get up")
{
    Stage stage(creatures::makeAnimal("person"));
    stage.run(0.5f);
    stage.reflexes.settings.getsUp = false;
    stage.reflexes.drop(stage.world, stage.members[0]);
    stage.run(12.0f);
    CHECK(stage.reflexes.isDown());
    CHECK(stage.findBone(0).y < stage.height * 0.4f);
    stage.reflexes.getUp();
    stage.run(5.0f);
    CHECK(stage.reflexes.isSteady());
}

TEST_CASE("Knocks from every side, on the run and in the air, never leave one in pieces or in the ground")
{
    for (const creatures::Design& design : getAnimals())
    {
        CAPTURE(design.name);
        Stage stage(design);
        const std::size_t bones = stage.creature.getPlaces().size();
        const engine::Skeleton& skeleton = stage.creature.getSkeleton();
        for (int i = 0; i < BATTERING; i++)
        {
            if (i % 75 == 30)
            {
                const float round = (float)i * 1.7f;
                stage.knock(0.2f + (float)(i % 7) * 0.45f, { std::cos(round), 0.35f * std::sin(round * 2.0f), std::sin(round) });
            }
            if (i % 400 == 390)
            {
                (void)stage.mover.jumpAhead(stage.finder); // Not while it's down
            }
            stage.step(stage.creature.getPlace().getForward() * stage.speed);
            for (std::size_t bone = 0; bone < bones; bone++)
            {
                const Vector3 now = stage.findBone(bone);
                REQUIRE(std::isfinite(dot(now, now)));
                REQUIRE(now.y > stage.height * -0.1f);
                const int parent = skeleton.getParent((int)bone);
                if (parent >= 0)
                {
                    const float rest = distance(skeleton.getRestInModel((int)bone).position, skeleton.getRestInModel(parent).position);
                    REQUIRE(distance(now, stage.findBone((std::size_t)parent)) < rest + stage.height * 0.3f);
                }
            }
        }
        stage.run(15.0f);
        CHECK(stage.reflexes.isSteady());
    }
}

TEST_CASE("It's knocked down a slope and gets up standing on it")
{
    Stage stage(creatures::makeAnimal("dog"));
    const engine::Quaternion tilt = engine::fromAxisAngle({ 0.0f, 0.0f, 1.0f }, -0.3f);
    stage.ground.boxes.clear();
    stage.ground.blocks.push_back({ {}, { 100.0f, 1.0f, 100.0f }, tilt });
    stage.ground.blocks.back().middle = rotate({ 0.0f, -1.0f, 0.0f }, tilt);
    stage.floor.normal = cyclone::Vector3(std::sin(0.3f), std::cos(0.3f), 0.0f);
    stage.run(1.0f);
    stage.knock(1.5f);
    stage.run(12.0f);
    CHECK(stage.reflexes.isSteady());
    const Vector3 place = stage.creature.getPlace().position;
    CHECK(place.x > stage.height);
    CHECK(std::abs(stage.ground.findDepth(place)) < stage.height * 0.1f);
}

TEST_CASE("A sore leg is on the ground for less of the time, and a useless one isn't used")
{
    for (const std::string name : { "person", "dog", "horse", "spider" })
    {
        CAPTURE(name);
        const creatures::Design design = creatures::makeAnimal(name);
        for (const float hurt : { 0.7f, 1.0f })
        {
            const CreatureWorld ground = makeFlatWorld();
            CreatureWalker walker(design, ground);
            walker.creature.setHurt(walker.creature.getFeet()[0].limb, hurt);
            walker.walk({ 0.0f, 0.0f, walker.getUnit() * 0.35f }, 3.0f);
            const std::size_t feet = walker.creature.getFeet().size();
            std::vector<int> down(feet, 0);
            for (int i = 0; i < 600; i++)
            {
                walker.step({ 0.0f, 0.0f, walker.getUnit() * 0.35f });
                for (std::size_t foot = 0; foot < feet; foot++)
                {
                    const creatures::Creature::Foot& one = walker.creature.getFeet()[foot];
                    down[foot] += one.isUp ? 0 : 1;
                }
            }
            const int other = down[1];
            CHECK(walker.creature.getLameness() == doctest::Approx(hurt / (float)feet));
            CHECK((hurt < 0.9f ? down[0] > 60 : down[0] == 0));
            CHECK((float)down[0] < (float)other * 0.75f);
            // Once it's better, it walks on it again
            walker.creature.setHurt(walker.creature.getFeet()[0].limb, 0.0f);
            walker.walk({ 0.0f, 0.0f, walker.getUnit() * 0.35f }, 2.0f);
            const FootReport healed = walker.walk({ 0.0f, 0.0f, walker.getUnit() * 0.35f }, 4.0f);
            CHECK_FALSE(walker.creature.isBusy(walker.creature.getFeet()[0].limb));
            CHECK(healed.slid < 0.03f);
        }
    }
}
