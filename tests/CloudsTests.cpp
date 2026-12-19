#include <algorithm>
#include <cmath>

#include <doctest/doctest.h>

#include <engine/Clouds.h>
#include <engine/Quality.h>
#include <engine/Wind.h>

using engine::Clouds;
using engine::Vector3;

namespace
{
    constexpr float FULL_SQUARE = 2600.0f * 21.0f; // How far apart the same cloud comes again, in metres

    engine::Wind makeWind(float speed)
    {
        engine::Wind wind;
        wind.direction = { 1.0f, 0.0f, 0.0f };
        wind.speed = speed;
        return wind;
    }

    Clouds makeClouds(float cover)
    {
        Clouds clouds;
        clouds.layers = { engine::makeHeapClouds(cover) };
        return clouds;
    }

    // How much of the sky has more cloud than not
    float measure(const Clouds& clouds)
    {
        constexpr int ACROSS = 64;
        int covered = 0;
        for (int i = 0; i < ACROSS * ACROSS; i++)
        {
            const Vector3 place = { (float)(i % ACROSS) / ACROSS * FULL_SQUARE, 0.0f, (float)(i / ACROSS) / ACROSS * FULL_SQUARE };
            covered += clouds.getAmount(0, place) > 0.5f ? 1 : 0;
        }
        return (float)covered / (float)(ACROSS * ACROSS);
    }

    // How unlike two skies are, from 0 to 1
    float compare(const Clouds& one, const Clouds& other, Vector3 moved = {})
    {
        constexpr int PLACES = 500;
        float total = 0.0f;
        for (int i = 0; i < PLACES; i++)
        {
            const Vector3 place = { (float)i * 731.0f, 0.0f, (float)i * 417.0f };
            total += std::abs(one.getAmount(0, place) - other.getAmount(0, place + moved));
        }
        return total / (float)PLACES;
    }
}

TEST_CASE("Clouds cover as much of the sky as they're asked to, however long they go on")
{
    const engine::Wind wind = makeWind(0.0f);
    for (const float cover : { 0.15f, 0.4f, 0.7f, 0.9f })
    {
        Clouds clouds = makeClouds(cover);
        clouds.update(0.0f, wind);
        CHECK(measure(clouds) == doctest::Approx(cover).epsilon(0.12));
        for (int i = 0; i < 200; i++)
        {
            clouds.update(30.0f, wind);
        }
        CHECK(measure(clouds) == doctest::Approx(cover).epsilon(0.12));
        // It takes effect at once
        clouds.layers[0].cover = 0.5f;
        clouds.update(0.0f, wind);
        CHECK(measure(clouds) == doctest::Approx(0.5f).epsilon(0.12));
    }
    Clouds clear = makeClouds(0.0f);
    clear.update(0.0f, wind);
    CHECK(measure(clear) == 0.0f);
    CHECK(clear.getCover() == 0.0f);
    Clouds full = makeClouds(1.0f);
    full.update(0.0f, wind);
    CHECK(measure(full) == 1.0f);
}

TEST_CASE("Clouds grow and fade slowly, and a seed always gives the same ones")
{
    const engine::Wind wind = makeWind(0.0f);
    Clouds clouds = makeClouds(0.4f);
    Clouds same = makeClouds(0.4f);
    Clouds other = makeClouds(0.4f);
    other.setSeed(5);
    for (Clouds* pClouds : { &clouds, &same, &other })
    {
        pClouds->update(0.0f, wind);
    }
    CHECK(compare(clouds, same) == 0.0f);
    CHECK(compare(clouds, other) > 0.2f);

    float most = 0.0f;
    Clouds last = makeClouds(0.4f);
    last.update(0.0f, wind);
    for (int i = 0; i < 300; i++)
    {
        clouds.update(1.0f, wind);
        most = std::max(most, compare(clouds, last));
        last.update(1.0f, wind);
    }
    CHECK(most < 0.02f); // So nothing pops
    CHECK(compare(clouds, same) > 0.1f); // After five minutes
    same.layers[0].change = 0.0f;
    other = makeClouds(0.4f);
    other.update(0.0f, wind);
    same.update(600.0f, wind);
    CHECK(compare(same, other) == 0.0f);
}

TEST_CASE("Clouds drift with the wind at their own height")
{
    engine::Wind wind = makeWind(3.0f);
    wind.layers = { { .height = 1000.0f, .direction = { 0.0f, 0.0f, 1.0f }, .speed = 20.0f } };
    Clouds still = makeClouds(0.4f);
    Clouds moved = makeClouds(0.4f);
    for (Clouds* pClouds : { &still, &moved })
    {
        pClouds->layers[0].change = 0.0f;
        pClouds->update(0.0f, wind);
    }
    for (int i = 0; i < 100; i++)
    {
        moved.update(1.0f, wind);
    }
    CHECK(compare(still, moved) > 0.1f);
    CHECK(compare(still, moved, { 0.0f, 0.0f, 2000.0f }) < 0.01f);
}

TEST_CASE("Clouds shade what's under them, and nothing over them")
{
    const engine::Wind wind = makeWind(0.0f);
    const Vector3 noon = { 0.0f, 1.0f, 0.0f };
    Clouds clouds = makeClouds(0.4f);
    clouds.update(0.0f, wind);
    int shaded = 0;
    for (int i = 0; i < 400; i++)
    {
        const Vector3 place = { (float)i * 731.0f, 0.0f, (float)i * 417.0f };
        const float through = clouds.getSunlight(place, noon);
        CHECK(through >= 0.0f);
        CHECK(through <= 1.0f);
        shaded += through < 0.5f ? 1 : 0;
        CHECK(clouds.getSunlight(place + Vector3{ 0.0f, 5000.0f, 0.0f }, noon) == 1.0f);
    }
    CHECK(shaded > 80);
    CHECK(shaded < 240);
    CHECK(clouds.getSunlight({}, { 1.0f, 0.0f, 0.0f }) == 1.0f);
}

TEST_CASE("Phones get flat clouds, and computers better ones with each level")
{
    const engine::Quality low = engine::makeQuality(engine::QualityLevel::LOW);
    const engine::Quality high = engine::makeQuality(engine::QualityLevel::HIGH);
    CHECK(low.clouds == engine::CloudDetail::FLAT);
    CHECK((high.clouds == engine::CloudDetail::FULL || high.hasPlainLight));
}
