#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>

#include <music/Harmony.h>
#include <music/Player.h>
#include <music/Score.h>
#include <music/Song.h>
#include <music/Sounds.h>

using music::BEAT;

namespace
{
    constexpr int BAR = BEAT * 4;

    music::Song makeSong()
    {
        music::Song song;
        song.tempo = 120.0f;
        song.instruments = { { .name = "Low", .sound = "soft chip", .room = 0.0f }, { .name = "High", .sound = "chip", .room = 0.0f, .from = 0.6f } };
        song.patterns = { { .name = "A", .notes = { { .start = 0, .length = 240, .key = 48 } } }, { .name = "B", .notes = { { .start = 0, .length = 1920, .key = 72, .instrument = 1 } } } };
        song.blocks = { { .pattern = 0, .bar = 0, .bars = 4 }, { .pattern = 1, .bar = 0, .bars = 4, .row = 1 } };
        song.parts = { { .name = "Calm", .bar = 0, .bars = 2 }, { .name = "Fight", .bar = 2, .bars = 1 }, { .name = "Won", .bar = 3, .bars = 1, .next = music::Next::STOP } };
        return song;
    }

    std::vector<float> hear(music::Player& player, double seconds)
    {
        std::vector<float> samples((std::size_t)(seconds * music::RATE) * 2);
        player.fill(samples);
        return samples;
    }

    float findLoudness(const std::vector<float>& samples)
    {
        const double sum = std::accumulate(samples.begin(), samples.end(), 0.0, [](double all, float sample) { return all + (double)sample * sample; });
        return (float)std::sqrt(sum / (double)std::max<std::size_t>(samples.size(), 1));
    }

    // From how often it rises through the middle, for one that's nearly a plain wave
    float findPitch(const std::vector<float>& samples)
    {
        int cycles = 0;
        for (std::size_t i = 2; i < samples.size(); i += 2)
        {
            cycles += samples[i - 2] < 0.0f && samples[i] >= 0.0f ? 1 : 0;
        }
        return (float)cycles / ((float)samples.size() / 2.0f / music::RATE);
    }
}

TEST_CASE("A song comes back from its file as it was")
{
    music::Song song = makeSong();
    song.swing = { 0.5f, BEAT / 4 };
    song.scale = { 3, "minor" };
    song.instruments[0].bright = -0.25f;
    song.instruments[1].home = 65;
    song.patterns[0].notes[0].late = -14;
    song.patterns[0].tight = 0.4f;
    song.parts[0].next = music::Next::ON;
    song.parts[0].to = "Won";
    const std::string text = song.write().write();
    const core::Result<music::Song> read = music::Song::read(text);
    REQUIRE(read.isOk());
    CHECK(read.getValue() == song);
    CHECK(read.getValue().write().write() == text);
}

TEST_CASE("A song file that's broken says what's wrong with it")
{
    CHECK_FALSE(music::Song::read("").isOk());
    CHECK_FALSE(music::Song::read("[1, 2]").isOk());
    CHECK_FALSE(music::Song::read(R"({"instruments": [{"name": "A"}, {"name": "A"}]})").isOk());
    CHECK_FALSE(music::Song::read(R"({"instruments": [{"name": "A"}], "patterns": [{"name": "P", "notes": {"B": ["0 1 C4"]}}]})").isOk());
    CHECK_FALSE(music::Song::read(R"({"instruments": [{"name": "A"}], "patterns": [{"name": "P", "notes": {"A": ["0 -5 C4"]}}]})").isOk());
    CHECK(music::Song::read(R"({"instruments": [], "tempo": "fast", "beats": -3})").isOk());
}

TEST_CASE("Swing moves only what's between the beats")
{
    const music::Swing swing{ 1.0f, BEAT / 2 };
    CHECK(swing.move(0) == 0);
    CHECK(swing.move(240) == 320);
    CHECK(swing.move(480) == 480);
    CHECK(swing.move(960 + 240) == 960 + 320);
    int before = -1;
    for (int tick = 0; tick < BAR; tick += 60)
    {
        CHECK(swing.move(tick) > before);
        before = swing.move(tick);
    }
}

TEST_CASE("Keys and chords fit their scale")
{
    const music::Scale scale = music::readScale("A minor").value();
    CHECK(music::doesFit(scale, 60));
    CHECK_FALSE(music::doesFit(scale, 61));
    CHECK(music::findFitting(scale, 61) == 62);
    CHECK(music::climb(scale, 69, 7) == 81);
    CHECK(music::climb(scale, 69, -1) == 67);
    CHECK(music::nameChord(music::buildChord(scale, 57, music::ChordKind::THREE)) == "Am");
    CHECK(music::nameChord(music::buildChord(scale, 55, music::ChordKind::FOUR)) == "G7");
    CHECK(music::nameChord(music::buildChord(scale, 53, music::ChordKind::TWO)) == "F5");
    CHECK(music::nameChord(music::buildChord(music::readScale("C major five").value(), 60, music::ChordKind::THREE)) == "C");
    CHECK_FALSE(music::readScale("H major").has_value());
    CHECK(music::findKey("C#4") == 61);
    CHECK(music::getKeyName(61) == "C#4");
    CHECK(music::findKey("nothing") == -1);
}

TEST_CASE("The scale is found from the notes")
{
    std::vector<music::Note> notes;
    for (const int key : { 62, 65, 69, 74, 72, 70, 69, 67, 65, 64, 62 })
    {
        notes.push_back({ .key = key });
    }
    CHECK(music::getScaleName(music::guessScale(notes)) == "D minor");
}

TEST_CASE("Every instrument makes a sound at the right height, and ends")
{
    for (const music::SoundKind& kind : music::listSounds())
    {
        CAPTURE(std::string(kind.pName));
        music::Song song;
        song.instruments = { { .name = "One", .sound = kind.pName, .room = 0.0f } };
        for (const int key : { kind.low, (kind.low + kind.high) / 2, kind.high })
        {
            CAPTURE(key);
            music::Player player;
            player.setScore(music::prepare(song));
            player.press(0, key, 1.0f);
            const std::vector<float> samples = hear(player, 0.8);
            const float loudest = std::abs(*std::max_element(samples.begin(), samples.end(), [](float a, float b) { return std::abs(a) < std::abs(b); }));
            CHECK(loudest > 0.05f);
            CHECK(loudest < 1.0f);
            player.letGo(0, key);
            hear(player, 7.0);
            CHECK(findLoudness(hear(player, 0.1)) < 0.002f);
        }
    }
}

TEST_CASE("Instruments that are plain waves are in tune")
{
    music::Song song;
    song.instruments = { { .name = "One", .sound = "soft chip", .room = 0.0f } };
    music::Player player;
    player.setScore(music::prepare(song));
    player.press(0, 69, 1.0f);
    CHECK(findPitch(hear(player, 1.0)) == doctest::Approx(440.0f).epsilon(0.005));
}

TEST_CASE("Each kit has every drum")
{
    for (const char* pKit : { "drums", "drum machine", "big drums" })
    {
        const music::Recordings kit = music::getKit(pKit);
        REQUIRE((kit != nullptr));
        for (const music::DrumKind& drum : music::listDrums())
        {
            CHECK(std::any_of(kit->begin(), kit->end(), [&drum](const music::Recording& each) { return each.home == drum.key && each.samples.size() > 1000; }));
        }
    }
    CHECK((music::getKit("piano") == nullptr));
}

TEST_CASE("Notes are played when they should be, in pieces of any size")
{
    const music::Song song = makeSong();
    std::vector<float> whole;
    for (const double piece : { 1.0, 0.0101, 0.00037 })
    {
        CAPTURE(piece);
        music::Player player;
        player.setScore(music::prepare(song));
        player.play();
        std::vector<float> samples;
        // Bounded: each piece adds some
        while (samples.size() < (std::size_t)music::RATE * 2)
        {
            const std::vector<float> next = hear(player, piece);
            samples.insert(samples.end(), next.begin(), next.end());
        }
        const auto first = std::find_if(samples.begin(), samples.end(), [](float sample) { return std::abs(sample) > 0.01f; });
        CHECK((first - samples.begin()) / 2 < music::RATE / 200);
        CHECK(player.getPlace().tick == doctest::Approx((double)samples.size() / 2 / music::RATE * 2.0 * BEAT).epsilon(0.001));
    }
}

TEST_CASE("Parts go round, move on when asked at the next bar, and end")
{
    music::Player player;
    player.setScore(music::prepare(makeSong()));
    player.play();
    hear(player, 0.1);
    CHECK(player.getPlace().isPlaying);
    CHECK(player.getPlace().part == 0);
    hear(player, 4.5); // A bar takes two seconds, and this part has two
    CHECK(player.getPlace().part == 0);
    CHECK(player.getPlace().tick < BAR);

    player.go(1);
    hear(player, 0.2);
    CHECK(player.getPlace().part == 0);
    hear(player, 1.5);
    CHECK(player.getPlace().part == 1);
    CHECK(player.getPlace().tick >= 2 * BAR);

    player.go(0, music::When::BEAT);
    hear(player, 0.55);
    CHECK(player.getPlace().part == 0);

    player.go(2, music::When::END);
    hear(player, 3.0);
    CHECK(player.getPlace().part == 0);
    hear(player, 1.5);
    CHECK(player.getPlace().part == 2);
    hear(player, 2.0);
    CHECK_FALSE(player.getPlace().isPlaying);
}

TEST_CASE("Instruments come in as it gets more exciting")
{
    music::Player player;
    player.setScore(music::prepare(makeSong()));
    player.play();
    hear(player, 0.5);
    CHECK(findLoudness(hear(player, 0.4)) < 0.005f);
    player.setIntensity(1.0f);
    hear(player, 2.5);
    CHECK(findLoudness(hear(player, 0.4)) > 0.03f);
    player.setIntensity(0.0f);
    hear(player, 3.6);
    CHECK(findLoudness(hear(player, 0.4)) < 0.005f);
}

TEST_CASE("Beats are counted, and those before the start aren't")
{
    music::Player player;
    player.setScore(music::prepare(makeSong()));
    player.play(0, 1);
    hear(player, 1.0);
    CHECK(player.getPlace().tick < 0.0);
    CHECK(player.getPlace().beats == 0);
    hear(player, 1.05);
    CHECK(player.getPlace().beats == 1);
    CHECK(player.getPlace().isBar);
    hear(player, 0.5);
    CHECK(player.getPlace().beats == 2);
    CHECK_FALSE(player.getPlace().isBar);
}

TEST_CASE("A song can be changed while it plays")
{
    music::Song song = makeSong();
    music::Player player;
    player.setScore(music::prepare(song));
    player.play();
    for (int i = 0; i < 40; i++)
    {
        song.tempo = 100.0f + (float)i;
        song.patterns[0].notes[0].key = 40 + i % 12;
        i == 20 ? song.removeInstrument(1) : void();
        i == 30 ? song.blocks.clear() : void();
        player.setScore(music::prepare(song));
        i % 3 == 0 ? player.setScore(music::prepare(song)) : void(); // Twice before it's heard
        const std::vector<float> samples = hear(player, 0.05);
        CHECK(std::all_of(samples.begin(), samples.end(), [](float sample) { return std::isfinite(sample) && std::abs(sample) <= 1.0f; }));
    }
    CHECK(player.getPlace().isPlaying);
}

TEST_CASE("Notes are played as they were tapped, on the beat, or in between")
{
    music::Song song = makeSong();
    const music::Note note{ .start = 240, .late = 30 };
    song.patterns[0].tight = 0.0f;
    CHECK(music::findPlayed(song, song.patterns[0], note) == 270);
    song.patterns[0].tight = 0.5f;
    CHECK(music::findPlayed(song, song.patterns[0], note) == 255);
    song.patterns[0].tight = 1.0f;
    song.swing.amount = 1.0f;
    CHECK(music::findPlayed(song, song.patterns[0], note) == 320);
}

TEST_CASE("A pattern goes round for as long as its block")
{
    music::Song song = makeSong();
    song.parts.clear();
    song.blocks = { { .pattern = 0, .bar = 1, .bars = 3 } };
    const std::shared_ptr<const music::Score> score = music::prepare(song);
    REQUIRE(score->events.size() == 3);
    CHECK(score->events[0].tick == BAR);
    CHECK(score->events[2].tick == 3 * BAR);
    CHECK(music::preparePattern(song, 1)->bars == 1);
}

TEST_CASE("A whole song can be made into samples")
{
    const std::vector<float> samples = music::renderSong(makeSong(), 1.0f);
    CHECK(samples.size() / 2 >= (std::size_t)music::RATE * 8);
    CHECK(samples.size() / 2 < (std::size_t)music::RATE * 12);
    CHECK(findLoudness(samples) > 0.02f);
}

TEST_CASE("Taking an instrument or a pattern out leaves the others as they are")
{
    music::Song song = makeSong();
    song.removeInstrument(0);
    CHECK(song.instruments[0].name == "High");
    CHECK(song.patterns[0].notes.empty());
    CHECK(song.patterns[1].notes[0].instrument == 0);
    song.removePattern(0);
    REQUIRE(song.blocks.size() == 1);
    CHECK(song.blocks[0].pattern == 0);
}
