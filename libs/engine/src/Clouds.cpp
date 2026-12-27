#include "engine/Clouds.h"

#include "CloudFronts.h"
#include "CloudMap.h"
#include "CloudSky.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

#include "core/Assert.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        constexpr float STEP_SECONDS = 30.0f;

        // The same as in clouds.hlsli
        float getRolled(float rolls, Vector2 at)
        {
            constexpr float TURN = 2.0f * std::numbers::pi_v<float>;
            constexpr float ROLLS = 47.0f;
            const float bent = std::sin(TURN * (7.0f * at.x + 3.0f * at.y)) + 0.6f * std::sin(TURN * (17.0f * at.x - 5.0f * at.y));
            return 1.0f - std::clamp(rolls, 0.0f, 1.0f) * 0.8f * (0.5f - 0.5f * std::sin(TURN * ROLLS * at.y + 1.7f * bent));
        }
    }

    CloudLayer makeHeapClouds(float cover)
    {
        CloudLayer layer;
        layer.cover = cover;
        return layer;
    }

    CloudLayer makeTowerClouds(float cover, float towers)
    {
        CloudLayer layer = makeHeapClouds(cover);
        layer.towers = towers;
        return layer;
    }

    CloudLayer makeStormClouds(float cover)
    {
        CloudLayer layer;
        layer.bottom = 900.0f;
        layer.thickness = 4500.0f;
        layer.cover = cover;
        layer.density = 0.1f;
        layer.size = 7000.0f;
        return layer;
    }

    CloudLayer makeBlanketClouds(float cover)
    {
        CloudLayer layer;
        layer.bottom = 700.0f;
        layer.thickness = 500.0f;
        layer.cover = cover;
        layer.density = 0.06f;
        layer.size = 2200.0f;
        layer.lumps = 0.45f;
        layer.streaks = 0.5f;
        layer.rolls = 0.85f;
        return layer;
    }

    CloudLayer makeRollClouds(float cover)
    {
        CloudLayer layer;
        layer.bottom = 4200.0f;
        layer.thickness = 450.0f;
        layer.cover = cover;
        layer.density = 0.07f;
        layer.size = 1900.0f;
        layer.lumps = 0.8f;
        layer.streaks = 0.35f;
        layer.rolls = 1.0f;
        return layer;
    }

    CloudLayer makeVeilClouds(float cover)
    {
        CloudLayer layer;
        layer.bottom = 5500.0f;
        layer.thickness = 900.0f;
        layer.cover = cover;
        layer.density = 0.003f;
        layer.size = 9000.0f;
        layer.lumps = 0.25f;
        layer.streaks = 0.4f;
        layer.change = 0.5f;
        return layer;
    }

    CloudLayer makeWispClouds(float cover)
    {
        CloudLayer layer;
        layer.bottom = 8000.0f;
        layer.thickness = 500.0f;
        layer.cover = cover;
        layer.density = 0.0016f;
        layer.size = 6000.0f;
        layer.lumps = 1.3f;
        layer.streaks = 0.8f;
        layer.change = 0.5f;
        return layer;
    }

    Clouds::Clouds() = default;
    Clouds::~Clouds() = default;
    Clouds::Clouds(Clouds&& other) noexcept = default;
    Clouds& Clouds::operator=(Clouds&& other) noexcept = default;

    void Clouds::setSeed(std::uint32_t seed)
    {
        mSeed = seed;
        mMaps.clear();
        mpFronts.reset();
        CORE_ASSERT(mMaps.empty());
    }

    void Clouds::blow(std::size_t layer, float dt, const Wind& wind)
    {
        const CloudLayer& look = layers[layer];
        Weather& weather = mWeather[layer];
        CORE_ASSERT(layer < mMaps.size());
        const Vector3 air = wind.getSteady(floor + look.bottom + look.thickness * 0.5f);
        const CloudMap::Cover cover = { std::clamp(look.cover, 0.0f, 1.0f), look.patches };
        if (!mMaps[layer].isMade())
        {
            mMaps[layer].make(mSeed + (std::uint32_t)layer * 7919u, cover);
            const Vector2 way = normalize(Vector2{ air.x, air.z });
            weather = {};
            weather.way = length(way) > 0.5f ? way : weather.way;
            weather.cover = cover.amount;
            weather.patches = cover.patches;
            mCoverChanges++;
        }
        else if (std::abs(cover.amount - weather.cover) > 0.001f || std::abs(cover.patches - weather.patches) > 0.001f)
        {
            mMaps[layer].setCover(cover);
            weather.cover = cover.amount;
            weather.patches = cover.patches;
            mCoverChanges++;
        }
        weather.pace = { air.x, air.z };
        weather.x += (double)air.x * (double)dt;
        weather.z += (double)air.z * (double)dt;
        weather.part += dt * std::max(look.change, 0.0f) / STEP_SECONDS;
        if (weather.part >= 1.0f)
        {
            // Only one, however long the frame was
            weather.part = std::fmod(weather.part, 1.0f);
            mMaps[layer].step(cover);
        }
        CORE_ASSERT(weather.part >= 0.0f && weather.part < 1.0f);
    }

    void Clouds::update(float dt, const Wind& wind)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(layers.size() <= MOST_LAYERS))
        {
            return;
        }
        if (mMaps.size() != layers.size())
        {
            mMaps.resize(layers.size());
        }
        if (mpFronts == nullptr)
        {
            mpFronts = std::make_unique<CloudFronts>();
            mpFronts->start(mSeed);
        }
        for (std::size_t i = 0; i < layers.size(); i++)
        {
            blow(i, dt, wind);
        }
        CORE_ASSERT(painted.size() <= MOST_PAINTED);
        if (painted != mPaintedBefore)
        {
            mPaintedBefore = painted;
            mCoverChanges++;
        }
    }

    float Clouds::getAmount(std::size_t layer, Vector3 place) const
    {
        if (layer >= mMaps.size() || layer >= layers.size() || !mMaps[layer].isMade())
        {
            return 0.0f;
        }
        const CloudLayer& look = layers[layer];
        const Weather& weather = mWeather[layer];
        const CloudSky::Places places = CloudSky::findPlaces(look, weather.way, (double)place.x - weather.x, (double)place.z - weather.z);
        CORE_ASSERT(look.size > 0.0f);
        CORE_ASSERT(std::isfinite(places.map.x + places.map.y));
        // The same weather for every layer, which goes along with the lowest
        const float larger = findLarger((double)place.x, (double)place.z);
        return std::clamp(mMaps[layer].getAt(places.map.x, places.map.y, weather.part) + larger * mMaps[layer].getPush(), 0.0f, 1.0f) * getRolled(look.rolls, places.map);
    }

    float Clouds::getPaintedPush() const
    {
        const float push = !mMaps.empty() && mMaps[0].isMade() ? mMaps[0].getPush() : 0.0f;
        CORE_ASSERT(push >= 0.0f);
        return push > 0.0001f ? 1.0f / push : 0.0f;
    }

    float Clouds::findLarger(double x, double z) const
    {
        CORE_ASSERT(mpFronts != nullptr);
        const float usual = mpFronts->getAt(x - mWeather[0].x, z - mWeather[0].z);
        float added = 0.0f;
        for (const CloudPatch& patch : painted)
        {
            const float far = (float)std::hypot(x - (double)patch.at.x, z - (double)patch.at.y) / std::max(patch.radius, 1.0f);
            const float inside = std::max(1.0f - far * far, 0.0f);
            added += patch.amount * inside * inside; // The same as in clouds.hlsli
        }
        CORE_ASSERT(std::isfinite(added));
        return usual + added * getPaintedPush();
    }

    Clouds::Drift Clouds::getDrift() const
    {
        Drift drift{};
        for (std::size_t i = 0; i < mWeather.size(); i++)
        {
            drift[i * 2] = mWeather[i].x;
            drift[i * 2 + 1] = mWeather[i].z;
        }
        CORE_ASSERT(std::isfinite(drift[0]));
        return drift;
    }

    void Clouds::setDrift(const Drift& drift)
    {
        for (std::size_t i = 0; i < mWeather.size(); i++)
        {
            CORE_ASSERT(std::isfinite(drift[i * 2] + drift[i * 2 + 1]));
            mWeather[i].x = drift[i * 2];
            mWeather[i].z = drift[i * 2 + 1];
        }
    }

    void Clouds::moveOrigin(Vector3 by)
    {
        for (CloudPatch& patch : painted)
        {
            patch.at = patch.at - Vector2{ by.x, by.z };
        }
        mPaintedBefore = painted;
        CORE_ASSERT(std::isfinite(by.x + by.y + by.z));
        floor -= by.y;
        for (Weather& weather : mWeather)
        {
            weather.x -= (double)by.x;
            weather.z -= (double)by.z;
        }
        for (const std::unique_ptr<CloudSky>& pSky : mSkies)
        {
            pSky != nullptr ? pSky->moveOrigin(by) : void();
        }
        CORE_ASSERT(std::isfinite(mWeather[0].x));
    }

    float Clouds::getSunlight(Vector3 place, Vector3 sunDirection) const
    {
        CORE_ASSERT(std::abs(length(sunDirection) - 1.0f) < 0.01f);
        CORE_ASSERT(layers.size() <= MOST_LAYERS);
        if (sunDirection.y <= 0.0f)
        {
            return 1.0f;
        }
        constexpr float GAPS = 0.3f; // Amounts below this are mostly blue sky, as the noise leaves little of them
        constexpr float FILLED = 0.4f;
        float depth = 0.0f;
        for (std::size_t i = 0; i < layers.size(); i++)
        {
            const float up = floor + layers[i].bottom + layers[i].thickness * 0.4f - place.y;
            if (up > 0.0f)
            {
                const float amount = getAmount(i, place + sunDirection * (up / std::max(sunDirection.y, 0.05f)));
                depth += std::max(amount - GAPS, 0.0f) / (1.0f - GAPS) * layers[i].density * layers[i].thickness * FILLED;
            }
        }
        return std::exp(-depth);
    }

    float Clouds::getCover() const
    {
        constexpr float FILLED = 0.4f;
        float clear = 1.0f;
        for (const CloudLayer& layer : layers)
        {
            CORE_ASSERT(layer.density >= 0.0f);
            clear *= 1.0f - std::clamp(layer.cover, 0.0f, 1.0f) * (1.0f - std::exp(-FILLED * layer.density * layer.thickness));
        }
        CORE_ASSERT(clear >= 0.0f && clear <= 1.0f);
        return 1.0f - clear;
    }
}
