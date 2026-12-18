#include "creatures2d/Soft.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>
#include <engine/Draw2D.h>

namespace creatures2d
{
    using engine::Vector2;

    Blob::Blob(Vector2 middle, float radius, int count, float firmness) : mRadius(radius), mFirmness(firmness)
    {
        CORE_ASSERT(radius > 0.0f && count >= 6);
        CORE_ASSERT(firmness > 0.0f && firmness <= 1.0f);
        mPoints.reserve((std::size_t)count, (std::size_t)count * 2);
        const float skin = radius * std::sin(std::numbers::pi_v<float> / (float)count);
        for (int i = 0; i < count; i++)
        {
            const float angle = 2.0f * std::numbers::pi_v<float> * (float)i / (float)count;
            Point point;
            point.at = middle + Vector2{ std::cos(angle), std::sin(angle) } * (radius - skin);
            point.radius = skin;
            (void)mPoints.add(point); // In order round the ring
        }
        for (int i = 0; i < count; i++)
        {
            mPoints.link(i, (i + 1) % count, 0.9f);
            mPoints.bend(i, (i + 1) % count, (i + 2) % count, 0.08f * firmness);
        }
        (void)mPoints.keepArea(0, count, firmness); // Its only ring
    }

    void Blob::update(const engine::Tilemap& map, const PhysicsSettings& settings, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        mPoints.step(&map, settings, dt);
    }

    Blob Blob::split(Vector2 way)
    {
        CORE_ASSERT(engine::length(way) > 0.0f);
        const Vector2 middle = getMiddle();
        const Vector2 speed = (mPoints.points[0].at - mPoints.points[0].before);
        const float half = mRadius / std::sqrt(2.0f);
        const Vector2 apart = engine::normalize(way) * (half * 0.6f);
        const int count = (int)mPoints.points.size();
        Blob other(middle + apart, half, count, mFirmness);
        *this = Blob(middle - apart, half, count, mFirmness);
        for (int i = 0; i < count; i++)
        {
            mPoints.points[(std::size_t)i].before -= speed - apart * 0.2f;
            other.mPoints.points[(std::size_t)i].before -= speed + apart * 0.2f;
        }
        CORE_ASSERT(half > 0.0f);
        return other;
    }

    void Blob::knock(Vector2 speed, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        for (int i = 0; i < (int)mPoints.points.size(); i++)
        {
            mPoints.setSpeed(i, mPoints.getSpeed(i, dt) + speed, dt);
        }
    }

    Vector2 Blob::getMiddle() const
    {
        Vector2 sum{};
        for (const Point& point : mPoints.points)
        {
            sum += point.at;
        }
        CORE_ASSERT(!mPoints.points.empty());
        return sum / (float)mPoints.points.size();
    }

    void Blob::draw(engine::Color color, const Look& look) const
    {
        CORE_ASSERT(mRadius > 0.0f);
        const Vector2 middle = getMiddle();
        const std::size_t count = mPoints.points.size();
        for (int pass = 0; pass < 2; pass++)
        {
            const engine::Color now = pass == 0 ? look.outlineColor : color;
            const float grow = pass == 0 ? look.outline : 0.0f;
            for (std::size_t i = 0; i < count; i++)
            {
                const Point& a = mPoints.points[i];
                const Point& b = mPoints.points[(i + 1) % count];
                engine::drawTriangle(middle, a.at, b.at, now);
                engine::drawCircle(a.at, a.radius + grow, now);
                const Vector2 side = turnRight(engine::normalize(b.at - a.at)) * (a.radius + grow);
                engine::drawTriangle(a.at + side, b.at + side, b.at - side, now);
                engine::drawTriangle(a.at + side, b.at - side, a.at - side, now);
            }
        }
        CORE_ASSERT(count >= 3);
    }

    Cloth::Cloth(Vector2 topLeft, float width, float height, int across, int down) : mAcross(across), mDown(down)
    {
        CORE_ASSERT(across >= 2 && down >= 2);
        CORE_ASSERT(width > 0.0f && height > 0.0f);
        mPoints.reserve((std::size_t)across * (std::size_t)down, (std::size_t)across * (std::size_t)down * 4);
        for (int y = 0; y < down; y++)
        {
            for (int x = 0; x < across; x++)
            {
                Point point;
                point.at = topLeft + Vector2{ width * (float)x / (float)(across - 1), height * (float)y / (float)(down - 1) };
                point.radius = 1.0f;
                point.mass = 0.2f;
                point.canStand = false;
                (void)mPoints.add(point); // Row by row
            }
        }
        for (int y = 0; y < down; y++)
        {
            for (int x = 0; x < across; x++)
            {
                if (x + 1 < across)
                {
                    mPoints.link(getIndex(x, y), getIndex(x + 1, y), 0.9f);
                }
                if (y + 1 < down)
                {
                    mPoints.link(getIndex(x, y), getIndex(x, y + 1), 0.9f);
                }
                if (x + 1 < across && y + 1 < down)
                {
                    mPoints.link(getIndex(x, y), getIndex(x + 1, y + 1), 0.25f);
                    mPoints.link(getIndex(x + 1, y), getIndex(x, y + 1), 0.25f);
                }
            }
        }
        for (int x = 0; x < across; x++)
        {
            mPoints.pins.push_back({ getIndex(x, 0), mPoints.points[(std::size_t)getIndex(x, 0)].at, 1.0f });
        }
    }

    void Cloth::update(const engine::Tilemap& map, const PhysicsSettings& settings, Vector2 wind, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(std::isfinite(wind.x) && std::isfinite(wind.y));
        for (std::size_t i = 0; i < mPoints.points.size(); i++)
        {
            // Gusts that roll along it, so it ripples rather than swinging as one
            const float gust = 0.6f + 0.4f * std::sin((float)i * 0.7f + mPoints.points[i].at.x * 0.05f + mPoints.points[i].at.y * 0.03f);
            mPoints.points[i].push += wind * gust;
        }
        mPoints.step(&map, settings, dt);
    }

    void Cloth::draw(engine::Color front, engine::Color back) const
    {
        CORE_ASSERT(mAcross > 1 && mDown > 1);
        for (int y = 0; y + 1 < mDown; y++)
        {
            for (int x = 0; x + 1 < mAcross; x++)
            {
                const Vector2 a = mPoints.points[(std::size_t)getIndex(x, y)].at;
                const Vector2 b = mPoints.points[(std::size_t)getIndex(x + 1, y)].at;
                const Vector2 c = mPoints.points[(std::size_t)getIndex(x + 1, y + 1)].at;
                const Vector2 d = mPoints.points[(std::size_t)getIndex(x, y + 1)].at;
                const bool isFront = cross(b - a, d - a) > 0.0f;
                const engine::Color shade = engine::brighten(isFront ? front : back, (x + y) % 2 == 0 ? 0.0f : -0.06f);
                engine::drawTriangle(a, b, c, shade);
                engine::drawTriangle(a, c, d, shade);
            }
        }
        CORE_ASSERT(mAcross >= 2 && mDown >= 2);
    }
}
