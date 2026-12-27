#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>

#include <doctest/doctest.h>

#include <synth/Change.h>
#include <synth/Sound.h>

using synth::Change;
using synth::ChangeLength;
using synth::Sides;

namespace
{
    constexpr int RATE = 48000;

    std::vector<float> makeTone(float hz, float seconds, float loud = 0.5f)
    {
        std::vector<float> samples((std::size_t)(seconds * RATE));
        for (std::size_t i = 0; i < samples.size(); i++)
        {
            samples[i] = loud * std::sin(2.0f * std::numbers::pi_v<float> * hz * (float)i / RATE);
        }
        return samples;
    }

    // How much of one pitch is in it, from a quarter to three quarters
    float listen(const std::vector<float>& samples, float hz)
    {
        const std::size_t from = samples.size() / 4;
        const std::size_t to = samples.size() * 3 / 4;
        double along = 0.0;
        double across = 0.0;
        for (std::size_t i = from; i < to; i++)
        {
            const double angle = 2.0 * std::numbers::pi * hz * (double)i / RATE;
            along += samples[i] * std::cos(angle);
            across += samples[i] * std::sin(angle);
        }
        return (float)(2.0 * std::sqrt(along * along + across * across) / (double)(to - from));
    }

    float measurePower(const std::vector<float>& samples, std::size_t from, std::size_t to)
    {
        double sum = 0.0;
        for (std::size_t i = from; i < to; i++)
        {
            sum += (double)samples[i] * samples[i];
        }
        return (float)std::sqrt(sum / (double)(to - from));
    }

    Sides use(const Sides& sides, const char* pName, const std::vector<float>& values)
    {
        const Change* pChange = synth::findChange(pName);
        REQUIRE(pChange != nullptr);
        return synth::applyChange(sides, RATE, *pChange, values);
    }
}

TEST_CASE("Every change gives a sound of the length it says, that isn't broken")
{
    const Sides sides = { makeTone(440.0f, 0.5f), makeTone(330.0f, 0.5f) };
    for (const Change& change : synth::listChanges())
    {
        CAPTURE(change.pLabel);
        std::vector<std::vector<float>> tries = { synth::listUsual(change), {}, {} };
        for (const synth::ChangeSetting& setting : change.settings)
        {
            CHECK(setting.usual >= setting.low);
            CHECK(setting.usual <= setting.high);
            tries[1].push_back(setting.low);
            tries[2].push_back(setting.high);
        }
        for (const std::vector<float>& values : tries)
        {
            const Sides out = synth::applyChange(sides, RATE, change, values);
            REQUIRE(out.size() == 2);
            CHECK(out[0].size() == out[1].size());
            CHECK(std::isfinite(synth::findPeak(out)));
            CHECK((change.length != ChangeLength::SAME || out[0].size() == sides[0].size()));
            CHECK((change.length != ChangeLength::RINGS || out[0].size() > sides[0].size()));
        }
        const Sides tiny = { std::vector<float>(3, 0.1f) }; // Hardly a sound at all
        CHECK(std::isfinite(synth::findPeak(synth::applyChange(tiny, RATE, change, synth::listUsual(change)))));
    }
    CHECK(synth::findChange("none") == nullptr);
}

TEST_CASE("Another pitch keeps the length, and another speed keeps the pitch unless it's told to go along")
{
    const Sides sides = { makeTone(440.0f, 1.0f) };
    const Sides higher = use(sides, "pitch", { 12.0f });
    CHECK(listen(higher[0], 880.0f) > 0.4f);
    CHECK(listen(higher[0], 440.0f) < 0.05f);
    const Sides deeper = use(sides, "pitch", { -7.0f });
    CHECK(listen(deeper[0], 440.0f * std::pow(2.0f, -7.0f / 12.0f)) > 0.4f);

    const Sides faster = use(sides, "speed", { 2.0f, 0.0f });
    CHECK(faster[0].size() == (std::size_t)RATE / 2);
    CHECK(listen(faster[0], 440.0f) > 0.4f);
    const Sides tape = use(sides, "speed", { 2.0f, 1.0f });
    CHECK(tape[0].size() == (std::size_t)RATE / 2);
    CHECK(listen(tape[0], 880.0f) > 0.45f);
}

TEST_CASE("What would be too high to play is left out when a sound is sped up, rather than coming back as another pitch")
{
    const std::vector<float> high = synth::respeed(makeTone(15000.0f, 0.5f), 2.0); // To 30 kHz, which would be heard as 18
    CHECK(measurePower(high, high.size() / 4, high.size() * 3 / 4) < 0.01f);
}

TEST_CASE("An echo is heard late and quieter, and a room goes on after the sound")
{
    Sides click = { std::vector<float>(100, 0.0f) };
    click[0][0] = 1.0f;
    const Sides echoed = use(click, "echo", { 0.1f, 0.5f, 3.0f });
    CHECK(echoed[0][4800] == doctest::Approx(0.5f));
    CHECK(echoed[0][9600] == doctest::Approx(0.25f));
    CHECK(echoed[0][14400] == doctest::Approx(0.125f));
    const Sides room = use(click, "room", { 0.5f, 1.0f });
    CHECK(measurePower(room[0], 9600, 14400) > measurePower(room[0], 48000, 52800));
    CHECK(measurePower(room[0], 48000, 52800) > 0.0f);
    CHECK(std::abs(room[0].back()) < 0.001f);
}

TEST_CASE("Hiss is taken out, and what's over it stays")
{
    std::vector<float> samples = synth::noise(2.0f, 5).gain(0.03f).samples;
    const std::vector<float> tone = makeTone(600.0f, 1.0f, 0.4f);
    std::transform(tone.begin(), tone.end(), samples.begin() + RATE, samples.begin() + RATE, [](float one, float two) { return one + two; });
    const Sides cleaned = use({ samples }, "noise", { 0.9f });
    CHECK(measurePower(cleaned[0], 9600, 38400) < measurePower(samples, 9600, 38400) * 0.25f);
    const std::vector<float> later(cleaned[0].begin() + RATE, cleaned[0].end());
    CHECK(listen(later, 600.0f) == doctest::Approx(0.4f).epsilon(0.1));
    CHECK(synth::removeNoise({ samples }, 0.0f)[0] == samples);
}

TEST_CASE("A sound that loops goes on at its start as it was at its end")
{
    const std::vector<float> hum = makeTone(97.3f, 2.0f); // Which doesn't fit its length
    const Sides looped = use({ hum }, "loop", { 0.5f });
    CHECK(looped[0].size() == hum.size() - RATE / 2);
    CHECK(std::abs(looped[0].front() - looped[0].back()) < 0.02f);
    CHECK(std::abs(hum.front() - hum.back()) > 0.1f);
}

TEST_CASE("Fades, loudness and backwards do just what they say")
{
    const Sides flat = { std::vector<float>(1001, 0.5f) };
    CHECK(use(flat, "fade-in", { 0.0f })[0].front() == 0.0f);
    CHECK(use(flat, "fade-in", { 0.0f })[0][500] == doctest::Approx(0.25f));
    CHECK(use(flat, "fade-out", { 0.0f })[0].back() == doctest::Approx(0.0f));
    CHECK(use(flat, "louder", { -6.0206f })[0][3] == doctest::Approx(0.25f));
    CHECK(use(flat, "louder", { 500.0f })[0][3] == doctest::Approx(0.5f * std::pow(10.0f, 1.5f))); // Only as far as it goes
    Sides steps = { { 0.1f, 0.2f, 0.3f } };
    CHECK(use(steps, "backwards", {})[0] == std::vector<float>{ 0.3f, 0.2f, 0.1f });
}

TEST_CASE("Evening out brings up what's quiet, and muffling takes the high from it")
{
    std::vector<float> samples = makeTone(300.0f, 1.0f, 0.8f);
    const std::vector<float> quiet = makeTone(300.0f, 1.0f, 0.05f);
    samples.insert(samples.end(), quiet.begin(), quiet.end());
    const Sides even = use({ samples }, "even", { 1.0f });
    CHECK(measurePower(even[0], RATE + 20000, RATE * 2) > measurePower(samples, RATE + 20000, RATE * 2) * 3.0f);
    CHECK(synth::findPeak(even) == doctest::Approx(0.8f).epsilon(0.02));
    CHECK(listen(use({ makeTone(6000.0f, 0.5f) }, "muffle", { 0.6f })[0], 6000.0f) < 0.05f);
    CHECK(listen(use({ makeTone(100.0f, 0.5f) }, "muffle", { 0.6f })[0], 100.0f) > 0.45f);
}
