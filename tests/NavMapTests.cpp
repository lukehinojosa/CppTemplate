#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

#include "ai/AirMap.h"
#include "ai/PathFinder.h"
#include "ai/PathFollower.h"
#include "ai/SurfaceMap.h"

using ai::Vec3;

namespace
{
    // Corners anticlockwise seen from outside
    void addQuad(std::vector<ai::Triangle>& triangles, Vec3 a, Vec3 b, Vec3 c, Vec3 d)
    {
        triangles.push_back({ a, b, c });
        triangles.push_back({ a, c, d });
    }

    void addBox(std::vector<ai::Triangle>& triangles, Vec3 low, Vec3 high)
    {
        addQuad(triangles, { low.x, high.y, low.z }, { low.x, high.y, high.z }, { high.x, high.y, high.z }, { high.x, high.y, low.z });
        addQuad(triangles, { low.x, low.y, low.z }, { high.x, low.y, low.z }, { high.x, low.y, high.z }, { low.x, low.y, high.z });
        addQuad(triangles, { low.x, low.y, high.z }, { high.x, low.y, high.z }, { high.x, high.y, high.z }, { low.x, high.y, high.z });
        addQuad(triangles, { high.x, low.y, low.z }, { low.x, low.y, low.z }, { low.x, high.y, low.z }, { high.x, high.y, low.z });
        addQuad(triangles, { high.x, low.y, high.z }, { high.x, low.y, low.z }, { high.x, high.y, low.z }, { high.x, high.y, high.z });
        addQuad(triangles, { low.x, low.y, low.z }, { low.x, low.y, high.z }, { low.x, high.y, high.z }, { low.x, high.y, low.z });
    }

    // Facing out, or in for the inside of a hollow one
    std::vector<ai::Triangle> makeBall(float radius, bool isInside)
    {
        constexpr int RINGS = 24;
        constexpr int SIDES = 48;
        const auto place = [radius](int ring, int side)
        {
            const float down = 3.14159265f * (float)ring / RINGS;
            const float round = 6.2831853f * (float)(side % SIDES) / SIDES;
            return Vec3{ std::sin(down) * std::cos(round), std::cos(down), std::sin(down) * std::sin(round) } * radius;
        };
        std::vector<ai::Triangle> triangles;
        for (int ring = 0; ring < RINGS; ring++)
        {
            for (int side = 0; side < SIDES; side++)
            {
                const Vec3 a = place(ring, side);
                const Vec3 b = place(ring + 1, side);
                const Vec3 c = place(ring + 1, side + 1);
                const Vec3 d = place(ring, side + 1);
                if (isInside)
                {
                    addQuad(triangles, a, b, c, d);
                }
                else
                {
                    addQuad(triangles, d, c, b, a);
                }
            }
        }
        return triangles;
    }

    const ai::Walker CRAWLER = { 0.15f, 0.3f, 0.05f, 60.0f, 0.0f };
}

TEST_CASE("The triangle tree finds the first hit and what's near")
{
    std::vector<ai::Triangle> triangles;
    for (int i = 0; i < 20; i++)
    {
        addBox(triangles, { (float)i * 2.0f, 0.0f, 0.0f }, { (float)i * 2.0f + 1.0f, 1.0f, 1.0f });
    }
    const ai::TriangleTree tree(triangles);
    const ai::TriangleTree::Hit hit = tree.cast({ 40.0f, 0.5f, 0.5f }, { -5.0f, 0.5f, 0.5f });
    REQUIRE(hit.triangle >= 0);
    CHECK(hit.place.x == doctest::Approx(39.0f));
    CHECK(tree.cast({ 1.5f, 5.0f, 0.5f }, { 1.5f, -5.0f, 0.5f }).triangle < 0);
    CHECK(tree.isTouched({ 1.5f, 0.0f, 0.5f }, { 1.5f, 3.0f, 0.5f }, 0.51f));
    CHECK_FALSE(tree.isTouched({ 1.5f, 0.0f, 0.5f }, { 1.5f, 3.0f, 0.5f }, 0.49f));
    CHECK_FALSE(ai::TriangleTree().isTouched({}, {}, 1.0f));
}

TEST_CASE("The distance between a line and a triangle")
{
    const ai::Triangle triangle = { { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 4.0f } };
    CHECK(ai::getDistanceSquared({ 1.0f, 2.0f, 1.0f }, { 1.0f, 5.0f, 1.0f }, triangle) == doctest::Approx(4.0f)); // Over its middle
    CHECK(ai::getDistanceSquared({ 1.0f, -2.0f, 1.0f }, { 1.0f, 5.0f, 1.0f }, triangle) == doctest::Approx(0.0f)); // Through it
    CHECK(ai::getDistanceSquared({ -3.0f, -1.0f, 1.0f }, { -3.0f, 1.0f, 1.0f }, triangle) == doctest::Approx(9.0f)); // Beside an edge
    CHECK(ai::getDistanceSquared({ 1.0f, 2.0f, 1.0f }, { 1.0f, 2.0f, 1.0f }, triangle) == doctest::Approx(4.0f)); // A single point
}

TEST_CASE("Walking over an open floor is one straight line")
{
    std::vector<ai::Triangle> triangles;
    addQuad(triangles, { -10.0f, 0.0f, -10.0f }, { -10.0f, 0.0f, 10.0f }, { 10.0f, 0.0f, 10.0f }, { 10.0f, 0.0f, -10.0f });
    const ai::SurfaceMap map(triangles, {});
    ai::PathFinder finder;
    ai::Path path;
    REQUIRE(finder.find(map, { -8.0f, 0.2f, -7.0f }, { 8.0f, 0.0f, 3.0f }, path));
    CHECK(path.points.size() == 2);
    CHECK(path.points.front().place.y == doctest::Approx(0.0f));
    CHECK(path.points.back().place.x == doctest::Approx(8.0f));
    CHECK(path.points.back().place.z == doctest::Approx(3.0f));
}

TEST_CASE("Walls are gone round with room to spare")
{
    std::vector<ai::Triangle> triangles;
    addQuad(triangles, { -10.0f, 0.0f, -10.0f }, { -10.0f, 0.0f, 10.0f }, { 10.0f, 0.0f, 10.0f }, { 10.0f, 0.0f, -10.0f });
    addBox(triangles, { -0.1f, 0.0f, -10.0f }, { 0.1f, 3.0f, 6.0f });
    const ai::SurfaceMap map(triangles, {});
    ai::PathFinder finder;
    ai::Path path;
    REQUIRE(finder.find(map, { -5.0f, 0.0f, 0.0f }, { 5.0f, 0.0f, 0.0f }, path));
    const float shortest = 2.0f * std::sqrt(25.0f + 36.0f);
    CHECK(path.getLength() > shortest);
    CHECK(path.getLength() < shortest * 1.12f);
    for (std::size_t i = 1; i < path.points.size(); i++)
    {
        const Vec3 body = { 0.0f, 1.0f, 0.0f };
        CHECK_FALSE(map.getTree().isTouched(path.points[i - 1].place + body, path.points[i].place + body, 0.3f));
    }
}

TEST_CASE("Stairs are climbed, ledges aren't, and the nearest place is given instead")
{
    std::vector<ai::Triangle> triangles;
    addQuad(triangles, { -10.0f, 0.0f, -5.0f }, { -10.0f, 0.0f, 5.0f }, { 10.0f, 0.0f, 5.0f }, { 10.0f, 0.0f, -5.0f });
    for (int i = 0; i < 8; i++)
    {
        addBox(triangles, { (float)i * 0.3f, 0.0f, -1.0f }, { 5.0f, (float)(i + 1) * 0.25f, 1.0f });
    }
    addBox(triangles, { -6.0f, 0.0f, -1.0f }, { -4.0f, 2.0f, 1.0f });
    const ai::SurfaceMap map(triangles, {});
    ai::PathFinder finder;
    ai::Path path;
    REQUIRE(finder.find(map, { 8.0f, 0.0f, 0.0f }, { 4.0f, 2.0f, 0.0f }, path));
    CHECK(path.points.back().place.y == doctest::Approx(2.0f));
    CHECK(path.getLength() > 10.0f); // Round to the foot of the stairs

    CHECK_FALSE(finder.find(map, { -9.0f, 0.0f, 0.0f }, { -5.0f, 2.0f, 0.0f }, path));
    CHECK_FALSE(path.isWhole);
    REQUIRE(!path.points.empty());
    CHECK(path.points.back().place.y == doctest::Approx(0.0f));
    CHECK(path.points.back().place.x > -7.0f);
    CHECK_FALSE(map.areConnected(map.findPlace({ -5.0f, 2.0f, 0.0f }, 1.0f), map.findPlace({ -9.0f, 0.0f, 0.0f }, 1.0f)));
}

TEST_CASE("Low ceilings and steep slopes are left out")
{
    std::vector<ai::Triangle> triangles;
    addQuad(triangles, { -5.0f, 0.0f, -5.0f }, { -5.0f, 0.0f, 5.0f }, { 5.0f, 0.0f, 5.0f }, { 5.0f, 0.0f, -5.0f });
    addBox(triangles, { 1.0f, 1.2f, -5.0f }, { 5.0f, 1.5f, 5.0f });
    addQuad(triangles, { -8.0f, 6.0f, -5.0f }, { -8.0f, 6.0f, 5.0f }, { -5.0f, 0.0f, 5.0f }, { -5.0f, 0.0f, -5.0f });
    const ai::SurfaceMap tall(triangles, {});
    CHECK(tall.findPlace({ 3.0f, 0.0f, 0.0f }, 0.5f) < 0);
    CHECK(tall.findPlace({ -6.5f, 3.0f, 0.0f }, 0.5f) < 0);
    ai::Walker small;
    small.height = 1.0f;
    small.steepest = 70.0f;
    const ai::SurfaceMap low(triangles, small);
    CHECK(low.findPlace({ 3.0f, 0.0f, 0.0f }, 0.5f) >= 0);
    CHECK(low.findPlace({ -6.5f, 3.0f, 0.0f }, 0.5f) >= 0);
}

TEST_CASE("All the way round a planet, on its outside and its inside")
{
    const std::array<bool, 2> sides = { false, true };
    for (const bool isInside : sides)
    {
        CAPTURE(isInside);
        const float radius = 6.0f;
        const ai::SurfaceMap map(makeBall(radius, isInside), {}, isInside ? ai::UpRule::towards({}) : ai::UpRule::awayFrom({}));
        ai::PathFinder finder;
        ai::Path path;
        REQUIRE(finder.find(map, { 0.0f, radius, 0.0f }, { 0.5f, -radius, 0.0f }, path));
        CHECK(path.getLength() > 3.0f * radius);
        CHECK(path.getLength() < 3.6f * radius);
        for (const ai::PathPoint& point : path.points)
        {
            CHECK(point.place.length() == doctest::Approx(radius).epsilon(0.02));
            CHECK(dot(point.up, point.place.normalized()) * (isInside ? -1.0f : 1.0f) > 0.99f);
        }
        // Followed at a steady speed without ever leaving the surface or turning suddenly
        ai::PathFollower follower;
        follower.follow(path);
        Vec3 last = follower.getFooting().place;
        for (int i = 0; i < 2000 && follower.isFollowing(); i++)
        {
            follower.advance(0.05f);
            const ai::Footing at = follower.getFooting();
            CHECK((at.place - last).length() < 0.0501f);
            CHECK(at.place.length() == doctest::Approx(radius).epsilon(0.02));
            last = at.place;
        }
        CHECK_FALSE(follower.isFollowing());
    }
}

TEST_CASE("Crawlers go up walls, over ceilings and round every side of a box")
{
    // Inside a room
    std::vector<ai::Triangle> room;
    addBox(room, { -3.0f, 0.0f, -3.0f }, { 3.0f, 3.0f, 3.0f });
    for (ai::Triangle& triangle : room)
    {
        std::swap(triangle.b, triangle.c);
    }
    const ai::SurfaceMap inside(room, CRAWLER, ai::UpRule::anySurface(), 0.2f);
    ai::PathFinder finder;
    ai::Path path;
    REQUIRE(finder.find(inside, { 0.0f, 0.0f, 0.0f }, { 0.5f, 3.0f, 0.0f }, path));
    CHECK(path.points.back().up.y == doctest::Approx(-1.0f));
    CHECK(path.getLength() > 6.0f);
    CHECK(path.getLength() < 10.0f);

    // Over the outside of a box, from its top to its underside
    std::vector<ai::Triangle> box;
    addBox(box, { -1.0f, -1.0f, -1.0f }, { 1.0f, 1.0f, 1.0f });
    const ai::SurfaceMap outside(box, CRAWLER, ai::UpRule::anySurface(), 0.2f);
    REQUIRE(finder.find(outside, { 0.0f, 1.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, path));
    CHECK(path.getLength() > 3.9f);
    CHECK(path.getLength() < 4.6f);
    for (std::size_t i = 1; i < path.points.size(); i++)
    {
        // Never through the box
        const Vec3 middle = ai::mix(path.points[i - 1].place, path.points[i].place, 0.5f);
        CHECK(std::max({ std::abs(middle.x), std::abs(middle.y), std::abs(middle.z) }) > 0.97f);
    }
}

TEST_CASE("Mud is gone round, jumps are used and obstacles block")
{
    std::vector<ai::Triangle> triangles;
    addQuad(triangles, { -10.0f, 0.0f, -10.0f }, { -10.0f, 0.0f, 10.0f }, { 10.0f, 0.0f, 10.0f }, { 10.0f, 0.0f, -10.0f });
    addQuad(triangles, { 14.0f, 0.0f, -3.0f }, { 14.0f, 0.0f, 3.0f }, { 20.0f, 0.0f, 3.0f }, { 20.0f, 0.0f, -3.0f });
    ai::SurfaceMap map(triangles, {});
    ai::PathFinder finder;
    ai::Path path;

    map.setArea({ 0.0f, 0.0f, 0.0f }, 3.0f, 1);
    ai::PathWish wish;
    wish.areaCosts[1] = 10.0f;
    REQUIRE(finder.find(map, { -8.0f, 0.0f, 0.0f }, { 8.0f, 0.0f, 0.0f }, path, wish));
    for (const ai::PathPoint& point : path.points)
    {
        CHECK(point.place.length() > 2.6f);
    }

    CHECK_FALSE(finder.find(map, { 8.0f, 0.0f, 0.0f }, { 18.0f, 0.0f, 0.0f }, path));
    REQUIRE(map.addJump({ 9.5f, 0.0f, 0.0f }, { 14.5f, 0.0f, 0.0f }, 7, 3.0f));
    REQUIRE(finder.find(map, { 8.0f, 0.0f, 0.0f }, { 18.0f, 0.0f, 0.0f }, path));
    ai::PathFollower follower;
    follower.follow(path);
    follower.advance(5.0f);
    CHECK(follower.getJump() == 7);
    follower.finishJump();
    CHECK(follower.getJump() == -1);
    follower.advance(20.0f);
    CHECK_FALSE(follower.isFollowing());
    CHECK(follower.getFooting().place.x == doctest::Approx(18.0f));

    const int version = map.getVersion();
    const int crate = map.addObstacle({ 9.5f, 0.5f, 0.0f }, 1.0f);
    CHECK(map.getVersion() != version);
    CHECK_FALSE(finder.find(map, { 6.0f, 0.0f, 0.0f }, { 18.0f, 0.0f, 0.0f }, path));
    map.moveObstacle(crate, { 0.0f, 0.5f, 8.0f });
    CHECK(finder.find(map, { 6.0f, 0.0f, 0.0f }, { 18.0f, 0.0f, 0.0f }, path));
    map.removeObstacle(crate);
    for (int i = 0; i < map.getPlaceCount(); i++)
    {
        REQUIRE_FALSE(map.isBlocked(i));
    }
}

TEST_CASE("Steering keeps something that's moved another way on its path")
{
    std::vector<ai::Triangle> triangles;
    addQuad(triangles, { -10.0f, 0.0f, -10.0f }, { -10.0f, 0.0f, 10.0f }, { 10.0f, 0.0f, 10.0f }, { 10.0f, 0.0f, -10.0f });
    addBox(triangles, { -0.1f, 0.0f, -10.0f }, { 0.1f, 3.0f, 6.0f });
    const ai::SurfaceMap map(triangles, {});
    ai::PathFinder finder;
    ai::Path path;
    REQUIRE(finder.find(map, { -5.0f, 0.0f, 0.0f }, { 5.0f, 0.0f, 0.0f }, path));
    ai::PathFollower follower;
    follower.follow(path);
    Vec3 position = { -5.2f, 0.0f, 0.3f };
    for (int i = 0; i < 600 && follower.isFollowing(); i++)
    {
        position += follower.steer(position) * 0.05f;
        CHECK(follower.getDistanceOff(position) < 0.4f);
    }
    CHECK_FALSE(follower.isFollowing());
    CHECK((position - Vec3{ 5.0f, 0.0f, 0.0f }).length() < 0.3f);
}

TEST_CASE("Flyers go over, under and through gaps wide enough")
{
    std::vector<ai::Triangle> triangles;
    addBox(triangles, { -0.2f, 0.0f, -5.0f }, { 0.2f, 4.0f, 5.0f });
    addBox(triangles, { -0.2f, 5.5f, -5.0f }, { 0.2f, 10.0f, 5.0f });
    const ai::AirMap map(triangles, { -5.0f, 0.0f, -5.0f }, { 5.0f, 10.0f, 5.0f }, 0.3f, 0.5f);
    ai::PathFinder finder;
    ai::Path path;
    REQUIRE(finder.find(map, { -4.0f, 1.0f, 0.0f }, { 4.0f, 1.0f, 2.0f }, path));
    CHECK(path.points.back().place.x == doctest::Approx(4.0f));
    CHECK(path.points.size() < 8);
    for (std::size_t i = 1; i < path.points.size(); i++)
    {
        CHECK_FALSE(ai::TriangleTree(triangles).isTouched(path.points[i - 1].place, path.points[i].place, 0.25f));
    }
    const ai::AirMap wide(triangles, { -5.0f, 0.0f, -5.0f }, { 5.0f, 10.0f, 5.0f }, 0.9f, 0.5f);
    CHECK_FALSE(finder.find(wide, { -3.0f, 2.0f, 0.0f }, { 3.0f, 2.0f, 0.0f }, path));
}

TEST_CASE("Maps and finders with nothing in them are harmless")
{
    const ai::SurfaceMap map({}, {});
    ai::PathFinder finder;
    ai::Path path;
    CHECK_FALSE(finder.find(map, {}, { 1.0f, 0.0f, 0.0f }, path));
    CHECK(path.points.empty());
    ai::PathFollower follower;
    follower.advance(1.0f);
    CHECK_FALSE(follower.isFollowing());
    CHECK(follower.getDistanceLeft() == 0.0f);
}
