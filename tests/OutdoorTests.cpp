#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include <doctest/doctest.h>

#include <engine/Clouds.h>
#include <engine/Effects.h>
#include <engine/Fog.h>
#include <engine/Sky.h>
#include <engine/SkyPicture.h>
#include <engine/Wind.h>
#include <engine/WindNoise.h>
#include <engine/WorldPlace.h>

using engine::Vector3;

namespace
{
    constexpr int WIDTH = 64;
    constexpr int HEIGHT = 32;

    struct Pixel
    {
        unsigned char r = 128;
        unsigned char g = 128;
        unsigned char b = 128;
        unsigned char power = 128; // With this, 128 is an amount of light of a half
    };

    class TemporaryFile
    {
    public:
        explicit TemporaryFile(const std::string& bytes) : mPath(std::filesystem::temp_directory_path() / "cpptemplate_sky_test.hdr")
        {
            std::ofstream file(mPath, std::ios::binary);
            file.write(bytes.data(), (std::streamsize)bytes.size());
        }
        ~TemporaryFile()
        {
            std::error_code ignored;
            std::filesystem::remove(mPath, ignored);
        }
        TemporaryFile(const TemporaryFile&) = delete;
        TemporaryFile& operator=(const TemporaryFile&) = delete;
        std::string getPath() const { return mPath.string(); }

    private:
        std::filesystem::path mPath;
    };

    std::string makeHeader()
    {
        return "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y " + std::to_string(HEIGHT) + " +X " + std::to_string(WIDTH) + "\n";
    }

    std::string makePlain(const std::vector<Pixel>& pixels)
    {
        std::string bytes = makeHeader();
        for (const Pixel& pixel : pixels)
        {
            bytes += { (char)pixel.r, (char)pixel.g, (char)pixel.b, (char)pixel.power };
        }
        return bytes;
    }

    // The same, with each part of each row as a run and then a stretch
    std::string makePacked(Pixel pixel)
    {
        std::string bytes = makeHeader();
        static_assert(WIDTH == 60 + 4); // 0xBC is a run of 60
        for (int y = 0; y < HEIGHT; y++)
        {
            bytes += { 2, 2, 0, (char)WIDTH };
            for (const unsigned char part : { pixel.r, pixel.g, pixel.b, pixel.power })
            {
                bytes += { '\xBC', (char)part, 4 };
                bytes += std::string(4, (char)part);
            }
        }
        return bytes;
    }

    std::vector<Pixel> makeSky()
    {
        std::vector<Pixel> pixels((std::size_t)(WIDTH * HEIGHT));
        for (std::size_t i = pixels.size() / 2; i < pixels.size(); i++)
        {
            pixels[i] = { 32, 32, 32, 128 }; // Darker ground
        }
        return pixels;
    }

    float measureLoudness(engine::WindNoise& noise, int ear)
    {
        std::vector<float> samples(88200);
        noise.fill(samples.data(), 44100); // To settle
        noise.fill(samples.data(), 44100);
        float total = 0.0f;
        for (std::size_t i = (std::size_t)ear; i < samples.size(); i += 2)
        {
            total += samples[i] * samples[i];
        }
        return std::sqrt(total / 44100.0f);
    }
}

TEST_CASE("Wind blows about as fast as it's set to, and gusts come and go")
{
    engine::Wind wind;
    wind.direction = { 2.0f, 5.0f, 0.0f };
    wind.speed = 8.0f;
    wind.gusts = 0.6f;
    Vector3 total{};
    float slowest = 100.0f;
    float fastest = 0.0f;
    constexpr int PLACES = 4000;
    for (int i = 0; i < PLACES; i++)
    {
        const Vector3 air = wind.getAt({ (float)(i % 80) * 23.0f, 3.0f, (float)(i / 80) * 31.0f });
        total += air / (float)PLACES;
        slowest = std::min(slowest, air.x);
        fastest = std::max(fastest, air.x);
        CHECK(air.y == 0.0f);
    }
    CHECK(total.x == doctest::Approx(8.0f).epsilon(0.08));
    CHECK(std::abs(total.z) < 0.5f);
    CHECK(slowest < 5.0f);
    CHECK(fastest > 11.0f);
    CHECK(slowest >= 8.0f * 0.4f - 0.001f);

    wind.gusts = 0.0f;
    CHECK(wind.getAt({ 12.0f, 0.0f, 40.0f }).x == doctest::Approx(8.0f));
    wind.speed = 0.0f;
    CHECK(length(wind.getAt({ 12.0f, 0.0f, 40.0f })) == 0.0f);
}

TEST_CASE("Gusts are carried along with the wind, and never jump when it turns")
{
    engine::Wind wind;
    wind.direction = { 1.0f, 0.0f, 0.0f };
    wind.speed = 10.0f;
    const Vector3 place = { 5.0f, 0.0f, -7.0f };
    const float before = wind.getGust(place);
    wind.update(1.0f);
    CHECK(wind.getGust(place + Vector3{ 10.0f, 0.0f, 0.0f }) == doctest::Approx(before).epsilon(0.01));

    float last = wind.getGust(place);
    float mostJump = 0.0f;
    for (int i = 0; i < 20000; i++)
    {
        const float angle = (float)i * 0.7f; // Right round every few frames
        wind.direction = { std::cos(angle), 0.0f, std::sin(angle) };
        wind.speed = i % 2 == 0 ? 20.0f : 3.0f;
        wind.update(1.0f / 60.0f);
        mostJump = std::max(mostJump, std::abs(wind.getGust(place) - last));
        last = wind.getGust(place);
    }
    CHECK(mostJump < 0.15f);
}

TEST_CASE("Things lean with the wind but stay put at the foot, even after a long time")
{
    engine::Wind wind;
    wind.direction = { 1.0f, 0.0f, 0.0f };
    wind.speed = 15.0f;
    wind.gusts = 0.0f;
    const engine::Matrix place = engine::makeTranslation({ 3.0f, 2.0f, 1.0f });
    const Vector3 top = { 0.0f, 8.0f, 0.0f };
    float last = transform(top, wind.lean(place, 8.0f, 0.1f)).x;
    for (int i = 0; i < 2000; i++)
    {
        wind.update(i < 1000 ? 1.0f : 1.0f / 60.0f);
        const engine::Matrix leaning = wind.lean(place, 8.0f, 0.1f);
        const Vector3 foot = transform(Vector3{}, leaning);
        CHECK(foot.x == doctest::Approx(3.0f));
        const float now = transform(top, leaning).x;
        CHECK(now > 3.1f);
        CHECK(now < 11.0f);
        if (i > 1000)
        {
            CHECK(std::abs(now - last) < 0.05f);
        }
        last = now;
    }
}

TEST_CASE("Wind carries only the particles that want it")
{
    engine::ParticleSettings settings;
    settings.burst = 1;
    settings.life = { 10.0f, 10.0f };
    settings.speed = { 0.0f, 0.0f };
    engine::ParticleSettings carried = settings;
    carried.wind = 0.5f;
    engine::Effects effects;
    effects.addEffect("still", { settings });
    effects.addEffect("carried", { carried });
    engine::Wind wind;
    wind.direction = { 1.0f, 0.0f, 0.0f };
    wind.speed = 6.0f;
    wind.gusts = 0.0f;
    effects.setWind(&wind);
    effects.play("still", {});
    effects.play("carried", {});
    for (int i = 0; i < 61; i++)
    {
        effects.update(1.0f / 60.0f);
    }
    REQUIRE(effects.countParticles() == 2);
    const std::array<float, 2> went = { effects.getParticle(0).x, effects.getParticle(1).x };
    CHECK(std::min(went[0], went[1]) == doctest::Approx(0.0f));
    CHECK(std::max(went[0], went[1]) == doctest::Approx(3.0f).epsilon(0.05));
}

TEST_CASE("A long flight stays exact to less than a millimetre, however far it goes")
{
    constexpr float REACH = 1000.0f;
    constexpr int FRAMES = 60000;
    const Vector3 step = { 40.0f, 7.125f, -33.0f }; // Faster than any jet
    Vector3 camera = { 0.25f, 1.75f, 0.5f };
    Vector3 hand = camera + Vector3{ 0.125f, -0.25f, -0.375f };
    const Vector3 apart = hand - camera;
    engine::WorldPlace origin;
    for (int i = 0; i < FRAMES; i++)
    {
        camera += step;
        hand += step;
        const Vector3 by = engine::findOriginMove(engine::WorldPlace{} + camera, REACH);
        origin = origin + by;
        camera -= by;
        hand -= by;
        REQUIRE(length(camera) <= REACH + 64.0f);
        REQUIRE(length(hand - camera - apart) < 0.001f);
    }
    const engine::WorldPlace end = origin + camera;
    CHECK(std::abs(end.x - (0.25 + 40.0 * FRAMES)) < 0.01);
    CHECK(std::abs(end.y - (1.75 + 7.125 * FRAMES)) < 0.01);
    CHECK(length(engine::findOriginMove(engine::WorldPlace{} + Vector3{ 500.0f, 0.0f, 0.0f }, REACH)) == 0.0f);
    CHECK(length(engine::findOriginMove({ 2000000.0, 0.0, 0.0 }, 0.0f)) == 0.0f); // Games that never asked for it
}

TEST_CASE("Moving where numbers start changes nothing about the weather")
{
    const Vector3 by = { 1280.0f, 320.0f, -2048.0f };
    const Vector3 place = { 1300.0f, 340.0f, -2000.0f };
    engine::Wind wind;
    wind.layers = { { .height = 1000.0f, .speed = 12.0f, .gusts = 0.2f } };
    wind.gusts = 1.0f;
    engine::Clouds clouds;
    clouds.layers = { engine::makeHeapClouds(0.5f) };
    for (int i = 0; i < 120; i++)
    {
        wind.update(0.1f);
        clouds.update(0.1f, wind);
    }
    const Vector3 air = wind.getAt(place);
    const float cloud = clouds.getAmount(0, place);
    const float sun = clouds.getSunlight(place, { 0.0f, 1.0f, 0.0f });
    wind.moveOrigin(by);
    clouds.moveOrigin(by);
    CHECK(distance(wind.getAt(place - by), air) < 0.02f);
    CHECK(clouds.getAmount(0, place - by) == doctest::Approx(cloud).epsilon(0.01));
    CHECK(clouds.getSunlight(place - by, { 0.0f, 1.0f, 0.0f }) == doctest::Approx(sun).epsilon(0.01));
}

TEST_CASE("Fog hides what's far off, and lies low")
{
    engine::Fog fog;
    CHECK(fog.getClearness({}, { 5000.0f, 0.0f, 0.0f }) == 1.0f);
    fog.visibility = 1000.0f;
    fog.height = 50.0f;
    const Vector3 eye = { 0.0f, 0.0f, 0.0f };
    CHECK(fog.getClearness(eye, { 1000.0f, 0.0f, 0.0f }) == doctest::Approx(0.02f).epsilon(0.01));
    CHECK(fog.getClearness(eye, { 10.0f, 0.0f, 0.0f }) > 0.95f);
    const Vector3 above = { 0.0f, 400.0f, 0.0f };
    CHECK(fog.getClearness(above, above + Vector3{ 1000.0f, 0.0f, 0.0f }) > 0.99f);

    // The same both ways, and the same as adding it up a little at a time
    const Vector3 top = { 300.0f, 120.0f, 40.0f };
    CHECK(fog.getClearness(eye, top) == doctest::Approx(fog.getClearness(top, eye)));
    float inParts = 1.0f;
    for (int i = 0; i < 500; i++)
    {
        inParts *= fog.getClearness(lerp(eye, top, (float)i / 500.0f), lerp(eye, top, (float)(i + 1) / 500.0f));
    }
    CHECK(fog.getClearness(eye, top) == doctest::Approx(inParts).epsilon(0.01));
    // No step where a way becomes level
    CHECK(fog.getClearness(eye, { 500.0f, 0.049f, 0.0f }) == doctest::Approx(fog.getClearness(eye, { 500.0f, 0.051f, 0.0f })).epsilon(0.01));
}

TEST_CASE("Fog is the sun's colour only towards it")
{
    engine::Fog fog;
    fog.color = { 0.1f, 0.2f, 0.3f };
    fog.sunColor = { 0.9f, 0.5f, 0.2f };
    const Vector3 sun = { 1.0f, 0.1f, 0.0f };
    CHECK(fog.getColor({}, { 10.0f, 0.0f, 0.0f }, sun).x == doctest::Approx(0.9f));
    CHECK(fog.getColor({}, { -10.0f, 0.0f, 0.0f }, sun).x == doctest::Approx(0.1f));
}

TEST_CASE("Sky pictures are read whichever way they're packed")
{
    for (const std::string& bytes : { makePlain(std::vector<Pixel>((std::size_t)(WIDTH * HEIGHT))), makePacked({}) })
    {
        const TemporaryFile file(bytes);
        engine::SkyPicture picture;
        REQUIRE(picture.read(file.getPath()));
        CHECK(picture.look({ 0.3f, 0.5f, -0.2f }).y == doctest::Approx(0.5f));
        CHECK(!picture.hasSun());
    }
}

TEST_CASE("Broken sky pictures are turned down")
{
    const std::string whole = makePacked({});
    std::string tooLong = whole;
    tooLong[makeHeader().size() + 4] = '\xFF'; // A run that goes past the end of its row
    std::string empty = whole;
    empty[makeHeader().size() + 4] = 0; // One that goes nowhere
    for (const std::string& bytes : { whole.substr(0, whole.size() / 2), whole.substr(0, 20), std::string("#?RADIANCE\n\n-Y 0 +X 5\n"),
                                      std::string("#?RADIANCE\n\n-Y 99999999 +X 99999999\n"), tooLong, empty })
    {
        const TemporaryFile file(bytes);
        engine::SkyPicture picture;
        CHECK(!picture.read(file.getPath()));
        CHECK(!picture.isLoaded());
    }
    engine::SkyPicture picture;
    CHECK(!picture.read("nowhere.hdr"));
}

TEST_CASE("The sun in a sky picture is found, and left out of the rest")
{
    std::vector<Pixel> pixels = makeSky();
    // Three quarters of the way across and a quarter of the way down is east, half way up
    pixels[(std::size_t)(8 * WIDTH + 48)] = { 250, 200, 125, 140 };
    const TemporaryFile file(makePlain(pixels));
    engine::SkyPicture picture;
    REQUIRE(picture.read(file.getPath()));
    REQUIRE(picture.hasSun());
    const engine::SunLight& sun = picture.getSun();
    CHECK(sun.direction.x == doctest::Approx(0.7f).epsilon(0.1));
    CHECK(sun.direction.y == doctest::Approx(0.7f).epsilon(0.1));
    CHECK(sun.color.r > sun.color.b);
    CHECK(picture.look(sun.direction).x <= 8.01f);

    engine::Sky sky;
    sky.setPicture(&picture);
    sky.pictureTurn = 90.0f;
    const Vector3 turned = sky.getPictureSun();
    CHECK(turned.z == doctest::Approx(sun.direction.x).epsilon(0.1));
    CHECK(sky.look(turned, turned).x > 1.0f); // What's in the picture turns along with its sun
}

TEST_CASE("A sky is brighter towards a low sun, and darker at night")
{
    const engine::Sky sky;
    const Vector3 sunset = { 1.0f, 0.02f, 0.0f };
    CHECK(sky.look({ 1.0f, 0.01f, 0.2f }, sunset).x > sky.look({ -1.0f, 0.01f, 0.2f }, sunset).x);
    const Vector3 up = { 0.0f, 1.0f, 0.0f };
    CHECK(sky.look(up, { 0.2f, 1.0f, 0.0f }).z > sky.look(up, { 0.2f, -1.0f, 0.0f }).z * 10.0f);
    // The same as the three colours say
    const engine::Surroundings around = sky.getSurroundings({ 0.2f, 1.0f, 0.0f });
    CHECK(sky.look(up, { 0.6f, 0.8f, 0.0f }).z == doctest::Approx(around.above.z).epsilon(0.05));
}

TEST_CASE("Wind noise grows with the wind, is loudest in the ear it blows into, and never too loud")
{
    const Vector3 right = { 1.0f, 0.0f, 0.0f };
    std::array<float, 4> loudness{};
    const std::array<float, 4> speeds = { 0.0f, 4.0f, 10.0f, 20.0f };
    for (std::size_t i = 0; i < speeds.size(); i++)
    {
        engine::WindNoise noise;
        noise.update({ 0.0f, 0.0f, speeds[i] }, right, 1.0f);
        loudness[i] = measureLoudness(noise, 0);
    }
    CHECK(loudness[0] == doctest::Approx(0.0f));
    CHECK(loudness[1] > 0.0005f);
    CHECK(loudness[2] > loudness[1] * 1.5f);
    CHECK(loudness[3] > loudness[2] * 1.5f);
    CHECK(loudness[3] < 0.5f);

    engine::WindNoise fromRight;
    fromRight.update({ -12.0f, 0.0f, 0.0f }, right, 1.0f);
    const float left = measureLoudness(fromRight, 0);
    CHECK(measureLoudness(fromRight, 1) > left * 1.5f);
}
