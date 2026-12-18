#include "Pack.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <core/Assert.h>
#include <creatures/Animals.h>
#include <engine/Draw2D.h>
#include <engine/Tools.h>

using engine::Vector2;

namespace
{
    // Where each one starts, as a column of the cave and a row to look down for the ground from, and how high its hips
    // are in tiles, which makes small ones bigger and big ones smaller than they really are, so all of them fit
    struct Start
    {
        const char* pName;
        int column;
        int row;
        float hips;
    };

    constexpr std::array<Start, 12> STARTS = { {
        { "person", 6, 26, 2.3f },
        { "dog", 10, 26, 1.3f },
        { "cat", 14, 26, 0.9f },
        { "horse", 23, 26, 2.5f },
        { "bird", 38, 26, 1.5f },
        { "lizard", 47, 26, 0.45f },
        { "spider", 52, 26, 0.55f },
        { "ant", 58, 26, 0.35f },
        { "crab", 66, 35, 0.6f },
        { "centipede", 76, 26, 0.3f },
        { "centaur", 90, 26, 2.5f },
        { "oddity", 100, 26, 1.6f },
    } };

    constexpr float GRAB_SPRING = 600.0f;
    constexpr float GRAB_DAMPING = 30.0f;
    constexpr float GRAB_REACH = 14.0f; // Pixels from the pointer to what it picks up
    constexpr float KNOCK = 260.0f; // Pixels a second
    constexpr std::size_t MOST_BLOBS = 24;

    float findRandom(float low, float high)
    {
        return low + (high - low) * (float)engine::randomInt(0, 1000) / 1000.0f;
    }

    Vector2 findFeet(const Critter& critter)
    {
        const creatures2d::Creature& body = critter.body;
        return body.getDesign().style.isClinging ? body.getMiddle() : body.getMiddle() - body.getUp() * body.getHipHeight();
    }
}

void Pack::start(const Cave& cave)
{
    CORE_ASSERT(cave.getMap().getWidth() > 0);
    mCritters.clear();
    mCritters.reserve(STARTS.size());
    for (std::size_t i = 0; i < STARTS.size(); i++)
    {
        const Start& start = STARTS[i];
        const creatures::Design design = creatures::makeAnimal(start.pName);
        const float scale = start.hips * (float)Cave::TILE / design.getHipHeight();
        const Vector2 feet = cave.findGround({ ((float)start.column + 0.5f) * (float)Cave::TILE, (float)(start.row * Cave::TILE) });
        Critter& critter = mCritters.emplace_back();
        critter.name = start.pName;
        critter.body = creatures2d::Creature(design, scale, feet, mPhysics.gravity.y, i % 2 == 0 ? 1 : -1);
        critter.ways.build(cave.getMap(), critter.body.getAbilities());
        critter.path.reserve(256);
        critter.speed = findRandom(0.3f, 0.55f);
        critter.rest = findRandom(0.5f, 3.0f);
    }
    mCloths = { creatures2d::Cloth({ 86.0f * Cave::TILE, 21.0f * Cave::TILE }, 40.0f, 72.0f, 6, 9),
                creatures2d::Cloth({ 40.0f * Cave::TILE, 22.0f * Cave::TILE }, 56.0f, 48.0f, 8, 7) };
    mBlobs.clear();
    mBlobs.reserve(MOST_BLOBS);
    addBlob({ 92.0f * Cave::TILE, 28.0f * Cave::TILE });
    addBlob({ 97.0f * Cave::TILE, 30.0f * Cave::TILE });
    CORE_ASSERT(mCritters.size() == STARTS.size());
}

std::vector<std::string> Pack::getNames() const
{
    CORE_ASSERT(mCritters.size() <= STARTS.size());
    std::vector<std::string> names;
    for (const Critter& critter : mCritters)
    {
        names.push_back(critter.name);
        names.back().front() = (char)std::toupper((unsigned char)names.back().front());
    }
    CORE_ASSERT(names.size() == mCritters.size());
    return names;
}

void Pack::update(const Cave& cave, int driven, const Controls& controls, bool doesAsItLikes, float dt)
{
    CORE_ASSERT(dt > 0.0f);
    CORE_ASSERT(driven >= 0 && driven < (int)mCritters.size());
    mSeconds += dt;
    pull(dt);
    for (int i = 0; i < (int)mCritters.size(); i++)
    {
        Critter& critter = mCritters[(std::size_t)i];
        if (i == driven)
        {
            drive(critter, controls);
        }
        else if (doesAsItLikes)
        {
            wander(cave, critter, dt);
        }
        else
        {
            critter.body.setGoal({}, 0.0f);
        }
        critter.body.update(cave.getMap(), mPhysics, dt);
    }
    for (creatures2d::Blob& blob : mBlobs)
    {
        blob.update(cave.getMap(), mPhysics, dt);
    }
    const Vector2 wind = { 40.0f + 70.0f * std::sin(mSeconds * 0.6f), 0.0f };
    for (creatures2d::Cloth& cloth : mCloths)
    {
        cloth.update(cave.getMap(), mPhysics, wind, dt);
    }
}

void Pack::drive(Critter& critter, const Controls& controls)
{
    CORE_ASSERT(std::isfinite(controls.way.x) && std::isfinite(controls.way.y));
    critter.follower = {};
    critter.body.setGoal(controls.way, controls.speed);
    if (controls.isLimp != critter.body.isLimp())
    {
        critter.body.setLimp(controls.isLimp);
    }
    if (controls.isJumping)
    {
        critter.body.jump(engine::normalize(critter.body.getUp() + controls.way * 0.8f));
    }
    CORE_ASSERT(controls.speed >= 0.0f);
}

void Pack::wander(const Cave& cave, Critter& critter, float dt)
{
    CORE_ASSERT(cave.getMap().getWidth() > 0);
    if (critter.body.isLimp())
    {
        critter.body.setLimp(false);
    }
    if (critter.follower.isFollowing())
    {
        if (!critter.follower.steer(critter.body, critter.speed, dt))
        {
            critter.follower = {};
            critter.rest = findRandom(1.0f, 3.0f);
        }
        return;
    }
    critter.body.setGoal({}, 0.0f);
    critter.rest -= dt;
    if (critter.rest <= 0.0f)
    {
        pickGoal(cave, critter);
        critter.rest = findRandom(2.0f, 5.0f);
    }
    CORE_ASSERT(dt > 0.0f);
}

void Pack::pickGoal(const Cave& cave, Critter& critter)
{
    CORE_ASSERT(critter.ways.countPlaces() >= 0);
    const engine::Tilemap& map = cave.getMap();
    const ai::GridPoint here = map.getCell(findFeet(critter));
    for (int tries = 0; tries < 24; tries++)
    {
        // The first place it could be below a random height in a random column
        ai::GridPoint cell = { std::clamp(here.x + engine::randomInt(-30, 30), 0, map.getWidth() - 1), -1 };
        for (int y = engine::randomInt(0, map.getHeight() - 1); y < map.getHeight() && cell.y < 0; y++)
        {
            cell.y = critter.ways.canBeAt({ cell.x, y }) ? y : -1;
        }
        if (cell.y < 0)
        {
            continue;
        }
        const engine::Rectangle area = map.getCellArea(cell.x, cell.y);
        if (critter.ways.find(findFeet(critter), { area.x + area.width / 2.0f, area.y + area.height / 2.0f }, critter.path) && critter.path.size() > 1)
        {
            critter.follower.start(critter.path);
            critter.speed = engine::randomInt(0, 4) == 0 ? findRandom(1.0f, 1.6f) : findRandom(0.3f, 0.55f);
            return;
        }
    }
    CORE_ASSERT(map.getWidth() > 0);
}

void Pack::draw(const creatures2d::Look& look, bool showsWays, int driven) const
{
    CORE_ASSERT(driven < (int)mCritters.size());
    CORE_ASSERT(look.outline >= 0.0f);
    for (const creatures2d::Cloth& cloth : mCloths)
    {
        cloth.draw({ 170, 60, 60, 255 }, { 120, 40, 46, 255 });
    }
    for (const Critter& critter : mCritters)
    {
        creatures2d::drawCreature(critter.body, look);
        const std::vector<creatures2d::WayPoint>& path = critter.follower.getPath();
        for (std::size_t i = 1; showsWays && critter.follower.isFollowing() && i < path.size(); i++)
        {
            const bool isJump = path[i].how == creatures2d::MoveKind::JUMP;
            engine::drawLine(path[i - 1].at, path[i].at, 1.0f, isJump ? engine::ORANGE : engine::fade(engine::SKYBLUE, 0.7f));
        }
    }
    for (const creatures2d::Blob& blob : mBlobs)
    {
        blob.draw({ 110, 200, 140, 255 }, look);
    }
    const Vector2 middle = mCritters[(std::size_t)driven].body.getMiddle();
    const float above = mCritters[(std::size_t)driven].body.getHipHeight() * 1.8f + 6.0f;
    engine::drawTriangle(middle - Vector2{ 3.0f, above + 5.0f }, middle - Vector2{ -3.0f, above + 5.0f }, middle - Vector2{ 0.0f, above }, engine::GOLD);
}

creatures2d::Points* Pack::findGrabbed()
{
    if (mGrabbed < 0)
    {
        return nullptr;
    }
    const int critters = (int)mCritters.size();
    CORE_ASSERT(mGrabbed < critters + (int)mBlobs.size());
    return mGrabbed < critters ? &mCritters[(std::size_t)mGrabbed].body.getPoints() : &mBlobs[(std::size_t)(mGrabbed - critters)].getPoints();
}

void Pack::grab(Vector2 at)
{
    CORE_ASSERT(std::isfinite(at.x) && std::isfinite(at.y));
    float nearest = GRAB_REACH;
    mGrabbed = -1;
    const int critters = (int)mCritters.size();
    for (int i = 0; i < critters + (int)mBlobs.size(); i++)
    {
        const creatures2d::Points& points = i < critters ? mCritters[(std::size_t)i].body.getPoints() : mBlobs[(std::size_t)(i - critters)].getPoints();
        for (std::size_t p = 0; p < points.points.size(); p++)
        {
            const float far = engine::distance(points.points[p].at, at) - points.points[p].radius;
            if (far < nearest)
            {
                nearest = far;
                mGrabbed = i;
                mGrabbedPoint = (int)p;
            }
        }
    }
    mGrabTo = at;
    CORE_ASSERT(nearest <= GRAB_REACH);
}

void Pack::letGo()
{
    mGrabbed = -1;
    mGrabbedPoint = -1;
}

void Pack::pull(float dt)
{
    CORE_ASSERT(dt > 0.0f);
    creatures2d::Points* pPoints = findGrabbed();
    if (pPoints == nullptr)
    {
        return;
    }
    CORE_ASSERT(mGrabbedPoint >= 0 && mGrabbedPoint < (int)pPoints->points.size());
    creatures2d::Point& point = pPoints->points[(std::size_t)mGrabbedPoint];
    const Vector2 speed = (point.at - point.before) / dt;
    // Strong enough to lift the whole body by one point, as it would be by a hand
    point.push += ((mGrabTo - point.at) * GRAB_SPRING - speed * GRAB_DAMPING) * (float)std::max<std::size_t>(pPoints->points.size() / 2, 1);
}

void Pack::knock(Vector2 at)
{
    CORE_ASSERT(std::isfinite(at.x) && std::isfinite(at.y));
    for (Critter& critter : mCritters)
    {
        const Vector2 away = critter.body.getMiddle() - at;
        if (engine::length(away) < critter.body.getHipHeight() * 2.0f + 24.0f)
        {
            critter.body.knock(engine::normalize(away) * KNOCK + Vector2{ 0.0f, -KNOCK * 0.6f });
        }
    }
    for (creatures2d::Blob& blob : mBlobs)
    {
        const Vector2 away = blob.getMiddle() - at;
        if (engine::length(away) < blob.getRadius() * 2.0f + 24.0f)
        {
            blob.knock(engine::normalize(away) * KNOCK + Vector2{ 0.0f, -KNOCK * 0.6f }, 1.0f / 60.0f);
        }
    }
    CORE_ASSERT(mCritters.size() == STARTS.size());
}

void Pack::addBlob(Vector2 at)
{
    if (mBlobs.size() < MOST_BLOBS)
    {
        letGo(); // Its blob might move in memory
        mBlobs.emplace_back(at, findRandom(7.0f, 12.0f));
    }
    CORE_ASSERT(mBlobs.size() <= MOST_BLOBS);
}

void Pack::splitBlobs()
{
    CORE_ASSERT(mBlobs.size() <= mBlobs.capacity());
    letGo();
    const std::size_t count = mBlobs.size();
    for (std::size_t i = 0; i < count && mBlobs.size() < MOST_BLOBS; i++)
    {
        if (mBlobs[i].getRadius() > 4.0f)
        {
            mBlobs.push_back(mBlobs[i].split({ findRandom(-1.0f, 1.0f), -0.3f }));
        }
    }
    CORE_ASSERT(mBlobs.size() <= MOST_BLOBS);
}
