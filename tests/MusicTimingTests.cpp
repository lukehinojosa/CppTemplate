#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <iterator>
#include <random>
#include <string>
#include <vector>

#include <music/Timing.h>

using music::BEAT;

namespace
{
    // Someone who means one thing and plays it a little off
    struct Player
    {
        float tempo = 110.0f;
        double lag = 0.0; // Seconds
        double sloppy = 0.015;
        double drift = 0.0; // How much slower by the end, as a part of the speed
        music::Swing swing{};
        unsigned int seed = 1;

        std::vector<music::Tap> play(const std::vector<int>& bar, int barTicks, int bars, double start = 0.0) const
        {
            std::mt19937 random(seed);
            std::normal_distribution<double> off(0.0, sloppy);
            std::vector<music::Tap> taps;
            for (int i = 0; i < bars; i++)
            {
                for (const int place : bar)
                {
                    const double at = swing.move(place + i * barTicks) * 60.0 / tempo / BEAT;
                    taps.push_back({ .at = start + at * (1.0 + drift * i / std::max(bars - 1, 1)) + lag + off(random), .length = 0.09 });
                }
            }
            return taps;
        }
    };

    std::vector<int> repeat(const std::vector<int>& bar, int barTicks, int bars)
    {
        std::vector<int> all;
        for (int i = 0; i < bars; i++)
        {
            std::transform(bar.begin(), bar.end(), std::back_inserter(all), [i, barTicks](int place) { return place + i * barTicks; });
        }
        return all;
    }

    float countRight(const music::Meant& meant, const std::vector<int>& wanted)
    {
        int right = 0;
        for (const int place : wanted)
        {
            right += std::any_of(meant.notes.begin(), meant.notes.end(), [place](const music::Note& note) { return note.start == place; }) ? 1 : 0;
        }
        return (float)right / (float)std::max(wanted.size(), meant.notes.size());
    }

    struct Beat
    {
        std::string name;
        std::vector<int> bar;
        music::Meter meter;
        music::Swing swing;
        float tempo;
    };

    std::vector<Beat> listBeats()
    {
        return {
            { "plain beats", { 0, 480, 960, 1440 }, {}, {}, 120.0f },
            { "eighths", { 0, 240, 480, 720, 960, 1200, 1440, 1680 }, {}, {}, 110.0f },
            { "rock", { 0, 480, 720, 960, 1440, 1680 }, {}, {}, 120.0f },
            { "a gallop", { 0, 240, 360, 480, 720, 840, 960, 1200, 1320, 1440, 1680, 1800 }, {}, {}, 100.0f },
            { "sixteenths off the beat", { 0, 360, 720, 960, 1320, 1440 }, {}, {}, 96.0f },
            { "threes at the end", { 0, 480, 960, 1440, 1600, 1760 }, {}, {}, 100.0f },
            { "swing", { 0, 480, 720, 960, 1440, 1680 }, {}, { 0.9f, BEAT / 2 }, 120.0f },
            { "a waltz", { 0, 480, 720, 960 }, { 3, 2 }, {}, 130.0f },
            { "five to a bar", { 0, 480, 960, 1440, 1680, 1920 }, { 5, 2 }, {}, 120.0f },
            { "a slow one", { 0, 240, 720, 960, 1440, 1560, 1680, 1800 }, {}, {}, 72.0f },
            { "a fast one", { 0, 240, 480, 960, 1200, 1440 }, {}, {}, 172.0f },
            { "a jig", { 0, 160, 320, 480, 800 }, { 2, 3 }, {}, 90.0f },
        };
    }
}

TEST_CASE("Beats that are tapped a little off are heard as they were meant")
{
    constexpr int BARS = 4;
    constexpr int PLAYERS = 12;
    for (const Beat& beat : listBeats())
    {
        CAPTURE(beat.name);
        for (const double sloppy : { 0.008, 0.015, 0.022 })
        {
            CAPTURE(sloppy);
            float right = 0.0f;
            for (int i = 0; i < PLAYERS; i++)
            {
                const Player player{ .tempo = beat.tempo, .lag = 0.01 * i, .sloppy = sloppy, .swing = beat.swing, .seed = 100u + (unsigned int)i };
                const music::Meant meant = music::findMeant(player.play(beat.bar, beat.meter.getBar(), BARS), { .meter = beat.meter, .tempo = beat.tempo });
                right += countRight(meant, repeat(beat.bar, beat.meter.getBar(), BARS)) / PLAYERS;
            }
            CHECK(right > (sloppy < 0.01 ? 0.98f : sloppy < 0.02 ? 0.95f : 0.85f));
        }
    }
}

TEST_CASE("Beats tapped without a click tell their own speed")
{
    constexpr int BARS = 4;
    constexpr int PLAYERS = 12;
    for (const Beat& beat : listBeats())
    {
        CAPTURE(beat.name);
        float right = 0.0f;
        for (int i = 0; i < PLAYERS; i++)
        {
            const Player player{ .tempo = beat.tempo, .sloppy = 0.012, .drift = 0.01, .swing = beat.swing, .seed = 200u + (unsigned int)i };
            const std::vector<music::Tap> taps = player.play(beat.bar, beat.meter.getBar(), BARS, 1.7);
            music::Meant meant = music::findMeant(taps, { .meter = beat.meter });
            // Half or twice as fast is as good, and a button away
            const float times = beat.tempo / meant.tempo;
            const float speed = times > 1.5f ? 2.0f : times < 0.7f ? 0.5f : 1.0f;
            meant = speed != 1.0f ? music::findMeant(taps, { .meter = beat.meter, .speed = speed }) : meant;
            right += countRight(meant, repeat(beat.bar, beat.meter.getBar(), BARS)) / PLAYERS;
            CHECK(meant.tempo == doctest::Approx(beat.tempo).epsilon(0.03));
        }
        CHECK(right > 0.8f);
    }
}

TEST_CASE("How late someone is as a rule is taken off, and what's left is kept in the notes")
{
    const Player player{ .tempo = 120.0f, .lag = 0.065, .sloppy = 0.01 };
    const std::vector<music::Tap> taps = player.play({ 0, 480, 960, 1440 }, 1920, 4);
    const music::Meant meant = music::findMeant(taps, { .tempo = 120.0f });
    CHECK(meant.lag == doctest::Approx(0.065f).epsilon(0.15));
    REQUIRE(meant.notes.size() == taps.size());
    for (std::size_t i = 0; i < taps.size(); i++)
    {
        const double played = (meant.notes[i].start + meant.notes[i].late) * 60.0 / 120.0 / BEAT + meant.lag;
        CHECK(played == doctest::Approx(taps[i].at).epsilon(0.005));
    }
    CHECK(meant.says.find("late") < meant.says.size());
}

TEST_CASE("A press that bounced counts once, and a chord stays together")
{
    std::vector<music::Tap> taps = { { .at = 0.0 }, { .at = 0.012 }, { .at = 0.5 }, { .at = 1.0 }, { .at = 1.5 } };
    music::Meant meant = music::findMeant(taps, { .tempo = 120.0f });
    CHECK(meant.doubles == 1);
    CHECK(meant.notes.size() == 4);

    taps = { { .at = 0.0, .key = 60 }, { .at = 0.011, .key = 64 }, { .at = 0.019, .key = 67 }, { .at = 0.5, .key = 60 }, { .at = 1.0, .key = 62 }, { .at = 1.5, .key = 60 } };
    meant = music::findMeant(taps, { .tempo = 120.0f });
    REQUIRE(meant.notes.size() == 6);
    CHECK(meant.notes[0].start == 0);
    CHECK(meant.notes[1].start == 0);
    CHECK(meant.notes[2].start == 0);
}

TEST_CASE("Simpler or busier changes what a hurried beat is heard as")
{
    // Halfway between an eighth and a sixteenth
    std::vector<music::Tap> taps;
    for (int i = 0; i < 4; i++)
    {
        taps.push_back({ .at = i * 0.5 });
        taps.push_back({ .at = i * 0.5 + 0.312 });
    }
    const music::Meant simple = music::findMeant(taps, { .tempo = 120.0f, .busy = 0.0f, .canSwing = false });
    const music::Meant busy = music::findMeant(taps, { .tempo = 120.0f, .busy = 1.0f, .canSwing = false });
    REQUIRE(simple.notes.size() == 8);
    REQUIRE(busy.notes.size() == 8);
    CHECK(simple.notes[1].start == 240);
    CHECK(busy.notes[1].start != 240);
}

TEST_CASE("Nothing tapped, or once, is no trouble")
{
    CHECK(music::findMeant({}, {}).notes.empty());
    const std::vector<music::Tap> once = { { .at = 3.0 } };
    const music::Meant meant = music::findMeant(once, {});
    REQUIRE(meant.notes.size() == 1);
    CHECK(meant.notes[0].start == 0);
    CHECK(meant.bars == 1);
    CHECK_FALSE(music::findTempo({}).has_value());
}

TEST_CASE("A pattern's notes can be lined up again from how they were played")
{
    music::Song song;
    song.tempo = 120.0f;
    song.instruments.push_back({ .name = "Drums", .sound = "drums" });
    song.patterns.push_back({ .name = "Beat", .bars = 1, .notes = { { .start = 0, .late = 12 }, { .start = 480, .late = -20 }, { .start = 960, .late = 250 }, { .start = 1500 } } });
    music::lineUpAgain(song, 0, 0, 0.5f);
    const std::vector<music::Note>& notes = song.patterns[0].notes;
    REQUIRE(notes.size() == 4);
    CHECK(notes[0].start == 0);
    CHECK(notes[1].start == 480);
    CHECK(notes[2].start == 1200);
    CHECK(notes[2].late == 10);
    CHECK(notes[3].start == 1500); // Drawn, so it stays
}
