#include "StarterSongs.h"

#include <algorithm>
#include <array>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <core/Numbers.h>
#include <music/Harmony.h>

#include "editor/Commands.h"

namespace editor
{
    namespace
    {
        using music::BEAT;

        enum Drum
        {
            KICK = 36,
            RIM = 37,
            SNARE = 38,
            CLAP = 39,
            LOW_TOM = 41,
            HAT = 42,
            TOM = 45,
            OPEN_HAT = 46,
            HIGH_TOM = 48,
            CRASH = 49,
            RIDE = 51,
            TAMBOURINE = 54,
            HIGH_HAND = 60,
            LOW_HAND = 61,
            SHAKER = 70
        };

        // Writes a song in the way people jot one down: by the steps of its scale, and drums as rows of marks
        class Writer
        {
        public:
            Writer(float tempo, music::Meter meter, const std::string& scale, int home) : mHome(home)
            {
                song.tempo = tempo;
                song.meter = meter;
                song.scale = music::readScale(scale).value_or(music::Scale{});
                CORE_ASSERT(!song.scale.kind.empty());
                CORE_ASSERT(home > 0);
            }

            void play(const std::string& name, const std::string& sound, float volume, float side = 0.0f, float room = 0.2f, float from = 0.0f)
            {
                CORE_ASSERT(volume > 0.0f);
                CORE_ASSERT(song.findInstrument(name) < 0);
                song.instruments.push_back({ .name = name, .sound = sound, .volume = volume, .side = side, .room = room, .from = from });
            }

            // What follows goes in there
            void begin(const std::string& name, int bars)
            {
                CORE_ASSERT(bars > 0);
                CORE_ASSERT(song.findPattern(name) < 0);
                song.patterns.push_back({ .name = name, .bars = bars });
            }

            // Such as "X..x..x.", with X harder than x and o softer. It goes round until the pattern ends.
            void hit(const std::string& instrument, int drum, const std::string& marks, int step)
            {
                const int end = song.patterns.back().bars * song.meter.getBar();
                CORE_ASSERT(!marks.empty());
                for (int i = 0; i * step < end; i++)
                {
                    const char mark = marks[(std::size_t)i % marks.size()];
                    const float loud = mark == 'X' ? 1.0f : mark == 'x' ? 0.72f : 0.42f;
                    mark != '.' ? add(instrument, i * step, step, drum, loud) : void();
                }
                CORE_ASSERT(step > 0);
            }

            // Such as "1 . 3 5' - 2,": steps of the scale, with ' an octave up and , one down, - to hold and . to rest
            void tune(const std::string& instrument, const std::string& steps, int step, int octave = 0, float loud = 0.8f)
            {
                int at = 0;
                for (const std::string& word : splitWords(steps))
                {
                    if (word == "-")
                    {
                        CORE_ASSERT(!song.patterns.back().notes.empty());
                        song.patterns.back().notes.back().length += step;
                    }
                    else if (word != ".")
                    {
                        const bool isStrong = at % BEAT == 0;
                        add(instrument, at, step, findKey(word, octave), isStrong ? loud : loud * 0.86f);
                    }
                    at += step;
                }
                CORE_ASSERT(at <= song.patterns.back().bars * song.meter.getBar());
            }

            // Such as "1 6 4 5", each for so long
            void chords(const std::string& instrument, const std::string& steps, int length, int octave = 0, music::ChordKind kind = music::ChordKind::THREE, float loud = 0.62f)
            {
                int at = 0;
                for (const std::string& word : splitWords(steps))
                {
                    for (const int key : word != "." ? music::buildChord(song.scale, findKey(word, octave), kind) : std::vector<int>())
                    {
                        // Turned over so that they stay close to each other
                        const int near = key > mHome + octave * 12 + 9 ? key - 12 : key;
                        add(instrument, at, length, near, loud);
                    }
                    at += length;
                }
                CORE_ASSERT(length > 0);
            }

            // Each chord's notes one after another, in this order: "1323" is its lowest, its highest and so on
            void broken(const std::string& instrument, const std::string& steps, int length, const std::string& order, int step, int octave = 0, float loud = 0.6f)
            {
                int at = 0;
                CORE_ASSERT(step > 0 && !order.empty());
                for (const std::string& word : splitWords(steps))
                {
                    const std::vector<int> keys = music::buildChord(song.scale, findKey(word, octave), music::ChordKind::THREE);
                    for (int i = 0; i * step < length; i++)
                    {
                        const char mark = order[(std::size_t)i % order.size()];
                        const std::size_t which = (std::size_t)(mark - '1');
                        mark != '.' ? add(instrument, at + i * step, step * 3 / 2, keys[which % keys.size()] + (which >= keys.size() ? 12 : 0), i % 4 == 0 ? loud : loud * 0.8f) : void();
                    }
                    at += length;
                }
                CORE_ASSERT(at > 0);
            }

            void put(const std::string& pattern, int bar, int bars, int row)
            {
                const int which = song.findPattern(pattern);
                CORE_ASSERT(which >= 0);
                CORE_ASSERT(bars > 0);
                song.blocks.push_back({ .pattern = which, .bar = bar, .bars = bars, .row = row });
            }

            void part(const std::string& name, int bar, int bars, music::Next next = music::Next::ROUND)
            {
                CORE_ASSERT(bars > 0);
                CORE_ASSERT(song.findPart(name) < 0);
                song.parts.push_back({ .name = name, .bar = bar, .bars = bars, .next = next });
            }

            music::Song song;

        private:
            int findKey(const std::string& word, int octave) const
            {
                const int step = core::readWhole(word.substr(0, word.find_first_of("',"))).value_or(1);
                const int up = (int)std::count(word.begin(), word.end(), '\'') - (int)std::count(word.begin(), word.end(), ',');
                CORE_ASSERT(step >= 1 && step < 30);
                return music::climb(song.scale, mHome, step - 1) + (up + octave) * 12;
            }

            void add(const std::string& instrument, int at, int length, int key, float loud)
            {
                const int which = song.findInstrument(instrument);
                CORE_ASSERT(which >= 0);
                CORE_ASSERT(key >= 0 && key < 128);
                song.patterns.back().notes.push_back({ .start = at, .length = length, .key = key, .loud = loud, .instrument = which });
            }

            int mHome;
        };

        constexpr int BAR = BEAT * 4;
        constexpr int HALF = BEAT / 2;
        constexpr int QUICK = BEAT / 4;
        constexpr int THIRD = BEAT / 3;

        // Times as loud, so that they are all about as loud as each other
        music::Song finish(Writer& writer, float volume)
        {
            writer.song.volume = volume;
            for (int i = 0; i < (int)writer.song.patterns.size(); i++)
            {
                writer.song.sortNotes(i);
            }
            CORE_ASSERT(writer.song.countBars() > 0);
            CORE_ASSERT(!writer.song.instruments.empty());
            return std::move(writer.song);
        }

        music::Song makeAdventure()
        {
            Writer w(112.0f, {}, "D major", 62);
            w.play("Drums", "drums", 0.8f, 0.0f, 0.12f);
            w.play("Bass", "bass", 0.85f, 0.0f, 0.0f);
            w.play("Strings", "strings", 0.75f, -0.2f, 0.35f);
            w.play("Guitar", "guitar", 0.6f, 0.35f);
            w.play("Horns", "horns", 0.95f, 0.1f, 0.35f);
            w.play("Trumpets", "brass", 0.6f, 0.25f, 0.3f, 0.5f);
            w.play("Big Drums", "big drums", 0.7f, 0.0f, 0.25f, 0.6f);
            w.begin("Beat", 2);
            w.hit("Drums", KICK, "X.....x.X.......X.....x.X..x....", QUICK);
            w.hit("Drums", SNARE, "....X.......X..o....X.......X.xx", QUICK);
            w.hit("Drums", HAT, "x.o.x.o.", QUICK);
            w.hit("Big Drums", KICK, "X.......x.......", QUICK);
            w.hit("Big Drums", TOM, "......x.....x.xx", QUICK);
            w.begin("Chords", 4);
            w.chords("Strings", "1 5 6 4", BAR, -1);
            w.broken("Guitar", "1 5 6 4", BAR, "13243243", HALF, -1);
            w.tune("Bass", "1 . 1 . 1 . 5, . 5, . 5, . 5, . 7, . 6, . 6, . 6, . 1 . 4, . 4, . 4, . 5, .", HALF, -2, 0.9f);
            w.begin("Tune", 8);
            w.tune("Horns", "1 - - 2 3 - 5 - 5 - - 3 2 - - - 6 - - 5 3 - 1 - 4 - 3 - 2 - - - 1 - - 2 3 - 5 - 7 - - 6 5 - - - 6 - 5 - 3 - 5 - 4 - 2 - 1 - - -", HALF, 0, 0.85f);
            w.tune("Trumpets", "5 - - - 5 - - - 7 - - - 7 - - - 8 - - - 8 - - - 6 - - - 6 - 7 - 8 - - - 8 - - - 9 - - - 9 - - - 8 - - - 8 - - - 6 - - - 5 - - -", HALF, 0, 0.6f);
            w.begin("Fight Beat", 1);
            w.hit("Drums", KICK, "X..X..X.X..X..X.", QUICK);
            w.hit("Drums", SNARE, "....X..o....X.xx", QUICK);
            w.hit("Drums", HAT, "xoxo", QUICK);
            w.hit("Big Drums", LOW_TOM, "X..x..x.X.x.x.x.", QUICK);
            w.begin("Fight", 4);
            w.tune("Bass", "6, 6, 6, 6, 6, 6, 6, 6, 4, 4, 4, 4, 4, 4, 4, 4, 1 1 1 1 1 1 1 1 5, 5, 5, 5, 5, 5, 7, 7,", HALF, -2, 0.95f);
            w.chords("Strings", "6, 4, 1 5,", BAR, 0);
            w.tune("Horns", "6 - 6 7 8 - 6 - 4 - 4 5 6 - 4 - 5 - 5 6 5 - 3 - 2 - 3 - 5 - - -", HALF, 0, 0.95f);
            w.tune("Trumpets", "3' - 3' - 3' - 1' - 1' - 1' - 1' - 6 - 1' - 1' - 1' - 5 - 7 - 7 - 7 - - -", HALF, 0, 0.8f);
            w.begin("Won", 2);
            w.tune("Trumpets", "5 5 5 8 - - 6 7 8 - - - - - . .", HALF, 0, 0.95f);
            w.tune("Horns", "3 3 3 5 - - 4 5 5 - - - - - . .", HALF, 0, 0.9f);
            w.chords("Strings", "1 4 1", BAR * 2 / 3, 0);
            w.hit("Drums", CRASH, "X...............................", HALF);
            w.hit("Drums", SNARE, "xxxX....X.......", HALF);
            w.put("Beat", 0, 8, 0);
            w.put("Chords", 0, 8, 1);
            w.put("Tune", 0, 8, 2);
            w.put("Fight Beat", 8, 4, 0);
            w.put("Fight", 8, 4, 1);
            w.put("Won", 12, 2, 0);
            w.part("Walk", 0, 8);
            w.part("Fight", 8, 4);
            w.part("Won", 12, 2, music::Next::STOP);
            return finish(w, 0.66f);
        }

        music::Song makeVillage()
        {
            constexpr int WALTZ = BEAT * 3;
            Writer w(98.0f, { 3, 2 }, "F major", 65);
            w.play("Guitar", "guitar", 0.8f, -0.25f);
            w.play("Bass", "bass", 0.7f, 0.0f, 0.05f);
            w.play("Flute", "flute", 0.7f, 0.15f, 0.35f);
            w.play("Harp", "harp", 0.5f, 0.4f, 0.35f, 0.3f);
            w.play("Clarinet", "clarinet", 0.5f, -0.1f, 0.3f, 0.6f);
            w.play("Shaker", "drums", 0.45f, 0.2f, 0.1f, 0.3f);
            w.begin("Strumming", 8);
            w.broken("Guitar", "1 4 1 5 6 4 5 1", WALTZ, "123423", HALF, -1);
            w.tune("Bass", "1 - . 4 - . 1 - . 5, - . 6, - . 4, - . 5, - . 1 - .", BEAT, -2, 0.75f);
            w.broken("Harp", "1 4 1 5 6 4 5 1", WALTZ, "3.....", HALF, 1, 0.55f);
            w.hit("Shaker", SHAKER, "x.oox.", HALF);
            w.begin("Tune", 8);
            w.tune("Flute", "3 - 4 5 - 3 6 - 5 4 - - 5 - 3 1 - 3 2 - - - . . 1' - 7 6 - 5 6 - 5 4 - 6 5 - 4 2 - 7, 1 - - - . .", HALF, 0, 0.75f);
            w.tune("Clarinet", "1 - - - - - 1 - - 2 - - 3 - - - - - 7, - - - - - 3 - - 1 - - 4 - - 1 - - 2 - - 5, - - 5, - - - . .", HALF, 0, 0.55f);
            w.begin("Evening", 8);
            w.tune("Flute", "6 - - - 5 3 4 - - - 3 4 5 - - - 3 1 2 - - - . . 6 - - - 1' 6 5 - - - 3 5 4 - 3 2 - 3 1 - - - . .", HALF, 0, 0.65f);
            w.put("Strumming", 0, 16, 0);
            w.put("Tune", 0, 8, 1);
            w.put("Evening", 8, 8, 1);
            w.part("Day", 0, 8);
            w.part("Evening", 8, 8);
            return finish(w, 1.3f);
        }

        music::Song makeBattle()
        {
            Writer w(148.0f, {}, "E minor", 64);
            w.play("Big Drums", "big drums", 0.9f, 0.0f, 0.2f);
            w.play("Drums", "drums", 0.7f, 0.0f, 0.08f, 0.35f);
            w.play("Low Strings", "short strings", 0.95f, -0.25f, 0.15f);
            w.play("Bass", "synth bass", 0.6f, 0.0f, 0.0f, 0.35f);
            w.play("Strings", "strings", 0.7f, 0.2f, 0.3f);
            w.play("Brass", "brass", 0.75f, 0.1f, 0.3f, 0.55f);
            w.play("Choir", "choir", 0.6f, 0.0f, 0.45f, 0.8f);
            w.begin("Drums", 2);
            w.hit("Big Drums", KICK, "X.....X.....X...X.....X...X.X.x.", QUICK);
            w.hit("Big Drums", LOW_TOM, "....x.....x...x.....x.....x..xxx", QUICK);
            w.hit("Drums", KICK, "X.x.....X.x.....", QUICK);
            w.hit("Drums", SNARE, "....X.......X...", QUICK);
            w.hit("Drums", RIDE, "x.x.", QUICK);
            w.begin("Drive", 4);
            w.tune("Low Strings", "1 1 1' 1 1 1' 1 1 7, 7, 7 7, 7, 7 7, 7, 6, 6, 6 6, 6, 6 6, 6, 5, 5, 5 5, 5, 5 7, 7,", HALF, -2, 0.9f);
            w.tune("Bass", "1 1 1 1 1 1 1 1 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 7, 7,", HALF, -2, 0.85f);
            w.begin("Danger", 8);
            w.tune("Strings", "5 - - - 5 4 3 4 5 - - - - - 2 3 4 - - - 4 3 2 3 2 - - - - - . . 5 - - - 5 6 7 6 5 - - - 7 - 5 - 6 - - - 1' - 6 - 7 - - - - - - -", HALF, 0, 0.8f);
            w.tune("Brass", "1 - . 1 1 - 3 - 7, - . 7, 7, - 2 - 6, - . 6, 6, - 1 - 7, - 2 - 4 - 2 - 1 - . 1 1 - 3 - 7, - . 7, 2 - 5 - 6 - . 6 4 - 6 - 7 - 7 7 7 - - -", HALF, 0, 0.85f);
            w.chords("Choir", "1 7, 6, 5, 1 7, 4 5", BAR, 0, music::ChordKind::THREE, 0.7f);
            w.begin("Last Stand", 4);
            w.tune("Brass", "1' - - 7 1' - 3' - 2' - - 1' 7 - 5 - 6 - - 5 6 - 1' - 7 - 1' - 2' - - -", HALF, 0, 0.95f);
            w.tune("Strings", "3' - 3' - 3' - 3' - 2' - 2' - 2' - 2' - 1' - 1' - 1' - 1' - 7 - 7 - 2' - 2' -", HALF, 0, 0.8f);
            w.chords("Choir", "1 7, 6, 5,", BAR, 0, music::ChordKind::THREE, 0.85f);
            w.begin("Over", 2);
            w.tune("Strings", "1 - - - - - - -", BEAT, -1, 0.8f);
            w.tune("Brass", "1 - - - - - . .", BEAT, 0, 0.8f);
            w.hit("Big Drums", KICK, "X.......", BEAT);
            w.put("Drums", 0, 12, 0);
            w.put("Drive", 0, 12, 1);
            w.put("Danger", 0, 8, 2);
            w.put("Last Stand", 8, 4, 2);
            w.put("Over", 12, 2, 0);
            w.part("Fight", 0, 8);
            w.part("Last Stand", 8, 4);
            w.part("Over", 12, 2, music::Next::STOP);
            return finish(w, 0.5f);
        }

        music::Song makeChip()
        {
            Writer w(150.0f, {}, "C major", 60);
            w.play("Drums", "drum machine", 0.55f, 0.0f, 0.0f);
            w.play("Bass", "soft chip", 0.8f, 0.0f, 0.0f);
            w.play("Tune", "chip", 0.75f, -0.1f, 0.08f);
            w.play("Second", "chip", 0.45f, 0.3f, 0.08f, 0.35f);
            w.begin("Beat", 1);
            w.hit("Drums", KICK, "X.....X.X.......", QUICK);
            w.hit("Drums", SNARE, "....X.......X...", QUICK);
            w.hit("Drums", HAT, "x.x.", QUICK);
            w.begin("Bass", 4);
            w.tune("Bass", "1 1' 1 1' 1 1' 1 1' 6, 6 6, 6 6, 6 6, 6 4, 4 4, 4 4, 4 4, 4 5, 5 5, 5 5, 5 7, 7", HALF, -1, 0.9f);
            w.begin("Tune", 8);
            w.tune("Tune", "5 - 3 5 1' - 7 1' 6 - 3 6 1' - 6 - 6 - 4 6 1' - 6 - 5 - 7 - 2' - - - 3' - 2' 1' 5 - 1' - 1' - 7 6 3 - 6 - 4 5 6 1' 6 - 4 - 5 4 3 2 1 - . .", HALF, 0, 0.8f);
            w.broken("Second", "1 6, 4, 5, 1 6, 4, 5,", BAR, "1231", QUICK, 1, 0.5f);
            w.begin("Boss", 4);
            w.tune("Tune", "6 . 6 5 6 . 1' . 6 . 6 5 4 . 3 . 4 . 4 3 4 . 6 . 5 . 5 6 7 . 2' .", HALF, 0, 0.9f);
            w.broken("Second", "6, 6, 4, 5,", BAR, "1323", QUICK, 1, 0.6f);
            w.tune("Bass", "6, 6, . 6, 6, 6, . 6, 6, 6, . 6, 6, 6, . 6, 4, 4, . 4, 4, 4, . 4, 5, 5, . 5, 5, 5, 7, 7,", HALF, -1, 0.95f);
            w.begin("Game Over", 2);
            w.tune("Tune", "5 - 4 - 3 - 2 - 1 - - - . . . .", HALF, 0, 0.8f);
            w.tune("Bass", "1 - 7, - 6, - 5, - 1 - - - . . . .", HALF, -1, 0.8f);
            w.put("Beat", 0, 12, 0);
            w.put("Bass", 0, 8, 1);
            w.put("Tune", 0, 8, 2);
            w.put("Boss", 8, 4, 1);
            w.put("Game Over", 12, 2, 0);
            w.part("Level", 0, 8);
            w.part("Boss", 8, 4);
            w.part("Game Over", 12, 2, music::Next::STOP);
            return finish(w, 0.8f);
        }

        music::Song makeLofi()
        {
            Writer w(78.0f, {}, "A minor", 57);
            w.song.swing = { 0.55f, QUICK };
            w.play("Drums", "drum machine", 0.75f, 0.0f, 0.06f);
            w.play("Bass", "deep bass", 0.85f, 0.0f, 0.0f);
            w.play("Keys", "electric piano", 0.8f, -0.1f, 0.25f);
            w.play("Vibes", "vibraphone", 0.5f, 0.3f, 0.4f, 0.4f);
            w.play("Guitar", "guitar", 0.4f, -0.4f, 0.3f, 0.7f);
            w.begin("Beat", 2);
            w.hit("Drums", KICK, "X......xx.X.....X......x..X..x..", QUICK);
            w.hit("Drums", SNARE, "....X.......X..o", QUICK);
            w.hit("Drums", HAT, "x.xox.x.x.x.xox.", QUICK);
            w.begin("Chords", 4);
            w.chords("Keys", "4 . 7, . 3 . 6, .", BEAT * 2, 0, music::ChordKind::FOUR, 0.6f);
            w.tune("Bass", "4, - - . 4, - 7, . 7, - - . 7, - 3, . 3, - - . 3, - 6, . 6, - - . 6, - 1 .", HALF, -1, 0.85f);
            w.begin("Humming", 8);
            w.tune("Vibes", "1' - . 7 5 - - - 4 - . 5 7 - - - 5 - . 3 2 - 3 - 1 - - - . . . . 1' - . 2' 3' - 1' - 7 - . 5 4 - - - 5 - 7 - 5 - 3 - 3 - - - . . . .", HALF, 0, 0.6f);
            w.tune("Guitar", ". . . . . . 6 7 . . . . . . 4 5 . . . . . . 3 2 . . . . 1 3 5 - . . . . . . 6 7 . . . . . . 4 5 . . . . . . 3 2 . . . . 6 5 3 -", HALF, 0, 0.55f);
            w.put("Beat", 0, 8, 0);
            w.put("Chords", 0, 8, 1);
            w.put("Humming", 0, 8, 2);
            w.part("Home", 0, 8);
            return finish(w, 0.68f);
        }

        music::Song makeSpooky()
        {
            Writer w(84.0f, {}, "D dark minor", 62);
            w.play("Music Box", "music box", 0.75f, 0.2f, 0.5f);
            w.play("Pad", "pad", 0.55f, 0.0f, 0.4f);
            w.play("Cello", "cello", 0.75f, -0.3f, 0.35f, 0.25f);
            w.play("Bells", "bells", 0.5f, 0.1f, 0.55f, 0.45f);
            w.play("Heart", "big drums", 0.8f, 0.0f, 0.15f, 0.7f);
            w.begin("Creeping", 4);
            w.tune("Music Box", "5 3 1 3 5 3 1 3 6 4 1 4 6 4 1 4 5 2 7, 2 5 2 7, 2 5 3 1 3 7 5 3 1", HALF, 1, 0.65f);
            w.chords("Pad", "1 4 5 1", BAR, -1, music::ChordKind::THREE, 0.6f);
            w.tune("Cello", "1 - - 2 3 - - - 4 - - 3 1 - - - 2 - - 4 2 - 7, - 1 - - - - - - -", HALF, -1, 0.75f);
            w.hit("Bells", 50, "X...............................", HALF);
            w.hit("Heart", KICK, "X.x.............X.x.............", QUICK);
            w.begin("Found You", 2);
            w.tune("Cello", "1 2 1 2 1 2 1 2 1 2 1 2 1 2 3 4", HALF, -1, 0.9f);
            w.tune("Music Box", "1' 1' 7 7 1' 1' 7 7 1' 1' 7 7 6 6 5 5", HALF, 1, 0.8f);
            w.hit("Heart", KICK, "X.x.X.x.", QUICK);
            w.chords("Pad", "1 5", BAR, -1, music::ChordKind::THREE, 0.75f);
            w.put("Creeping", 0, 8, 0);
            w.put("Found You", 8, 4, 0);
            w.part("Creeping", 0, 8);
            w.part("Found You", 8, 4);
            return finish(w, 0.72f);
        }

        music::Song makeSpace()
        {
            Writer w(72.0f, {}, "C lydian", 60);
            w.play("Pad", "pad", 0.7f, 0.0f, 0.45f);
            w.play("Deep", "deep bass", 0.7f, 0.0f, 0.1f);
            w.play("Vibes", "vibraphone", 0.55f, 0.35f, 0.55f);
            w.play("Harp", "harp", 0.45f, -0.35f, 0.5f, 0.3f);
            w.play("Choir", "choir", 0.45f, 0.0f, 0.5f, 0.6f);
            w.begin("Drifting", 8);
            w.chords("Pad", "1 2 6, 5, 1 2 3 2", BAR, -1, music::ChordKind::FOUR, 0.55f);
            w.tune("Deep", "1 1 6, 5, 1 1 3, 2,", BAR, -2, 0.7f);
            w.tune("Vibes", "5 . . 4 . . 3 . . . . . 4 . 6 . 3 . . . 1 . . . 2 . . . . . . . 5 . . 7 . . 1' . . . . . 6 . 4 . 3 . . 5 . . 7 . . . . . 6 . . .", HALF, 1, 0.55f);
            w.broken("Harp", "1 2 6, 5, 1 2 3 2", BAR, "1.2.3.4.", QUICK, 0, 0.45f);
            w.tune("Choir", "5 - - - 6 - - - 5 - - - 4 - - - 3 - - - 4 - - - 7 - - - 6 - - -", BEAT, 0, 0.55f);
            w.put("Drifting", 0, 8, 0);
            w.part("Drifting", 0, 8);
            return finish(w, 1.4f);
        }

        music::Song makeDance()
        {
            Writer w(126.0f, {}, "A minor", 57);
            w.play("Drums", "drum machine", 0.8f, 0.0f, 0.03f);
            w.play("Bass", "synth bass", 0.75f, 0.0f, 0.0f);
            w.play("Stabs", "stab", 0.6f, 0.0f, 0.25f, 0.25f);
            w.play("Lead", "lead", 0.55f, 0.05f, 0.3f, 0.55f);
            w.play("Pad", "pad", 0.45f, 0.0f, 0.35f);
            w.begin("Beat", 2);
            w.hit("Drums", KICK, "X...", QUICK);
            w.hit("Drums", CLAP, "....X.......X...", QUICK);
            w.hit("Drums", OPEN_HAT, "..x.", QUICK);
            w.hit("Drums", HAT, "x.oxx.ox", QUICK);
            w.begin("Groove", 4);
            w.tune("Bass", ". . 1 1 . . 1 1 . . 1 1 . . 1 3 . . 6, 6, . . 6, 6, . . 6, 6, . . 6, 1 . . 3, 3, . . 3, 3, . . 3, 3, . . 3, 5, . . 7, 7, . . 7, 7, . . 7, 7, . . 7, 7,", QUICK, -2, 0.9f);
            w.chords("Pad", "1 6, 3 7,", BAR, 0, music::ChordKind::THREE, 0.55f);
            w.chords("Stabs", "1 . . 1 . . 1 . 6, . . 6, . . 6, . 3 . . 3 . . 3 . 7, . . 7, . . 7, .", HALF, 0, music::ChordKind::THREE, 0.75f);
            w.begin("Hook", 4);
            w.tune("Lead", "5 - 3 5 - 1' 7 - 5 - 4 3 - 1 3 - 5 - 3 5 - 7 5 - 4 - 2 4 - 5 - -", HALF, 1, 0.75f);
            w.begin("Breath", 4);
            w.chords("Pad", "4 1 6, 7,", BAR, 0, music::ChordKind::FOUR, 0.6f);
            w.broken("Lead", "4 1 6, 7,", BAR, "1234", QUICK, 0, 0.45f);
            w.put("Beat", 0, 8, 0);
            w.put("Groove", 0, 8, 1);
            w.put("Hook", 0, 8, 2);
            w.put("Breath", 8, 4, 1);
            w.part("Dance", 0, 8);
            w.part("Breath", 8, 4);
            return finish(w, 0.8f);
        }

        music::Song makeTavern()
        {
            Writer w(116.0f, { 2, 3 }, "D mixolydian", 62);
            w.play("Hand Drums", "drums", 0.7f, 0.1f, 0.12f);
            w.play("Bass", "bass", 0.75f, 0.0f, 0.03f);
            w.play("Guitar", "guitar", 0.7f, -0.3f);
            w.play("Violin", "violin", 0.7f, 0.2f, 0.25f);
            w.play("Pipes", "pan pipes", 0.5f, 0.35f, 0.3f, 0.5f);
            w.begin("Stomp", 2);
            w.hit("Hand Drums", LOW_HAND, "X..x..X..x.x", THIRD);
            w.hit("Hand Drums", HIGH_HAND, "..xo.x..xo..", THIRD);
            w.hit("Hand Drums", TAMBOURINE, "...x..", THIRD);
            w.begin("Strumming", 8);
            w.broken("Guitar", "1 1 7, 7, 1 1 7, 1", BEAT * 2, "132132", THIRD, -1, 0.65f);
            w.tune("Bass", "1 5, 1 5, 7, 4, 7, 4, 1 5, 1 5, 7, 4, 1 1", BEAT, -2, 0.85f);
            w.begin("Reel", 8);
            w.tune("Violin", "1 2 3 5 3 5 6 5 3 5 3 1 7, 1 2 4 2 4 5 4 2 4 2 7, 1 2 3 5 3 5 1' 7 6 5 3 1 2 4 3 2 1 7, 1 - - 1 - -", THIRD, 0, 0.8f);
            w.tune("Pipes", "5 - - 5 - - 1' - - 1' - - 4 - - 4 - - 2 - - 4 - - 5 - - 5 - - 1' - - 6 - - 4 - - 2 - - 3 - - 3 - -", THIRD, 0, 0.6f);
            w.put("Stomp", 0, 8, 0);
            w.put("Strumming", 0, 8, 1);
            w.put("Reel", 0, 8, 2);
            w.part("Dancing", 0, 8);
            return finish(w, 1.35f);
        }
    }

    std::span<const StarterSong> listStarterSongs()
    {
        static const std::array<StarterSong, 9> SONGS = { {
            { "adventure", "Adventure", "Horns and strings, for setting off somewhere", "Walk, Fight, Won", makeAdventure },
            { "village", "Village", "A gentle waltz with a guitar and a flute", "Day, Evening", makeVillage },
            { "battle", "Battle", "Big drums and brass, faster than a heart", "Fight, Last Stand, Over", makeBattle },
            { "chip", "Old Console", "Beeps, as from a cartridge", "Level, Boss, Game Over", makeChip },
            { "lofi", "Lo-Fi", "Slow and warm, for a rainy day at home", "Home", makeLofi },
            { "spooky", "Spooky", "A music box in an empty house", "Creeping, Found You", makeSpooky },
            { "space", "Space", "Hardly moving, for looking out of a window", "Drifting", makeSpace },
            { "dance", "Dance", "Straight on, for racing or a club", "Dance, Breath", makeDance },
            { "tavern", "Tavern", "A jig with a violin and hand drums", "Dancing", makeTavern },
        } };
        CORE_ASSERT(SONGS.back().make != nullptr);
        return SONGS;
    }

    const StarterSong* findStarterSong(const std::string& name)
    {
        const std::span<const StarterSong> songs = listStarterSongs();
        const auto it = std::find_if(songs.begin(), songs.end(), [&name](const StarterSong& each) { return each.name == name || each.pLabel == name; });
        CORE_ASSERT(!songs.empty());
        return it != songs.end() ? &*it : nullptr;
    }
}
