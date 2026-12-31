#include <algorithm>
#include <cmath>
#include <vector>

#include <doctest/doctest.h>

#include <core/Assert.h>
#include <engine/WaterNoise.h>
#include <engine/Whitecaps.h>

using engine::SoundField;
using engine::Vector3;
using engine::WaterNoise;

namespace
{
    float findPeak(const SoundField::Samples& sound)
    {
        float most = 0.0f;
        for (const float value : sound.values)
        {
            most = std::isfinite(value) ? std::max(most, std::abs(value)) : 1000.0f;
        }
        return most;
    }

    // How loud it is over a stretch of it
    float measure(const SoundField::Samples& sound, float from, float to)
    {
        const std::size_t first = std::min((std::size_t)(from * (float)sound.sampleRate), sound.values.size());
        const std::size_t last = std::min((std::size_t)(to * (float)sound.sampleRate), sound.values.size());
        double sum = 0.0;
        for (std::size_t i = first; i < last; i++)
        {
            sum += (double)sound.values[i] * (double)sound.values[i];
        }
        return last > first ? (float)std::sqrt(sum / (double)(last - first)) : 0.0f;
    }

    // How much of it is low
    float findLow(const SoundField::Samples& sound)
    {
        const float follows = 1.0f - std::exp(-6.2831853f * 400.0f / (float)sound.sampleRate);
        SoundField::Samples low = sound;
        float now = 0.0f;
        for (float& value : low.values)
        {
            now += (value - now) * follows;
            value = now;
        }
        return measure(low, 0.0f, 10.0f) / measure(sound, 0.0f, 10.0f);
    }

    void settle(WaterNoise& noise, Vector3 from, float foam, float speed, float area)
    {
        for (int i = 0; i < 40; i++)
        {
            noise.add(from, foam, speed, area);
            noise.finish({ .seconds = 1.0f / 60.0f }, 0.0f, { 0.0f, 0.0f, -1.0f });
        }
    }
}

TEST_CASE("a splash is loud at once and rains down after, lower and longer the larger it is")
{
    core::resetFailedAsserts();
    const SoundField::Samples pebble = engine::makeSplashSound(4.0f, 0.08f, 1);
    const SoundField::Samples boulder = engine::makeSplashSound(6.0f, 1.2f, 1);
    CHECK(findPeak(pebble) <= 1.0f);
    CHECK(findPeak(boulder) <= 1.0f);
    CHECK(findPeak(boulder) > findPeak(pebble));
    CHECK(boulder.values.size() > pebble.values.size());
    CHECK(findLow(boulder) > findLow(pebble) * 1.3f);
    CHECK(measure(boulder, 0.0f, 0.3f) > measure(boulder, 0.9f, 1.2f) * 2.0f);
    CHECK(measure(boulder, 0.6f, 0.9f) > 0.001f);
    CHECK(std::abs(boulder.values.back()) < 0.001f); // No click at the end
    CHECK(engine::makeSplashSound(4.0f, 0.3f, 1).values != engine::makeSplashSound(4.0f, 0.3f, 2).values);
    CHECK(engine::makeSplashSound(4.0f, 0.3f, 3).values == engine::makeSplashSound(4.0f, 0.3f, 3).values);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a step in deeper water is slower and lower")
{
    const SoundField::Samples shallow = engine::makeWadingSound(0.1f, 1);
    const SoundField::Samples deep = engine::makeWadingSound(0.9f, 1);
    CHECK(findPeak(shallow) > 0.2f);
    CHECK(findPeak(deep) <= 1.0f);
    CHECK(deep.values.size() > shallow.values.size());
    CHECK(findLow(deep) > findLow(shallow) * 1.3f);
}

TEST_CASE("surf is heard from where water breaks, louder the more and the faster it does")
{
    core::resetFailedAsserts();
    WaterNoise calm;
    settle(calm, { 5.0f, 0.0f, 0.0f }, 0.0f, 2.0f, 10.0f);
    CHECK(calm.getLoudness() <= 0.0f);
    WaterNoise slow;
    settle(slow, { 5.0f, 0.0f, 0.0f }, 0.5f, 0.2f, 10.0f);
    WaterNoise fast;
    settle(fast, { 5.0f, 0.0f, 0.0f }, 0.5f, 2.0f, 10.0f);
    WaterNoise far;
    settle(far, { 20.0f, 0.0f, 0.0f }, 0.5f, 2.0f, 10.0f);
    CHECK(slow.getLoudness() > 0.005f);
    CHECK(fast.getLoudness() > slow.getLoudness() * 2.0f);
    CHECK(far.getLoudness() < fast.getLoudness() * 0.4f);
    CHECK(fast.getLoudness() < 0.35f);
    for (std::size_t i = 0; i < WaterNoise::WAYS; i++)
    {
        CHECK((fast.getLoudnessFrom(i) <= 0.0001f || fast.getFrom(i).x > 4.9f));
    }
    settle(fast, {}, 0.0f, 0.0f, 0.0f);
    CHECK(fast.getLoudness() < 0.001f); // It fades once the foam is gone
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a waterfall is louder the more water comes down and the higher it falls from, and quieter far off")
{
    core::resetFailedAsserts();
    const auto listen = [](Vector3 ears, float speed, float amount)
    {
        WaterNoise noise;
        for (int i = 0; i < 200; i++)
        {
            noise.addFalling({ .at = { 5.0f, 0.0f, 0.0f }, .speed = speed, .amount = amount }, ears);
            noise.finish({ .seconds = 1.0f / 60.0f }, 0.0f, { 0.0f, 0.0f, -1.0f });
        }
        return noise.getLoudness();
    };
    const float high = listen({}, 12.0f, 2.2f);
    CAPTURE(high);
    CHECK(high > 0.1f);
    CHECK(high < 0.6f);
    CHECK(listen({}, 4.0f, 2.2f) < high * 0.8f);
    CHECK(listen({}, 12.0f, 0.1f) < high * 0.4f);
    CHECK(listen({ -45.0f, 0.0f, 0.0f }, 12.0f, 2.2f) < high * 0.2f);
    CHECK(listen({}, 0.0f, 0.0f) <= 0.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("surf reaches the ears as loud as it is, from its side, and falls silent when it stops")
{
    constexpr int RATE = 48000;
    constexpr int FRAMES = RATE / 60;
    core::resetFailedAsserts();
    SoundField field;
    field.prepare(RATE);
    const WaterNoise::Listening listening = { .ears = { 3.0f, 1.0f, 2.0f }, .seconds = 1.0f / 60.0f };
    field.setListener(listening.ears, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f });
    WaterNoise noise;
    noise.start(field);
    std::vector<float> both((std::size_t)FRAMES * 2);
    double left = 0.0;
    double right = 0.0;
    const auto run = [&noise, &field, &both, &listening, &left, &right](int frames, bool isMeasured, float seconds)
    {
        left = 0.0;
        right = 0.0;
        for (int i = 0; i < frames; i++)
        {
            noise.add({ 6.0f, 0.0f, 0.0f }, 0.5f, 2.0f, 6.0f);
            noise.finish(listening, 0.0f, { 0.0f, 0.0f, -1.0f });
            noise.play({ .ears = listening.ears, .seconds = seconds });
            field.update(1.0f / 60.0f);
            field.mix(both.data(), FRAMES, RATE);
            for (std::size_t j = 0; isMeasured && j < both.size(); j += 2)
            {
                left += (double)both[j] * (double)both[j];
                right += (double)both[j + 1] * (double)both[j + 1];
            }
        }
        left = std::sqrt(left / (double)(frames * FRAMES));
        right = std::sqrt(right / (double)(frames * FRAMES));
    };
    run(60, false, 1.0f / 60.0f);
    run(240, true, 1.0f / 60.0f);
    CAPTURE(left);
    CAPTURE(right);
    const double loudness = (double)noise.getLoudness();
    CHECK(loudness > 0.03);
    CHECK(right > left);
    CHECK(right > loudness * 0.5);
    CHECK(right < loudness * 2.0);
    run(90, false, 0.0f); // As when the game is paused
    run(10, true, 0.0f);
    CHECK(right < loudness * 0.02);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("under water the world is dull and quiet, with a low sound of its own")
{
    constexpr int RATE = 48000;
    constexpr int FRAMES = RATE / 60;
    core::resetFailedAsserts();
    SoundField field;
    field.prepare(RATE);
    field.setTracing(engine::EchoTracing::NONE);
    engine::DeepNoise deep;
    deep.start(field);
    std::vector<float> both((std::size_t)FRAMES * 2);
    const auto run = [&field, &deep, &both](int frames)
    {
        double sum = 0.0;
        for (int i = 0; i < frames; i++)
        {
            deep.update(1.0f);
            field.update(1.0f / 60.0f);
            field.mix(both.data(), FRAMES, RATE);
            for (const float value : both)
            {
                sum += (double)value * (double)value;
            }
        }
        return std::sqrt(sum / (double)((std::size_t)frames * both.size()));
    };
    CHECK(run(60) < 1e-5);
    CHECK(field.getThrough() == doctest::Approx(1.0f));
    field.setUnder(true);
    CHECK(run(3) < 0.02); // It eases in
    CHECK(field.getUnder() > 0.1f);
    CHECK(field.getUnder() < 0.9f);
    run(60);
    CHECK(field.getUnder() == doctest::Approx(1.0f));
    CHECK(field.getThrough() < 0.6f);
    const double bed = run(120);
    CAPTURE(bed);
    CHECK(bed > 0.002);
    CHECK(bed < 0.1);
    field.setUnder(false);
    run(120);
    CHECK(run(30) < bed * 0.05);
    CHECK(field.getThrough() == doctest::Approx(1.0f));
    deep.stop();
    CHECK_FALSE(deep.isStarted());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the sea far out is heard with its waves, and more of it in a wind that whitens it")
{
    core::resetFailedAsserts();
    const float between = engine::findSeaLoudness(0.25f, 0.0f, 0.0f);
    const float wave = engine::findSeaLoudness(0.25f, 0.25f, 0.0f);
    CHECK(between > 0.0f);
    CHECK(wave > between * 3.0f);
    CHECK(engine::findSeaLoudness(1.0f, 1.0f, 0.0f) > wave * 1.5f);
    CHECK(engine::findSeaLoudness(0.0f, 0.0f, 0.0f) == 0.0f);
    CHECK(engine::findSeaLoudness(0.25f, 0.25f, 4.0f) < wave * 1.1f); // A light breeze breaks nothing
    CHECK(engine::findSeaLoudness(0.25f, 0.0f, 16.0f) > wave);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("water is smoother in a calm, steeper in a gale, and whitens as was measured at sea")
{
    core::resetFailedAsserts();
    CHECK(engine::Whitecaps::findSteepness(engine::Whitecaps::USUAL) == doctest::Approx(1.0f));
    CHECK(engine::Whitecaps::findSteepness(0.0f) < 0.25f);
    CHECK(engine::Whitecaps::findSteepness(16.0f) > 1.7f);
    CHECK(engine::Whitecaps::findCover(3.0f) < 0.0005f);
    CHECK(engine::Whitecaps::findCover(10.0f) == doctest::Approx(0.01f).epsilon(0.1));
    CHECK(engine::Whitecaps::findCover(80.0f) <= 0.4f);
    CHECK(core::getNumFailedAsserts() == 0);
}
