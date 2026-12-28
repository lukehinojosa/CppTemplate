#include "engine/Wind.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <span>

#include "core/Assert.h"
#include "engine/ComputeShader.h"
#include "engine/Shader.h"

namespace engine
{
    namespace
    {
        constexpr float TURN = 2.0f * std::numbers::pi_v<float>;
        constexpr float GOLDEN_ANGLE = 2.39996323f;
        constexpr float MOST_TIME = 3600.0f; // Starts again after this, while numbers are still exact
        constexpr float ASIDE = 0.35f; // How much gusts push across the wind, next to along it

        Vector3 toSteady(Vector3 direction, float speed)
        {
            const Vector3 flat = { direction.x, 0.0f, direction.z };
            CORE_ASSERT(speed >= 0.0f && std::isfinite(speed));
            return length(flat) > 0.0001f ? normalize(flat) * speed : Vector3{};
        }
    }

    std::array<Vector4, Wind::WAVES> Wind::makeWaves(float size)
    {
        CORE_ASSERT(size > 0.0f);
        std::array<Vector4, WAVES> waves{};
        float length = size * 2.1f;
        float amount = 0.5f;
        for (std::size_t i = 0; i < waves.size(); i++)
        {
            // None is a whole number of another, so the pattern never repeats
            const float angle = GOLDEN_ANGLE * (float)i + 0.7f;
            const float tightness = TURN / length;
            waves[i] = { std::cos(angle) * tightness, std::sin(angle) * tightness, std::fmod(1.9f * (float)(i * i) + 0.4f, TURN), amount };
            length *= 0.71f;
            amount *= 0.8f;
        }
        CORE_ASSERT(amount > 0.0f);
        return waves;
    }

    void Wind::setGustSize(float metres)
    {
        if (CORE_ASSERT(metres > 0.0f) && CORE_ASSERT(std::isfinite(metres)))
        {
            mWaves = makeWaves(metres);
        }
    }

    Wind::Blowing Wind::getBlowing(float height) const
    {
        CORE_ASSERT(std::isfinite(height));
        CORE_ASSERT(layers.size() <= MOST_LAYERS);
        Blowing now = { toSteady(direction, speed), gusts };
        float below = floor;
        for (std::size_t i = 0; i < std::min(layers.size(), MOST_LAYERS); i++)
        {
            const WindLayer& layer = layers[i];
            const float top = std::max(floor + layer.height, below + 0.01f);
            const float part = std::clamp((height - below) / (top - below), 0.0f, 1.0f);
            now = { lerp(now.steady, toSteady(layer.direction, layer.speed), part), lerp(now.gusts, layer.gusts, part) };
            below = top;
        }
        return now;
    }

    void Wind::update(float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(std::isfinite(dt)))
        {
            return;
        }
        // Gusts are carried along by the wind itself, whichever way it turns
        const Vector3 travel = toSteady(direction, speed) * dt;
        for (Vector4& wave : mWaves)
        {
            wave.z = std::fmod(wave.z - wave.x * travel.x - wave.y * travel.z, TURN);
        }
        mTime = std::fmod(mTime + dt, MOST_TIME);
    }

    void Wind::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(by.x + by.y + by.z));
        floor -= by.y;
        for (Vector4& wave : mWaves)
        {
            wave.z = (float)std::remainder((double)wave.z + (double)wave.x * (double)by.x + (double)wave.y * (double)by.z, (double)TURN);
        }
        CORE_ASSERT(std::isfinite(mWaves[0].z));
    }

    Vector2 Wind::addWaves(Vector3 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        Vector2 total{};
        for (const Vector4& wave : mWaves)
        {
            const float angle = wave.x * place.x + wave.y * place.z + wave.z;
            total.x += std::sin(angle) * wave.w;
            total.y += std::cos(angle) * wave.w * (wave.x > 0.0f ? 1.0f : -1.0f);
        }
        CORE_ASSERT(std::isfinite(total.x + total.y));
        return { std::clamp(total.x, -1.0f, 1.0f), std::clamp(total.y, -1.0f, 1.0f) };
    }

    float Wind::getGust(Vector3 place) const
    {
        return addWaves(place).x;
    }

    Vector3 Wind::getAt(Vector3 place) const
    {
        CORE_ASSERT(gusts >= 0.0f && gusts <= 1.0f);
        const Blowing blowing = getBlowing(place.y);
        const Vector3 steady = blowing.steady;
        const Vector2 gust = addWaves(place) * blowing.gusts;
        const Vector3 aside = { -steady.z, 0.0f, steady.x };
        return steady * (1.0f + gust.x) + aside * (gust.y * ASIDE);
    }

    Matrix Wind::lean(const Matrix& place, float top, float sway, Vector3 moved) const
    {
        constexpr float PART = 0.75f; // Of the way up, where a straight lean meets a bent one
        const float tall = top * place.m5 * PART;
        CORE_ASSERT(sway >= 0.0f);
        if (tall <= 0.0f)
        {
            return place;
        }
        const Vector3 foot = { place.m12, place.m13, place.m14 };
        const Vector3 wind = getAt(foot + moved);
        const Vector3 cross = { -wind.z, 0.0f, wind.x };
        const float beat = mTime * (1.3f + 0.4f * std::min(sway, 5.0f)) - 0.2f * tall + foot.x * 1.7f + foot.z * 2.3f;
        Vector3 slope = (wind * (1.0f + 0.3f * std::sin(beat)) + cross * (0.2f * std::sin(beat * 0.73f + 1.3f))) * (0.01f * sway * tall);
        slope *= 1.0f / std::sqrt(1.0f + dot(slope, slope) * 2.5f);
        Matrix leaning = place;
        leaning.m0 += slope.x * place.m1;
        leaning.m4 += slope.x * place.m5;
        leaning.m8 += slope.x * place.m9;
        leaning.m2 += slope.z * place.m1;
        leaning.m6 += slope.z * place.m5;
        leaning.m10 += slope.z * place.m9;
        CORE_ASSERT(std::isfinite(leaning.m4 + leaning.m6));
        return leaning;
    }

    void Wind::upload(Shader& shader) const
    {
        tell(shader);
    }

    void Wind::upload(ComputeShader& shader) const
    {
        tell(shader);
    }

    template<typename T> void Wind::tell(T& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        const Vector3 steady = toSteady(direction, speed);
        shader.set("windWaves", std::span<const Vector4>(mWaves));
        shader.set("windBlow", Vector4{ steady.x, steady.z, std::clamp(gusts, 0.0f, 1.0f), mTime });
        std::array<Vector4, MOST_LAYERS> higher{};
        std::array<Vector4, MOST_LAYERS> spans{};
        float below = floor;
        for (std::size_t i = 0; i < std::min(layers.size(), MOST_LAYERS); i++)
        {
            const WindLayer& layer = layers[i];
            const float top = std::max(floor + layer.height, below + 0.01f);
            const Vector3 blow = toSteady(layer.direction, layer.speed);
            higher[i] = { blow.x, blow.z, std::clamp(layer.gusts, 0.0f, 1.0f), 0.0f };
            spans[i] = { below, 1.0f / (top - below), 0.0f, 0.0f };
            below = top;
        }
        shader.set("windHigher", std::span<const Vector4>(higher));
        shader.set("windSpans", std::span<const Vector4>(spans));
        CORE_ASSERT(mTime >= 0.0f);
    }
}
