#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <vector>

#include <doctest/doctest.h>

#include <core/Assert.h>
#include <engine/AirNoise.h>
#include <engine/Audio.h>
#include <engine/NoiseMaker.h>
#include <engine/SoundField.h>
#include <engine/WaterNoise.h>
#include <engine/Wind.h>
#include <engine/WindNoise.h>
#include <objects/GameObject.h>
#include <objects/Wind.h>
#include <objects/World.h>

using engine::Vector3;

namespace
{
    const engine::AirState SEA_LEVEL = { 288.15f, 101325.0f, 1.225f, 340.3f };

    float measure(const std::vector<float>& samples, std::size_t from, std::size_t stride)
    {
        float total = 0.0f;
        int count = 0;
        for (std::size_t i = from; i < samples.size(); i += stride)
        {
            total += samples[i] * samples[i];
            count++;
        }
        return std::sqrt(total / (float)count);
    }

    float measureEar(engine::WindNoise& noise, std::size_t ear)
    {
        std::vector<float> samples(88200);
        noise.fillEars(samples.data(), 44100); // To settle
        noise.fillEars(samples.data(), 44100);
        return measure(samples, ear, 2);
    }

    void listen(engine::WindNoise& noise, float speed, Vector3 blowsTo, const engine::WindListener& listener, float hood = 0.0f)
    {
        engine::Wind wind;
        wind.direction = blowsTo;
        wind.speed = speed;
        wind.gusts = 0.0f;
        noise.settings.hood = hood;
        for (int i = 0; i < 30; i++)
        {
            noise.update(1.0f / 30.0f, wind, listener, SEA_LEVEL);
        }
    }
}

TEST_CASE("A wire hums at the pitch measured in wind tunnels, and louder as the wind picks up")
{
    const engine::AirTone tone = engine::hearWire(0.004f, 10.0f, engine::makeMovingAir(10.0f, SEA_LEVEL));
    // A fifth of the wind's speed over its thickness, a little less in slow air
    CHECK(tone.hertz > 470.0f);
    CHECK(tone.hertz < 500.0f);
    const engine::AirTone faster = engine::hearWire(0.004f, 10.0f, engine::makeMovingAir(20.0f, SEA_LEVEL));
    CHECK(faster.hertz == doctest::Approx(tone.hertz * 2.0f).epsilon(0.03));
    CHECK(faster.pascals == doctest::Approx(tone.pascals * 8.0f).epsilon(0.1));
    // Too slow, or too thin, for the air to swirl at all
    CHECK(engine::hearWire(0.001f, 10.0f, engine::makeMovingAir(0.3f, SEA_LEVEL)).pascals == 0.0f);
    // A tenth of the way to space, the air is a third as thick
    const engine::AirState high = { 223.0f, 26500.0f, 0.41f, 299.5f };
    CHECK(engine::hearWire(0.004f, 10.0f, engine::makeMovingAir(10.0f, high)).pascals < tone.pascals * 0.5f);
}

TEST_CASE("Needles hiss higher than twigs, leaves rustle only once the wind can shake them, and a gap howls in tune with what's behind it")
{
    const engine::MovingAir air = engine::makeMovingAir(8.0f, SEA_LEVEL);
    const engine::Octaves needles = engine::hearStrands({ 0.0012f, 1000.0f, 0.6f }, air);
    const engine::Octaves twigs = engine::hearStrands({ 0.01f, 1000.0f, 0.6f }, air);
    const auto peak = [](const engine::Octaves& octaves) { return std::max_element(octaves.begin(), octaves.end()) - octaves.begin(); };
    CHECK(peak(needles) >= peak(twigs) + 2);
    CHECK(engine::addUp(engine::hearLeaves({ 100.0f, 0.06f }, engine::makeMovingAir(0.5f, SEA_LEVEL))) == 0.0f);
    CHECK(engine::addUp(engine::hearLeaves({ 100.0f, 0.06f }, air)) > 0.0f);

    // Its loudest howls are on the notes of the room behind it
    const engine::Gap gap = { 0.01f, 1.0f, 0.03f, 3.0f };
    const float lowest = 340.3f / 6.0f;
    float loudestOff = 0.0f;
    float loudest = 0.0f;
    float quietestOff = 0.0f;
    float quietest = 1e9f;
    for (int i = 60; i < 160; i++)
    {
        const float speed = (float)i * 0.1f;
        const engine::AirTone howl = engine::hearGap(gap, engine::makeMovingAir(speed, SEA_LEVEL));
        const float relative = howl.pascals / (speed * speed * speed);
        const float off = std::abs(howl.hertz / lowest - std::round(howl.hertz / lowest));
        loudestOff = relative > loudest ? off : loudestOff;
        loudest = std::max(loudest, relative);
        quietestOff = relative < quietest ? off : quietestOff;
        quietest = std::min(quietest, relative);
    }
    CHECK(loudestOff < 0.05f);
    CHECK(quietestOff > 0.2f);
    CHECK(loudest > quietest * 3.0f);
}

TEST_CASE("Wind round the head roars more the faster it goes, and higher")
{
    const engine::Octaves slow = engine::hearEar(0.0f, 1.0f, engine::makeMovingAir(5.0f, SEA_LEVEL));
    const engine::Octaves fast = engine::hearEar(0.0f, 1.0f, engine::makeMovingAir(20.0f, SEA_LEVEL));
    // At least as the push of the wind does, and more where there's more to hear
    CHECK(engine::addUp(fast) > engine::addUp(slow) * 256.0f);
    CHECK(fast[7] > slow[7] * 1000.0f);
    // A gentle breeze at the ears is about as loud as a quiet room, and a gale as loud as a busy road
    CHECK(engine::toDecibels(engine::addUpHeard(slow)) > 40.0f);
    CHECK(engine::toDecibels(engine::addUpHeard(fast)) < 105.0f);
}

TEST_CASE("Made-up noise comes out as loud as it's asked to be, and notes at their pitch")
{
    engine::NoiseMaker maker;
    engine::NoiseShape shape;
    shape.octaves[5] = 0.01f;
    shape.unevenness = 0.0f;
    maker.set(shape);
    std::vector<float> samples(48000);
    maker.fill(samples.data(), 48000, 48000);
    maker.fill(samples.data(), 48000, 48000);
    CHECK(measure(samples, 0, 1) == doctest::Approx(0.1f).epsilon(0.25));

    engine::NoiseMaker whistle;
    engine::NoiseShape note;
    note.tones[0] = { 700.0f, 0.1f, 0.02f };
    whistle.set(note);
    whistle.fill(samples.data(), 48000, 48000);
    whistle.fill(samples.data(), 48000, 48000);
    const auto strength = [&samples](float hertz)
    {
        float along = 0.0f;
        float across = 0.0f;
        for (std::size_t i = 0; i < samples.size(); i++)
        {
            const float angle = 6.2831853f * hertz * (float)i / 48000.0f;
            along += samples[i] * std::cos(angle);
            across += samples[i] * std::sin(angle);
        }
        return along * along + across * across;
    };
    CHECK(strength(700.0f) > strength(600.0f) * 10.0f);
    CHECK(strength(700.0f) > strength(800.0f) * 10.0f);
}

TEST_CASE("Wind in the ears is louder in a gale, in the ear it blows on, and quieter under a hood")
{
    engine::WindListener listener;
    listener.forward = { 0.0f, 0.0f, -1.0f };
    engine::WindNoise calm;
    engine::WindNoise breeze;
    engine::WindNoise gale;
    engine::WindNoise hooded;
    listen(calm, 0.0f, { 1.0f, 0.0f, 0.0f }, listener);
    listen(breeze, 5.0f, { -1.0f, 0.0f, 0.0f }, listener);
    listen(gale, 20.0f, { -1.0f, 0.0f, 0.0f }, listener);
    listen(hooded, 20.0f, { -1.0f, 0.0f, 0.0f }, listener, 1.0f);
    CHECK(measureEar(calm, 0) < 1e-6f);
    CHECK(measureEar(gale, 1) > measureEar(breeze, 1) * 3.0f);
    // Blowing from the right
    CHECK(measureEar(gale, 1) > measureEar(gale, 0) * 1.5f);
    CHECK(gale.getHeard().ears > hooded.getHeard().ears + 10.0f);

    // Running through still air makes a wind of its own
    engine::WindListener running = listener;
    running.velocity = { 0.0f, 0.0f, -6.0f };
    engine::WindNoise runner;
    listen(runner, 0.0f, { 1.0f, 0.0f, 0.0f }, running);
    CHECK(runner.getHeard().ears > 50.0f);
}

TEST_CASE("Sounds made as they play keep coming, from samples made just ahead of where they're read")
{
    int made = 0;
    std::shared_ptr<engine::LiveSamples> pLive = std::make_shared<engine::LiveSamples>(
        [&made](float* pOut, unsigned int frames)
        {
            for (unsigned int i = 0; i < frames; i++)
            {
                pOut[i] = ((made + (int)i) / 20) % 2 == 0 ? 0.5f : -0.5f;
            }
            made += (int)frames;
        },
        32000);
    engine::SoundField field;
    engine::PlacedSound sound;
    sound.position = { 0.0f, 0.0f, -1.0f };
    field.setTravelTime(false);
    field.setTracing(engine::EchoTracing::NONE);
    const engine::SoundHandle handle = field.start(pLive, sound);
    CHECK(field.isPlaying(handle));
    std::vector<float> out(2 * 48000);
    for (int second = 0; second < 6; second++)
    {
        field.update(1.0f / 60.0f);
        field.mix(out.data(), 48000, 48000);
    }
    // Long past what it keeps, so it has gone round several times
    CHECK(made >= 6 * 32000);
    CHECK(made < 6 * 32000 + 4096);
    CHECK(measure(out, 0, 2) > 0.1f);
}

TEST_CASE("a Wind in a scene is heard, by the first one only, until the game stops")
{
    core::resetFailedAsserts();
    engine::AudioManager audio;
    if (!audio.init())
    {
        MESSAGE("There's nothing to play sound on here, so this isn't tried");
        return;
    }
    audio.setMasterVolume(0.0f); // Nobody has to hear it
    objects::World world;
    world.setServices({ .pAudio = &audio });
    objects::Wind& wind = world.add("Wind").add<objects::Wind>();
    objects::Wind& other = world.add("Other").add<objects::Wind>();
    CHECK(!wind.isHeard());
    world.start();
    world.update(1.0f / 60.0f, 1.0f);
    CHECK(wind.isHeard());
    CHECK(!other.isHeard());
    wind.loudness = 0.0f;
    world.update(1.0f / 60.0f, 1.0f);
    CHECK(!wind.isHeard());
    wind.loudness = 1.0f;
    world.update(1.0f / 60.0f, 1.0f);
    CHECK(wind.isHeard());
    world.stop();
    CHECK(!wind.isHeard());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("wind doesn't drown the sea in a light breeze, but does in a gale")
{
    const auto measureWind = [](float speed)
    {
        engine::WindNoise noise;
        listen(noise, speed, { 0.0f, 0.0f, 1.0f }, {});
        return measureEar(noise, 0);
    };
    // As loud as WaterNoise plays it
    const auto findSea = [](float wind, float swell) { return engine::findSeaLoudness(0.25f, swell, wind) * std::sqrt(0.03f); };
    CHECK(measureWind(4.0f) < findSea(4.0f, 0.25f));
    CHECK(measureWind(22.0f) > findSea(22.0f, 0.25f));
}
