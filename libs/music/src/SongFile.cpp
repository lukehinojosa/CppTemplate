#include "music/Song.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <string_view>

#include <core/Assert.h>
#include <core/Numbers.h>

#include "music/Harmony.h"

namespace music
{
    using core::Data;

    namespace
    {
        constexpr std::array<const char*, 3> NEXT = { "round", "on", "stop" };

        float readPart(const Data& data, const char* pName, float usual, float low, float high)
        {
            const float value = (float)data.get(pName).getNumber(usual);
            CORE_ASSERT(low <= high);
            return std::isfinite(value) ? std::clamp(value, low, high) : usual;
        }

        int readCount(const Data& data, const char* pName, int usual, int low, int high)
        {
            CORE_ASSERT(low <= high);
            return (int)std::clamp<std::int64_t>(data.get(pName).getWhole(usual), low, high);
        }

        // Only what differs from usual, so files stay short
        void put(Data& data, const char* pName, float value, float usual)
        {
            CORE_ASSERT(std::isfinite(value));
            std::abs(value - usual) > 0.0005f ? data.set(pName, std::round((double)value * 1000.0) / 1000.0) : void();
        }

        // Such as "480 240 C4 80", with how late it was at the end when it was
        std::string writeNote(const Note& note)
        {
            CORE_ASSERT(note.length > 0);
            const std::string late = note.late != 0 ? " " + std::to_string(note.late) : "";
            return std::to_string(note.start) + " " + std::to_string(note.length) + " " + getKeyName(note.key) + " " + std::to_string(std::lround(note.loud * 100.0f)) + late;
        }

        std::optional<Note> readNote(std::string_view text, int instrument)
        {
            std::vector<std::string> words;
            // Bounded: each word takes at least a letter off what's left
            while (!text.empty())
            {
                const std::size_t end = std::min(text.find(' '), text.size());
                end > 0 ? words.push_back(std::string(text.substr(0, end))) : void();
                text.remove_prefix(std::min(end + 1, text.size()));
            }
            if (words.size() < 3)
            {
                return {};
            }
            const std::optional<int> start = core::readWhole(words[0]);
            const std::optional<int> length = core::readWhole(words[1]);
            const int key = findKey(words[2]);
            const int loud = words.size() > 3 ? core::readWhole(words[3]).value_or(80) : 80;
            const int late = words.size() > 4 ? core::readWhole(words[4]).value_or(0) : 0;
            if (!start.has_value() || !length.has_value() || *start < 0 || *length <= 0 || key < 0)
            {
                return {};
            }
            CORE_ASSERT(instrument >= 0);
            return Note{ .start = *start, .length = *length, .key = key, .loud = (float)std::clamp(loud, 0, 100) / 100.0f, .late = std::clamp(late, -BEAT, BEAT), .instrument = instrument };
        }

        Data writeInstrument(const Instrument& instrument)
        {
            const Instrument usual;
            Data data = Data::makeGroup();
            data.set("name", instrument.name);
            data.set("sound", instrument.sound);
            put(data, "volume", instrument.volume, -1.0f);
            put(data, "side", instrument.side, usual.side);
            put(data, "room", instrument.room, usual.room);
            put(data, "bright", instrument.bright, usual.bright);
            put(data, "soft", instrument.soft, usual.soft);
            put(data, "ring", instrument.ring, usual.ring);
            put(data, "from", instrument.from, usual.from);
            instrument.home != usual.home ? data.set("home", getKeyName(instrument.home)) : void();
            instrument.isOff ? data.set("off", true) : void();
            CORE_ASSERT(data.has("volume"));
            return data;
        }

        Instrument readInstrument(const Data& data)
        {
            Instrument read;
            read.name = data.get("name").getText("Instrument");
            read.sound = data.get("sound").getText(read.sound);
            read.volume = readPart(data, "volume", read.volume, 0.0f, 2.0f);
            read.side = readPart(data, "side", 0.0f, -1.0f, 1.0f);
            read.room = readPart(data, "room", read.room, 0.0f, 1.0f);
            read.bright = readPart(data, "bright", 0.0f, -1.0f, 1.0f);
            read.soft = readPart(data, "soft", 0.0f, -1.0f, 1.0f);
            read.ring = readPart(data, "ring", 0.0f, -1.0f, 1.0f);
            read.from = readPart(data, "from", 0.0f, 0.0f, 1.0f);
            const int home = findKey(data.get("home").getText("C4"));
            read.home = home >= 0 ? home : read.home;
            read.isOff = data.get("off").getFlag();
            CORE_ASSERT(!read.sound.empty() || data.has("sound"));
            return read;
        }

        Data writePattern(const Pattern& pattern, const std::vector<Instrument>& instruments)
        {
            Data data = Data::makeGroup();
            data.set("name", pattern.name);
            data.set("bars", pattern.bars);
            put(data, "tight", pattern.tight, 1.0f);
            Data notes = Data::makeGroup();
            for (const Note& note : pattern.notes)
            {
                CORE_ASSERT(note.instrument >= 0 && note.instrument < (int)instruments.size());
                notes[instruments[(std::size_t)note.instrument].name].add(writeNote(note));
            }
            data.set("notes", std::move(notes));
            CORE_ASSERT(data.has("notes"));
            return data;
        }

        core::Result<Pattern> readPattern(const Data& data, const Song& song)
        {
            Pattern read{ .name = data.get("name").getText("Pattern"), .bars = readCount(data, "bars", 1, 1, Song::MOST_BARS), .tight = readPart(data, "tight", 1.0f, 0.0f, 1.0f) };
            const Data& notes = data.get("notes");
            for (std::size_t i = 0; i < notes.getCount(); i++)
            {
                const auto it = std::find_if(song.instruments.begin(), song.instruments.end(), [&notes, i](const Instrument& each) { return each.name == notes.getName(i); });
                if (it == song.instruments.end())
                {
                    return core::Result<Pattern>::failure("\"" + read.name + "\" is played by " + notes.getName(i) + ", which it doesn't have");
                }
                for (std::size_t j = 0; j < notes.at(i).getCount(); j++)
                {
                    const std::optional<Note> note = readNote(notes.at(i).at(j).getText(), (int)(it - song.instruments.begin()));
                    if (!note.has_value())
                    {
                        return core::Result<Pattern>::failure("\"" + read.name + "\" has a note that can't be read: " + notes.at(i).at(j).getText());
                    }
                    read.notes.push_back(*note);
                }
            }
            CORE_ASSERT(read.bars > 0);
            return read;
        }

        void readArrangement(const Data& data, Song& song)
        {
            const Data& blocks = data.get("blocks");
            for (std::size_t i = 0; i < blocks.getCount(); i++)
            {
                const Data& each = blocks.at(i);
                const int pattern = song.findPattern(each.get("pattern").getText());
                const Block block{ pattern, readCount(each, "bar", 1, 1, Song::MOST_BARS) - 1, readCount(each, "bars", 1, 1, Song::MOST_BARS), readCount(each, "row", 1, 1, 100) - 1 };
                pattern >= 0 ? song.blocks.push_back(block) : void();
            }
            const Data& parts = data.get("parts");
            for (std::size_t i = 0; i < parts.getCount(); i++)
            {
                const Data& each = parts.at(i);
                const auto next = std::find(NEXT.begin(), NEXT.end(), each.get("then").getText(NEXT[0]));
                const bool isNamed = next == NEXT.end(); // Another part
                song.parts.push_back({ each.get("name").getText("Part"), readCount(each, "bar", 1, 1, Song::MOST_BARS) - 1, readCount(each, "bars", 4, 1, Song::MOST_BARS), isNamed ? Next::ON : (Next)(next - NEXT.begin()), isNamed ? each.get("then").getText() : "" });
            }
            std::sort(song.parts.begin(), song.parts.end(), [](const Part& a, const Part& b) { return a.bar < b.bar; });
            CORE_ASSERT(song.parts.size() == parts.getCount());
        }
    }

    Data Song::write() const
    {
        Data data = Data::makeGroup();
        put(data, "tempo", tempo, -1.0f);
        data.set("beats", meter.beats);
        meter.split != 2 ? data.set("split", meter.split) : void();
        put(data, "swing", swing.amount, 0.0f);
        swing.amount > 0.0f && swing.step != BEAT / 2 ? data.set("swing_step", swing.step) : void();
        data.set("scale", getScaleName(scale));
        put(data, "volume", volume, 1.0f);
        Data all = Data::makeList();
        std::for_each(instruments.begin(), instruments.end(), [&all](const Instrument& each) { all.add(writeInstrument(each)); });
        data.set("instruments", std::move(all));
        all = Data::makeList();
        std::for_each(patterns.begin(), patterns.end(), [this, &all](const Pattern& each) { all.add(writePattern(each, instruments)); });
        data.set("patterns", std::move(all));
        Data played = Data::makeList();
        for (const Block& block : blocks)
        {
            CORE_ASSERT(block.pattern >= 0 && block.pattern < (int)patterns.size());
            Data& each = played.add(Data::makeGroup());
            each.set("pattern", patterns[(std::size_t)block.pattern].name);
            each.set("bar", block.bar + 1);
            each.set("bars", block.bars);
            each.set("row", block.row + 1);
        }
        data.set("blocks", std::move(played));
        Data named = Data::makeList();
        for (const Part& part : parts)
        {
            Data& each = named.add(Data::makeGroup());
            each.set("name", part.name);
            each.set("bar", part.bar + 1);
            each.set("bars", part.bars);
            each.set("then", part.next == Next::ON && !part.to.empty() ? part.to : std::string(NEXT[(std::size_t)part.next]));
        }
        data.set("parts", std::move(named));
        CORE_ASSERT(data.has("tempo"));
        return data;
    }

    core::Result<Song> Song::readFrom(const Data& data)
    {
        if (!data.isGroup() || !data.has("instruments"))
        {
            return core::Result<Song>::failure("it isn't a song");
        }
        Song song;
        song.tempo = readPart(data, "tempo", song.tempo, SLOWEST, FASTEST);
        song.meter = { readCount(data, "beats", 4, 1, Meter::MOST_BEATS), readCount(data, "split", 2, 2, 3) };
        const int step = readCount(data, "swing_step", BEAT / 2, 1, BEAT);
        song.swing = { readPart(data, "swing", 0.0f, 0.0f, 1.0f), step == BEAT / 4 ? step : BEAT / 2 };
        song.scale = readScale(data.get("scale").getText()).value_or(Scale{ 0, "" });
        song.volume = readPart(data, "volume", 1.0f, 0.0f, 2.0f);
        const Data& instruments = data.get("instruments");
        for (std::size_t i = 0; i < instruments.getCount(); i++)
        {
            Instrument read = readInstrument(instruments.at(i));
            const bool isTaken = std::any_of(song.instruments.begin(), song.instruments.end(), [&read](const Instrument& each) { return each.name == read.name; });
            if (isTaken)
            {
                return core::Result<Song>::failure("it has two instruments called " + read.name);
            }
            song.instruments.push_back(std::move(read));
        }
        const Data& patterns = data.get("patterns");
        for (std::size_t i = 0; i < patterns.getCount(); i++)
        {
            core::Result<Pattern> read = readPattern(patterns.at(i), song);
            if (!read.isOk())
            {
                return core::Result<Song>::failure(read.getError());
            }
            song.patterns.push_back(read.takeValue());
            song.sortNotes((int)song.patterns.size() - 1);
        }
        readArrangement(data, song);
        CORE_ASSERT(song.tempo > 0.0f);
        CORE_ASSERT(song.instruments.size() == instruments.getCount());
        return song;
    }

    core::Result<Song> Song::read(const std::string& text)
    {
        const core::Result<Data> data = Data::read(text);
        CORE_ASSERT(data.isOk() || !data.getError().empty());
        return data.isOk() ? readFrom(data.getValue()) : core::Result<Song>::failure(data.getError());
    }
}
