#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <numbers>
#include <vector>

#include <cyclone/cyclone.h>

#include <engine/Conversions.h>
#include <engine/Effects.h>
#include <engine/FollowCamera.h>
#include <engine/Gizmos.h>
#include <engine/PhysicsGizmos.h>
#include <engine/SoundField.h>

using namespace engine;

namespace
{
    constexpr int RATE = 48000;

    std::shared_ptr<const SoundField::Samples> makeHum(float hertz, float seconds)
    {
        std::shared_ptr<SoundField::Samples> pSamples = std::make_shared<SoundField::Samples>();
        pSamples->sampleRate = RATE;
        pSamples->values.resize((std::size_t)(seconds * (float)RATE));
        for (std::size_t i = 0; i < pSamples->values.size(); i++)
        {
            pSamples->values[i] = 0.5f * std::sin(2.0f * std::numbers::pi_v<float> * hertz * (float)i / (float)RATE);
        }
        return pSamples;
    }

    struct Loudness
    {
        float left = 0.0f;
        float right = 0.0f;
    };

    // How loud each ear is over a tenth of a second
    Loudness listen(SoundField& field)
    {
        std::vector<float> out((std::size_t)RATE / 10 * 2);
        field.update();
        field.mix(out.data(), (unsigned int)out.size() / 2, RATE);
        Loudness heard;
        for (std::size_t i = 0; i < out.size(); i += 2)
        {
            heard.left += out[i] * out[i];
            heard.right += out[i + 1] * out[i + 1];
        }
        const float count = (float)out.size() / 2.0f;
        return { std::sqrt(heard.left / count), std::sqrt(heard.right / count) };
    }

    PlacedSound makeLoop(Vector3 position)
    {
        PlacedSound sound;
        sound.position = position;
        sound.playback = Playback::LOOP;
        return sound;
    }
}

TEST_CASE("A placed sound is louder in the nearer ear, and the same in both from in front")
{
    SoundField field;
    field.setListener({ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f });
    const SoundHandle handle = field.start(makeHum(440.0f, 1.0f), makeLoop({ 2.0f, 0.0f, 0.0f }));
    REQUIRE(handle.id != 0u);
    listen(field);
    const Loudness right = listen(field);
    CHECK(right.right > right.left * 1.5f);
    CHECK(right.left > 0.01f);

    field.move(handle, { 0.0f, 0.0f, -2.0f });
    listen(field);
    const Loudness front = listen(field);
    CHECK(front.left == doctest::Approx(front.right).epsilon(0.02));

    // Turned to face it from the other side, it's at their left
    field.setListener({ 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f });
    listen(field);
    const Loudness turned = listen(field);
    CHECK(turned.left > turned.right * 1.5f);
}

TEST_CASE("A placed sound fades with distance to nothing, and is dulled by something in the way")
{
    SoundField field;
    const SoundHandle handle = field.start(makeHum(3000.0f, 1.0f), makeLoop({ 0.0f, 0.0f, -1.0f }));
    float last = 1.0f;
    for (const float away : { 2.0f, 4.0f, 8.0f, 16.0f, 32.0f })
    {
        field.move(handle, { 0.0f, 0.0f, -away });
        listen(field);
        const float now = listen(field).left;
        CHECK(now < last * 0.7f);
        CHECK(now > 0.0f);
        last = now;
    }
    field.move(handle, { 0.0f, 0.0f, -60.0f });
    listen(field);
    CHECK(listen(field).left < 0.0001f);

    field.move(handle, { 0.0f, 0.0f, -2.0f });
    listen(field);
    const float open = listen(field).left;
    field.setMuffled(handle, 1.0f);
    listen(field);
    CHECK(listen(field).left < open * 0.25f);
}

TEST_CASE("Placed sounds end by themselves, can be stopped without a click, and give their voices back")
{
    SoundField field;
    PlacedSound once;
    once.position = { 0.0f, 0.0f, -1.0f };
    const std::shared_ptr<const SoundField::Samples> pHum = makeHum(200.0f, 0.05f);
    const SoundHandle handle = field.start(pHum, once);
    CHECK(field.isPlaying(handle));
    listen(field);
    CHECK_FALSE(field.isPlaying(handle));

    for (std::size_t i = 0; i < SoundField::MOST_VOICES * 3; i++)
    {
        CHECK(field.start(pHum, once).id != 0u);
        listen(field);
        field.update();
    }
    CHECK(pHum.use_count() == 1);

    const SoundHandle loop = field.start(makeHum(200.0f, 1.0f), makeLoop({ 0.0f, 0.0f, -1.0f }));
    listen(field);
    field.stop(loop);
    std::vector<float> out(2048);
    field.mix(out.data(), 1024, RATE);
    float biggestJump = 0.0f;
    for (std::size_t i = 2; i < out.size(); i += 2)
    {
        biggestJump = std::max(biggestJump, std::abs(out[i] - out[i - 2]));
    }
    CHECK(biggestJump < 0.05f);
    CHECK(std::abs(out[out.size() - 2]) < 0.01f);
    CHECK(field.countPlaying() == 0u);
    // Too far off to hear
    once.position = { 0.0f, 0.0f, -100.0f };
    CHECK(field.start(pHum, once).id == 0u);
}

TEST_CASE("Many loud placed sounds at once never go past full volume")
{
    SoundField field;
    for (int i = 0; i < 20; i++)
    {
        CHECK(field.start(makeHum(100.0f + (float)i, 1.0f), makeLoop({ 0.0f, 0.0f, -1.0f })).id != 0u);
    }
    std::vector<float> out(9600);
    field.mix(out.data(), 4800, RATE);
    CHECK(std::all_of(out.begin(), out.end(), [](float value) { return std::abs(value) <= 1.0f; }));
}

TEST_CASE("Effects give out particles, which land on the floor and are gone in the end")
{
    Effects effects;
    effects.setFloor([](Vector3) { return 1.0f; });
    ParticleSettings drops;
    drops.burst = 50;
    drops.life = { 1.0f, 2.0f };
    drops.lift = -10.0f;
    drops.bounce = 0.3f;
    effects.addEffect("drops", { drops });
    effects.play("drops", { 3.0f, 2.0f, 0.0f });
    float lowest = 100.0f;
    for (int i = 0; i < 130; i++)
    {
        effects.update(1.0f / 60.0f);
        if (i == 5)
        {
            CHECK(effects.countParticles() == 50u);
        }
        for (std::size_t n = 0; n < effects.countParticles(); n++)
        {
            lowest = std::min(lowest, effects.getParticle(n).y);
        }
    }
    CHECK(lowest >= 1.0f);
    CHECK(lowest < 1.01f);
    CHECK(effects.countParticles() == 0u);
}

TEST_CASE("A lasting effect gives out as many particles at any frame rate, along the whole way it moves")
{
    for (const int rate : { 30, 144 })
    {
        Effects effects;
        ParticleSettings trail;
        trail.rate = 100.0f;
        trail.life = { 5.0f, 5.0f };
        trail.speed = {};
        effects.addEffect("trail", { trail });
        const EffectHandle handle = effects.start("trail", { 0.0f, 0.0f, 0.0f });
        for (int i = 1; i <= rate; i++)
        {
            effects.move(handle, { 10.0f * (float)i / (float)rate, 0.0f, 0.0f });
            effects.update(1.0f / (float)rate);
        }
        CHECK(std::abs((int)effects.countParticles() - 100) <= 1);
        std::vector<float> places;
        for (std::size_t i = 0; i < effects.countParticles(); i++)
        {
            places.push_back(effects.getParticle(i).x);
        }
        std::sort(places.begin(), places.end());
        float widestGap = 0.0f;
        for (std::size_t i = 1; i < places.size(); i++)
        {
            widestGap = std::max(widestGap, places[i] - places[i - 1]);
        }
        CHECK(widestGap < 0.25f);
        effects.stop(handle);
        effects.update(0.1f);
        CHECK(std::abs((int)effects.countParticles() - 100) <= 1);
    }
}

TEST_CASE("There are never more particles than asked for, and colours are read from text")
{
    Effects effects(100);
    for (int i = 0; i < 20; i++)
    {
        effects.play("explosion", {});
    }
    effects.update(0.01f);
    CHECK(effects.countParticles() == 100u);
    const Color color = readColor("#ff8000", WHITE);
    CHECK(color.r == 255);
    CHECK(color.g == 128);
    CHECK(color.b == 0);
    CHECK(color.a == 255);
    CHECK(readColor("#ff800040", WHITE).a == 64);
    CHECK(readColor("orange", BLACK).r == 0);
}

TEST_CASE("Gizmos last as long as asked, and those from a fixed step stay until the next one")
{
    Gizmos gizmos;
    gizmos.line({}, { 1.0f, 0.0f, 0.0f }, RED);
    CHECK(gizmos.countLines() == 0u);
    gizmos.setShown(true);
    gizmos.line({}, { 1.0f, 0.0f, 0.0f }, RED);
    GizmoStyle lasting;
    lasting.seconds = 0.5f;
    gizmos.line({}, { 1.0f, 0.0f, 0.0f }, RED, lasting);
    CHECK(gizmos.countLines() == 2u);
    gizmos.beginFrame(0.1);
    CHECK(gizmos.countLines() == 1u);
    gizmos.beginFrame(0.5);
    CHECK(gizmos.countLines() == 0u);

    gizmos.beginStep();
    gizmos.line({}, { 1.0f, 0.0f, 0.0f }, RED);
    gizmos.endSteps();
    gizmos.beginFrame(0.01);
    gizmos.beginFrame(0.01);
    CHECK(gizmos.countLines() == 1u);
    gizmos.beginStep();
    CHECK(gizmos.countLines() == 0u);
    gizmos.endSteps();

    gizmos.box(Box{ { -1.0f, -1.0f, -1.0f }, { 1.0f, 1.0f, 1.0f } }, GREEN);
    CHECK(gizmos.countLines() == 12u);
}

TEST_CASE("The follow camera stays out of walls and comes back out past them")
{
    cyclone::World world;
    cyclone::BoxCollider wall(cyclone::Vector3(5, 5, (cyclone::real)0.5));
    wall.offset.setOrientationAndPos(cyclone::Quaternion(1, 0, 0, 0), cyclone::Vector3(0, 0, 3));
    world.colliders.push_back(&wall);
    world.updateColliders();
    FollowCamera follow;
    follow.shoulder = 0.0f;
    follow.pitch = 0.0f;
    Camera3D camera{};
    follow.update(camera, {}, 0.016f, world, {});
    CHECK(camera.position.z == doctest::Approx(2.5f - follow.radius).epsilon(0.01));
    CHECK(camera.target.z < camera.position.z);

    follow.look({ std::numbers::pi_v<float>, 0.0f });
    for (int i = 0; i < 200; i++)
    {
        follow.update(camera, {}, 0.016f, world, {});
    }
    CHECK(camera.position.z == doctest::Approx(-follow.distance).epsilon(0.01));
    // Forward on the stick goes the way it looks
    const Vector3 walk = follow.getWalk({ 0.0f, -1.0f });
    CHECK(walk.z == doctest::Approx(1.0f));
    const Vector3 right = follow.getWalk({ 1.0f, 0.0f });
    CHECK(right.x == doctest::Approx(-1.0f));
}
