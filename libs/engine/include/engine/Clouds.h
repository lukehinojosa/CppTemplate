#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "Math.h"
#include "Quality.h"

namespace engine
{
    class CloudFronts;
    class CloudMap;
    class CloudSky;
    class Wind;

    // Clouds at one height. The first ones are fair weather's heaps.
    struct CloudLayer
    {
        float bottom = 1300.0f; // Metres over Clouds::floor
        float thickness = 1100.0f;
        float cover = 0.35f; // How much of the sky has them, from 0 to 1
        float density = 0.09f; // How much of the light each metre stops
        float size = 2600.0f; // About how wide each is, in metres
        float lumps = 1.0f; // How torn and lumpy they are, from 0 for smooth
        float streaks = 0.0f; // Up to 1 for wisps combed out along the wind
        float patches = 1.0f; // How much clearer some places are than others far away, or 0 for the same everywhere
        float change = 1.0f; // How quickly they grow and fade, or 0 to only drift
        float rolls = 0.0f; // Up to 1 for long rolls lying along the wind
        // Great towers that stand among them, in this share of the places there are for one, from 0 to 1. The seed says where,
        // and they swell up and shrink as the air gets damper and drier. Only for the lowest layer, with CloudDetail::KEPT or more.
        float towers = 0.0f;
        float towerHeight = 6000.0f; // Of the tallest, in metres
    };

    // Layers that games tend to want
    CloudLayer makeHeapClouds(float cover = 0.35f);
    CloudLayer makeTowerClouds(float cover = 0.35f, float towers = 0.4f); // Heaps, with great towers among them
    CloudLayer makeStormClouds(float cover = 0.6f); // Tall, and dark underneath
    CloudLayer makeBlanketClouds(float cover = 0.95f); // Low and grey
    CloudLayer makeRollClouds(float cover = 0.8f); // Rows of small ones, halfway up
    CloudLayer makeVeilClouds(float cover = 0.6f); // Smooth and thin, so that the sun shows through
    CloudLayer makeWispClouds(float cover = 0.45f); // Thin ice, very high up

    // Clouds that grow where the air is damp, drift with the wind at their height, and fade. Give them to a sky with
    // Sky::setClouds(), which lights them, draws them and has them shade the ground. Every detail shows the same ones.
    class Clouds
    {
    public:
        static constexpr std::size_t MOST_LAYERS = 4; // The same number as in cloud_values.hlsli

        Clouds();
        ~Clouds();
        Clouds(Clouds&& other) noexcept;
        Clouds& operator=(Clouds&& other) noexcept;

        std::vector<CloudLayer> layers; // From the lowest to the highest, with none inside another
        // How many seconds of flight ahead they thin out over, so that going into one isn't a flash. 0 leaves them alone, and it
        // makes no difference to anyone who isn't moving. Only for CloudDetail::FULL.
        float easing = 0.1f;
        // Next to how bright real ones are. A screen can't show that and their shading too, so cameras turn them down as well.
        float brightness = 0.95f;
        CloudDetail detail = CloudDetail::FULL; // From Quality::clouds
        float floor = 0.0f; // How high up in the game the ground is, and the sea is best
        float radius = 6360000.0f; // Of the world, so that they go down over the horizon

        // A different sky, which starts when they're next updated
        void setSeed(std::uint32_t seed);
        // Once a frame. Each layer drifts with the wind at its height, and changes by itself.
        void update(float dt, const Wind& wind);
        // See Game::onOriginMoved()
        void moveOrigin(Vector3 by);

        // About how much sunlight gets through them to a place, from 0 to 1
        float getSunlight(Vector3 place, Vector3 sunDirection) const;
        // How much of the sky they hide, from 0 to 1
        float getCover() const;
        // How much cloud the weather has over a place in one layer, from 0 to 1
        float getAmount(std::size_t layer, Vector3 place) const;

    private:
        friend class CloudSky;
        friend class Sky;

        // How one layer has got on
        struct Weather
        {
            double x = 0.0; // Metres it has drifted
            double z = 0.0;
            Vector2 pace{}; // Metres a second
            Vector2 way = { 1.0f, 0.0f }; // Streaks lie along the first wind it had
            float part = 0.0f; // Of the way to its next step
            float cover = -1.0f;
            float patches = 0.0f;
        };
        void blow(std::size_t layer, float dt, const Wind& wind);

        std::vector<CloudMap> mMaps;
        std::unique_ptr<CloudFronts> mpFronts;
        std::array<Weather, MOST_LAYERS> mWeather{};
        std::unique_ptr<CloudSky> mpSky; // What it takes to draw them
        std::uint32_t mSeed = 1;
        int mCoverChanges = 0; // Counts them, so that pictures of the maps know they're old
    };
}
