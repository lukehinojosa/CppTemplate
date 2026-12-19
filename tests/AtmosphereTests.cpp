#include <cmath>

#include <doctest/doctest.h>

#include <engine/Atmosphere.h>
#include <engine/Lighting.h>
#include <engine/Sky.h>
#include <engine/Wind.h>

using engine::Vector3;

namespace
{
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };

    Vector3 toSun(float degrees)
    {
        const float angle = engine::toRadians(degrees);
        return { std::cos(angle), std::sin(angle), 0.0f };
    }

    // Without the light a night has of its own
    engine::Sky makeSky(const engine::Atmosphere& air)
    {
        engine::Sky sky;
        sky.nightZenith = { 0, 0, 0, 255 };
        sky.nightHorizon = { 0, 0, 0, 255 };
        sky.setAtmosphere(&air);
        return sky;
    }
}

TEST_CASE("Earth's air is as warm, thick and quick to sound as the published standard says")
{
    struct Known
    {
        float height;
        float kelvin;
        float pascals;
        float density;
        float soundSpeed;
    };
    const engine::Atmosphere air = engine::makeEarthAir();
    for (const Known& known : { Known{ 0.0f, 288.15f, 101325.0f, 1.225f, 340.3f }, Known{ 5000.0f, 255.68f, 54048.0f, 0.7364f, 320.5f },
                                Known{ 10000.0f, 223.25f, 26500.0f, 0.4135f, 299.5f }, Known{ 20000.0f, 216.65f, 5529.3f, 0.08891f, 295.1f },
                                Known{ 50000.0f, 270.65f, 79.78f, 0.001027f, 329.8f } })
    {
        const engine::AirState found = air.getAir(known.height);
        CHECK(found.kelvin == doctest::Approx(known.kelvin).epsilon(0.002));
        CHECK(found.pascals == doctest::Approx(known.pascals).epsilon(0.01));
        CHECK(found.density == doctest::Approx(known.density).epsilon(0.01));
        CHECK(found.soundSpeed == doctest::Approx(known.soundSpeed).epsilon(0.003));
    }
    CHECK(air.getAir(-50.0f).pascals == doctest::Approx(101325.0f));
    CHECK(air.getAir(1e7f).density < 1e-9f);
}

TEST_CASE("The sky is blue by day, gold round a setting sun, and black in space")
{
    const engine::Atmosphere air = engine::makeEarthAir();
    const engine::Sky sky = makeSky(air);
    const Vector3 noon = sky.look(UP, toSun(60.0f));
    CHECK(noon.z > noon.y);
    CHECK(noon.y > noon.x);
    CHECK(noon.z > 0.2f);
    CHECK(noon.z < 1.0f);
    // Paler and brighter towards the horizon
    const Vector3 level = sky.look({ 0.0f, 0.03f, 1.0f }, toSun(60.0f));
    CHECK(level.x > noon.x * 2.0f);
    CHECK(level.x / level.z > noon.x / noon.z * 1.5f);

    const Vector3 sunset = sky.look({ 1.0f, 0.02f, 0.0f }, toSun(1.0f));
    CHECK(sunset.x > sunset.z * 2.0f);
    const Vector3 dusk = sky.look(UP, toSun(-4.0f));
    CHECK(dusk.z > dusk.x); // It's the ozone that does this
    CHECK(dusk.z < noon.z * 0.1f);
    CHECK(length(sky.look(UP, toSun(-30.0f))) < 0.0005f);
}

TEST_CASE("The sun reddens as it sinks and is whole above the air")
{
    const engine::Atmosphere air = engine::makeEarthAir();
    const auto getRed = [](const engine::SunLight& sun)
    {
        const Vector3 light = engine::toLight(sun.color, sun.intensity);
        return light.x / std::max(light.z, 0.0001f);
    };
    const engine::SunLight high = air.getSun(toSun(70.0f));
    const engine::SunLight low = air.getSun(toSun(3.0f));
    CHECK(high.intensity > 2.8f);
    CHECK(high.intensity < air.sunlight.x);
    CHECK(getRed(high) < 1.6f);
    CHECK(getRed(low) > getRed(high) * 2.0f);
    CHECK(low.intensity < high.intensity);
    CHECK(air.getSun(toSun(-2.0f)).intensity == 0.0f);

    CHECK(air.getSun(toSun(20.0f), 400000.0f).intensity == doctest::Approx(air.sunlight.x));
    CHECK(getRed(air.getSun(toSun(20.0f), 400000.0f)) == doctest::Approx(1.0f));
    CHECK(air.getSun(toSun(-5.0f), 400000.0f).intensity > 3.0f); // From up there it's still over the edge
    CHECK(air.getSun(toSun(-40.0f), 400000.0f).intensity == 0.0f);
    // No step where space begins
    CHECK(air.getSun(toSun(-8.0f), 99999.0f).intensity == doctest::Approx(air.getSun(toSun(-8.0f), 100001.0f).intensity).epsilon(0.01));
}

TEST_CASE("Layers are a game's own, from none to a thick one part of the way up")
{
    engine::Atmosphere air = engine::makeEarthAir();
    engine::Sky sky = makeSky(air);
    const Vector3 clear = sky.look({ 1.0f, 0.5f, 0.0f }, toSun(26.0f));
    air.layers[1].amount = 10.0f;
    sky.setAtmosphere(&air);
    const Vector3 hazy = sky.look({ 1.0f, 0.5f, 0.0f }, toSun(26.0f));
    CHECK(hazy.x > clear.x * 2.0f); // A glow round the sun

    const engine::AirLayer band = { .shape = engine::AirShape::BAND, .height = 500.0f, .middle = 3000.0f, .amount = 2.0f };
    CHECK(air.getThickness(band, 3000.0f) == doctest::Approx(2.0f));
    CHECK(air.getThickness(band, 3250.0f) == doctest::Approx(1.0f));
    CHECK(air.getThickness(band, 2400.0f) == 0.0f);

    air.layers.clear();
    sky.setAtmosphere(&air);
    CHECK(length(sky.look(UP, toSun(50.0f))) == 0.0f);
    CHECK(air.getSun(toSun(50.0f)).intensity == doctest::Approx(air.sunlight.x));
}

TEST_CASE("A world a tenth of the size has the same sky and the same air at a tenth of the height")
{
    const engine::Atmosphere whole = engine::makeEarthAir();
    const engine::Atmosphere small = engine::makeEarthAir(0.1f);
    CHECK(small.getAir(800.0f).pascals == doctest::Approx(whole.getAir(8000.0f).pascals).epsilon(0.001));
    const Vector3 sun = toSun(25.0f);
    const Vector3 way = normalize(Vector3{ 0.3f, 0.4f, 0.8f });
    const Vector3 expected = makeSky(whole).look(way, sun);
    const Vector3 found = makeSky(small).look(way, sun);
    CHECK(found.x == doctest::Approx(expected.x).epsilon(0.01));
    CHECK(found.z == doctest::Approx(expected.z).epsilon(0.01));
}

TEST_CASE("Wind turns from each height's to the next, without gusts where there's nothing to make them")
{
    engine::Wind wind;
    wind.direction = { 1.0f, 0.0f, 0.0f };
    wind.speed = 4.0f;
    wind.gusts = 0.0f;
    wind.floor = 100.0f;
    wind.layers = { { .height = 1000.0f, .direction = { 0.0f, 0.0f, 1.0f }, .speed = 12.0f }, { .height = 11000.0f, .direction = { 0.0f, 0.0f, 1.0f }, .speed = 40.0f } };
    CHECK(wind.getAt({ 5.0f, 100.0f, 5.0f }).x == doctest::Approx(4.0f));
    CHECK(wind.getAt({ 5.0f, -20.0f, 5.0f }).x == doctest::Approx(4.0f));
    const Vector3 between = wind.getAt({ 5.0f, 600.0f, 5.0f });
    CHECK(between.x == doctest::Approx(2.0f));
    CHECK(between.z == doctest::Approx(6.0f));
    CHECK(wind.getAt({ 5.0f, 6100.0f, 5.0f }).z == doctest::Approx(26.0f));
    CHECK(wind.getAt({ 5.0f, 60000.0f, 5.0f }).z == doctest::Approx(40.0f));

    wind.gusts = 1.0f;
    CHECK(wind.getAt({ 5.0f, 20000.0f, 5.0f }).z == doctest::Approx(40.0f));
}
