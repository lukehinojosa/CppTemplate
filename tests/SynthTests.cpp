#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

#include <core/Assert.h>
#include <synth/Colour.h>
#include <synth/Finish.h>
#include <synth/Foley.h>
#include <synth/Instruments.h>
#include <synth/Piece.h>
#include <synth/Roar.h>
#include <synth/Song.h>
#include <synth/Sound.h>
#include <synth/Stereo.h>
#include <synth/Stir.h>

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

TEST_CASE("Natural sounds are the same for the same seed and never too loud")
{
    const synth::Sound knock = synth::strike(0.3f, 300.0f, synth::Material::WOOD, 0.8f, 5);
    CHECK(knock.samples == synth::strike(0.3f, 300.0f, synth::Material::WOOD, 0.8f, 5).samples);
    CHECK(knock.samples != synth::strike(0.3f, 300.0f, synth::Material::WOOD, 0.8f, 6).samples);
    const synth::Sound growl = synth::call(0.5f, { 120.0f, 1.0f, 0.6f, 1.2f, 0.8f, 0.3f, 0.7f }, 9);
    const synth::Sound gravel = synth::scatter(0.5f, { 800.0f, 1500.0f, 8000.0f, 0.003f }, 4);
    for (const synth::Sound* pSound : { &knock, &growl, &gravel })
    {
        CHECK(loudest(pSound->samples) == doctest::Approx(1.0f));
        CHECK(strength(pSound->samples) > 0.001f);
    }
}

TEST_CASE("A finished stereo sound has the loudness asked for, and a loop joins up")
{
    const synth::Stereo wind = synth::widen(synth::pink(8.0f, 3), 0.6f);
    const synth::Finished loop = synth::finishWide(wind, -26.0f, synth::Ending::LOOP);
    CHECK(loop.channels == 2);
    CHECK(loop.samples.size() == (std::size_t)(5 * synth::RATE) * 2);
    CHECK(loudest(loop.samples) <= synth::PEAK_LIMIT);
    CHECK(std::abs(loop.samples.front() - loop.samples[loop.samples.size() - 2]) < 0.05f);

    const synth::Finished single = synth::finishWide(synth::pink(1.0f, 3), -20.0f, synth::Ending::FADE);
    CHECK(single.channels == 1);
    CHECK(synth::loudness(single.samples, synth::RATE) == doctest::Approx(-20.0f).epsilon(0.03));
    CHECK(single.samples.back() == doctest::Approx(0.0f).epsilon(0.001));
}

TEST_CASE("A room carries on after the sound and then dies away")
{
    const synth::Stereo dry = synth::strike(0.2f, 400.0f, synth::Material::CLAY, 0.8f, 2);
    const synth::Stereo wet = synth::inRoom(dry, { 1.0f, 0.5f, 5000.0f, 0.5f });
    CHECK(wet.seconds() == doctest::Approx(1.2f).epsilon(0.01));
    const std::vector<float>& heard = wet.left.samples;
    const std::vector<float> early(heard.begin() + synth::RATE / 4, heard.begin() + synth::RATE / 2);
    const std::vector<float> late(heard.end() - synth::RATE / 4, heard.end());
    CHECK(strength(early) > 0.0001f);
    CHECK(strength(late) < strength(early) * 0.2f);
}

TEST_CASE("A sound takes on the colours asked for")
{
    synth::Colour dark = {};
    dark.fill(-60.0f);
    dark[10] = -3.0f;
    dark[11] = -3.0f;
    synth::Stereo sound = synth::widen(synth::pink(2.0f, 3), 0.5f);
    const auto crispness = [](synth::Sound heard)
    {
        const float whole = strength(heard.samples);
        return strength(heard.band(2000.0f, 16000.0f).samples) / whole;
    };
    CHECK(crispness(sound.left) > 0.3f);
    synth::colourLike(sound, { dark }, 24.0f);
    CHECK(sound.seconds() == doctest::Approx(2.0f).epsilon(0.01));
    CHECK(strength(sound.left.samples) > 0.0001f);
    CHECK(crispness(sound.left) < 0.15f);
}

TEST_CASE("A sound's movement can be deepened and evened out")
{
    const auto fluttering = [](float depth)
    {
        synth::Sound sound = synth::noise(3.0f, 9);
        return synth::Stereo(sound.shape([depth](float t) { return 1.0f + depth * std::sin(6.2832f * 4.0f * t); }));
    };
    const auto apart = [](const synth::Stir& a, const synth::Stir& b)
    {
        float sum = 0.0f;
        for (std::size_t pace = 0; pace < a.size(); pace++)
        {
            for (std::size_t band = 0; band < a[pace].size(); band++)
            {
                sum += std::abs(a[pace][band] - b[pace][band]);
            }
        }
        return sum;
    };
    const synth::Stir little = synth::stirOf(fluttering(0.1f));
    const synth::Stir much = synth::stirOf(fluttering(0.8f));
    const float before = apart(little, much);
    REQUIRE(before > 5.0f);
    synth::Stereo deepened = fluttering(0.1f);
    synth::stirLike(deepened, much, 6.0f);
    synth::stirLike(deepened, much, 6.0f);
    CHECK(apart(synth::stirOf(deepened), much) < before * 0.75f);
    CHECK(deepened.seconds() == doctest::Approx(3.0f).epsilon(0.01));
    synth::Stereo evened = fluttering(0.8f);
    synth::stirLike(evened, little, 6.0f);
    synth::stirLike(evened, little, 6.0f);
    CHECK(apart(synth::stirOf(evened), little) < before * 0.75f);
}

TEST_CASE("A tone rings at its key, and no two are quite the same")
{
    synth::Layer strings;
    strings.playing = synth::Playing::HELD;
    const synth::LayerNote note = { .key = 69.0f, .held = 1.0f };
    const synth::Stereo played = synth::playTone(strings, note, 1, 2);
    CHECK(played.left.samples == synth::playTone(strings, note, 1, 2).left.samples);
    CHECK(played.left.samples != synth::playTone(strings, note, 1, 3).left.samples);
    const auto find = [&played](float pitch)
    {
        const std::vector<float> wave = synth::sine(1.0f, pitch).samples;
        const std::vector<float> later = synth::sine(1.0f, [pitch](float t) { return t < 0.001f ? pitch + 250.0f : pitch; }).samples; // A quarter of a turn on
        double sum = 0.0;
        double other = 0.0;
        for (std::size_t i = 0; i < wave.size(); i++)
        {
            sum += (double)wave[i] * played.left.samples[i];
            other += (double)later[i] * played.left.samples[i];
        }
        return std::hypot(sum, other);
    };
    CHECK(find(440.0f) > 10.0 * find(466.2f));
    CHECK(find(440.0f) > 10.0 * find(415.3f));
}

TEST_CASE("Drums and air need no colours of their own")
{
    synth::Layer drum;
    drum.playing = synth::Playing::HIT;
    drum.low = 60.0f;
    drum.high = 4000.0f;
    CHECK(strength(synth::playHit(drum, 1).left.samples) > 0.0001f);
    drum.playing = synth::Playing::AIR;
    CHECK(strength(synth::playAir(drum, 1.0f, 1).left.samples) > 0.0001f);
}

TEST_CASE("A drop can be nearly all ring")
{
    synth::Layer drops;
    drops.playing = synth::Playing::HIT;
    drops.low = 700.0f;
    drops.high = 6000.0f;
    drops.drip = { .low = 900.0f, .high = 2600.0f, .share = 0.8f, .often = 1.0f, .tail = 0.2f };
    const synth::Stereo drop = synth::playHit(drops, 1);
    CHECK(strength(drop.left.samples) > 0.0001f);
    CHECK(std::isfinite(loudest(drop.left.samples)));
}

namespace
{
    synth::Piece makePiece()
    {
        synth::Layer keys;
        keys.low = 57.0f;
        keys.high = 76.0f;
        keys.fade = 0.6f;
        synth::Layer pad;
        pad.playing = synth::Playing::HELD;
        pad.low = 45.0f;
        pad.high = 60.0f;
        pad.voices = 2.0f;
        pad.length = 3.0f;
        pad.rise = 0.5f;
        pad.share = -8.0f;
        synth::Layer drum;
        drum.playing = synth::Playing::HIT;
        drum.low = 60.0f;
        drum.high = 3000.0f;
        drum.steady = 0.9f;
        drum.share = -6.0f;
        synth::Piece piece;
        piece.name = "test";
        piece.seconds = 8.0f;
        piece.layers = { keys, pad, drum };
        return piece;
    }
}

TEST_CASE("A piece is made up from a few layers, the same each time, and another name makes another")
{
    synth::Piece piece = makePiece();
    const core::Result<synth::Stereo> played = synth::composePiece(piece);
    REQUIRE(played);
    CHECK(played.getValue().seconds() == doctest::Approx(8.0f).epsilon(0.02));
    CHECK(strength(played.getValue().left.samples) > 0.0001f);
    CHECK(std::all_of(played.getValue().left.samples.begin(), played.getValue().left.samples.end(), [](float sample) { return std::isfinite(sample); }));
    CHECK(synth::composePiece(piece).getValue().left.samples == played.getValue().left.samples);
    piece.name = "other";
    CHECK(synth::composePiece(piece).getValue().left.samples != played.getValue().left.samples);

    piece.isLoop = true;
    const synth::Finished loop = synth::finishWide(synth::composePiece(piece).takeValue(), -20.0f, synth::Ending::LOOP);
    REQUIRE(loop.channels == 2);
    CHECK((float)loop.samples.size() / 2.0f == doctest::Approx(8.0f * (float)synth::RATE).epsilon(0.001));
    CHECK(std::abs(loop.samples.front() - loop.samples[loop.samples.size() - 2]) < 0.05f);
}

TEST_CASE("A piece that can't be played says why")
{
    synth::Piece piece = makePiece();
    piece.layers[0].high = 20.0f;
    CHECK_FALSE(synth::composePiece(piece).getError().empty());
    piece = makePiece();
    piece.layers[1].gap = 0.0f;
    CHECK_FALSE(synth::composePiece(piece).getError().empty());
    piece = makePiece();
    piece.seconds = 5.0f;
    CHECK(synth::composePiece(piece));
    piece.isLoop = true;
    CHECK_FALSE(synth::composePiece(piece).getError().empty());
    CHECK_FALSE(synth::composePiece({}).getError().empty());
}

TEST_CASE("Nor is a piece with an impossible slide, drip, sweep or colour made into noise")
{
    core::resetFailedAsserts();
    const auto isRefused = [](const auto& change)
    {
        synth::Piece piece = makePiece();
        change(piece);
        return !synth::composePiece(piece).getError().empty();
    };
    CHECK(isRefused([](synth::Piece& piece) { piece.layers[0].slide.seconds = 0.0f; }));
    CHECK(isRefused([](synth::Piece& piece) { piece.layers[2].drip.low = 900.0f; }));
    CHECK(isRefused([](synth::Piece& piece) { piece.sweeps = { { -1.0f, 1.0f, 200.0f, 900.0f, -12.0f } }; }));
    CHECK(isRefused([](synth::Piece& piece) { piece.sweeps = { { 1.0f, 0.0f, 200.0f, 900.0f, -12.0f } }; }));
    CHECK(isRefused([](synth::Piece& piece) { piece.sweeps = { { 1.0f, 1.0f, 200.0f, 0.0f, -12.0f } }; }));
    CHECK(isRefused([](synth::Piece& piece) { piece.layers[2].colour.resize(synth::countColours(piece.layers[2]) + 1); }));
    CHECK_FALSE(isRefused([](synth::Piece& piece)
    {
        piece.layers[2].colour.resize(synth::countColours(piece.layers[2]));
        piece.layers[2].drip = { .low = 900.0f, .high = 2600.0f, .often = 1.0f };
        piece.sweeps = { { 1.0f, 1.0f, 200.0f, 900.0f, -12.0f } };
    }));
    CHECK(core::getNumFailedAsserts() == 0);
}
