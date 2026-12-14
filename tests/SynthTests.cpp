#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

#include <synth/Finish.h>
#include <synth/Roar.h>
#include <synth/Song.h>
#include <synth/Sound.h>

namespace
{
    // How many times it rises through the middle
    int countCycles(const std::vector<float>& samples)
    {
        int cycles = 0;
        for (std::size_t i = 1; i < samples.size(); i++)
        {
            cycles += samples[i - 1] < 0.0f && samples[i] >= 0.0f ? 1 : 0;
        }
        return cycles;
    }

    float loudest(const std::vector<float>& samples)
    {
        float peak = 0.0f;
        for (float sample : samples)
        {
            peak = std::max(peak, std::abs(sample));
        }
        return peak;
    }

    float strength(const std::vector<float>& samples)
    {
        double sum = 0.0;
        for (float sample : samples)
        {
            sum += (double)sample * sample;
        }
        return (float)std::sqrt(sum / (double)std::max<std::size_t>(samples.size(), 1));
    }

    std::vector<synth::Part> shortSong()
    {
        synth::PartStyle style;
        style.harmony = true;
        style.choir = 0.5f;
        style.backing = synth::Backing::RUN;
        style.bass = { { 0.0f, 7.0f }, { 8.0f, 7.0f } };
        style.drums = { "K.h.S.h.K.h.S.hH" };
        return { { style, { { "C", "C5:4 E5:4 G5:8" }, { "G7", "B4:4 D5:4 G4:8" } } } };
    }
}

TEST_CASE("Notes are read by name and length")
{
    CHECK(synth::pitchOf("A4").getValue() == 69);
    CHECK(synth::pitchOf("C4").getValue() == 60);
    CHECK(synth::pitchOf("F#5").getValue() == 78);
    CHECK(synth::pitchOf("Bb3").getValue() == 58);
    CHECK(synth::noteFrequency("A5") == doctest::Approx(880.0f));
    for (const char* name : { "", "H4", "C", "C#", "4C", "C44" })
    {
        CHECK_FALSE(synth::pitchOf(name).isOk());
    }

    const std::vector<synth::Note> notes = synth::readNotes("C5:3 -:1 E5:4/3").getValue();
    REQUIRE(notes.size() == 3);
    CHECK(notes[1].pitch < 0);
    CHECK(notes[2].start == doctest::Approx(4.0f));
    CHECK(notes[2].length == doctest::Approx(4.0f / 3.0f));
    for (const char* text : { "C5:", "C5:x", "C5:0", "C5:1/0", "C5:2z", "Q:1" })
    {
        CHECK_FALSE(synth::readNotes(text).getError().empty());
    }
}

TEST_CASE("Chords hold the right notes")
{
    CHECK(synth::Chord::parse("C").getValue().pitches(60, 72) == std::vector<int>{ 60, 64, 67 });
    CHECK(synth::Chord::parse("Am").getValue().pitches(57, 69) == std::vector<int>{ 57, 60, 64 });
    CHECK(synth::Chord::parse("Bb7").getValue().pitches(58, 70) == std::vector<int>{ 58, 62, 65, 68 });
    synth::Chord chord = synth::Chord::parse("C").getValue();
    chord.transpose(-1);
    CHECK(chord.root == 11);
    CHECK_FALSE(synth::Chord::parse("Cx").isOk());
    CHECK_FALSE(synth::Chord::parse("").isOk());
}

TEST_CASE("Waves play at the pitch asked for")
{
    CHECK(countCycles(synth::sine(1.0f, 440.0f).samples) == doctest::Approx(440).epsilon(0.01));
    CHECK(countCycles(synth::triangle(1.0f, 100.0f).samples) == doctest::Approx(100).epsilon(0.02));
    CHECK(countCycles(synth::sine(1.0f, synth::glide(1.0f, 100.0f, 400.0f)).samples) == doctest::Approx(216).epsilon(0.02));
    CHECK(countCycles(synth::pulseNote(69.0f, 1.0f, 0.5f).samples) == doctest::Approx(458).epsilon(0.02));
    CHECK(synth::sine(0.5f, 440.0f).seconds() == doctest::Approx(0.5f));
}

TEST_CASE("Filters keep what they should")
{
    const float before = strength(synth::sine(0.5f, 1000.0f).samples);
    CHECK(strength(synth::sine(0.5f, 1000.0f).lowpass(5000.0f).samples) == doctest::Approx(before).epsilon(0.02));
    CHECK(strength(synth::sine(0.5f, 1000.0f).lowpass(100.0f).samples) < before * 0.05f);
    CHECK(strength(synth::sine(0.5f, 1000.0f).highpass(5000.0f).samples) < before * 0.1f);
    CHECK(strength(synth::sine(0.5f, 1000.0f).band(700.0f, 1400.0f).samples) == doctest::Approx(before).epsilon(0.05));
    CHECK(strength(synth::sine(0.5f, 1000.0f).sweep(1000.0f).samples) == doctest::Approx(before).epsilon(0.05));
    CHECK(strength(synth::sine(0.5f, 1000.0f).sweep(8000.0f).samples) < before * 0.1f);
}

TEST_CASE("Resampling keeps length, pitch and level")
{
    const std::vector<float> samples = synth::sine(1.0f, 1000.0f).samples;
    for (int rate : { 24000, 32000, 8000 })
    {
        const std::vector<float> out = synth::resample(samples, synth::RATE, rate);
        CHECK(out.size() == (std::size_t)rate);
        CHECK(countCycles(out) == doctest::Approx(1000).epsilon(0.01));
        CHECK(strength(out) == doctest::Approx(strength(samples)).epsilon(0.01));
    }
    // Too high for the new rate, so it should vanish rather than turn into another note
    CHECK(strength(synth::resample(synth::sine(1.0f, 10000.0f).samples, synth::RATE, 8000)) < 0.01f);
}

TEST_CASE("Loudness matches the standard's reference tone")
{
    // A full strength tone at 997 Hz on one speaker is -3.01 by definition
    CHECK(synth::loudness(synth::sine(1.0f, 997.0f).samples, synth::RATE) == doctest::Approx(-3.01f).epsilon(0.02));
}

TEST_CASE("Every style finishes a sound at the loudness asked for, without clicks or clipping")
{
    for (synth::Style style : { synth::Style::CLEAN, synth::Style::CHIP, synth::Style::SAMPLE, synth::Style::SYNTH })
    {
        const std::vector<float> samples = synth::finish(synth::impact(0.3f, 230.0f, 60.0f, 0.1f, 0.05f, 200.0f, 900.0f, 3), style, -18.0f);
        const synth::Report report = synth::check(samples, synth::SOUND_RATE, -18.0f);
        CHECK(report.faults == "");
        CHECK(report.peak <= synth::PEAK_LIMIT);
        CHECK(report.seconds == doctest::Approx(0.3f).epsilon(0.01));
    }
    CHECK(synth::finish(synth::noise(0.1f, 5), synth::Style::SAMPLE, -20.0f) == synth::finish(synth::noise(0.1f, 5), synth::Style::SAMPLE, -20.0f));
    CHECK(synth::check({}, synth::SOUND_RATE, -18.0f).faults == "empty");
    CHECK(synth::check(std::vector<float>(2400, 0.9f), synth::SOUND_RATE, -18.0f).faults != "");
}

TEST_CASE("A song lasts exactly its bars and joins up where it loops")
{
    synth::SongSettings settings;
    settings.tempo = 187.5f;
    settings.hall = 0.2f;
    for (int introBars : { 0, 1 })
    {
        for (bool crisp : { false, true })
        {
            settings.introBars = introBars;
            settings.crisp = crisp;
            const synth::Song song = synth::compose(shortSong(), settings).takeValue();
            CHECK(song.left.size() == (std::size_t)(2.56 * synth::SONG_RATE + 0.5));
            CHECK(song.right.size() == song.left.size());
            CHECK(song.loopSeconds() == doctest::Approx(1.28 * introBars));
            const synth::SongReport report = synth::check(song, settings.loudness);
            CHECK(report.faults == "");
        }
    }
}

TEST_CASE("Songs that can't be played say why")
{
    synth::SongSettings settings;
    CHECK_FALSE(synth::compose({}, settings).getError().empty());

    std::vector<synth::Part> parts = shortSong();
    parts[0].bars[0].tune = "C5:4";
    CHECK_FALSE(synth::compose(parts, settings).getError().empty());
    parts = shortSong();
    parts[0].style.drums = { "K..." };
    CHECK_FALSE(synth::compose(parts, settings).getError().empty());
    parts[0].style.drums = { "Q..............." };
    CHECK_FALSE(synth::compose(parts, settings).getError().empty());
    settings.introBars = 2;
    CHECK_FALSE(synth::compose(shortSong(), settings).getError().empty());
}

TEST_CASE("The engine's roar follows the throttle and the air")
{
    synth::Roar roar;
    std::vector<float> out(44100);
    const auto play = [&roar, &out]
    {
        roar.fill(out.data(), (unsigned int)out.size());
        return strength(out);
    };
    CHECK(play() < 0.001f);

    roar.set(1.0f, 1.0f, 1.0f);
    play();
    const float inAir = play();
    CHECK(inAir > 0.02f);
    CHECK(loudest(out) < 1.0f);

    roar.set(1.0f, 1.0f, 0.0f);
    play();
    play();
    const float inSpace = play();
    CHECK(inSpace > 0.001f);
    CHECK(inSpace < inAir * 0.8f);

    roar.set(0.0f, 0.0f, 0.0f);
    play();
    CHECK(play() < 0.0001f);

    // Snapping the throttle open in space gives a puff even with the engine itself silent
    roar.set(0.0f, 1.0f, 0.0f);
    CHECK(play() > 0.001f);
}
