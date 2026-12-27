#include "music/Midi.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <string_view>
#include <utility>

#include <core/Assert.h>

#include "music/Harmony.h"
#include "music/Score.h"
#include "music/Sounds.h"

namespace music
{
    namespace
    {
        constexpr int DRUM_CHANNEL = 9;
        constexpr std::uint32_t RESOLUTION = 480; // Ticks in a quarter that files are written with

        // The nearest of ours to each eight of the standard's sounds, then those that differ from their eight
        constexpr std::array<const char*, 16> FAMILIES = { "piano", "vibraphone", "organ", "guitar", "bass", "strings", "strings", "brass", "clarinet", "flute", "lead", "pad", "pad", "steel drum", "steel drum", "chip" };
        constexpr std::array<std::pair<int, const char*>, 40> PROGRAMS = { {
            { 0, "piano" }, { 4, "electric piano" }, { 5, "electric piano" }, { 6, "harpsichord" }, { 7, "harpsichord" }, { 9, "glockenspiel" }, { 8, "music box" }, { 10, "music box" },
            { 11, "vibraphone" }, { 12, "marimba" }, { 13, "marimba" }, { 14, "bells" }, { 16, "organ" }, { 24, "guitar" }, { 29, "electric guitar" }, { 26, "electric guitar" }, { 27, "electric guitar" }, { 28, "electric guitar" }, { 30, "electric guitar" },
            { 32, "bass" }, { 38, "synth bass" }, { 39, "deep bass" }, { 40, "violin" }, { 42, "cello" }, { 43, "cello" }, { 45, "short strings" }, { 46, "harp" }, { 47, "big drums" },
            { 48, "strings" }, { 52, "choir" }, { 53, "choir" }, { 54, "choir" }, { 55, "stab" }, { 60, "horns" }, { 61, "brass" }, { 71, "clarinet" }, { 73, "flute" }, { 75, "pan pipes" }, { 80, "chip" }, { 81, "lead" },
        } };

        std::string findSoundFor(int program)
        {
            const auto it = std::find_if(PROGRAMS.begin(), PROGRAMS.end(), [program](const std::pair<int, const char*>& each) { return each.first == program; });
            CORE_ASSERT(program >= 0 && program < 128);
            return it != PROGRAMS.end() ? it->second : FAMILIES[(std::size_t)(program / 8) % FAMILIES.size()];
        }

        int findProgramFor(const std::string& sound)
        {
            const auto it = std::find_if(PROGRAMS.begin(), PROGRAMS.end(), [&sound](const std::pair<int, const char*>& each) { return sound == each.second; });
            const auto family = std::find_if(FAMILIES.begin(), FAMILIES.end(), [&sound](const char* pEach) { return sound == pEach; });
            CORE_ASSERT(!sound.empty());
            return it != PROGRAMS.end() ? it->first : family != FAMILIES.end() ? (int)(family - FAMILIES.begin()) * 8 : 0;
        }

        // Never past the end, where everything reads as 0
        class Bytes
        {
        public:
            explicit Bytes(std::span<const std::uint8_t> bytes) : mBytes(bytes) {}

            [[nodiscard]] bool isAtEnd() const { return mAt >= mBytes.size(); }
            std::uint8_t next()
            {
                const std::uint8_t byte = isAtEnd() ? 0 : mBytes[mAt];
                mAt = std::min(mAt + 1, mBytes.size());
                return byte;
            }

            std::uint32_t whole(int count)
            {
                std::uint32_t value = 0;
                CORE_ASSERT(count >= 1 && count <= 4);
                for (int i = 0; i < count; i++)
                {
                    value = value << 8 | next();
                }
                return value;
            }

            // As many bytes as it takes, seven bits in each
            std::uint32_t count()
            {
                std::uint32_t value = 0;
                for (int i = 0; i < 4; i++)
                {
                    const std::uint8_t byte = next();
                    value = value << 7 | (byte & 0x7Fu);
                    if (byte < 0x80)
                    {
                        break;
                    }
                }
                CORE_ASSERT(value < 1u << 28);
                return value;
            }

            std::span<const std::uint8_t> take(std::uint32_t count)
            {
                const std::size_t given = std::min<std::size_t>(count, mBytes.size() - mAt);
                const std::span<const std::uint8_t> taken = mBytes.subspan(mAt, given);
                mAt += given;
                CORE_ASSERT(mAt <= mBytes.size());
                return taken;
            }

        private:
            std::span<const std::uint8_t> mBytes;
            std::size_t mAt = 0;
        };

        struct Played
        {
            std::uint32_t at = 0;
            std::uint32_t length = 0;
            int key = 60;
            float loud = 0.8f;
        };

        struct Pedal
        {
            std::uint32_t at = 0;
            bool isDown = false;
        };

        struct Voice
        {
            std::string name;
            int program = 0;
            float volume = 0.8f;
            float side = 0.0f;
            std::vector<Played> played;
            std::vector<Pedal> pedals; // Each time it was pressed or let go, in order
        };

        struct File
        {
            std::map<std::pair<int, int>, Voice> voices; // By track and channel
            int tempos = 0;
            int meters = 0;
            float tempo = 120.0f; // Quarters a minute
            int beats = 4;
            int unit = 4;
        };

        void readAbout(Bytes& bytes, File& file, std::string& trackName)
        {
            const std::uint8_t kind = bytes.next();
            const std::uint32_t size = bytes.count();
            Bytes about(bytes.take(size));
            if (kind == 0x03)
            {
                const std::span<const std::uint8_t> name = about.take(size);
                trackName.clear();
                std::for_each(name.begin(), name.end(), [&trackName](std::uint8_t letter) { letter >= 32 && letter < 127 ? trackName.push_back((char)letter) : void(); });
            }
            else if (kind == 0x51 && size == 3)
            {
                const std::uint32_t each = std::max(about.whole(3), 1u);
                file.tempo = file.tempos == 0 ? 60000000.0f / (float)each : file.tempo;
                file.tempos++;
            }
            else if (kind == 0x58 && size >= 2)
            {
                const int beats = about.next();
                const int unit = 1 << std::min<int>(about.next(), 5);
                file.beats = file.meters == 0 ? std::max(beats, 1) : file.beats;
                file.unit = file.meters == 0 ? unit : file.unit;
                file.meters++;
            }
            CORE_ASSERT(file.tempo > 0.0f);
            CORE_ASSERT(file.beats > 0);
        }

        // Notes that are let go while the pedal is down ring on until it's up, or until they're played again
        void holdByPedal(Voice& voice, std::uint32_t end)
        {
            const std::vector<Pedal>& pedals = voice.pedals;
            std::map<int, std::uint32_t> next; // When each key is played again
            std::stable_sort(voice.played.begin(), voice.played.end(), [](const Played& a, const Played& b) { return a.at < b.at; });
            for (std::size_t i = voice.played.size(); i-- > 0;)
            {
                Played& played = voice.played[i];
                const std::uint32_t off = played.at + played.length;
                const auto it = std::upper_bound(pedals.begin(), pedals.end(), off, [](std::uint32_t at, const Pedal& pedal) { return at < pedal.at; });
                if (it != pedals.begin() && std::prev(it)->isDown)
                {
                    const std::ptrdiff_t held = std::find_if(it, pedals.end(), [](const Pedal& pedal) { return !pedal.isDown; }) - pedals.begin();
                    const std::uint32_t up = held < (std::ptrdiff_t)pedals.size() ? pedals[(std::size_t)held].at : end;
                    const std::uint32_t again = next.contains(played.key) ? next[played.key] : end;
                    played.length = std::max(std::min(up, again), off) - played.at;
                }
                next[played.key] = played.at;
                CORE_ASSERT(played.length > 0);
            }
            CORE_ASSERT(next.size() <= 128);
        }

        void readTrack(Bytes bytes, int track, File& file)
        {
            struct Held
            {
                std::uint32_t at = 0;
                float loud = -1.0f; // Below 0 when it isn't
            };
            std::vector<Held> held((std::size_t)16 * 128);
            std::string name;
            std::uint32_t at = 0;
            std::uint8_t status = 0;
            // Bounded: every event takes at least a byte
            while (!bytes.isAtEnd())
            {
                at += bytes.count();
                std::uint8_t first = bytes.next();
                if (first == 0xFF)
                {
                    readAbout(bytes, file, name);
                    continue;
                }
                if (first == 0xF0 || first == 0xF7)
                {
                    bytes.take(bytes.count());
                    continue;
                }
                const bool isStatus = first >= 0x80;
                status = isStatus ? first : status;
                first = isStatus ? bytes.next() : first;
                const int kind = status >> 4;
                const int channel = status & 0xF;
                const int second = kind == 0xC || kind == 0xD ? 0 : bytes.next() & 0x7F;
                const int key = first & 0x7F;
                Voice& voice = file.voices[{ track, channel }];
                voice.program = kind == 0xC ? key : voice.program;
                voice.volume = kind == 0xB && key == 7 ? (float)second / 127.0f : voice.volume;
                voice.side = kind == 0xB && key == 10 ? std::clamp(((float)second - 64.0f) / 63.0f, -1.0f, 1.0f) : voice.side;
                kind == 0xB && key == 64 ? voice.pedals.push_back({ at, second >= 64 }) : void();
                if (kind != 0x8 && kind != 0x9)
                {
                    continue;
                }
                Held& now = held[(std::size_t)channel * 128 + (std::size_t)key];
                now.loud >= 0.0f ? voice.played.push_back({ now.at, std::max(at - now.at, 1u), key, now.loud }) : void();
                now = kind == 0x9 && second > 0 ? Held{ at, (float)second / 127.0f } : Held{};
            }
            for (std::pair<const std::pair<int, int>, Voice>& each : file.voices)
            {
                each.second.name = each.first.first == track ? name : each.second.name;
                each.first.first == track && !each.second.pedals.empty() ? holdByPedal(each.second, at) : void();
                CORE_ASSERT(each.first.second >= 0 && each.first.second < 16);
            }
            CORE_ASSERT(bytes.isAtEnd());
        }

        // How long our beat is in quarters: a jig's is three eighths long
        float setMeter(const File& file, Song& song)
        {
            const bool isJig = file.unit == 8 && file.beats % 3 == 0;
            const int beats = isJig ? file.beats / 3 : file.unit == 2 ? file.beats * 2 : file.beats;
            const float quarters = isJig ? 1.5f : file.unit == 8 ? 0.5f : file.unit == 16 ? 0.25f : 1.0f;
            song.meter = { std::clamp(beats, 1, Meter::MOST_BEATS), isJig ? 3 : 2 };
            song.tempo = std::clamp(file.tempo / quarters, Song::SLOWEST, Song::FASTEST);
            CORE_ASSERT(quarters > 0.0f);
            CORE_ASSERT(song.meter.beats > 0);
            return quarters;
        }

        // Some bars at a time, where the same ones again are only another block
        void addPatterns(Song& song, int instrument, const std::vector<Note>& notes)
        {
            constexpr int CHUNK = 4; // Bars
            const int bar = song.meter.getBar();
            int last = 0;
            std::for_each(notes.begin(), notes.end(), [&last](const Note& note) { last = std::max(last, note.getEnd()); });
            const int bars = std::min((last + bar - 1) / bar, Song::MOST_BARS);
            const std::string name = song.instruments[(std::size_t)instrument].name;
            const std::size_t first = song.patterns.size();
            CORE_ASSERT(bar > 0);
            for (int from = 0; from < bars;)
            {
                int to = from + CHUNK;
                const auto isCut = [&to, from, bar](const Note& note) { return note.start >= from * bar && note.start < to * bar && note.getEnd() > to * bar + BEAT / 8; };
                // Bounded: it grows until the end of the song at most
                while (to < bars && std::any_of(notes.begin(), notes.end(), isCut))
                {
                    to += CHUNK;
                }
                Pattern pattern{ .name = name + (song.patterns.size() > first ? " " + std::to_string(song.patterns.size() - first + 1) : ""), .bars = std::min(to, bars) - from };
                for (Note note : notes)
                {
                    const bool isIn = note.start >= from * bar && note.start < to * bar;
                    note.start -= from * bar;
                    isIn ? pattern.notes.push_back(note) : void();
                }
                const auto same = std::find_if(song.patterns.begin() + (std::ptrdiff_t)first, song.patterns.end(), [&pattern](const Pattern& each) { return each.bars == pattern.bars && each.notes == pattern.notes; });
                const int which = (int)(same - song.patterns.begin());
                if (!pattern.notes.empty())
                {
                    song.blocks.push_back({ .pattern = which, .bar = from, .bars = pattern.bars, .row = instrument });
                    same == song.patterns.end() ? song.patterns.push_back(std::move(pattern)) : void();
                }
                from = to;
            }
            CORE_ASSERT(song.patterns.size() >= first);
        }

        void putCount(std::vector<std::uint8_t>& bytes, std::uint32_t value)
        {
            CORE_ASSERT(value < 1u << 28);
            for (int shift = 21; shift > 0; shift -= 7)
            {
                value >> shift != 0 ? bytes.push_back((std::uint8_t)(0x80 | (value >> shift & 0x7F))) : void();
            }
            bytes.push_back((std::uint8_t)(value & 0x7F));
        }

        void putWhole(std::vector<std::uint8_t>& bytes, std::uint32_t value, int count)
        {
            CORE_ASSERT(count >= 1 && count <= 4);
            for (int i = count - 1; i >= 0; i--)
            {
                bytes.push_back((std::uint8_t)(value >> (i * 8)));
            }
        }

        void putTrack(std::vector<std::uint8_t>& bytes, std::vector<std::uint8_t> track)
        {
            constexpr std::string_view MARK = "MTrk";
            track.insert(track.end(), { 0x00, 0xFF, 0x2F, 0x00 });
            bytes.insert(bytes.end(), MARK.begin(), MARK.end());
            putWhole(bytes, (std::uint32_t)track.size(), 4);
            bytes.insert(bytes.end(), track.begin(), track.end());
            CORE_ASSERT(track.size() >= 4);
        }

        void putText(std::vector<std::uint8_t>& bytes, const std::string& name)
        {
            CORE_ASSERT(name.size() < 1000);
            bytes.insert(bytes.end(), { 0x00, 0xFF, 0x03 });
            putCount(bytes, (std::uint32_t)name.size());
            bytes.insert(bytes.end(), name.begin(), name.end());
        }

        // One instrument's notes, with both the start and the end of each in order
        std::vector<std::uint8_t> writeTrack(const Song& song, const Score& score, int instrument, int channel, double scale)
        {
            struct Change
            {
                std::uint32_t at;
                std::uint8_t loud; // 0 lets go
                std::uint8_t key;
            };
            const Instrument& about = song.instruments[(std::size_t)instrument];
            std::vector<Change> changes;
            changes.reserve(score.events.size() * 2);
            for (const Score::Event& event : score.events)
            {
                if (event.instrument == instrument)
                {
                    changes.push_back({ (std::uint32_t)std::lround(event.tick * scale), (std::uint8_t)std::clamp((int)std::lround(event.loud * 127.0f), 1, 127), (std::uint8_t)event.key });
                    changes.push_back({ (std::uint32_t)std::lround((event.tick + event.length) * scale), 0, (std::uint8_t)event.key });
                }
            }
            std::stable_sort(changes.begin(), changes.end(), [](const Change& a, const Change& b) { return a.at != b.at ? a.at < b.at : a.loud == 0 && b.loud != 0; });
            std::vector<std::uint8_t> track;
            putText(track, about.name);
            const std::uint8_t which = (std::uint8_t)channel;
            track.insert(track.end(), { 0x00, (std::uint8_t)(0xC0 | which), (std::uint8_t)(channel == DRUM_CHANNEL ? 0 : findProgramFor(about.sound)) });
            track.insert(track.end(), { 0x00, (std::uint8_t)(0xB0 | which), 7, (std::uint8_t)std::clamp((int)std::lround(about.volume * 127.0f), 0, 127) });
            track.insert(track.end(), { 0x00, (std::uint8_t)(0xB0 | which), 10, (std::uint8_t)std::clamp((int)std::lround(64.0f + about.side * 63.0f), 0, 127) });
            std::uint32_t at = 0;
            for (const Change& change : changes)
            {
                CORE_ASSERT(change.at >= at);
                putCount(track, change.at - at);
                track.insert(track.end(), { (std::uint8_t)((change.loud > 0 ? 0x90 : 0x80) | which), change.key, change.loud });
                at = change.at;
            }
            CORE_ASSERT(channel >= 0 && channel < 16);
            return track;
        }

        // As an instrument with its patterns, and gives its notes
        std::vector<Note> addVoice(const Voice& voice, bool isDrums, double scale, Song& song)
        {
            Instrument instrument{ .name = voice.name.empty() ? "Instrument" : voice.name, .sound = isDrums ? "drums" : findSoundFor(voice.program), .volume = voice.volume, .side = voice.side };
            const std::string plain = instrument.name;
            // Bounded: there are only so many instruments to be called the same
            for (int i = 2; std::any_of(song.instruments.begin(), song.instruments.end(), [&instrument](const Instrument& each) { return each.name == instrument.name; }); i++)
            {
                instrument.name = plain + " " + std::to_string(i);
            }
            const int number = (int)song.instruments.size();
            std::vector<Note> notes;
            notes.reserve(voice.played.size());
            for (const Played& played : voice.played)
            {
                notes.push_back({ .start = (int)std::lround(played.at * scale), .length = std::max((int)std::lround(played.length * scale), 1), .key = played.key, .loud = played.loud, .instrument = number });
            }
            std::stable_sort(notes.begin(), notes.end(), [](const Note& a, const Note& b) { return a.start != b.start ? a.start < b.start : a.key < b.key; });
            song.instruments.push_back(std::move(instrument));
            addPatterns(song, number, notes);
            CORE_ASSERT(scale > 0.0);
            CORE_ASSERT(!notes.empty());
            return notes;
        }
    }

    core::Result<MidiSong> readMidi(std::span<const std::uint8_t> bytes)
    {
        constexpr std::uint32_t HEAD = 0x4D546864; // "MThd"
        constexpr std::uint32_t TRACK = 0x4D54726B; // "MTrk"
        Bytes all(bytes);
        if (all.whole(4) != HEAD)
        {
            return core::Result<MidiSong>::failure("it isn't a MIDI file");
        }
        Bytes head(all.take(all.whole(4)));
        head.whole(2);
        head.whole(2);
        const std::uint32_t division = head.whole(2);
        if (division == 0 || (division & 0x8000) != 0)
        {
            return core::Result<MidiSong>::failure("it's timed by film frames instead of beats, which can't be read");
        }
        File file;
        // Bounded: every piece takes at least eight bytes
        for (int track = 0; !all.isAtEnd();)
        {
            const bool isTrack = all.whole(4) == TRACK;
            const Bytes piece(all.take(all.whole(4)));
            isTrack ? readTrack(piece, track++, file) : void();
        }
        MidiSong read;
        Song& song = read.song;
        const double scale = (double)BEAT / division / setMeter(file, song);
        std::vector<Note> tune;
        for (const std::pair<const std::pair<int, int>, Voice>& each : file.voices)
        {
            const bool isDrums = each.first.second == DRUM_CHANNEL;
            const std::vector<Note> notes = each.second.played.empty() ? std::vector<Note>() : addVoice(each.second, isDrums, scale, song);
            isDrums ? void() : (void)tune.insert(tune.end(), notes.begin(), notes.end());
        }
        if (song.instruments.empty())
        {
            return core::Result<MidiSong>::failure("it has no notes in it");
        }
        song.scale = guessScale(tune);
        file.tempos > 1 ? read.notes.push_back("Its speed changes on the way, but only the first speed is kept") : void();
        file.meters > 1 ? read.notes.push_back("Its beats to a bar change on the way, but only the first are kept") : void();
        CORE_ASSERT(!song.patterns.empty());
        CORE_ASSERT(!song.blocks.empty());
        return read;
    }

    std::vector<std::uint8_t> writeMidi(const Song& song)
    {
        constexpr std::string_view MARK = "MThd";
        const std::shared_ptr<const Score> score = prepare(song);
        // A jig's beat is three eighths, which only the standard's own counting can say
        const bool isJig = song.meter.split == 3;
        const double quarters = isJig ? 1.5 : 1.0;
        std::vector<std::uint8_t> bytes(MARK.begin(), MARK.end());
        putWhole(bytes, 6, 4);
        putWhole(bytes, 1, 2);
        putWhole(bytes, (std::uint32_t)song.instruments.size() + 1, 2);
        putWhole(bytes, RESOLUTION, 2);
        std::vector<std::uint8_t> first;
        first.insert(first.end(), { 0x00, 0xFF, 0x51, 0x03 });
        putWhole(first, (std::uint32_t)std::lround(60000000.0 / (song.tempo * quarters)), 3);
        first.insert(first.end(), { 0x00, 0xFF, 0x58, 0x04, (std::uint8_t)(isJig ? song.meter.beats * 3 : song.meter.beats), (std::uint8_t)(isJig ? 3 : 2), 24, 8 });
        putTrack(bytes, std::move(first));
        int next = 0;
        for (std::size_t i = 0; i < song.instruments.size(); i++)
        {
            const SoundKind* pKind = findSound(song.instruments[i].sound);
            const bool isDrums = pKind != nullptr && pKind->isDrums;
            const int channel = isDrums ? DRUM_CHANNEL : next;
            next = isDrums ? next : (next + 1) % 16;
            next += next == DRUM_CHANNEL ? 1 : 0;
            putTrack(bytes, writeTrack(song, *score, (int)i, channel, quarters * RESOLUTION / BEAT));
        }
        CORE_ASSERT(bytes.size() > MARK.size());
        CORE_ASSERT(score != nullptr);
        return bytes;
    }
}
