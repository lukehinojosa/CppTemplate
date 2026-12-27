#include <doctest/doctest.h>

#include <algorithm>
#include <vector>

#include <music/Midi.h>

namespace
{
    music::Song makeSong()
    {
        music::Song song;
        song.tempo = 96.0f;
        song.meter = { 3, 2 };
        song.instruments = { { .name = "Tune", .sound = "flute", .side = -0.5f }, { .name = "Drums", .sound = "drums" } };
        song.patterns = { { .name = "Tune", .bars = 2, .notes = { { .start = 0, .length = 480, .key = 67 }, { .start = 480, .length = 240, .key = 69 }, { .start = 1440, .length = 960, .key = 72, .loud = 0.5f } } }, { .name = "Beat", .notes = { { .start = 0, .length = 120, .key = 36, .instrument = 1 }, { .start = 480, .length = 120, .key = 38, .instrument = 1 } } } };
        song.blocks = { { .pattern = 0, .bar = 0, .bars = 2 }, { .pattern = 1, .bar = 0, .bars = 2, .row = 1 } };
        return song;
    }

    std::vector<music::MidiPress> hearAll(const std::vector<int>& bytes)
    {
        music::MidiListener listener;
        std::vector<music::MidiPress> presses;
        for (const int byte : bytes)
        {
            const std::optional<music::MidiPress> press = listener.hear((std::uint8_t)byte);
            press.has_value() ? presses.push_back(*press) : void();
        }
        return presses;
    }
}

TEST_CASE("A song comes back from a MIDI file as it went in")
{
    const std::vector<std::uint8_t> bytes = music::writeMidi(makeSong());
    const core::Result<music::MidiSong> read = music::readMidi(bytes);
    REQUIRE(read.isOk());
    const music::Song& song = read.getValue().song;
    CHECK(song.tempo == doctest::Approx(96.0f).epsilon(0.001));
    CHECK(song.meter == music::Meter{ 3, 2 });
    REQUIRE(song.instruments.size() == 2);
    CHECK(song.instruments[0].name == "Tune");
    CHECK(song.instruments[0].sound == "flute");
    CHECK(song.instruments[0].side == doctest::Approx(-0.5f).epsilon(0.05));
    CHECK(song.instruments[1].sound == "drums");
    REQUIRE(song.patterns.size() == 2);
    REQUIRE(song.patterns[0].notes.size() == 3);
    CHECK(song.patterns[0].notes[2].start == 1440);
    CHECK(song.patterns[0].notes[2].length == 960);
    CHECK(song.patterns[0].notes[2].loud == doctest::Approx(0.5f).epsilon(0.02));
    CHECK(song.patterns[1].notes.size() == 4); // The beat, twice
}

TEST_CASE("A jig keeps its counting in a MIDI file")
{
    music::Song song = makeSong();
    song.meter = { 2, 3 };
    const core::Result<music::MidiSong> read = music::readMidi(music::writeMidi(song));
    REQUIRE(read.isOk());
    CHECK(read.getValue().song.meter == music::Meter{ 2, 3 });
    CHECK(read.getValue().song.tempo == doctest::Approx(96.0f).epsilon(0.001));
    CHECK(read.getValue().song.patterns[0].notes[1].start == 480);
}

TEST_CASE("Notes in a MIDI file ring on while the pedal is down")
{
    // Two short notes with the pedal down, the first of them again before it's let go, and one without it
    const std::vector<std::uint8_t> track = {
        0, 0xB0, 64, 127, 0, 0x90, 60, 80, 24, 0x90, 60, 0, 24, 0x90, 64, 80, 24, 0x90, 64, 0, 24, 0x90, 60, 80, 24, 0x90, 60, 0, // To 120
        72, 0xB0, 64, 0, 0, 0x90, 67, 80, 24, 0x90, 67, 0, 0, 0xFF, 0x2F, 0 // Up at 192
    };
    std::vector<std::uint8_t> bytes = { 'M', 'T', 'h', 'd', 0, 0, 0, 6, 0, 0, 0, 1, 0, 96, 'M', 'T', 'r', 'k', 0, 0, 0, (std::uint8_t)track.size() };
    bytes.insert(bytes.end(), track.begin(), track.end());
    const core::Result<music::MidiSong> read = music::readMidi(bytes);
    REQUIRE(read.isOk());
    const std::vector<music::Note>& notes = read.getValue().song.patterns.front().notes;
    REQUIRE(notes.size() == 4);
    CHECK(notes[0].length == 96 * 5); // Until it's played again
    CHECK(notes[1].length == 144 * 5); // Until the pedal is up
    CHECK(notes[2].length == 96 * 5);
    CHECK(notes[3].length == 24 * 5);
}

TEST_CASE("Bars that repeat in a MIDI file become one pattern")
{
    music::Song song = makeSong();
    song.blocks = { { .pattern = 1, .bar = 0, .bars = 12 } };
    const core::Result<music::MidiSong> read = music::readMidi(music::writeMidi(song));
    REQUIRE(read.isOk());
    CHECK(read.getValue().song.patterns.size() == 1);
    CHECK(read.getValue().song.blocks.size() == 3);
}

TEST_CASE("A broken MIDI file is refused or cut short, and never crashes")
{
    CHECK_FALSE(music::readMidi({}).isOk());
    const std::vector<std::uint8_t> whole = music::writeMidi(makeSong());
    for (std::size_t length = 0; length < whole.size(); length++)
    {
        const core::Result<music::MidiSong> read = music::readMidi(std::span<const std::uint8_t>(whole).first(length));
        CHECK((read.isOk() || !read.getError().empty()));
    }
    std::vector<std::uint8_t> spoiled = whole;
    for (std::size_t i = 14; i < spoiled.size(); i++)
    {
        const std::uint8_t was = spoiled[i];
        spoiled[i] = 0xFF;
        const core::Result<music::MidiSong> read = music::readMidi(spoiled);
        CHECK((read.isOk() || !read.getError().empty()));
        spoiled[i] = was;
    }
}

TEST_CASE("Keys of a MIDI instrument are heard however it says them")
{
    const std::vector<music::MidiPress> presses = hearAll({ 0x90, 60, 100, 62, 80, 0xF8, 60, 0, 0x80, 62, 64, 0xB0, 64, 127, 0x99, 36, 0xFE, 127 });
    REQUIRE(presses.size() == 5);
    CHECK(presses[0].isDown);
    CHECK(presses[0].key == 60);
    CHECK(presses[1].key == 62); // Without saying again that it's a note
    CHECK_FALSE(presses[2].isDown); // No loudness means let go
    CHECK_FALSE(presses[3].isDown);
    CHECK(presses[4].channel == 9);
    CHECK(presses[4].loud == doctest::Approx(1.0f));
    CHECK(hearAll({ 60, 100, 0xF0, 1, 2, 3, 0xF7, 5 }).empty());
}

TEST_CASE("Listening for MIDI instruments works with none plugged in")
{
    music::MidiInput input;
    input.look();
    std::vector<music::MidiPress> presses;
    input.read(presses);
    CHECK(input.getNames().size() < 100);
}
