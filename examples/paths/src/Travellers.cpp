#include "Travellers.h"

#include <array>
#include <cmath>
#include <utility>

#include <engine/PathGizmos.h>
#include <engine/Tools.h>

#include "core/Assert.h"

using engine::Color;
using engine::Vector3;

namespace
{
    constexpr float CRATE_SIZE = 0.9f;
    constexpr float LEAP_SECONDS = 0.75f;
    constexpr float LEAP_HEIGHT = 0.7f;
    constexpr float EASE = 14.0f; // How quickly what's shown catches up
    constexpr float WING_BEATS = 12.0f;
    constexpr float REACH = 2.0f;
    constexpr float SPREAD = 0.75f; // Metres between those sent to the same place
    constexpr int TRIES = 12;

    constexpr std::array<Color, 5> COLORS = { Color{ 255, 255, 255, 255 }, Color{ 255, 178, 160, 255 }, Color{ 176, 226, 255, 255 }, Color{ 190, 255, 180, 255 },
                                              Color{ 255, 226, 150, 255 } };
    constexpr std::array<Color, 5> SHELLS = { Color{ 198, 44, 52, 255 }, Color{ 40, 120, 90, 255 }, Color{ 56, 84, 180, 255 }, Color{ 226, 140, 32, 255 },
                                              Color{ 130, 60, 150, 255 } };

    const engine::MoveSet& getGaits()
    {
        static const engine::MoveSet GAITS = { "gaits", { { "idle", {} }, { "walk", { 0.0f, 1.6f } } } };
        return GAITS;
    }
}

void Travellers::start(World& world, const engine::Skeleton& skeleton)
{
    CORE_ASSERT(world.pMap != nullptr);
    removeCrates(); // From the world they were in before
    mpWorld = &world;
    mVersion = world.pMap->getVersion();
    mTravellers.clear();
    mTravellers.resize((std::size_t)COUNT);
    for (int i = 0; i < COUNT; i++)
    {
        Traveller& traveller = mTravellers[(std::size_t)i];
        traveller.animator = engine::Animator(skeleton);
        traveller.color = world.body == Body::PERSON ? COLORS[(std::size_t)i % COLORS.size()] : SHELLS[(std::size_t)i % SHELLS.size()];
        putSomewhere(traveller);
        traveller.walk = (float)i * 0.37f;
        goSomewhere(traveller);
    }
    CORE_ASSERT(mTravellers.size() == (std::size_t)COUNT);
}

void Travellers::putSomewhere(Traveller& traveller)
{
    const ai::NavMap& map = *mpWorld->pMap;
    CORE_ASSERT(map.getPlaceCount() > 0);
    const ai::Vec3 start = engine::toAi(mpWorld->start);
    int place = map.findPlace(start, REACH);
    if (!CORE_ASSERT(place >= 0))
    {
        place = 0;
    }
    ai::Path path;
    for (int i = 0; i < TRIES; i++)
    {
        const int other = engine::randomInt(0, map.getPlaceCount() - 1);
        if (mFinder.find(map, start, map.getPlace(other), path))
        {
            place = other;
            break;
        }
    }
    traveller.goal = map.getPlace(place);
    traveller.place = engine::toEngine(traveller.goal);
    traveller.up = engine::toEngine(map.getUp(place));
    traveller.forward = engine::toEngine(flatten(ai::Vec3{ 0.3f, 0.2f, 1.0f }, map.getUp(place)).normalized());
}

void Travellers::goSomewhere(Traveller& traveller)
{
    const ai::NavMap& map = *mpWorld->pMap;
    CORE_ASSERT(map.getPlaceCount() > 0);
    ai::Path path;
    // Not everywhere can be got to, such as the top of a wall
    for (int i = 0; i < TRIES; i++)
    {
        const int place = engine::randomInt(0, map.getPlaceCount() - 1);
        if (mFinder.find(map, engine::toAi(traveller.place), map.getPlace(place), path) && path.getLength() > 3.0f)
        {
            traveller.goal = map.getPlace(place);
            traveller.follower.follow(path);
            return;
        }
        if (path.points.empty())
        {
            putSomewhere(traveller); // A crate came down on top of them
        }
    }
    traveller.rest = 1.0f;
    CORE_ASSERT(traveller.rest > 0.0f);
}

bool Travellers::goTo(Traveller& traveller, ai::Vec3 goal)
{
    if (traveller.leap > 0.0f)
    {
        return true; // In the air, so they carry on the way they were going
    }
    CORE_ASSERT(std::isfinite(goal.x + goal.y + goal.z));
    ai::Path path;
    const bool isWhole = mFinder.find(*mpWorld->pMap, engine::toAi(traveller.place), goal, path);
    traveller.goal = isWhole ? goal : traveller.goal;
    traveller.rest = 0.0f;
    traveller.follower.follow(path); // As near as they can get, when it isn't
    CORE_ASSERT(mpWorld != nullptr);
    return isWhole;
}

void Travellers::sendTo(Vector3 place)
{
    CORE_ASSERT(mpWorld != nullptr);
    CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
    const ai::NavMap& map = *mpWorld->pMap;
    const int middle = map.findPlace(engine::toAi(place), REACH);
    const Vector3 up = middle >= 0 ? engine::toEngine(map.getUp(middle)) : Vector3{ 0.0f, 1.0f, 0.0f };
    const Vector3 side = normalize(cross(up, std::abs(up.y) > 0.9f ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 1.0f, 0.0f }));
    for (std::size_t i = 0; i < mTravellers.size(); i++)
    {
        // Round each other rather than all on the same spot
        const Vector3 offset = rotate(side * (SPREAD * std::sqrt((float)i)), engine::fromAxisAngle(up, (float)i * 2.4f));
        const int spot = map.findPlace(engine::toAi(place + offset), SPREAD);
        if (spot < 0 || !goTo(mTravellers[i], map.getPlace(spot)))
        {
            (void)goTo(mTravellers[i], engine::toAi(place));
        }
    }
}

void Travellers::leap(Traveller& traveller, float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    CORE_ASSERT(traveller.follower.getJump() >= 0);
    const ai::Footing from = traveller.follower.getFooting();
    traveller.leap += dt / LEAP_SECONDS;
    const ai::Vec3 end = traveller.follower.getJumpEnd().place;
    if (traveller.leap >= 1.0f)
    {
        traveller.leap = 0.0f;
        traveller.follower.finishJump();
        return;
    }
    const ai::Vec3 place = mix(from.place, end, traveller.leap) + from.up * (LEAP_HEIGHT * 4.0f * traveller.leap * (1.0f - traveller.leap));
    show(traveller, place, from.up, flatten(end - from.place, from.up).normalized(), dt);
    traveller.place = engine::toEngine(place);
}

void Travellers::move(Traveller& traveller, float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    if (traveller.rest > 0.0f)
    {
        traveller.rest -= dt;
        if (traveller.rest <= 0.0f)
        {
            goSomewhere(traveller);
        }
        return;
    }
    if (!traveller.follower.isFollowing())
    {
        traveller.rest = 0.5f + (float)engine::randomInt(0, 15) / 10.0f;
        return;
    }
    if (traveller.follower.getJump() >= 0)
    {
        leap(traveller, dt);
        return;
    }
    traveller.follower.advance(mpWorld->speed * dt);
    traveller.walk += mpWorld->speed * dt;
    const ai::Footing footing = traveller.follower.getFooting();
    show(traveller, footing.place, footing.up, traveller.follower.getForward(), dt);
    CORE_ASSERT(std::isfinite(traveller.walk));
}

void Travellers::show(Traveller& traveller, ai::Vec3 place, ai::Vec3 up, ai::Vec3 forward, float dt) const
{
    const float share = 1.0f - std::exp(-EASE * dt);
    CORE_ASSERT(share >= 0.0f && share <= 1.0f);
    traveller.place = lerp(traveller.place, engine::toEngine(place), share);
    const Vector3 turned = lerp(traveller.up, engine::toEngine(up), share);
    traveller.up = length(turned) > 0.1f ? normalize(turned) : engine::toEngine(up);
    const Vector3 ahead = lerp(traveller.forward, engine::toEngine(forward), share * 0.6f);
    const Vector3 level = ahead - traveller.up * dot(ahead, traveller.up);
    if (length(level) > 0.05f)
    {
        traveller.forward = normalize(level);
    }
    CORE_ASSERT(std::isfinite(traveller.place.x));
}

void Travellers::update(float dt)
{
    if (mpWorld == nullptr)
    {
        return;
    }
    CORE_ASSERT(mpWorld->pMap != nullptr);
    const bool hasChanged = mVersion != mpWorld->pMap->getVersion();
    mVersion = mpWorld->pMap->getVersion();
    for (Traveller& traveller : mTravellers)
    {
        if (hasChanged && traveller.follower.isFollowing())
        {
            (void)goTo(traveller, traveller.goal); // Or as near as they can now
        }
        const bool isMoving = traveller.rest <= 0.0f && traveller.follower.isFollowing();
        move(traveller, dt);
        if (mpWorld->body == Body::PERSON)
        {
            if (traveller.leap > 0.0f)
            {
                traveller.animator.play("jump");
            }
            else
            {
                traveller.animator.setMove(isMoving ? mpWorld->speed : 0.0f);
                traveller.animator.play(getGaits());
            }
            traveller.animator.update(dt);
        }
        else if (mpWorld->body == Body::BIRD && !isMoving)
        {
            traveller.walk += dt; // It has to keep flapping to stay up
        }
    }
    CORE_ASSERT(dt >= 0.0f);
}

bool Travellers::addCrate(Vector3 place)
{
    CORE_ASSERT(mpWorld != nullptr);
    ai::NavMap& map = *mpWorld->pMap;
    const int nearest = map.findPlace(engine::toAi(place), REACH);
    if (nearest < 0)
    {
        return false;
    }
    Crate crate;
    const Vector3 up = engine::toEngine(map.getUp(nearest));
    const Vector3 side = std::abs(up.y) > 0.9f ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
    const float size = mpWorld->body == Body::BEETLE ? CRATE_SIZE * 0.6f : CRATE_SIZE;
    crate.place = makePlace(place, up, side, size / CRATE_SIZE);
    crate.obstacle = map.addObstacle(engine::toAi(place), size * 0.62f);
    mCrates.push_back(crate);
    CORE_ASSERT(crate.obstacle >= 0);
    return true;
}

void Travellers::removeCrates()
{
    for (const Crate& crate : mCrates)
    {
        CORE_ASSERT(mpWorld != nullptr);
        mpWorld->pMap->removeObstacle(crate.obstacle);
    }
    mCrates.clear();
    CORE_ASSERT(mCrates.empty());
}

void Travellers::draw(const engine::Lighting& lighting, const Bodies& bodies) const
{
    if (mpWorld == nullptr)
    {
        return;
    }
    CORE_ASSERT(mpWorld->pMap != nullptr);
    for (const Traveller& traveller : mTravellers)
    {
        const engine::Matrix place = makePlace(traveller.place, traveller.up, traveller.forward);
        switch (mpWorld->body)
        {
        case Body::PERSON:
            bodies.drawPerson(lighting, traveller.animator, place, traveller.color);
            break;
        case Body::BEETLE:
            bodies.drawBeetle(lighting, place, traveller.walk, traveller.color);
            break;
        case Body::BIRD:
            bodies.drawBird(lighting, place, traveller.walk * WING_BEATS / mpWorld->speed, traveller.color);
            break;
        }
    }
    for (const Crate& crate : mCrates)
    {
        bodies.drawCrate(lighting, crate.place, CRATE_SIZE);
    }
    CORE_ASSERT(lighting.getShader().isLoaded());
}

void Travellers::showPaths(engine::Gizmos& gizmos) const
{
    for (const Traveller& traveller : mTravellers)
    {
        if (traveller.follower.isFollowing())
        {
            showPath(gizmos, traveller.follower.getPath(), traveller.color);
        }
    }
    CORE_ASSERT(mTravellers.empty() || mpWorld != nullptr);
}
