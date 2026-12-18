#include "creatures2d/Points.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

#include "creatures2d/Tiles.h"

namespace creatures2d
{
    using engine::Vector2;

    float findAngle(Vector2 a, Vector2 b)
    {
        return std::atan2(cross(a, b), engine::dot(a, b));
    }

    float wrapAngle(float angle)
    {
        CORE_ASSERT(std::isfinite(angle));
        return std::remainder(angle, 2.0f * std::numbers::pi_v<float>);
    }

    Vector2 rotate(Vector2 v, float angle)
    {
        const float c = std::cos(angle);
        const float s = std::sin(angle);
        return { v.x * c - v.y * s, v.x * s + v.y * c };
    }

    void Points::reserve(std::size_t count, std::size_t joins)
    {
        points.reserve(count);
        links.reserve(joins);
        bends.reserve(joins);
        pins.reserve(count);
        rings.reserve(count / 3 + 1);
    }

    int Points::add(Point point)
    {
        CORE_ASSERT(point.mass > 0.0f && point.radius >= 0.0f);
        point.before = point.at;
        points.push_back(point);
        return (int)points.size() - 1;
    }

    void Points::link(int a, int b, float stiffness, LinkKind kind)
    {
        CORE_ASSERT(a >= 0 && a < (int)points.size() && b >= 0 && b < (int)points.size());
        CORE_ASSERT(a != b);
        links.push_back({ a, b, engine::distance(points[(std::size_t)a].at, points[(std::size_t)b].at), stiffness, kind });
    }

    void Points::bend(int a, int b, int c, float stiffness)
    {
        CORE_ASSERT(a >= 0 && b >= 0 && c >= 0);
        CORE_ASSERT(a < (int)points.size() && b < (int)points.size() && c < (int)points.size());
        const Vector2 middle = points[(std::size_t)b].at;
        bends.push_back({ a, b, c, findAngle(points[(std::size_t)a].at - middle, points[(std::size_t)c].at - middle), stiffness });
    }

    int Points::keepArea(int first, int count, float stiffness)
    {
        CORE_ASSERT(first >= 0 && count >= 3);
        CORE_ASSERT(first + count <= (int)points.size());
        float area = 0.0f;
        for (int i = 0; i < count; i++)
        {
            area += cross(get(first + i).at, get(first + (i + 1) % count).at) / 2.0f;
        }
        rings.push_back({ first, count, area, stiffness });
        return (int)rings.size() - 1;
    }

    void Points::step(const engine::Tilemap* pMap, const PhysicsSettings& settings, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(settings.passes > 0 && settings.passes <= 16);
        move(settings, dt);
        for (Point& point : points)
        {
            if (pMap != nullptr && point.isSolid)
            {
                stopTunnelling(*pMap, point);
            }
        }
        for (int pass = 0; pass < settings.passes; pass++)
        {
            solveLinks();
            solveBends();
            solvePins();
            solveRings();
            for (Point& point : points)
            {
                if (pMap != nullptr && point.isSolid)
                {
                    touchTiles(*pMap, point, settings.grip);
                }
            }
        }
    }

    void Points::move(const PhysicsSettings& settings, float dt)
    {
        CORE_ASSERT(settings.drag >= 0.0f && settings.drag < 1.0f);
        for (Point& point : points)
        {
            const Vector2 speed = (point.at - point.before) * (1.0f - settings.drag);
            point.before = point.at;
            point.at += speed + (settings.gravity + point.push) * (dt * dt);
            point.push = {};
            point.touching = {};
            CORE_ASSERT(std::isfinite(point.at.x) && std::isfinite(point.at.y));
        }
    }

    void Points::solveLinks()
    {
        CORE_ASSERT(tone >= 0.0f && tone <= 1.0f);
        for (const Link& link : links)
        {
            Point& a = points[(std::size_t)link.a];
            Point& b = points[(std::size_t)link.b];
            const Vector2 between = b.at - a.at;
            const float now = engine::length(between);
            if (now < 1e-5f || (link.kind == LinkKind::ROPE && now <= link.length))
            {
                continue;
            }
            const float aShare = b.mass / (a.mass + b.mass);
            const Vector2 fix = between * ((now - link.length) / now * link.stiffness);
            a.at += fix * aShare;
            b.at -= fix * (1.0f - aShare);
        }
        CORE_ASSERT(points.size() >= 2 || links.empty());
    }

    void Points::solveBends()
    {
        CORE_ASSERT(tone >= 0.0f && tone <= 1.0f);
        CORE_ASSERT(tone >= 0.0f);
        for (const Bend& bend : bends)
        {
            Point& a = points[(std::size_t)bend.a];
            Point& b = points[(std::size_t)bend.b];
            Point& c = points[(std::size_t)bend.c];
            const Vector2 toA = a.at - b.at;
            const Vector2 toC = c.at - b.at;
            if (engine::dot(toA, toA) < 1e-8f || engine::dot(toC, toC) < 1e-8f)
            {
                continue;
            }
            const float turn = wrapAngle(bend.angle - findAngle(toA, toC)) * std::min(bend.stiffness * tone, 1.0f);
            const float mass = a.mass + b.mass + c.mass;
            const Vector2 middle = (a.at * a.mass + b.at * b.mass + c.at * c.mass) / mass;
            // The lighter end turns further, so the bend never sets the whole body spinning
            const float aHeft = a.mass * engine::dot(toA, toA);
            const float cHeft = c.mass * engine::dot(toC, toC);
            a.at = b.at + rotate(toA, -turn * cHeft / (aHeft + cHeft));
            c.at = b.at + rotate(toC, turn * aHeft / (aHeft + cHeft));
            // Back to where they were together, so a bend never moves the body along
            const Vector2 back = middle - (a.at * a.mass + b.at * b.mass + c.at * c.mass) / mass;
            a.at += back;
            b.at += back;
            c.at += back;
        }
    }

    void Points::solvePins()
    {
        for (const Pin& pin : pins)
        {
            CORE_ASSERT(pin.point >= 0 && pin.point < (int)points.size());
            Point& point = points[(std::size_t)pin.point];
            point.at = engine::lerp(point.at, pin.at, std::clamp(pin.strength, 0.0f, 1.0f));
        }
    }

    void Points::solveRings()
    {
        for (const Ring& ring : rings)
        {
            CORE_ASSERT(ring.first + ring.count <= (int)points.size());
            float area = 0.0f;
            float sum = 0.0f;
            for (int i = 0; i < ring.count; i++)
            {
                const Vector2 here = get(ring.first + i).at;
                const Vector2 across = get(ring.first + (i + 1) % ring.count).at - get(ring.first + (i + ring.count - 1) % ring.count).at;
                area += cross(here, get(ring.first + (i + 1) % ring.count).at) / 2.0f;
                sum += engine::dot(across, across) / 4.0f;
            }
            if (sum < 1e-6f)
            {
                continue;
            }
            const float amount = (ring.area - area) / sum * ring.stiffness;
            // Each point moves out the way that grows the area fastest, worked out before any of them move
            Vector2 lastBefore = get(ring.first + ring.count - 1).at;
            const Vector2 firstBefore = points[(std::size_t)ring.first].at;
            for (int i = 0; i < ring.count; i++)
            {
                Point& point = get(ring.first + i);
                const Vector2 next = i + 1 < ring.count ? get(ring.first + i + 1).at : firstBefore;
                const Vector2 across = next - lastBefore;
                lastBefore = point.at;
                point.at += Vector2{ across.y, -across.x } * (amount / 2.0f);
            }
            CORE_ASSERT(std::isfinite(amount));
        }
    }

    void Points::shift(Vector2 by)
    {
        CORE_ASSERT(std::isfinite(by.x) && std::isfinite(by.y));
        for (Point& point : points)
        {
            point.at += by;
            point.before += by;
        }
    }

    Vector2 Points::getSpeed(int point, float dt) const
    {
        CORE_ASSERT(point >= 0 && point < (int)points.size());
        CORE_ASSERT(dt > 0.0f);
        const Point& p = points[(std::size_t)point];
        return (p.at - p.before) / dt;
    }

    void Points::setSpeed(int point, Vector2 speed, float dt)
    {
        CORE_ASSERT(point >= 0 && point < (int)points.size());
        CORE_ASSERT(dt > 0.0f);
        Point& p = points[(std::size_t)point];
        p.before = p.at - speed * dt;
    }
}
