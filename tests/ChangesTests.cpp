#include <doctest/doctest.h>

#include <algorithm>
#include <span>
#include <vector>

#include "Changes.h"
#include "RayScene.h"

// What light that settles over many frames goes by to know where it should hurry
using engine::Changes;
using engine::Light;
using engine::Vector3;
using engine::graphics::RaySolid;

namespace
{
    constexpr Changes::Around DAY = { { 0.0f, 1.0f, 0.0f }, { 5.0f, 5.0f, 5.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 0.2f, 0.2f, 0.2f } };

    RaySolid makeSolid(unsigned int shape, Vector3 place)
    {
        RaySolid solid;
        solid.place = { 1.0f, 0.0f, 0.0f, place.x, 0.0f, 1.0f, 0.0f, place.y, 0.0f, 0.0f, 1.0f, place.z };
        solid.shape = shape;
        solid.color = { 1.0f, 1.0f, 1.0f, 1.0f };
        return solid;
    }

    struct Watched
    {
        Changes changes;
        std::vector<RaySolid> solids = { makeSolid(1, {}), makeSolid(2, { 10.0f, 0.0f, 0.0f }), makeSolid(3, { 20.0f, 0.0f, 0.0f }), makeSolid(3, { 30.0f, 0.0f, 0.0f }) };
        std::vector<Light> lights = { Light{}, Light{} };
        Changes::Around around = DAY;

        Watched()
        {
            lights[1].position = { 50.0f, 3.0f, 0.0f };
            lights[1].range = 7.0f;
            look();
            look();
        }
        std::size_t look()
        {
            changes.look(solids, lights, around);
            return changes.getMoved().size() + changes.getLit().size();
        }
        bool covers(Vector3 place) const
        {
            bool isCovered = false;
            for (const std::span<const engine::Vector4> spots : { changes.getMoved(), changes.getLit() })
            {
                isCovered = isCovered || std::any_of(spots.begin(), spots.end(), [place](const engine::Vector4& spot) { return distance(place, { spot.x, spot.y, spot.z }) <= spot.w; });
            }
            return isCovered;
        }
    };
}

TEST_CASE("everything is new at first, and nothing is while all stays as it was")
{
    Watched watched;
    CHECK(watched.changes.getMoved().empty());
    CHECK(watched.changes.getLit().empty());
    CHECK(watched.changes.isCalm());
    watched.changes.forget();
    CHECK(watched.look() == 1);
    CHECK(watched.covers({ 1000.0f, 0.0f, 0.0f }));
    CHECK(!watched.changes.isCalm());
}

TEST_CASE("things that move count both where they were and where they are")
{
    Watched watched;
    watched.solids[1].place[3] = 100.0f;
    CHECK(watched.look() == 2);
    CHECK(watched.changes.getLit().empty()); // So what was there may take its time
    CHECK(watched.covers({ 10.0f, 1.0f, 0.0f }));
    CHECK(watched.covers({ 100.0f, 1.0f, 0.0f }));
    CHECK(!watched.covers({ 20.0f, 0.0f, 0.0f }));
    CHECK(watched.look() == 0);
}

TEST_CASE("small moves add up")
{
    Watched watched;
    watched.solids[2].place[7] += 0.03f;
    CHECK(watched.look() == 0);
    watched.solids[2].place[7] += 0.03f;
    CHECK(watched.look() > 0);
}

TEST_CASE("what sways in the wind all the time doesn't count")
{
    Watched watched;
    watched.solids[1].marks = engine::RayScene::IS_RESTLESS;
    watched.look();
    watched.solids[1].place[3] += 0.5f;
    CHECK(watched.look() == 0);
}

TEST_CASE("one thing that comes or goes doesn't count for those after it")
{
    Watched watched;
    watched.solids.insert(watched.solids.begin() + 1, makeSolid(9, { 60.0f, 0.0f, 0.0f }));
    CHECK(watched.look() == 1);
    CHECK(watched.covers({ 60.0f, 0.0f, 0.0f }));
    watched.solids.erase(watched.solids.begin() + 1);
    CHECK(watched.look() == 1);
    CHECK(watched.covers({ 60.0f, 0.0f, 0.0f }));
    CHECK(watched.look() == 0);
    watched.solids.clear();
    CHECK(watched.look() == 4);
}

TEST_CASE("lamps count as far as they reach, but not when they only flicker")
{
    Watched watched;
    watched.lights[1].intensity = 0.95f;
    CHECK(watched.look() == 0);
    watched.lights[1].intensity = 0.0f;
    CHECK(watched.look() == 1);
    CHECK(watched.changes.getMoved().empty());
    CHECK(watched.covers({ 56.0f, 3.0f, 0.0f }));
    CHECK(!watched.covers({ 60.0f, 3.0f, 0.0f }));
    watched.lights.pop_back();
    CHECK(watched.look() == 0);
}

TEST_CASE("a torch that sways in a hand moves, and one that's thrown elsewhere is another light")
{
    Watched watched;
    watched.lights[1].kind = engine::LightKind::SPOT;
    watched.lights[1].direction = { 0.0f, 0.0f, -1.0f };
    CHECK(watched.look() == 1);
    CHECK(watched.changes.getLit().size() == 1);
    watched.lights[1].direction = normalize(Vector3{ 0.1f, 0.0f, -1.0f });
    watched.lights[1].position.y += 0.2f;
    CHECK(watched.look() > 0);
    CHECK(watched.changes.getLit().empty());
    CHECK(watched.covers({ 56.0f, 3.0f, 0.0f }));
    CHECK(watched.look() == 0);
    watched.lights[1].direction = { 1.0f, 0.0f, 0.0f };
    CHECK(watched.look() > 0);
    CHECK(watched.changes.getMoved().empty());
}

TEST_CASE("a sun that moves on slowly keeps it from being calm, and one that's switched off counts everywhere")
{
    Watched watched;
    for (int i = 1; i < 100; i++)
    {
        watched.around.sunDirection = normalize(Vector3{ 0.005f * (float)i, 1.0f, 0.0f });
        CHECK(watched.look() == 0);
        CHECK(!watched.changes.isCalm());
    }
    watched.look();
    CHECK(watched.changes.isCalm());
    watched.around.sun = {};
    CHECK(watched.look() == 1);
    CHECK(watched.covers({ -500.0f, 0.0f, 0.0f }));
}

TEST_CASE("more places than there's room for are joined, so none is left out")
{
    Watched watched;
    watched.solids.clear();
    watched.look();
    for (int i = 0; i < 40; i++)
    {
        watched.solids.push_back(makeSolid(1, { (float)i * 20.0f, 0.0f, 0.0f }));
    }
    CHECK(watched.look() == Changes::MOST);
    for (int i = 0; i < 40; i++)
    {
        CHECK(watched.covers({ (float)i * 20.0f, 0.0f, 0.0f }));
    }
}

TEST_CASE("moving the origin changes nothing")
{
    Watched watched;
    const Vector3 by = { 500.0f, 0.0f, -200.0f };
    for (RaySolid& solid : watched.solids)
    {
        solid.place[3] -= by.x;
        solid.place[11] -= by.z;
    }
    for (Light& light : watched.lights)
    {
        light.position -= by;
    }
    watched.changes.moveOrigin(by);
    CHECK(watched.look() == 0);
    CHECK(watched.changes.isCalm());
}
