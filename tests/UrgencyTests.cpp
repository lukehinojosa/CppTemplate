#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include <creatures/Animals.h>
#include <creatures/Creature.h>
#include <creatures/Design.h>
#include <creatures/Mind.h>
#include <creatures/Mover.h>
#include <creatures/Moves.h>

#include "CreatureWorld.h"

using creatures::Design;
using engine::Vector3;

// When a creature takes its time, when it can't, and how it settles afterwards
namespace
{
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
    constexpr float FRAME = 1.0f / 60.0f;
    constexpr float CLIFF = 12.0f; // How far ahead the ground ends

    creatures::Moves loadDogMoves()
    {
        const auto loaded = creatures::loadMoves(DOG_MOVES_FILE);
        REQUIRE(loaded);
        return loaded.getValue();
    }

    CreatureWorld makeCliff(float grip)
    {
        CreatureWorld world;
        world.boxes.push_back({ { -60.0f, -1.0f, -60.0f }, { 60.0f, 0.0f, CLIFF } });
        world.boxes.push_back({ { -60.0f, -9.0f, -60.0f }, { 60.0f, -8.0f, 80.0f } });
        world.grip = grip;
        return world;
    }

    creatures::MindSettings makeWishes(float speed)
    {
        creatures::MindSettings wishes;
        wishes.speed = speed;
        wishes.isWandering = false;
        return wishes;
    }

    // One frame of doing what it has in mind
    void think(CreatureWalker& walker, creatures::Mind& mind, const creatures::FindGround& findGround)
    {
        const Vector3 wanted = mind.update(walker.creature, walker.mover, UP, findGround, FRAME);
        walker.mover.settings.daring = mind.getDaring();
        walker.step(wanted);
    }

    // How straight a foreleg is, where 1 is all the way
    float findStraightness(const creatures::Creature& creature, const std::string& side)
    {
        const auto find = [&creature, &side](const char* pBone) { return creature.getPlaces()[(std::size_t)creature.getSkeleton().findBone(pBone + side)].position; };
        const Vector3 shoulder = find("fore2");
        const Vector3 elbow = find("fore3");
        const Vector3 wrist = find("fore4");
        return distance(shoulder, wrist) / (distance(shoulder, elbow) + distance(elbow, wrist));
    }

    // How often it picks a foot up again once it has stopped
    int countSettling(const creatures::Moves& moves, float speed, float daring, int when)
    {
        const CreatureWorld world = makeFlatWorld();
        CreatureWalker walker(creatures::makeAnimal("dog"), world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        walker.walk({ 0.0f, 0.0f, speed * walker.getUnit() }, (float)when * FRAME);
        walker.mover.settings.daring = daring;
        int lifts = 0;
        for (int i = 0; i < 400; i++)
        {
            std::vector<creatures::Creature::Foot> before(walker.creature.getFeet().begin(), walker.creature.getFeet().end());
            const bool isStill = length(walker.mover.getVelocity()) < walker.getUnit() * 0.04f;
            walker.step({});
            for (std::size_t foot = 0; foot < before.size() && isStill; foot++)
            {
                lifts += walker.creature.getFeet()[foot].isUp && !before[foot].isUp ? 1 : 0;
            }
        }
        const float away = distance(walker.creature.getPlace().position, walker.mover.getPlace().position);
        CHECK(away < walker.creature.getHipHeight() * 0.4f);
        return lifts;
    }
}

TEST_CASE("A dog that stops moves its body over its feet, and hardly any of them again")
{
    const creatures::Moves moves = loadDogMoves();
    for (const float speed : { 0.4f, 0.9f, 1.6f, 2.2f })
    {
        CAPTURE(speed);
        int lifts = 0;
        for (int when = 300; when < 350; when += 5)
        {
            const int now = countSettling(moves, speed, 0.0f, when);
            CHECK(now <= 4);
            lifts += now;
        }
        CHECK(lifts <= 24);
    }
    CHECK(countSettling(moves, 2.0f, 1.0f, 300) == 0); // It comes forward over them after a skid
}

TEST_CASE("A dog stretches with straight forelegs on ground that falls away or rises")
{
    const creatures::Moves moves = loadDogMoves();
    const Design design = creatures::makeAnimal("dog");
    for (const float slope : { 5.0f, 12.0f, 20.0f, -10.0f, -20.0f })
    {
        CAPTURE(slope);
        CreatureWorld world;
        const engine::Quaternion turn = engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, engine::toRadians(slope));
        world.boxes.push_back({ { -5.0f, -3.0f, -5.0f }, { 5.0f, 0.0f, 0.15f } });
        world.blocks.push_back({ Vector3{ 0.0f, 0.0f, 0.15f } + rotate(Vector3{ 0.0f, -1.0f, 2.0f }, turn), { 5.0f, 1.0f, 2.0f }, turn });
        CreatureWalker walker(design, world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        walker.walk({}, 0.5f);
        REQUIRE(walker.creature.act("stretch"));
        walker.walk({}, 2.0f);
        for (const char* pSide : { ".L", ".R" })
        {
            CHECK(findStraightness(walker.creature, pSide) > 0.9f);
        }
        for (const creatures::Creature::Foot& foot : walker.creature.getFeet())
        {
            const float out = walker.mover.getPlace().toLocal(foot.place.position).z - foot.rest.z;
            CHECK((foot.rest.z < 0.0f || out > design.getHipHeight() * 0.6f));
            CHECK(std::abs(world.findDepth(foot.place.position)) < 0.01f);
        }
    }
}

TEST_CASE("A dog slows down in time for where it's going, however slippery it is")
{
    const creatures::Moves moves = loadDogMoves();
    const Vector3 goal = { 2.0f, 0.0f, 14.0f };
    for (const float grip : { 1.0f, 0.45f, 0.15f })
    {
        CAPTURE(grip);
        CreatureWorld world = makeFlatWorld();
        world.grip = grip;
        const creatures::FindGround findGround = world.getFinder();
        CreatureWalker walker(creatures::makeAnimal("dog"), world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        creatures::Mind mind(makeWishes(1.8f * walker.getUnit()), {}, 4);
        mind.goTo(goal);
        float slid = 0.0f;
        float fastest = 0.0f;
        for (int i = 0; i < 900; i++)
        {
            think(walker, mind, findGround);
            slid += length(walker.creature.getSkid()) * FRAME;
            fastest = std::max(fastest, length(walker.mover.getVelocity()) / walker.getUnit());
        }
        CHECK(slid < 0.02f);
        CHECK(distance(walker.mover.getPlace().position, goal) < 1.2f);
        CHECK((grip < 0.2f ? fastest < 1.5f : fastest > 1.6f)); // It doesn't trust the ice
    }
}

TEST_CASE("A dog pulls up short when what it's following does, and slides if it has to")
{
    const creatures::Moves moves = loadDogMoves();
    CreatureWorld world = makeFlatWorld();
    world.grip = 0.45f;
    const creatures::FindGround findGround = world.getFinder();
    CreatureWalker walker(creatures::makeAnimal("dog"), world);
    walker.creature.setMoves(moves);
    walker.mover.place({});
    creatures::Mind mind(makeWishes(0.8f * walker.getUnit()), {}, 4);
    Vector3 leader = { 0.0f, 0.0f, 2.0f };
    float slidBefore = 0.0f;
    float slidAfter = 0.0f;
    float daring = 0.0f;
    for (int i = 0; i < 700; i++)
    {
        const Vector3 speed = { 0.0f, 0.0f, i < 400 ? 1.6f * walker.getUnit() : 0.0f };
        leader += speed * FRAME;
        mind.follow(leader, speed);
        think(walker, mind, findGround);
        const float slid = length(walker.creature.getSkid()) * FRAME;
        slidBefore += i > 200 && i < 400 ? slid : 0.0f;
        slidAfter += i >= 400 ? slid : 0.0f;
        daring = i >= 400 ? std::max(daring, mind.getDaring()) : daring;
    }
    CHECK(slidBefore < 0.01f);
    CHECK(slidAfter > 0.1f);
    CHECK(daring > 0.9f);
    CHECK(mind.getDaring() < 0.1f);
    CHECK(length(walker.mover.getVelocity()) < 0.01f);
    CHECK(distance(walker.mover.getPlace().position, leader) < 2.0f);
}

TEST_CASE("In a hurry a dog whips round and runs the other way while it's still sliding")
{
    const creatures::Moves moves = loadDogMoves();
    const CreatureWorld world = makeFlatWorld();
    for (const float daring : { 0.0f, 1.0f })
    {
        CAPTURE(daring);
        CreatureWalker walker(creatures::makeAnimal("dog"), world);
        walker.creature.setMoves(moves);
        walker.mover.place({});
        walker.mover.settings.daring = daring;
        const Vector3 wanted = { 0.0f, 0.0f, 2.0f * walker.getUnit() };
        walker.walk(wanted, 4.0f);
        int round = 0;
        int backwards = 0;
        int stood = 0;
        for (int i = 1; i <= 150; i++)
        {
            walker.step(-wanted);
            const bool isRound = walker.mover.getPlace().getForward().z < -0.9f;
            round = isRound && round == 0 ? i : round;
            backwards += isRound && walker.mover.getVelocity().z > 0.2f * walker.getUnit() ? 1 : 0;
            stood += walker.creature.getSteps().isMoving() ? 0 : 1;
        }
        CHECK(stood == 0); // Its legs keep going
        CHECK(walker.mover.getVelocity().z < -1.8f * walker.getUnit());
        CHECK((daring > 0.0f ? round < 30 : round > 50));
        CHECK((daring > 0.0f ? backwards > 10 : backwards == 0));
    }
}

TEST_CASE("Good sense keeps a frightened dog off the edge of a slippery cliff")
{
    const creatures::Moves moves = loadDogMoves();
    for (const float grip : { 0.45f, 0.15f })
    {
        CAPTURE(grip);
        const CreatureWorld world = makeCliff(grip);
        const creatures::FindGround findGround = world.getFinder();
        for (const float sense : { 1.0f, 0.0f })
        {
            CAPTURE(sense);
            CreatureWalker walker(creatures::makeAnimal("dog"), world);
            walker.creature.setMoves(moves);
            walker.mover.place({});
            creatures::MindSettings wishes = makeWishes(1.6f * walker.getUnit());
            wishes.sense = sense;
            creatures::Mind mind(wishes, {}, 4);
            float lowest = 0.0f;
            for (int i = 0; i < 700; i++)
            {
                mind.flee(walker.mover.getPlace().position - Vector3{ 0.3f, 0.0f, 2.5f });
                think(walker, mind, findGround);
                lowest = std::min(lowest, walker.mover.getPlace().position.y);
            }
            CHECK((sense > 0.0f ? lowest > -0.01f : lowest < -5.0f));
        }
    }
}
