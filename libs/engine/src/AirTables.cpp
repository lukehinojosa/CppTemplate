#include "AirTables.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

#include "core/Assert.h"
#include "engine/Atmosphere.h"
#include "engine/Parallel.h"

namespace engine
{
    namespace
    {
        constexpr float PI_ONCE = std::numbers::pi_v<float>;
        constexpr float ALL_AROUND = 1.0f / (4.0f * PI_ONCE);
        constexpr float MOST_FORWARDS = 0.95f;
        constexpr int SUN_STEPS = 40;
        constexpr int SPREAD_STEPS = 16;
        constexpr int LOOK_STEPS = 24;
        constexpr int SPREAD_DIRECTIONS = 48;

        Vector3 fade(Vector3 depth)
        {
            return { std::exp(-depth.x), std::exp(-depth.y), std::exp(-depth.z) };
        }

        Vector3 divide(Vector3 a, Vector3 b)
        {
            return { a.x / std::max(b.x, 1e-9f), a.y / std::max(b.y, 1e-9f), a.z / std::max(b.z, 1e-9f) };
        }

        // Between the four nearest, with a place from 0 to 1 that runs from the first's middle to the last's
        Vector3 readTable(const std::vector<Vector3>& table, int width, int height, float across, float down)
        {
            CORE_ASSERT(table.size() == (std::size_t)width * (std::size_t)height);
            CORE_ASSERT(std::isfinite(across + down));
            const float x = std::clamp(across, 0.0f, 1.0f) * (float)(width - 1);
            const float y = std::clamp(down, 0.0f, 1.0f) * (float)(height - 1);
            const int left = std::min((int)x, width - 2);
            const int above = std::min((int)y, height - 2);
            const auto at = [&table, width](int column, int row) { return table[(std::size_t)row * (std::size_t)width + (std::size_t)column]; };
            const Vector3 upper = lerp(at(left, above), at(left + 1, above), x - (float)left);
            return lerp(upper, lerp(at(left, above + 1), at(left + 1, above + 1), x - (float)left), y - (float)above);
        }
    }

    void AirTables::makeHeights(const Atmosphere& atmosphere)
    {
        CORE_ASSERT(atmosphere.top > 0.0f && atmosphere.radius > 0.0f);
        mRadius = atmosphere.radius / METRES;
        mTop = atmosphere.top / METRES;
        mGround = atmosphere.ground;
        mSunSize = std::max(toRadians(atmosphere.sunSize) * 0.5f, 0.0001f);
        float forwards = 0.0f;
        float weights = 0.0f;
        for (std::size_t i = 0; i < mAir.size(); i++)
        {
            // Closer together near the ground, where it changes most
            const float part = (float)i / (float)(mAir.size() - 1);
            Air& air = mAir[i];
            air = {};
            for (const AirLayer& layer : atmosphere.layers)
            {
                const float thickness = atmosphere.getThickness(layer, part * part * atmosphere.top);
                const Vector3 scatter = layer.scatter * thickness;
                (layer.forwards > 0.0f ? air.forward : air.even) += scatter;
                air.all += scatter + layer.absorb * thickness;
                forwards += layer.forwards * scatter.y * part;
                weights += layer.forwards > 0.0f ? scatter.y * part : 0.0f;
            }
        }
        mForwards = weights > 0.0f ? std::min(forwards / weights, MOST_FORWARDS) : 0.0f;
        CORE_ASSERT(std::isfinite(mForwards));
    }

    AirTables::Air AirTables::getAir(float height) const
    {
        CORE_ASSERT(mTop > 0.0f);
        const float place = std::sqrt(std::clamp(height / mTop, 0.0f, 1.0f)) * (float)(HEIGHTS - 1);
        const std::size_t below = (std::size_t)std::min((int)place, HEIGHTS - 2);
        const float part = place - (float)below;
        const Air& low = mAir[below];
        const Air& high = mAir[below + 1];
        CORE_ASSERT(part >= 0.0f);
        return { lerp(low.even, high.even, part), lerp(low.forward, high.forward, part), lerp(low.all, high.all, part), mForwards };
    }

    float AirTables::findGround(float height, float up) const
    {
        const float b = (mRadius + height) * up;
        const float c = height * (height + 2.0f * mRadius);
        const float inside = b * b - c;
        CORE_ASSERT(height >= 0.0f);
        return up < 0.0f && inside > 0.0f ? c / (std::sqrt(inside) - b) : -1.0f;
    }

    float AirTables::findTop(float height, float up) const
    {
        const float b = (mRadius + height) * up;
        const float c = (height - mTop) * (height + 2.0f * mRadius + mTop);
        CORE_ASSERT(std::isfinite(b + c));
        return std::sqrt(std::max(b * b - c, 0.0f)) - b;
    }

    float AirTables::getHeight(float height, float up, float far) const
    {
        const float from = mRadius + height;
        const float added = far * (2.0f * from * up + far);
        const float c = height * (height + 2.0f * mRadius);
        CORE_ASSERT(far >= 0.0f);
        return std::max((c + added) / (std::sqrt(std::max(from * from + added, 0.0f)) + mRadius), 0.0f);
    }

    float AirTables::getShown(float height, float sunUp) const
    {
        CORE_ASSERT(height >= 0.0f);
        const float horizon = -std::sqrt(height * (height + 2.0f * mRadius)) / (mRadius + height);
        CORE_ASSERT(horizon <= 0.0f);
        return std::clamp((sunUp - horizon) / (2.0f * mSunSize) + 0.5f, 0.0f, 1.0f);
    }

    Vector3 AirTables::followOut(float height, float up) const
    {
        const float far = findTop(height, up);
        CORE_ASSERT(far >= 0.0f);
        Vector3 depth{};
        float last = 0.0f;
        for (int i = 0; i < SUN_STEPS; i++)
        {
            const float part = (float)(i + 1) / (float)SUN_STEPS;
            const float next = far * part * part;
            depth += getAir(getHeight(height, up, (last + next) * 0.5f)).all * (next - last);
            last = next;
        }
        CORE_ASSERT(std::isfinite(depth.x));
        return fade(depth);
    }

    bool AirTables::enter(Ray& ray) const
    {
        CORE_ASSERT(ray.height >= 0.0f);
        if (ray.height <= mTop)
        {
            return true;
        }
        const float b = (mRadius + ray.height) * ray.up;
        const float inside = b * b - (ray.height - mTop) * (ray.height + 2.0f * mRadius + mTop);
        if (ray.up >= 0.0f || inside <= 0.0f)
        {
            return false;
        }
        const float near = -b - std::sqrt(inside);
        const float edge = mRadius + mTop;
        CORE_ASSERT(near >= 0.0f);
        ray = { mTop, (b + near) / edge, ((mRadius + ray.height) * ray.sunUp + near * ray.towardsSun) / edge, ray.towardsSun };
        return true;
    }

    Vector3 AirTables::followSun(float height, float sunUp) const
    {
        const float from = std::max(height, 0.0f);
        const float shown = getShown(from, sunUp);
        const float horizon = -std::sqrt(from * (from + 2.0f * mRadius)) / (mRadius + from);
        CORE_ASSERT(mTop > 0.0f);
        Ray ray = { from, std::max(sunUp, horizon), sunUp, 1.0f };
        CORE_ASSERT(shown >= 0.0f);
        return (enter(ray) ? followOut(ray.height, ray.up) : Vector3{ 1.0f, 1.0f, 1.0f }) * shown;
    }

    void AirTables::makeSuns()
    {
        const float widest = std::sqrt(mTop * (mTop + 2.0f * mRadius));
        CORE_ASSERT(widest > 0.0f);
        mSuns.assign((std::size_t)WAYS * (std::size_t)WAY_HEIGHTS, {});
        const auto fill = [this, widest](int first, int end)
        {
            for (int y = first; y < end; y++)
            {
                const float level = widest * (float)y / (float)(WAY_HEIGHTS - 1); // How far off the horizon is
                const float height = level * level / (std::sqrt(level * level + mRadius * mRadius) + mRadius);
                for (int x = 0; x < WAYS; x++)
                {
                    const float far = lerp(mTop - height, level + widest, (float)x / (float)(WAYS - 1));
                    const float up = far > 0.0001f ? (widest * widest - level * level - far * far) / (2.0f * (mRadius + height) * far) : 1.0f;
                    mSuns[(std::size_t)y * (std::size_t)WAYS + (std::size_t)x] = followOut(std::min(height, mTop), std::clamp(up, -1.0f, 1.0f));
                }
            }
        };
        parallelFor(WAY_HEIGHTS, fill);
        CORE_ASSERT(std::isfinite(mSuns.back().x));
    }

    Vector3 AirTables::getSun(float height, float sunUp) const
    {
        const float from = std::clamp(height, 0.0f, mTop);
        const float widest = std::sqrt(mTop * (mTop + 2.0f * mRadius));
        const float level = std::sqrt(from * (from + 2.0f * mRadius));
        CORE_ASSERT(widest > 0.0f);
        const float up = std::max(sunUp, -level / (mRadius + from));
        const float nearest = mTop - from;
        const float across = (findTop(from, up) - nearest) / (level + widest - nearest);
        CORE_ASSERT(std::isfinite(across));
        return readTable(mSuns, WAYS, WAY_HEIGHTS, across, level / widest) * getShown(from, sunUp);
    }

    Vector3 AirTables::getSpread(float height, float sunUp) const
    {
        CORE_ASSERT(mTop > 0.0f);
        CORE_ASSERT(areMade());
        return readTable(mSpread, SPREAD_WAYS, SPREAD_HEIGHTS, sunUp * 0.5f + 0.5f, std::sqrt(std::clamp(height / mTop, 0.0f, 1.0f)));
    }

    AirTables::Followed AirTables::follow(const Ray& ray, float far, int steps, Light kind) const
    {
        CORE_ASSERT(far >= 0.0f && steps > 0);
        const float sunLow = 0.75f * ALL_AROUND * (1.0f + ray.towardsSun * ray.towardsSun);
        const float g = mForwards;
        const float ahead = ALL_AROUND * (1.0f - g * g) / std::pow(std::max(1.0f + g * g - 2.0f * g * ray.towardsSun, 1e-4f), 1.5f);
        const float from = mRadius + ray.height;
        Followed result;
        float last = 0.0f;
        for (int i = 0; i < steps; i++)
        {
            const float part = (float)(i + 1) / (float)steps;
            const float next = far * part * part;
            const float step = next - last;
            const float middle = (last + next) * 0.5f;
            last = next;
            const float height = getHeight(ray.height, ray.up, middle);
            const float sunUp = std::clamp((from * ray.sunUp + middle * ray.towardsSun) / (mRadius + height), -1.0f, 1.0f);
            const Air air = getAir(height);
            const Vector3 sent = air.even + air.forward;
            const Vector3 sun = getSun(height, sunUp);
            const Vector3 given = kind == Light::ONCE ? multiply(sent, sun) * ALL_AROUND
                                                      : multiply(air.even * sunLow + air.forward * ahead, sun) + multiply(sent, getSpread(height, sunUp));
            const Vector3 left = fade(air.all * step);
            const Vector3 share = multiply(result.through, divide(Vector3{ 1.0f, 1.0f, 1.0f } - left, air.all));
            result.light += multiply(given, share);
            result.carried += multiply(sent, share);
            result.through = multiply(result.through, left);
        }
        CORE_ASSERT(std::isfinite(result.light.x));
        return result;
    }

    Vector3 AirTables::gather(float height, float sunUp) const
    {
        constexpr float GOLDEN_ANGLE = 2.39996323f;
        const float sunLevel = std::sqrt(std::max(1.0f - sunUp * sunUp, 0.0f));
        Vector3 once{};
        Vector3 carried{};
        for (int i = 0; i < SPREAD_DIRECTIONS; i++)
        {
            const float up = 1.0f - 2.0f * ((float)i + 0.5f) / (float)SPREAD_DIRECTIONS;
            const float towards = up * sunUp + std::sqrt(1.0f - up * up) * std::cos(GOLDEN_ANGLE * (float)i) * sunLevel;
            const float ground = findGround(height, up);
            const float far = ground >= 0.0f ? ground : findTop(height, up);
            const Followed found = follow({ height, up, sunUp, towards }, far, SPREAD_STEPS, Light::ONCE);
            once += found.light;
            carried += found.carried;
            if (ground >= 0.0f)
            {
                const float groundSun = ((mRadius + height) * sunUp + far * towards) / mRadius;
                once += multiply(multiply(found.through, mGround), getSun(0.0f, groundSun)) * (std::max(groundSun, 0.0f) / PI_ONCE);
            }
        }
        constexpr float EACH = 1.0f / (float)SPREAD_DIRECTIONS;
        const Vector3 kept = carried * EACH;
        CORE_ASSERT(kept.x >= 0.0f);
        CORE_ASSERT(kept.z < 1.0f);
        // Every bounce passes on the same share again, so they add up to this
        return divide(once * EACH, Vector3{ 1.0f, 1.0f, 1.0f } - kept);
    }

    void AirTables::make(const Atmosphere& atmosphere)
    {
        makeHeights(atmosphere);
        makeSuns();
        std::vector<Vector3> spread((std::size_t)SPREAD_WAYS * (std::size_t)SPREAD_HEIGHTS);
        const auto fill = [this, &spread](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                const int row = i / SPREAD_WAYS;
                const float part = (float)row / (float)(SPREAD_HEIGHTS - 1);
                spread[(std::size_t)i] = gather(part * part * mTop, (float)(i % SPREAD_WAYS) / (float)(SPREAD_WAYS - 1) * 2.0f - 1.0f);
            }
        };
        parallelFor((int)spread.size(), fill);
        mSpread = std::move(spread);
        CORE_ASSERT(areMade());
        CORE_ASSERT(std::isfinite(mSpread.front().x));
    }

    Vector3 AirTables::look(float height, Vector3 way, Vector3 sun) const
    {
        if (!CORE_ASSERT(areMade()) || !CORE_ASSERT(std::isfinite(height)))
        {
            return {};
        }
        Ray ray = { std::max(height, 0.0f), way.y, sun.y, dot(way, sun) };
        if (!enter(ray))
        {
            return {};
        }
        const float ground = findGround(ray.height, ray.up);
        const float far = ground >= 0.0f ? ground : findTop(ray.height, ray.up);
        const Followed found = follow(ray, far, LOOK_STEPS, Light::ALL);
        if (ground < 0.0f)
        {
            return found.light;
        }
        const float groundSun = std::clamp(((mRadius + ray.height) * ray.sunUp + far * ray.towardsSun) / mRadius, -1.0f, 1.0f);
        const Vector3 arriving = getSun(0.0f, groundSun) * (std::max(groundSun, 0.0f) / PI_ONCE) + getSpread(0.0f, groundSun) * 2.0f;
        return found.light + multiply(multiply(found.through, mGround), arriving);
    }

    std::vector<Vector3> AirTables::makeSheet() const
    {
        CORE_ASSERT(areMade());
        std::vector<Vector3> sheet((std::size_t)HEIGHTS * (std::size_t)SHEET_HEIGHT);
        for (std::size_t i = 0; i < mAir.size(); i++)
        {
            sheet[i] = mAir[i].even;
            sheet[i + mAir.size()] = mAir[i].forward;
            sheet[i + mAir.size() * 2] = mAir[i].all;
        }
        const auto place = [&sheet](const std::vector<Vector3>& table, int width, int left)
        {
            for (std::size_t i = 0; i < table.size(); i++)
            {
                const std::size_t row = i / (std::size_t)width;
                sheet[(row + (std::size_t)ROWS) * (std::size_t)HEIGHTS + i % (std::size_t)width + (std::size_t)left] = table[i];
            }
        };
        place(mSuns, WAYS, 0);
        place(mSpread, SPREAD_WAYS, WAYS);
        static_assert(WAYS + SPREAD_WAYS <= HEIGHTS);
        CORE_ASSERT(mTop > 0.0f);
        return sheet;
    }
}
