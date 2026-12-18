#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <creatures/Animals.h>
#include <creatures/Creature.h>
#include <creatures/Crowd.h>
#include <creatures/Design.h>
#include <creatures/Mind.h>
#include <creatures/Mover.h>
#include <creatures/Moves.h>

#include "CreatureWorld.h"

using creatures::Creature;
using creatures::Design;
using creatures::LimbKind;
using engine::Vector3;

namespace
{
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
    constexpr float FRAME = 1.0f / 60.0f;
    constexpr float GRAVITY = 9.81f;

    creatures::Moves loadDogMoves()
    {
        const auto loaded = creatures::loadMoves(DOG_MOVES_FILE);
        REQUIRE(loaded);
        return loaded.getValue();
    }

    struct Moving
    {
        const char* pName;
        const char* pMoves;
    };

    // The animals with movements made for them
    constexpr std::array<Moving, 2> MOVING = { { { "dog", DOG_MOVES_FILE }, { "cat", CAT_MOVES_FILE } } };

    creatures::Moves loadMovesOf(const Moving& animal)
    {
        const auto loaded = creatures::loadMoves(animal.pMoves);
        REQUIRE(loaded);
        return loaded.getValue();
    }

    engine::Quaternion turnRound(float degrees)
    {
        return engine::fromAxisAngle(UP, engine::toRadians(degrees));
    }

    engine::Quaternion tip(float degrees)
    {
        return engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, engine::toRadians(degrees));
    }

    std::vector<Vector3> findJoints(const Creature& creature)
    {
        std::vector<Vector3> joints;
        for (const engine::BonePlace& place : creature.getPlaces())
        {
            joints.push_back(engine::transform(place.position, creature.getTransform()));
        }
        return joints;
    }

    // How suddenly any joint but those of the tail changes its speed, in times the pull of the Earth
    class Jolts
    {
    public:
        float update(const Creature& creature)
        {
            const std::vector<Vector3> now = findJoints(creature);
            std::vector<Vector3> speeds;
            float worst = 0.0f;
            for (std::size_t i = 0; i < now.size() && !mBefore.empty(); i++)
            {
                speeds.push_back((now[i] - mBefore[i]) / FRAME);
                const bool isTail = creature.getSkeleton().getBoneName((int)i).starts_with("tail");
                worst = mSpeeds.empty() || isTail ? worst : std::max(worst, distance(speeds[i], mSpeeds[i]) / FRAME / GRAVITY);
            }
            mBefore = now;
            mSpeeds = speeds;
            return worst;
        }

    private:
        std::vector<Vector3> mBefore;
        std::vector<Vector3> mSpeeds;
    };

    // How deep any of its body is in the world, as a share of how high its hips are
    float findClip(const Creature& creature, const CreatureWorld& world)
    {
        const Design& design = creature.getDesign();
        const std::vector<Vector3> joints = findJoints(creature);
        const std::vector<creatures::LimbDesign> limbs = design.getAllLimbs();
        float deepest = 0.0f;
        const auto check = [&deepest, &world](Vector3 from, Vector3 to, float fromRadius, float toRadius)
        {
            for (int i = 1; i < 5; i++)
            {
                // Paws are meant to touch, so not all the way to the end
                const float share = (float)i / 6.0f;
                deepest = std::max(deepest, world.findDepth(engine::lerp(from, to, share)) + engine::lerp(fromRadius, toRadius, share) * 0.8f);
            }
        };
        for (std::size_t i = 0; i + 2 < design.spine.size(); i++)
        {
            check(joints[i], joints[i + 1], design.spine[i].radius, design.spine[i + 1].radius);
        }
        for (std::size_t i = 0; i < limbs.size(); i++)
        {
            const std::size_t first = (std::size_t)creature.getFirstBone((int)i);
            const std::size_t count = limbs[i].joints.size();
            for (std::size_t joint = 0; joint + 1 < count; joint++)
            {
                const Vector3 end = joint + 2 < count ? joints[first + joint + 1] : creature.getTip((int)i);
                check(joints[first + joint], end, limbs[i].radii[joint], limbs[i].radii[joint + 1]);
            }
        }
        return deepest / design.getHipHeight();
    }

    // The same dog with other lengths: its legs, its back, its neck, and how far up its legs the middle joints are
    struct Build
    {
        const char* pName = "";
        float legs = 1.0f;
        float back = 1.0f;
        float neck = 1.0f;
        float joints = 0.0f;
    };

    Design reshape(const Design& dog, const Build& build)
    {
        Design made = dog;
        const float up = (build.legs - 1.0f) * (dog.limbs[0].joints.front().y - dog.limbs[0].joints.back().y);
        std::vector<Vector3> moved(dog.limbs.size());
        for (creatures::SpinePoint& point : made.spine)
        {
            point.place = { point.place.x, point.place.y + up, point.place.z * build.back };
        }
        for (std::size_t i = 0; i < dog.limbs.size(); i++)
        {
            creatures::LimbDesign& limb = made.limbs[i];
            const bool isLeg = limb.kind == creatures::LimbKind::LEG;
            const float longer = isLeg ? build.legs : limb.kind == creatures::LimbKind::NECK ? build.neck : 1.0f;
            const Vector3 was = limb.joints.front();
            const Vector3 start = was + Vector3{ 0.0f, up, dog.spine[(std::size_t)limb.spinePoint].place.z * (build.back - 1.0f) };
            const std::size_t last = limb.joints.size() - 1;
            moved[i] = start + (limb.joints[last] - was) * longer - limb.joints[last];
            for (std::size_t joint = 0; joint <= last; joint++)
            {
                const bool isMiddle = isLeg && joint > 0 && joint < last;
                limb.joints[joint] = start + (limb.joints[joint] - was) * longer + Vector3{ 0.0f, isMiddle ? build.joints : 0.0f, 0.0f };
            }
        }
        for (creatures::Detail& detail : made.details)
        {
            for (std::size_t i = 0; i < dog.limbs.size(); i++)
            {
                detail.place += dog.limbs[i].name == detail.limb ? moved[i] : Vector3{};
            }
        }
        return made;
    }

    // Which way every length of its legs and its neck goes, seen from the side, through one step
    std::vector<std::vector<float>> findWays(CreatureWalker& walker, Vector3 wanted)
    {
        constexpr std::size_t PARTS = 16;
        std::vector<std::vector<Vector3>> sums(PARTS);
        const std::vector<creatures::LimbDesign> limbs = walker.creature.getDesign().getAllLimbs();
        for (int i = 0; i < 360; i++)
        {
            walker.step(wanted);
            const std::vector<Vector3> joints = findJoints(walker.creature);
            std::vector<Vector3>& sum = sums[std::min((std::size_t)(walker.creature.getSteps().getPhase() * (float)PARTS), PARTS - 1)];
            std::size_t at = 0;
            for (std::size_t limb = 0; limb < limbs.size(); limb++)
            {
                const std::size_t first = (std::size_t)walker.creature.getFirstBone((int)limb);
                for (std::size_t joint = 0; joint + 2 < limbs[limb].joints.size() && limbs[limb].kind != creatures::LimbKind::TAIL; joint++)
                {
                    sum.resize(std::max(sum.size(), at + 1));
                    const Vector3 way = joints[first + joint + 1] - joints[first + joint];
                    sum[at] += normalize(Vector3{ 0.0f, way.y, way.z });
                    at++;
                }
            }
        }
        std::vector<std::vector<float>> ways;
        for (const std::vector<Vector3>& sum : sums)
        {
            std::vector<float>& part = ways.emplace_back();
            for (const Vector3 way : sum)
            {
                part.push_back(std::atan2(way.z, -way.y));
            }
        }
        return ways;
    }

    // Degrees apart, on average
    float compareWays(const std::vector<std::vector<float>>& a, const std::vector<std::vector<float>>& b)
    {
        float sum = 0.0f;
        int count = 0;
        for (std::size_t part = 0; part < std::min(a.size(), b.size()); part++)
        {
            for (std::size_t i = 0; i < std::min(a[part].size(), b[part].size()); i++)
            {
                sum += engine::toDegrees(std::abs(std::remainder(a[part][i] - b[part][i], 2.0f * std::numbers::pi_v<float>)));
                count++;
            }
        }
        return count > 0 ? sum / (float)count : 180.0f;
    }

    CreatureWorld makeRoom(std::string_view kind)
    {
        CreatureWorld world = makeFlatWorld();
        if (kind == "slopes")
        {
            for (int i = 0; i < 6; i++)
            {
                const engine::Quaternion turn = turnRound((float)i * 60.0f);
                world.blocks.push_back({ rotate(Vector3{ 0.0f, -1.2f, 7.0f }, turn), { 3.0f, 2.0f, 5.0f }, turn * tip(i % 2 == 0 ? -25.0f : 25.0f) });
            }
            return world;
        }
        world.blocks.push_back({ { 0.0f, 10.0f, 8.0f }, { 60.0f, 10.0f, 1.0f } });
        world.blocks.push_back({ { 0.0f, 10.0f, -8.0f }, { 60.0f, 10.0f, 1.0f } });
        world.blocks.push_back({ { 8.0f, 10.0f, 0.0f }, { 1.0f, 10.0f, 60.0f } });
        world.blocks.push_back({ { -8.0f, 10.0f, 0.0f }, { 1.0f, 10.0f, 60.0f } });
        if (kind == "sloped ceiling")
        {
            world.blocks.push_back({ { 0.0f, 2.0f, 0.0f }, { 9.0f, 1.0f, 12.0f }, tip(10.0f) });
        }
        if (kind == "rocks")
        {
            for (int i = 0; i < 30; i++)
            {
                const float far = 1.5f + 0.17f * (float)i;
                const float round = (float)i * 2.4f;
                const Vector3 half = { 0.5f, 0.12f + 0.1f * (float)(i % 4), 0.4f };
                world.blocks.push_back({ { far * std::cos(round), 0.05f, far * std::sin(round) }, half, engine::fromEuler(0.2f * std::sin((float)i), (float)i, 0.2f) });
            }
        }
        return world;
    }
}

TEST_CASE("Dogs and cats keep their whole bodies out of walls, slopes, ceilings and rocks")
{
    for (const Moving& animal : MOVING)
    {
        CAPTURE(std::string(animal.pName));
        const creatures::Moves moves = loadMovesOf(animal);
        const Design own = creatures::makeAnimal(animal.pName);
        const Design design = creatures::scaleDesign(own, 0.53f / own.getHipHeight()); // The rooms are laid out for a dog's size
        for (const char* kind : { "walls", "slopes", "sloped ceiling", "rocks" })
        {
            CAPTURE(std::string(kind));
            const CreatureWorld world = makeRoom(kind);
            for (const float speed : { 0.35f, 0.8f })
            {
                CAPTURE(speed);
                CreatureWalker walker(design, world);
                walker.creature.setMoves(moves);
                walker.mover.place({});
                const int frames = 1500;
                int clips = 0;
                float deepest = 0.0f;
                float went = 0.0f;
                for (int i = 0; i < frames; i++)
                {
                    const float turning = walker.mover.isBlocked() ? 1.2f : 0.15f * std::sin((float)i * 0.01f);
                    const Vector3 way = rotate(walker.mover.getPlace().getForward(), engine::fromAxisAngle(UP, turning));
                    walker.step(way * (speed * walker.getUnit()));
                    const float clip = findClip(walker.creature, world);
                    clips += clip > 0.1f ? 1 : 0;
                    deepest = std::max(deepest, clip);
                    went += length(walker.mover.getVelocity()) * FRAME;
                }
                CHECK((float)clips / (float)frames < 0.04f);
                CHECK(deepest < 0.35f);
                CHECK(went > 0.6f * speed * walker.getUnit() * (float)frames * FRAME); // Rather than by standing still
            }
        }
    }
}

TEST_CASE("Dogs and cats go into every movement and out of it without a jolt")
{
    for (const Moving& animal : MOVING)
    {
        CAPTURE(std::string(animal.pName));
        const creatures::Moves moves = loadMovesOf(animal);
        const Design dog = creatures::makeAnimal(animal.pName);
        const Design design = creatures::scaleDesign(dog, 0.7f / dog.getHipHeight());
        const CreatureWorld world = makeFlatWorld();
        for (const char* act : { "strike", "jump", "sit", "sniff", "stretch", "shake", "stop" })
        {
            CAPTURE(std::string(act));
            for (const float speed : { 0.0f, 0.5f, 1.8f })
            {
                CAPTURE(speed);
                for (int when = 120; when < 160; when += 5)
                {
                    CAPTURE(when);
                    CreatureWalker walker(design, world);
                    walker.creature.setMoves(moves);
                    walker.mover.place({});
                    Jolts jolts;
                    float worst = 0.0f;
                    for (int i = 0; i < 330; i++)
                    {
                        const Vector3 ahead = walker.mover.getPlace().getForward();
                        const std::string_view name = act;
                        if (i == when && name == "strike")
                        {
                            const int limb = walker.creature.findLimb("neck");
                            walker.creature.strike(limb, walker.creature.getTip(limb) + walker.mover.getVelocity() * 0.3f + ahead * 0.2f);
                        }
                        else if (i == when && name == "jump")
                        {
                            REQUIRE(walker.mover.jumpAhead(world.getFinder()));
                        }
                        else if (i == when && name != "stop")
                        {
                            CHECK(walker.creature.act(act));
                        }
                        const bool isStaying = i > when && name != "strike" && name != "jump";
                        walker.step(isStaying ? Vector3{} : ahead * (speed * walker.getUnit()));
                        const float jolt = jolts.update(walker.creature);
                        worst = i > 100 ? std::max(worst, jolt) : worst;
                    }
                    CHECK(worst < 90.0f);
                }
            }
        }
    }
}

TEST_CASE("A frame that takes too long doesn't show in how a dog moves")
{
    const creatures::Moves moves = loadDogMoves();
    const Design design = creatures::makeAnimal("dog");
    const CreatureWorld world = makeFlatWorld();
    const creatures::FindGround findGround = world.getFinder();
    const float height = design.getHipHeight();
    const float unit = std::sqrt(height * GRAVITY);
    for (const float speed : { 0.35f, 0.8f, 1.8f })
    {
        CAPTURE(speed);
        std::array<float, 3> fastest{};
        std::array<float, 3> furthest{};
        const std::array<float, 3> hitches = { FRAME, 0.1f, 0.25f };
        for (std::size_t kind = 0; kind < hitches.size(); kind++)
        {
            Creature creature(design);
            creatures::Mover mover(design);
            creature.setMoves(moves);
            mover.place({});
            creatures::Member member;
            member.pCreature = &creature;
            member.pMover = &mover;
            std::vector<Vector3> before;
            for (int i = 0; i < 900; i++)
            {
                const bool isHitch = i > 100 && i % 45 == 0;
                member.wanted = mover.getPlace().getForward() * (speed * unit);
                creatures::updateCrowd(std::span(&member, 1), mover.getPlace().position, findGround, isHitch ? hitches[kind] : FRAME);
                std::vector<Vector3> now;
                for (const engine::BonePlace& place : creature.getPlaces())
                {
                    now.push_back(place.position);
                }
                for (std::size_t k = 0; k + 3 < now.size() && i > 110 && !isHitch; k++)
                {
                    fastest[kind] = std::max(fastest[kind], distance(now[k], before[k]) / FRAME / unit);
                }
                before = now;
                for (const Creature::Foot& foot : creature.getFeet())
                {
                    const Vector3 off = foot.place.position - mover.getPlace().toWorld(foot.rest);
                    furthest[kind] = i > 110 ? std::max(furthest[kind], std::hypot(off.x, off.z) / height) : furthest[kind];
                }
            }
        }
        for (std::size_t kind = 1; kind < hitches.size(); kind++)
        {
            CAPTURE(hitches[kind]);
            CHECK(fastest[kind] < fastest[0] * 1.25f);
            CHECK(furthest[kind] < furthest[0] * 1.25f);
        }
    }
}

TEST_CASE("A dog left to itself goes places, looks about and rests")
{
    const creatures::Moves moves = loadDogMoves();
    const Design design = creatures::makeAnimal("dog");
    CreatureWorld world = makeFlatWorld();
    for (int i = 0; i < 26; i++)
    {
        const float far = 2.0f + 0.5f * (float)i;
        const float round = (float)i * 2.4f;
        const Vector3 half = { 0.2f + 0.2f * (float)(i % 4), i % 3 == 0 ? 2.0f : 0.15f * (float)(i % 5), 0.3f };
        world.blocks.push_back({ { far * std::cos(round), 0.0f, far * std::sin(round) }, half, turnRound((float)i * 57.0f) });
    }
    const creatures::FindGround findGround = world.getFinder();
    CreatureWalker walker(design, world);
    walker.creature.setMoves(moves);
    walker.mover.place({});
    creatures::MindSettings settings;
    settings.speed = 0.5f * walker.getUnit();
    creatures::Mind mind(settings, {}, 2);
    const int frames = 6000;
    std::array<int, 4> moods{};
    int clips = 0;
    int blocked = 0;
    int acts = 0;
    bool wasActing = false;
    float went = 0.0f;
    for (int i = 0; i < frames; i++)
    {
        walker.step(mind.update(walker.creature, walker.mover, UP, findGround, FRAME));
        moods[(std::size_t)mind.getMood()]++;
        clips += findClip(walker.creature, world) > 0.1f ? 1 : 0;
        blocked += walker.mover.isBlocked() ? 1 : 0;
        acts += walker.creature.isActing() && !wasActing ? 1 : 0;
        wasActing = walker.creature.isActing();
        went += length(walker.mover.getVelocity()) * FRAME;
    }
    CHECK(went > 40.0f);
    CHECK(acts >= 2);
    CHECK(std::all_of(moods.begin(), moods.end(), [](int count) { return count > 0; }));
    CHECK((float)blocked / (float)frames < 0.06f);
    CHECK((float)clips / (float)frames < 0.02f);
}

TEST_CASE("A dog bites what's in front of it, and only once, with its paws left to walk")
{
    const creatures::Moves moves = loadDogMoves();
    const CreatureWorld world = makeFlatWorld();
    const Design design = creatures::makeAnimal("dog");
    const float height = design.getHipHeight();
    for (const float speed : { 0.0f, 0.4f, 1.6f })
    {
        CAPTURE(speed);
        CreatureWalker walker(design, world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        walker.walk({}, 0.5f);
        walker.walk(Vector3{ 0.0f, 0.0f, 1.0f } * (speed * walker.getUnit()), 2.0f);
        const int neck = walker.creature.findLimb("neck");
        const Vector3 ahead = { -0.1f * height, -0.1f * height, 0.35f * height };
        const Vector3 right = walker.creature.getTip(neck) + walker.mover.getVelocity() * (walker.creature.getBeat() * 1.42f) + ahead;
        CHECK(walker.creature.findStriker(right) == neck);
        walker.creature.strike(neck, right);
        int hits = 0;
        float missed = 1.0e9f;
        for (int i = 0; i < 120; i++)
        {
            walker.step(Vector3{ 0.0f, 0.0f, 1.0f } * (speed * walker.getUnit()));
            const bool isHit = walker.creature.hasStruck(neck);
            hits += isHit ? 1 : 0;
            missed = isHit ? distance(walker.creature.getTip(neck), right) / height : missed;
        }
        CHECK(hits == 1);
        CHECK(missed < 0.15f);
        CHECK_FALSE(walker.creature.isBusy(neck));
    }
}

TEST_CASE("Running dogs and cats keep their speed through a jump, and go further the faster they run")
{
    for (const Moving& animal : MOVING)
    {
        CAPTURE(std::string(animal.pName));
        const creatures::Moves moves = loadMovesOf(animal);
        const CreatureWorld world = makeFlatWorld();
        const Design design = creatures::makeAnimal(animal.pName);
        float before = 0.0f;
        for (const float speed : { 1.0f, 1.6f, 2.6f })
        {
            CAPTURE(speed);
            CreatureWalker walker(design, world);
            walker.creature.setMoves(moves);
            walker.mover.place({});
            const Vector3 wanted = Vector3{ 0.0f, 0.0f, 1.0f } * (speed * walker.getUnit());
            walker.walk(wanted, 2.0f);
            REQUIRE(walker.mover.jumpAhead(world.getFinder()));
            float slowest = 1.0e9f;
            float flown = 0.0f;
            int airborne = 0;
            for (int i = 0; i < 120; i++)
            {
                walker.step(wanted);
                const float now = walker.mover.getVelocity().z;
                slowest = std::min(slowest, now / length(wanted));
                flown += walker.mover.getMotion().isInAir ? now * FRAME : 0.0f;
                airborne += walker.mover.getMotion().isInAir ? 1 : 0;
            }
            CHECK(slowest > 0.9f);
            CHECK(airborne > 15);
            CHECK(flown > before);
            before = flown;
        }
    }
}

TEST_CASE("Running dogs and cats jump a gap without stopping at the edge")
{
    for (const Moving& animal : MOVING)
    {
        CAPTURE(std::string(animal.pName));
        const creatures::Moves moves = loadMovesOf(animal);
        const Design design = creatures::makeAnimal(animal.pName);
        const float size = design.getHipHeight() / 0.53f; // As far for its size as for a dog
        CreatureWorld world;
        world.boxes = { { { -10.0f, -1.0f, -32.0f }, { 10.0f, 0.0f, 8.0f * size } }, { { -10.0f, -1.0f, 9.4f * size }, { 10.0f, 0.0f, 50.0f } } };
        CreatureWalker walker(design, world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        const Vector3 wanted = Vector3{ 0.0f, 0.0f, 1.0f } * (1.6f * walker.getUnit());
        walker.walk(wanted, 1.0f);
        float slowest = 1.0e9f;
        float lowest = 1.0e9f;
        for (int i = 0; i < 240; i++)
        {
            walker.step(wanted);
            slowest = std::min(slowest, walker.mover.getVelocity().z / length(wanted));
            lowest = std::min(lowest, walker.mover.getPlace().position.y);
        }
        CHECK(walker.mover.getPlace().position.z > 10.0f * size);
        CHECK(slowest > 0.85f);
        CHECK(lowest > -0.05f);
    }
}

TEST_CASE("Movements that can't be read are turned away")
{
    CHECK_FALSE(creatures::loadMoves("not_there.moves.json"));
    const creatures::Moves moves = loadDogMoves();
    for (const char* name : { "idle", "walk", "trot", "gallop", "sniff", "sit", "stretch", "shake", "jump", "running jump", "bite" })
    {
        CAPTURE(std::string(name));
        CHECK(moves.find(name) >= 0);
    }
    CHECK(moves.find("moonwalk") < 0);
}

TEST_CASE("Dogs and cats with other bone lengths move the same way")
{
    for (const Moving& animal : MOVING)
    {
        CAPTURE(std::string(animal.pName));
        const creatures::Moves moves = loadMovesOf(animal);
        const Design dog = creatures::makeAnimal(animal.pName);
        const CreatureWorld world = makeFlatWorld();
        const std::array<Build, 8> builds = { { { "long legs", 1.35f }, { "short legs", 0.7f }, { "long back", 1.0f, 1.35f }, { "short back", 1.0f, 0.75f },
                                                { "long neck", 1.0f, 1.0f, 1.5f }, { "short neck", 1.0f, 1.0f, 0.7f }, { "long all over", 1.3f, 1.3f, 1.3f }, { "shorter shins", 1.0f, 1.0f, 1.0f, -0.03f } } };
        for (const float speed : { 0.38f, 0.98f, 1.6f, 2.2f })
        {
            CAPTURE(speed);
            const auto walk = [&moves, &world, speed](const Design& design, FootReport& report)
            {
                CreatureWalker walker(design, world);
                walker.creature.setMoves(moves);
                walker.mover.place({});
                const Vector3 wanted = Vector3{ 0.0f, 0.0f, 1.0f } * (speed * walker.getUnit());
                walker.walk(wanted, 3.0f);
                report = walker.walk(wanted, 3.0f);
                return findWays(walker, wanted);
            };
            FootReport report;
            const std::vector<std::vector<float>> usual = walk(dog, report);
            for (const Build& build : builds)
            {
                CAPTURE(std::string(build.pName));
                const Design design = reshape(dog, build);
                REQUIRE(design.check().isOk());
                const float apart = compareWays(usual, walk(design, report));
                CHECK(apart < 8.0f);
                CHECK(report.missed < 0.01f);
                CHECK(report.slid < 0.01f);
                CHECK(report.sank < 0.01f);
            }
        }
    }
}

namespace
{
    struct StopReport
    {
        float far = 0.0f; // Hip heights it went on for
        float slid = 0.0f; // The most that a paw on the ground did in a frame, in hip heights
        float lowest = 1.0f; // That its rump got, in hip heights
        float away = 0.0f; // How far any paw is from where it stands once it's all over
        float jolt = 0.0f;
    };

    StopReport stopDog(const creatures::Moves& moves, float speed, float grip, int when)
    {
        const Design design = creatures::makeAnimal("dog");
        const float height = design.getHipHeight();
        CreatureWorld world = makeFlatWorld();
        CreatureWalker walker(design, world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        walker.walk({ 0.0f, 0.0f, speed * walker.getUnit() }, (float)when * FRAME);
        world.grip = grip;
        walker.mover.settings.daring = 1.0f;
        StopReport report;
        Jolts jolts;
        const float start = walker.mover.getPlace().position.z;
        for (int i = 0; i < 600; i++)
        {
            std::vector<Creature::Foot> before(walker.creature.getFeet().begin(), walker.creature.getFeet().end());
            walker.step({});
            report.jolt = std::max(report.jolt, jolts.update(walker.creature));
            report.lowest = std::min(report.lowest, findJoints(walker.creature).front().y / height);
            for (std::size_t foot = 0; foot < before.size(); foot++)
            {
                const Creature::Foot& now = walker.creature.getFeet()[foot];
                const bool isDown = !before[foot].isUp && !now.isUp;
                report.slid = isDown ? std::max(report.slid, distance(now.place.position, before[foot].place.position) / height) : report.slid;
            }
        }
        for (const Creature::Foot& foot : walker.creature.getFeet())
        {
            report.away = std::max(report.away, distance(foot.place.position, walker.creature.getPlace().toWorld(foot.rest)) / height);
        }
        report.far = (walker.mover.getPlace().position.z - start) / height;
        CHECK(length(walker.mover.getVelocity()) < 0.01f);
        return report;
    }
}

TEST_CASE("Dogs and cats that stop short from a run slide, and from a walk they don't")
{
    for (const Moving& animal : MOVING)
    {
        CAPTURE(std::string(animal.pName));
        const creatures::Moves moves = loadMovesOf(animal);
        for (int when = 200; when < 230; when += 5)
        {
            CAPTURE(when);
            const StopReport walked = stopDog(moves, 0.4f, 1.0f, when);
            CHECK(walked.slid < 0.004f);
            CHECK(walked.far < 0.4f);
            const StopReport ran = stopDog(moves, 2.2f, 1.0f, when);
            CHECK(ran.slid > 0.05f);
            CHECK(ran.far > 2.0f);
            CHECK(ran.far < 5.0f);
            CHECK(ran.lowest < 0.7f); // It leans back against it
            CHECK(ran.away < 0.2f); // And stands up straight afterwards
            CHECK(ran.jolt < 70.0f);
            const StopReport wet = stopDog(moves, 2.2f, 0.45f, when);
            const StopReport icy = stopDog(moves, 2.2f, 0.15f, when);
            CHECK(wet.far > ran.far * 1.8f);
            CHECK(icy.far > wet.far * 2.5f);
            CHECK(icy.jolt < 70.0f);
        }
    }
}

TEST_CASE("Legs get nowhere on ice until it has caught up with them")
{
    const creatures::Moves moves = loadDogMoves();
    const Design design = creatures::makeAnimal("dog");
    std::array<float, 2> far{};
    std::array<float, 2> backwards{};
    for (std::size_t i = 0; i < far.size(); i++)
    {
        CreatureWorld world = makeFlatWorld();
        world.grip = i == 0 ? 1.0f : 0.15f;
        CreatureWalker walker(design, world);
        walker.mover.settings.daring = 1.0f;
        walker.creature.setMoves(moves);
        walker.mover.place({});
        for (int frame = 0; frame < 60; frame++)
        {
            walker.step({ 0.0f, 0.0f, 1.5f * walker.getUnit() });
            backwards[i] = std::min(backwards[i], walker.creature.getSkid().z / walker.getUnit());
        }
        far[i] = walker.mover.getPlace().position.z;
        CHECK(walker.mover.isSkidding() == (i == 1));
    }
    CHECK(backwards[0] == 0.0f);
    CHECK(backwards[1] < -0.3f);
    CHECK(far[1] > 0.1f);
    CHECK(far[0] > far[1] * 3.0f);
}

TEST_CASE("A slope holds a dog when it's dry and not when it's icy")
{
    const creatures::Moves moves = loadDogMoves();
    const Design design = creatures::makeAnimal("dog");
    for (const float grip : { 1.0f, 0.15f })
    {
        CAPTURE(grip);
        CreatureWorld world;
        world.blocks.push_back({ {}, { 40.0f, 0.5f, 40.0f }, tip(20.0f) });
        world.grip = grip;
        CreatureWalker walker(design, world);
        walker.creature.setMoves(moves);
        const Vector3 start = world.cast({ 0.0f, 5.0f, 0.0f }, { 0.0f, -5.0f, 0.0f }).point;
        walker.mover.place(creatures::makeFrame(start, UP, { 0.0f, 0.0f, 1.0f }));
        walker.walk({}, 2.0f);
        const float dropped = start.y - walker.mover.getPlace().position.y;
        CHECK((grip < 1.0f ? dropped > 0.5f : std::abs(dropped) < 0.01f));
        CHECK(findClip(walker.creature, world) < 0.04f);
    }
}

TEST_CASE("A dog that slides into a wall stays out of it")
{
    const creatures::Moves moves = loadDogMoves();
    const Design design = creatures::makeAnimal("dog");
    for (const float turn : { 0.0f, 25.0f, 60.0f })
    {
        CAPTURE(turn);
        CreatureWorld world = makeFlatWorld();
        world.blocks.push_back({ { 0.0f, 1.0f, 18.0f }, { 12.0f, 2.0f, 0.3f }, turnRound(turn) });
        world.grip = 0.15f;
        CreatureWalker walker(design, world);
        walker.mover.settings.daring = 1.0f;
        walker.creature.setMoves(moves);
        walker.mover.place({});
        float deepest = 0.0f;
        for (int i = 0; i < 900; i++)
        {
            const bool isGoing = walker.mover.getPlace().position.z < 12.0f && i < 500;
            walker.step({ 0.0f, 0.0f, isGoing ? 2.0f * walker.getUnit() : 0.0f });
            deepest = std::max(deepest, findClip(walker.creature, world) / design.getHipHeight());
        }
        CHECK(deepest < 0.12f);
        CHECK(length(walker.mover.getVelocity()) < 0.05f);
    }
}

TEST_CASE("Dogs and cats sit on their bottoms")
{
    for (const Moving& animal : MOVING)
    {
        CAPTURE(std::string(animal.pName));
        const creatures::Moves moves = loadMovesOf(animal);
        const Design design = creatures::makeAnimal(animal.pName);
        const CreatureWorld world = makeFlatWorld();
        CreatureWalker walker(design, world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        walker.walk({}, 0.5f);
        REQUIRE(walker.creature.act("sit"));
        walker.walk({}, 2.5f);
        const std::vector<Vector3> joints = findJoints(walker.creature);
        const float radius = design.spine.front().radius;
        const Vector3 back = joints[design.spine.size() - 2] - joints.front();
        CHECK(joints.front().y - radius < 0.04f);
        CHECK(joints.front().y - radius > -0.01f);
        CHECK(engine::toDegrees(std::atan2(back.y, back.z)) > 40.0f);
        CHECK(walker.creature.isActing());
        walker.creature.stopActing();
        walker.walk({}, 4.0f);
        CHECK_FALSE(walker.creature.isActing());
        CHECK(findJoints(walker.creature).front().y > design.getHipHeight() * 0.9f);
    }
}

TEST_CASE("Running animals fly between their steps, and fall like anything else while they do")
{
    const creatures::Moves moves = loadDogMoves();
    const CreatureWorld world = makeFlatWorld();
    for (const char* pName : { "dog", "cat", "horse", "person", "bird" })
    {
        CAPTURE(pName);
        const Design design = creatures::makeAnimal(pName);
        CreatureWalker walker(design, world);
        if (std::string_view(pName) == "dog")
        {
            walker.creature.setMoves(moves);
        }
        walker.mover.place({});
        const Vector3 wanted = Vector3{ 0.0f, 0.0f, 2.0f } * walker.getUnit();
        walker.walk(wanted, 5.0f);
        std::vector<float> heights;
        std::vector<bool> isFlying;
        for (int i = 0; i < 300; i++)
        {
            walker.step(wanted);
            const std::vector<Vector3> joints = findJoints(walker.creature);
            heights.push_back(joints[design.spine.size() / 2].y);
            const std::span<const Creature::Foot> feet = walker.creature.getFeet();
            isFlying.push_back(std::all_of(feet.begin(), feet.end(), [](const Creature::Foot& foot) { return foot.isUp; }));
        }
        float pull = 0.0f;
        int flying = 0;
        for (std::size_t i = 2; i + 2 < heights.size(); i++)
        {
            pull += isFlying[i] ? (heights[i + 2] - 2.0f * heights[i] + heights[i - 2]) / (4.0f * FRAME * FRAME * GRAVITY) : 0.0f;
            flying += isFlying[i] ? 1 : 0;
        }
        CHECK(flying > 40);
        CHECK(pull / (float)std::max(flying, 1) < -0.6f);
        CHECK(pull / (float)std::max(flying, 1) > -1.5f);
    }
}

TEST_CASE("Dogs and cats stretch with their forelegs straight and their chests down")
{
    for (const Moving& animal : MOVING)
    {
        CAPTURE(std::string(animal.pName));
        const creatures::Moves moves = loadMovesOf(animal);
        const Design design = creatures::makeAnimal(animal.pName);
        const CreatureWorld world = makeFlatWorld();
        CreatureWalker walker(design, world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        walker.walk({}, 0.5f);
        REQUIRE(walker.creature.act("stretch"));
        walker.walk({}, 2.0f);
        const std::vector<Vector3> joints = findJoints(walker.creature);
        const engine::Skeleton& skeleton = walker.creature.getSkeleton();
        for (const char* pSide : { ".L", ".R" })
        {
            const std::string side = pSide;
            const Vector3 shoulder = joints[(std::size_t)skeleton.findBone("fore2" + side)];
            const Vector3 elbow = joints[(std::size_t)skeleton.findBone("fore3" + side)];
            const Vector3 wrist = joints[(std::size_t)skeleton.findBone("fore4" + side)];
            const float bent = distance(shoulder, wrist) / (distance(shoulder, elbow) + distance(elbow, wrist));
            CHECK(bent > 0.96f);
            CHECK(wrist.z > shoulder.z + design.getHipHeight() * 0.6f);
        }
        CHECK(joints[(std::size_t)skeleton.findBone("fore2.L")].y < design.getHipHeight() * 0.42f);
        CHECK(joints.front().y > design.getHipHeight());
    }
}
