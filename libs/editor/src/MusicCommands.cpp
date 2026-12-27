#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <iterator>
#include <optional>
#include <utility>

#include <core/Assert.h>
#include <core/Numbers.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <music/Harmony.h>
#include <music/Midi.h>
#include <music/Sounds.h>

#include "Files.h"
#include "MusicWindow.h"
#include "editor/Editor.h"
#include "editor/SoundMix.h"

// Commands for songs: their files, what's in them, and what's played
namespace editor
{
    using Outcome = core::Result<core::Data>;
    using Kind = Argument::Kind;

    namespace
    {
        const Argument IN = { "in", "the song's file, or the one in front unless given", false };
        const Argument INSTRUMENT = { "instrument", "its name or its number from 1, or the chosen one unless given", false };
        const Argument PATTERN = { "pattern", "its name or its number from 1, or the chosen one unless given", false };
        constexpr const char* NEW_FOLDER = "assets/music/";
        constexpr std::string_view MIDI_ENDINGS = ".mid .midi";
        constexpr std::array<std::string_view, 3> WHENS = { "beat", "bar", "end" };
        constexpr std::array<std::string_view, 3> NEXTS = { "round", "on", "stop" };

        // To the thousandth, so that beats read as people would write them
        double round(double value)
        {
            CORE_ASSERT(std::isfinite(value));
            return std::round(value * 1000.0) / 1000.0;
        }

        std::string writeShort(double value)
        {
            const std::string text = core::Data(round(value)).write();
            CORE_ASSERT(!text.empty());
            return text.ends_with(".0") ? text.substr(0, text.size() - 2) : text;
        }

        // By a drum's name as well, such as "snare"
        int findPlayedKey(const std::string& name)
        {
            CORE_ASSERT(name.size() < 1000);
            const auto isLetter = [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b) || (a == ' ' && b == '-'); };
            const std::span<const music::DrumKind> drums = music::listDrums();
            const auto it = std::find_if(drums.begin(), drums.end(), [&name, isLetter](const music::DrumKind& drum)
            {
                const std::string_view own = drum.pName;
                return std::equal(own.begin(), own.end(), name.begin(), name.end(), isLetter);
            });
            CORE_ASSERT(!drums.empty());
            return it != drums.end() ? it->key : music::findKey(name);
        }

        // Such as "1 C4, 2.5 E4 0.5 90": the beat from 1, the key, how many beats long and how hard up to 100
        core::Result<std::vector<music::Note>> readNotes(const std::string& text, int instrument)
        {
            using Read = core::Result<std::vector<music::Note>>;
            std::vector<music::Note> notes;
            std::size_t at = 0;
            while (at < text.size()) // Bounded: each round goes past a comma or to the end
            {
                const std::size_t end = std::min(text.find(',', at), text.size());
                const std::vector<std::string> words = splitWords(text.substr(at, end - at));
                at = end + 1;
                const std::optional<float> beat = !words.empty() ? core::readFraction(words[0]) : std::nullopt;
                const int key = words.size() > 1 ? findPlayedKey(words[1]) : -1;
                const float length = words.size() > 2 ? core::readFraction(words[2]).value_or(0.0f) : 0.5f;
                const float loud = words.size() > 3 ? core::readFraction(words[3]).value_or(0.0f) : 80.0f;
                if (!beat.has_value() || *beat < 1.0f || *beat > 100000.0f || key < 0 || length <= 0.0f || length > 1000.0f || loud <= 0.0f)
                {
                    return Read::failure("each note is a beat from 1 and a key or a drum, then how many beats long and how hard up to 100, such as \"1 C4, 2.5 E4 0.5 90\" or \"1 kick, 2 snare\"");
                }
                notes.push_back({ .start = (int)std::lround((*beat - 1.0f) * music::BEAT), .length = std::max((int)std::lround(length * music::BEAT), 1), .key = key, .loud = std::min(loud / 100.0f, 1.0f), .instrument = instrument });
            }
            CORE_ASSERT(instrument >= 0);
            return notes;
        }

        // Such as "0.51 1.02 1.49", or "0:kick 0.5:snare", or "0:C4:0.4" with how long each was held
        core::Result<std::vector<music::Tap>> readTaps(const std::string& text, int key)
        {
            using Read = core::Result<std::vector<music::Tap>>;
            std::vector<music::Tap> taps;
            for (const std::string& word : splitWords(text))
            {
                const std::size_t first = std::min(word.find(':'), word.size());
                const std::size_t second = std::min(word.find(':', std::min(first + 1, word.size())), word.size());
                const std::optional<float> when = core::readFraction(word.substr(0, first));
                const std::string name = first < word.size() ? word.substr(first + 1, second - first - 1) : std::string();
                const int played = name.empty() ? key : findPlayedKey(name);
                const float length = second < word.size() ? core::readFraction(word.substr(second + 1)).value_or(0.0f) : 0.1f;
                if (!when.has_value() || played < 0 || length <= 0.0f || *when > 3600.0f)
                {
                    return Read::failure(word + " has to be when it was pressed in seconds, such as 1.02, with a key or a drum if there are several: 1.02:snare");
                }
                taps.push_back({ .at = (double)*when, .length = (double)length, .key = played });
            }
            CORE_ASSERT(key >= 0);
            return taps;
        }

        core::Data describeInstrument(const music::Instrument& instrument)
        {
            CORE_ASSERT(instrument.volume >= 0.0f);
            core::Data shown = core::Data::makeGroup();
            shown.set("name", instrument.name);
            shown.set("sound", instrument.sound);
            shown.set("volume", round(instrument.volume));
            shown.set("side", round(instrument.side));
            shown.set("room", round(instrument.room));
            shown.set("from", round(instrument.from));
            shown.set("off", instrument.isOff);
            CORE_ASSERT(shown.has("sound"));
            return shown;
        }

        // As readNotes() takes them, by instrument
        core::Data describeNotes(const music::Song& song, const music::Pattern& pattern)
        {
            CORE_ASSERT(pattern.bars > 0);
            core::Data shown = core::Data::makeGroup();
            for (std::size_t i = 0; i < song.instruments.size(); i++)
            {
                const music::SoundKind* pKind = music::findSound(song.instruments[i].sound);
                std::string text;
                for (const music::Note& note : pattern.notes)
                {
                    if (note.instrument != (int)i)
                    {
                        continue;
                    }
                    const music::DrumKind* pDrum = pKind != nullptr && pKind->isDrums ? music::findDrum(note.key) : nullptr;
                    std::string name = pDrum != nullptr ? pDrum->pName : music::getKeyName(note.key);
                    std::replace(name.begin(), name.end(), ' ', '-');
                    text += (text.empty() ? "" : ", ") + writeShort((double)note.start / music::BEAT + 1.0) + " " + name + " " + writeShort((double)note.length / music::BEAT) + " " + std::to_string(std::lround(note.loud * 100.0f));
                }
                text.empty() ? void() : shown.set(song.instruments[i].name, text);
            }
            CORE_ASSERT(shown.isGroup());
            return shown;
        }

        core::Data describeParts(const music::Song& song)
        {
            core::Data shown = core::Data::makeList();
            for (const music::Part& part : song.parts)
            {
                core::Data each = core::Data::makeGroup();
                each.set("name", part.name);
                each.set("bar", part.bar + 1);
                each.set("bars", part.bars);
                each.set("next", std::string(NEXTS[(std::size_t)part.next]));
                part.to.empty() ? void() : each.set("to", part.to);
                shown.add(std::move(each));
            }
            CORE_ASSERT(shown.getCount() == song.parts.size());
            return shown;
        }

        [[nodiscard]] bool writeBytes(const std::string& path, const std::vector<std::uint8_t>& bytes)
        {
            CORE_ASSERT(!path.empty());
            return engine::writeText(path, std::string(bytes.begin(), bytes.end()));
        }

        core::Result<music::Song> readSource(const std::string& path)
        {
            const std::string bytes = engine::readText(path);
            CORE_ASSERT(!path.empty());
            if (!hasEnding(path, MIDI_ENDINGS))
            {
                return music::Song::read(bytes);
            }
            const std::vector<std::uint8_t> numbers(bytes.begin(), bytes.end());
            core::Result<music::MidiSong> read = music::readMidi(numbers);
            if (!read.isOk())
            {
                return core::Result<music::Song>::failure(read.getError());
            }
            std::for_each(read.getValue().notes.begin(), read.getValue().notes.end(), [&path](const std::string& note) { engine::logInfo("EDITOR: %s: %s", path.c_str(), note.c_str()); });
            return read.getValue().song;
        }

        // Which of these it is, or the first
        int findChoice(std::span<const std::string_view> choices, const std::string& name)
        {
            const auto it = std::find(choices.begin(), choices.end(), name);
            CORE_ASSERT(!choices.empty());
            return it != choices.end() ? (int)(it - choices.begin()) : 0;
        }

        std::vector<std::string> list(std::span<const std::string_view> choices)
        {
            CORE_ASSERT(!choices.empty());
            return std::vector<std::string>(choices.begin(), choices.end());
        }

        // Empty when none is chosen
        template<typename T> std::string getNameOf(const std::vector<T>& all, int which)
        {
            return which >= 0 && which < (int)all.size() ? all[(std::size_t)which].name : std::string();
        }

        core::Data listMusicSounds()
        {
            core::Data all = core::Data::makeGroup();
            for (const music::SoundKind& kind : music::listSounds())
            {
                all[kind.pGroup].set(kind.pName, std::string(kind.pHelp));
            }
            core::Data drums = core::Data::makeList();
            for (const music::DrumKind& drum : music::listDrums())
            {
                std::string name = drum.pName;
                std::transform(name.begin(), name.end(), name.begin(), [](char letter) { return letter == ' ' ? '-' : (char)std::tolower((unsigned char)letter); });
                drums.add(std::move(name));
            }
            all.set("drums that a kit has", std::move(drums));
            CORE_ASSERT(all.isGroup());
            return all;
        }
    }

    core::Result<SongFiles::Open*> MusicWindow::findSong(const core::Data& given) const
    {
        using Found = core::Result<Open*>;
        const std::string path = ProjectFiles::tidy(given.get("in").getText());
        CORE_ASSERT(getEditor().getProject() != nullptr);
        if (!path.empty())
        {
            return getSongs().open(path);
        }
        return getSongs().getShown() != nullptr ? Found(getSongs().getShown()) : Found::failure("no song is open; \"music open\" opens one, and \"music new\" makes one");
    }

    core::Data MusicWindow::describe(const Open& song) const
    {
        CORE_ASSERT(song.draft.getPattern() < (int)song.draft.getSong().patterns.size());
        const music::Song& shown = song.draft.getSong();
        core::Data data = core::Data::makeGroup();
        data.set("path", song.path);
        data.set("saved", song.draft.isSaved());
        data.set("front", getSongs().getShown() == &song);
        data.set("tempo", round(shown.tempo));
        data.set("beats", shown.meter.beats);
        data.set("bars", shown.countBars());
        data.set("seconds", round(shown.countBars() * shown.meter.getBar() * shown.getSecondsPerTick()));
        data.set("instrument", getNameOf(shown.instruments, song.draft.getInstrument()));
        data.set("pattern", getNameOf(shown.patterns, song.draft.getPattern()));
        CORE_ASSERT(data.has("path"));
        return data;
    }

    Outcome MusicWindow::openSong(const std::string& path)
    {
        CORE_ASSERT(getEditor().getProject() != nullptr);
        if (!hasEnding(path, MIDI_ENDINGS))
        {
            return showFile(path);
        }
        // The song that was made of it before, or else a new one
        const std::string song = path.substr(0, path.find_last_of('.')) + music::Song::ENDING;
        core::Data given = core::Data::makeGroup();
        given.set("name", song);
        given.set("from", path);
        CORE_ASSERT(SongFiles::isOne(song));
        return getEditor().getFiles().find(song) != nullptr ? showFile(song) : makeSong(given);
    }

    Outcome MusicWindow::showFile(const std::string& path)
    {
        CORE_ASSERT(mLater.size() < 100);
        const core::Result<Open*> opened = getSongs().open(path);
        if (!opened.isOk())
        {
            return Outcome::failure(opened.getError());
        }
        mIsStarting = false;
        CORE_ASSERT(getSongs().getShown() == opened.getValue());
        getEditor().show(*this);
        return describe(*opened.getValue());
    }

    Outcome MusicWindow::makeSong(const core::Data& given)
    {
        CORE_ASSERT(getEditor().getProject() != nullptr);
        const std::string name = given.get("name").getText();
        const std::string from = given.get("from").getText();
        const StarterSong* pStarter = findStarterSong(from);
        const std::string source = ProjectFiles::tidy(from);
        const bool isFile = pStarter == nullptr && (SongFiles::isOne(source) || hasEnding(source, MIDI_ENDINGS));
        if (name.empty() || (!from.empty() && pStarter == nullptr && !isFile))
        {
            return Outcome::failure(name.empty() ? "it needs a name, such as cave" : "there's no ready-made song called " + from + "; \"music starters\" lists them");
        }
        music::Song song = pStarter != nullptr ? pStarter->make() : SongDraft::makeEmpty();
        if (isFile)
        {
            const bool isThere = getEditor().getFiles().find(source) != nullptr;
            core::Result<music::Song> read = isThere ? readSource(getEditor().getFiles().getFolder() + "/" + source) : core::Result<music::Song>::failure("there's no file at " + source);
            if (!read.isOk())
            {
                return Outcome::failure("couldn't read " + source + ": " + read.getError());
            }
            song = read.takeValue();
        }
        const std::string path = ProjectFiles::tidy((name.starts_with("assets/") ? "" : NEW_FOLDER) + name + (SongFiles::isOne(name) ? "" : music::Song::ENDING));
        const Done added = getSongs().add(path, song);
        CORE_ASSERT(added.isOk() || !added.getError().empty());
        return added.isOk() ? showFile(path) : Outcome::failure(added.getError());
    }

    Outcome MusicWindow::saveSongs(const core::Data& given)
    {
        CORE_ASSERT(getEditor().getProject() != nullptr);
        std::vector<Open*> wanted;
        if (given.get("all").getFlag())
        {
            const std::vector<std::string> unsaved = getSongs().listUnsaved();
            std::transform(unsaved.begin(), unsaved.end(), std::back_inserter(wanted), [this](const std::string& path) { return getSongs().find(path); });
        }
        else
        {
            const core::Result<Open*> found = findSong(given);
            if (!found.isOk())
            {
                return Outcome::failure(found.getError());
            }
            wanted.push_back(found.getValue());
        }
        core::Data paths = core::Data::makeList();
        for (Open* pSong : wanted)
        {
            const Done saved = getSongs().save(*pSong);
            if (!saved.isOk())
            {
                return Outcome::failure(saved.getError());
            }
            paths.add(pSong->path);
        }
        CORE_ASSERT(paths.getCount() == wanted.size());
        return paths;
    }

    Outcome MusicWindow::closeSong(const core::Data& given)
    {
        CORE_ASSERT(given.isGroup() || given.isNothing());
        const core::Result<Open*> found = findSong(given);
        if (!found.isOk() || (!found.getValue()->draft.isSaved() && !given.get("discard").getFlag()))
        {
            return Outcome::failure(found.isOk() ? found.getValue()->path + " has changes that aren't saved. Save them with \"music save\", or give them up with --discard" : found.getError());
        }
        const std::string path = found.getValue()->path;
        if (getSongs().getShown() == found.getValue())
        {
            cancelTapping();
            stop();
        }
        getSongs().close(path);
        CORE_ASSERT(getSongs().find(path) == nullptr);
        return core::Data(path);
    }

    Outcome MusicWindow::showSong(const core::Data& given) const
    {
        CORE_ASSERT(getEditor().getProject() != nullptr);
        const core::Result<Open*> found = findSong(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const music::Song& song = found.getValue()->draft.getSong();
        core::Data shown = describe(*found.getValue());
        shown.set("scale", music::getScaleName(song.scale));
        shown.set("swing", round(song.swing.amount));
        core::Data instruments = core::Data::makeList();
        std::for_each(song.instruments.begin(), song.instruments.end(), [&instruments](const music::Instrument& each) { instruments.add(describeInstrument(each)); });
        shown.set("instruments", std::move(instruments));
        core::Data patterns = core::Data::makeList();
        for (const music::Pattern& pattern : song.patterns)
        {
            core::Data each = core::Data::makeGroup();
            each.set("name", pattern.name);
            each.set("bars", pattern.bars);
            each.set("tight", round(pattern.tight));
            each.set("notes", describeNotes(song, pattern));
            patterns.add(std::move(each));
        }
        shown.set("patterns", std::move(patterns));
        core::Data blocks = core::Data::makeList();
        for (const music::Block& block : song.blocks)
        {
            core::Data each = core::Data::makeGroup();
            each.set("pattern", song.patterns[(std::size_t)block.pattern].name);
            each.set("bar", block.bar + 1);
            each.set("bars", block.bars);
            each.set("row", block.row + 1);
            blocks.add(std::move(each));
        }
        shown.set("blocks", std::move(blocks));
        shown.set("parts", describeParts(song));
        CORE_ASSERT(shown.has("parts"));
        return shown;
    }

    Outcome MusicWindow::exportSong(const core::Data& given)
    {
        const core::Result<Open*> found = findSong(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const music::Song& song = found.getValue()->draft.getSong();
        const std::string usual = found.getValue()->path.substr(0, found.getValue()->path.find_last_of('.')) + ".mid";
        const std::string path = ProjectFiles::tidy(given.get("path").getText(usual));
        ProjectFiles& files = getEditor().getFiles();
        const bool isMidi = hasEnding(path, MIDI_ENDINGS);
        if (!ProjectFiles::isAsset(path) || (!isMidi && !SoundMix::canSave(path)) || song.countBars() == 0)
        {
            return Outcome::failure(song.countBars() == 0 ? "the song is empty" : "it can become a .mid or a .wav file inside the assets folder");
        }
        CORE_ASSERT(!files.getFolder().empty());
        const std::string whole = files.getFolder() + "/" + path;
        Done written = isMidi ? Done(writeBytes(whole, music::writeMidi(song))) : Done(true);
        if (!isMidi)
        {
            mPlayer.setFolder(files.getFolder());
            const float intensity = (float)given.get("intensity").getNumber(1.0);
            const std::vector<float> samples = music::renderSong(song, std::clamp(intensity, 0.0f, 1.0f), [this](const std::string& sound) { return mPlayer.load(sound); });
            synth::Sides sides(2, std::vector<float>(samples.size() / 2));
            for (std::size_t i = 0; i + 1 < samples.size(); i += 2)
            {
                sides[0][i / 2] = samples[i];
                sides[1][i / 2] = samples[i + 1];
            }
            SoundMix mix;
            mix.rate = music::RATE;
            mix.tracks.push_back({ .name = "Song" });
            SoundMix::put(mix.tracks.front(), 0, std::move(sides));
            written = mix.save(whole);
        }
        if (!written.isOk() || !written.getValue())
        {
            return Outcome::failure(written.isOk() ? "couldn't write " + path : written.getError());
        }
        (void)files.lookAgain();
        files.hurry(path);
        CORE_ASSERT(files.find(path) != nullptr);
        return core::Data(path);
    }

    void MusicWindow::addFiles(Commands& commands)
    {
        const auto hasProject = [this]() { return getEditor().getProject() != nullptr; };
        const auto hasSong = [this]() { return getSongs().getShown() != nullptr; };
        const auto start = [this](const core::Data& given) -> Outcome
        {
            startNew(given.get("name").getText());
            getEditor().show(*this);
            return core::Data();
        };
        const Argument all = { "all", "whether to save all that are open", false, Kind::FLAG };
        commands.add({ .name = "music new", .help = "Makes a song in the project and opens it in the Music Maker", .run = [this](const core::Data& given) { return makeSong(given); }, .arguments = { { "name", "such as cave, which is put in " + std::string(NEW_FOLDER) + ", or a whole path" }, { "from", "a ready-made one to begin with, as \"music starters\" lists them, or a .mid or .song file of the project", false } }, .canRun = hasProject });
        commands.add({ .name = "music start", .help = "Shows what a new song can begin with, in the Music Maker", .run = start, .arguments = { { "name", "to begin with", false } }, .menu = "File/New Song...", .canRun = hasProject });
        commands.add({ .name = "music open", .help = "Opens a song in the Music Maker, or makes one of a MIDI file", .run = [this](const core::Data& given) { return openSong(ProjectFiles::tidy(given.get("path").getText())); }, .arguments = { { "path", "the file's, such as assets/music/cave.song" } }, .canRun = hasProject });
        commands.add({ .name = "music close", .help = "Closes a song", .run = [this](const core::Data& given) { return closeSong(given); }, .arguments = { IN, { "discard", "whether to give up changes that aren't saved", false, Kind::FLAG } }, .canRun = hasSong });
        commands.add({ .name = "music save", .help = "Saves a song, which the game has from then on", .run = [this](const core::Data& given) { return saveSongs(given); }, .arguments = { IN, all }, .canRun = hasProject });
        commands.add({ .name = "music show", .help = "Shows all that's in a song: its instruments, patterns with their notes, where they're played, and its parts", .run = [this](const core::Data& given) { return showSong(given); }, .arguments = { IN }, .canRun = hasProject });
        commands.add({ .name = "music export", .help = "Makes a MIDI file of a song for other music programs, or a sound file of how it's heard", .run = [this](const core::Data& given) { return exportSong(given); }, .arguments = { { "path", "a .mid or a .wav inside the assets folder, or a .mid beside the song unless given", false }, { "intensity", "from calm at 0 to exciting at 1, for a sound file", false, Kind::NUMBER }, IN }, .canRun = hasProject });
        CORE_ASSERT(commands.find("music new") != nullptr);
        CORE_ASSERT(commands.find("music save") != nullptr);
    }

    void MusicWindow::addLists(Commands& commands)
    {
        const auto hasProject = [this]() { return getEditor().getProject() != nullptr; };
        const auto listOpen = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeList();
            std::for_each(getSongs().getAll().begin(), getSongs().getAll().end(), [this, &all](const std::unique_ptr<Open>& pSong) { all.add(describe(*pSong)); });
            return all;
        };
        const auto starters = [](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            std::for_each(listStarterSongs().begin(), listStarterSongs().end(), [&all](const StarterSong& starter) { all.set(std::string(starter.name), std::string(starter.pHelp) + ". Its parts: " + starter.pParts); });
            return all;
        };
        const auto scales = [](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            std::for_each(music::listScales().begin(), music::listScales().end(), [&all](const music::ScaleKind& kind) { all.set(kind.pName, std::string(kind.pHelp)); });
            return all;
        };
        const auto devices = [this](const core::Data&) -> Outcome
        {
            mpMidi != nullptr ? mpMidi->look() : (void)(mpMidi = std::make_unique<music::MidiInput>());
            core::Data all = core::Data::makeList();
            std::for_each(mpMidi->getNames().begin(), mpMidi->getNames().end(), [&all](const std::string& name) { all.add(name); });
            return all;
        };
        commands.add({ .name = "music list", .help = "Lists the songs that are open", .run = listOpen, .canRun = hasProject });
        commands.add({ .name = "music starters", .help = "Lists the ready-made songs that a new one can begin with", .run = starters });
        commands.add({ .name = "music sounds", .help = "Lists what instruments can sound like, and the drums there are", .run = [](const core::Data&) -> Outcome { return listMusicSounds(); } });
        commands.add({ .name = "music scales", .help = "Lists the scales, each with how it feels", .run = scales });
        commands.add({ .name = "music devices", .help = "Lists the MIDI instruments that are plugged in", .run = devices });
        CORE_ASSERT(commands.find("music sounds") != nullptr);
        CORE_ASSERT(commands.find("music devices") != nullptr);
    }

    void MusicWindow::addEdit(Commands& commands, const char* pName, const char* pHelp, std::vector<Argument> arguments, const SongChange& act)
    {
        CORE_ASSERT(pName != nullptr);
        CORE_ASSERT(act != nullptr);
        arguments.push_back(IN);
        const auto run = [this, act](const core::Data& given) -> Outcome
        {
            const core::Result<Open*> found = findSong(given);
            const Done done = found.isOk() ? act(found.getValue()->draft, given) : Done::failure(found.getError());
            return done.isOk() ? Outcome(describe(*found.getValue())) : Outcome::failure(done.getError());
        };
        commands.add({ .name = pName, .help = pHelp, .run = run, .arguments = std::move(arguments), .canRun = [this]() { return getEditor().getProject() != nullptr; } });
    }

    void MusicWindow::addEdits(Commands& commands)
    {
        const auto set = [](SongDraft& draft, const core::Data& given)
        {
            music::Song song = draft.getSong();
            const std::string scale = given.get("scale").getText();
            const std::optional<music::Scale> read = scale == "none" ? music::Scale{ song.scale.root, "" } : music::readScale(scale);
            if (given.has("scale") && !read.has_value())
            {
                return Done::failure("there's no scale called " + scale + "; it's a note and one from \"music scales\", such as \"D minor\", or none");
            }
            song.scale = given.has("scale") ? *read : song.scale;
            song.tempo = std::clamp((float)given.get("tempo").getNumber(song.tempo), music::Song::SLOWEST, music::Song::FASTEST);
            song.meter.beats = (int)std::clamp<std::int64_t>(given.get("beats").getWhole(song.meter.beats), 1, music::Meter::MOST_BEATS);
            song.meter.split = given.has("threes") ? (given.get("threes").getFlag() ? 3 : 2) : song.meter.split;
            song.swing.amount = std::clamp((float)given.get("swing").getNumber(song.swing.amount), 0.0f, 1.0f);
            song.volume = std::clamp((float)given.get("volume").getNumber(song.volume), 0.0f, 2.0f);
            song != draft.getSong() ? draft.change(song, "Timing") : void();
            return Done(true);
        };
        const auto undo = [](SongDraft& draft, const core::Data&) { return draft.undo() ? Done(true) : Done::failure("there's nothing to undo"); };
        const auto redo = [](SongDraft& draft, const core::Data&) { return draft.redo() ? Done(true) : Done::failure("there's nothing to do again"); };
        const auto add = [](SongDraft& draft, const core::Data& given)
        {
            const std::string sound = given.get("sound").getText();
            const bool isKnown = music::findSound(sound) != nullptr || hasEnding(sound, engine::SOUND_ENDINGS);
            return isKnown ? draft.addInstrument(given.get("name").getText(), sound) : Done::failure("nothing sounds like " + sound + "; \"music sounds\" lists what there is, and a sound of the project does as well");
        };
        const auto change = [](SongDraft& draft, const core::Data& given)
        {
            const core::Result<int> which = draft.findInstrument(given.get("instrument").getText());
            if (!which.isOk())
            {
                return Done::failure(which.getError());
            }
            draft.chooseInstrument(which.getValue());
            music::Instrument next = draft.getSong().instruments[(std::size_t)which.getValue()];
            next.name = given.get("name").getText(next.name);
            next.sound = given.get("sound").getText(next.sound);
            const std::array<std::pair<const char*, float*>, 7> numbers = { { { "volume", &next.volume }, { "side", &next.side }, { "room", &next.room }, { "bright", &next.bright }, { "soft", &next.soft }, { "ring", &next.ring }, { "from", &next.from } } };
            std::for_each(numbers.begin(), numbers.end(), [&given](const std::pair<const char*, float*>& number) { *number.second = (float)given.get(number.first).getNumber(*number.second); });
            next.isOff = given.get("off").getFlag(next.isOff);
            return draft.setInstrument(which.getValue(), next);
        };
        const auto remove = [](SongDraft& draft, const core::Data& given)
        {
            const core::Result<int> which = draft.findInstrument(given.get("instrument").getText());
            return which.isOk() ? draft.removeInstrument(which.getValue()) : Done::failure(which.getError());
        };
        const Argument sound = { "sound", "from \"music sounds\", such as piano, or a sound of the project" };
        const Argument name = { "name", "what it's called", false };
        addEdit(commands, "music set", "Changes how fast a song goes, how it's counted, and which notes fit", { { "tempo", "beats a minute", false, Kind::NUMBER }, { "beats", "in a bar", false, Kind::WHOLE }, { "threes", "whether each beat falls into three, as in a jig", false, Kind::FLAG }, { "swing", "how late every second note is, from 0 to 1", false, Kind::NUMBER }, { "scale", "such as \"D minor\", or none for all notes", false }, { "volume", "times as loud", false, Kind::NUMBER } }, set);
        addEdit(commands, "music undo", "Undoes the last change to a song", {}, undo);
        addEdit(commands, "music redo", "Does again what was undone", {}, redo);
        addEdit(commands, "music add-instrument", "Adds an instrument to a song", { sound, name }, add);
        addEdit(commands, "music set-instrument", "Changes an instrument", { INSTRUMENT, name, { "sound", sound.help, false }, { "volume", "from 0 to 2", false, Kind::NUMBER }, { "side", "from -1 at the left to 1", false, Kind::NUMBER }, { "room", "how much it echoes, from 0 to 1", false, Kind::NUMBER }, { "bright", "from -1 to 1", false, Kind::NUMBER }, { "soft", "how slowly it begins, from -1 to 1", false, Kind::NUMBER }, { "ring", "how long it rings on, from -1 to 1", false, Kind::NUMBER }, { "from", "how exciting the game has to be for it to be heard, from 0 to 1", false, Kind::NUMBER }, { "off", "true so that it isn't heard", false, Kind::FLAG } }, change);
        addEdit(commands, "music remove-instrument", "Takes an instrument out of a song, with all it plays", { INSTRUMENT }, remove);
        CORE_ASSERT(commands.find("music set") != nullptr);
        CORE_ASSERT(commands.find("music redo") != nullptr);
    }

    // Chooses the pattern and the instrument that a command names
    MusicWindow::Done MusicWindow::chooseGiven(SongDraft& draft, const core::Data& given)
    {
        const core::Result<int> pattern = draft.findPattern(given.get("pattern").getText());
        const core::Result<int> instrument = draft.findInstrument(given.get("instrument").getText());
        if (!pattern.isOk() || !instrument.isOk())
        {
            return Done::failure(pattern.isOk() ? instrument.getError() : pattern.getError());
        }
        draft.choosePattern(pattern.getValue());
        draft.chooseInstrument(instrument.getValue());
        CORE_ASSERT(draft.getPattern() == pattern.getValue());
        CORE_ASSERT(draft.getInstrument() == instrument.getValue());
        return true;
    }

    void MusicWindow::addNoteEdits(Commands& commands)
    {
        const auto put = [](SongDraft& draft, const core::Data& given)
        {
            const Done chosen = chooseGiven(draft, given);
            const core::Result<std::vector<music::Note>> notes = chosen.isOk() ? readNotes(given.get("notes").getText(), draft.getInstrument()) : core::Result<std::vector<music::Note>>::failure(chosen.getError());
            return notes.isOk() ? draft.putNotes(notes.getValue(), "Put Notes") : Done::failure(notes.getError());
        };
        const auto clear = [](SongDraft& draft, const core::Data& given)
        {
            const Done chosen = chooseGiven(draft, given);
            return chosen.isOk() ? draft.clear(draft.getPattern(), draft.getInstrument()) : chosen;
        };
        const auto tap = [](SongDraft& draft, const core::Data& given)
        {
            const Done chosen = chooseGiven(draft, given);
            const std::string name = given.get("key").getText();
            const int key = name.empty() ? 38 : findPlayedKey(name);
            const core::Result<std::vector<music::Tap>> taps = chosen.isOk() && key >= 0 ? readTaps(given.get("times").getText(), key) : core::Result<std::vector<music::Tap>>::failure(chosen.isOk() ? "there's no key or drum called " + name : chosen.getError());
            if (!taps.isOk() || taps.getValue().empty())
            {
                return Done::failure(taps.isOk() ? "it needs when each was pressed, in seconds" : taps.getError());
            }
            const music::Song before = draft.getSong();
            const bool isEmpty = std::all_of(before.patterns.begin(), before.patterns.end(), [](const music::Pattern& pattern) { return pattern.notes.empty(); });
            music::TimingWish wish{ .meter = before.meter, .busy = std::clamp((float)given.get("busy").getNumber(0.5), 0.0f, 1.0f), .canSwing = isEmpty, .swing = before.swing };
            wish.tempo = given.get("click").getFlag() ? std::optional<float>(before.tempo) : std::nullopt;
            const music::Meant meant = music::findMeant(taps.getValue(), wish);
            engine::logInfo("EDITOR: %s", meant.says.c_str());
            return draft.putMeant(before, meant, draft.getInstrument(), given.get("over").getFlag());
        };
        const auto lineUp = [](SongDraft& draft, const core::Data& given)
        {
            const Done chosen = chooseGiven(draft, given);
            Done lined = chosen.isOk() && given.has("busy") ? draft.lineUp(draft.getInstrument(), (float)given.get("busy").getNumber()) : chosen;
            if (!lined.isOk())
            {
                return lined;
            }
            const music::Pattern pattern = draft.getSong().patterns[(std::size_t)draft.getPattern()];
            return draft.setPattern(draft.getPattern(), pattern.name, pattern.bars, (float)given.get("tight").getNumber(pattern.tight));
        };
        const Argument busy = { "busy", "whether hurried presses are thought to be plain beats at 0, or quick notes at 1", false, Kind::NUMBER };
        addEdit(commands, "music put", "Puts notes into a pattern", { { "notes", "each a beat from 1 and a key or a drum, then how many beats long and how hard up to 100: \"1 C4, 2.5 E4 0.5 90\" or \"1 kick, 2 snare\"" }, INSTRUMENT, PATTERN }, put);
        addEdit(commands, "music clear", "Takes out all that an instrument plays in a pattern", { INSTRUMENT, PATTERN }, clear);
        addEdit(commands, "music tap", "Puts a beat that was tapped into a pattern, lined up as it was meant", { { "times", "when each was pressed, in seconds: \"0 0.52 0.98\", or \"0:kick 0.5:snare\" with which, or \"0:C4:0.4\" with how long" }, { "key", "what all of them play, or the snare unless given", false }, { "click", "whether it was tapped along with the song's own speed, from its first beat at 0. Otherwise the speed is found", false, Kind::FLAG }, busy, { "over", "whether it's added to what's there", false, Kind::FLAG }, INSTRUMENT, PATTERN }, tap);
        addEdit(commands, "music line-up", "Changes how a pattern that was played in is lined up with the beat", { { "tight", "from 0, just as it was played, to 1, on the beat", false, Kind::NUMBER }, busy, INSTRUMENT, PATTERN }, lineUp);
        CORE_ASSERT(commands.find("music tap") != nullptr);
        CORE_ASSERT(commands.find("music line-up") != nullptr);
    }

    void MusicWindow::addPatternEdits(Commands& commands)
    {
        const auto add = [](SongDraft& draft, const core::Data& given) { return draft.addPattern(given.get("name").getText(), (int)std::clamp<std::int64_t>(given.get("bars").getWhole(2), 0, 1000)); };
        const auto copy = [](SongDraft& draft, const core::Data& given)
        {
            const core::Result<int> which = draft.findPattern(given.get("pattern").getText());
            return which.isOk() ? draft.copyPattern(which.getValue(), given.get("name").getText()) : Done::failure(which.getError());
        };
        const auto set = [](SongDraft& draft, const core::Data& given)
        {
            const core::Result<int> which = draft.findPattern(given.get("pattern").getText());
            if (!which.isOk())
            {
                return Done::failure(which.getError());
            }
            draft.choosePattern(which.getValue());
            const music::Pattern pattern = draft.getSong().patterns[(std::size_t)which.getValue()];
            return draft.setPattern(which.getValue(), given.get("name").getText(pattern.name), (int)std::clamp<std::int64_t>(given.get("bars").getWhole(pattern.bars), 1, music::Song::MOST_BARS), pattern.tight);
        };
        const auto remove = [](SongDraft& draft, const core::Data& given)
        {
            const core::Result<int> which = draft.findPattern(given.get("pattern").getText());
            return which.isOk() ? draft.removePattern(which.getValue()) : Done::failure(which.getError());
        };
        const Argument bars = { "bars", "how many it lasts", false, Kind::WHOLE };
        addEdit(commands, "music add-pattern", "Adds an empty pattern", { { "name", "such as Beat", false }, bars }, add);
        addEdit(commands, "music copy-pattern", "Makes another pattern like one", { PATTERN, { "name", "the new one's", false } }, copy);
        addEdit(commands, "music set-pattern", "Changes a pattern's name or how long it is", { PATTERN, { "name", "what it's called from then on", false }, bars }, set);
        addEdit(commands, "music remove-pattern", "Deletes a pattern, from everywhere it's played", { PATTERN }, remove);
        CORE_ASSERT(commands.find("music add-pattern") != nullptr);
        CORE_ASSERT(commands.find("music remove-pattern") != nullptr);
    }

    void MusicWindow::addArranging(Commands& commands)
    {
        const auto place = [](SongDraft& draft, const core::Data& given)
        {
            const core::Result<int> which = draft.findPattern(given.get("pattern").getText());
            if (!which.isOk())
            {
                return Done::failure(which.getError());
            }
            const auto read = [&given](const char* pName, int usual) { return (int)std::clamp<std::int64_t>(given.get(pName).getWhole(usual), -1, 10000); };
            return draft.putBlock({ .pattern = which.getValue(), .bar = read("bar", 1) - 1, .bars = read("bars", draft.getSong().patterns[(std::size_t)which.getValue()].bars), .row = read("row", 1) - 1 });
        };
        const auto take = [](SongDraft& draft, const core::Data& given)
        {
            const std::vector<music::Block>& blocks = draft.getSong().blocks;
            const std::int64_t bar = given.get("bar").getWhole() - 1;
            const std::int64_t row = given.get("row").getWhole(1) - 1;
            const auto it = std::find_if(blocks.begin(), blocks.end(), [bar, row](const music::Block& block) { return block.row == row && bar >= block.bar && bar < block.getEnd(); });
            return draft.removeBlock((std::size_t)(it - blocks.begin()));
        };
        const auto part = [](SongDraft& draft, const core::Data& given)
        {
            const std::string name = given.get("name").getText();
            const int which = draft.getSong().findPart(name);
            music::Part next = which >= 0 ? draft.getSong().parts[(std::size_t)which] : music::Part{ .name = name };
            const std::string before = next.name;
            next.name = given.get("rename").getText(next.name);
            next.bar = (int)std::clamp<std::int64_t>(given.get("bar").getWhole(next.bar + 1), 0, 10000) - 1;
            next.bars = (int)std::clamp<std::int64_t>(given.get("bars").getWhole(next.bars), 0, 10000);
            next.next = given.has("next") ? (music::Next)findChoice(NEXTS, given.get("next").getText()) : next.next;
            next.to = given.get("to").getText(next.to);
            return draft.setPart(before, next);
        };
        const Argument bar = { "bar", "from 1", false, Kind::WHOLE };
        const Argument bars = { "bars", "how many it lasts", false, Kind::WHOLE };
        const Argument row = { "row", "of the timeline, from 1. Those on others are heard with it", false, Kind::WHOLE };
        addEdit(commands, "music place", "Has the song play a pattern there, round and round when that's longer than it", { PATTERN, bar, bars, row }, place);
        addEdit(commands, "music take", "Has the song no longer play what's there", { { "bar", "from 1", true, Kind::WHOLE }, row }, take);
        addEdit(commands, "music part", "Names some bars of a song for the game to ask for, or changes that", { { "name", "such as Fight" }, bar, bars, { "next", "what follows: round goes round until the game asks for another", false, Kind::TEXT, list(NEXTS) }, { "to", "the part it goes on to, or the one after it unless given", false }, { "rename", "what it's called from then on", false } }, part);
        addEdit(commands, "music remove-part", "Takes a part away, and leaves what's played there", { { "name", "the part's" } }, [](SongDraft& draft, const core::Data& given) { return draft.removePart(given.get("name").getText()); });
        CORE_ASSERT(commands.find("music part") != nullptr);
        CORE_ASSERT(commands.find("music place") != nullptr);
    }

    void MusicWindow::addPlaying(Commands& commands)
    {
        const auto hasSong = [this]() { return getSongs().getShown() != nullptr; };
        const auto toOutcome = [](const Done& done) { return done.isOk() ? Outcome(core::Data()) : Outcome::failure(done.getError()); };
        const auto playIt = [this, toOutcome](const core::Data& given) -> Outcome
        {
            SongDraft& draft = getSongs().getShown()->draft;
            const std::string pattern = given.get("pattern").getText();
            const std::string part = given.get("part").getText();
            const int which = draft.getSong().findPart(part);
            const core::Result<int> found = draft.findPattern(pattern);
            if ((!part.empty() && which < 0) || (!pattern.empty() && !found.isOk()))
            {
                return Outcome::failure(!pattern.empty() && !found.isOk() ? found.getError() : "it has no part called " + part);
            }
            pattern.empty() ? void() : draft.choosePattern(found.getValue());
            mIntensity = std::clamp((float)given.get("intensity").getNumber(mIntensity), 0.0f, 1.0f);
            const int bar = which >= 0 ? draft.getSong().parts[(std::size_t)which].bar : (int)std::clamp<std::int64_t>(given.get("bar").getWhole(1), 1, music::Song::MOST_BARS) - 1;
            return toOutcome(play(!pattern.empty(), bar));
        };
        const auto stopIt = [this](const core::Data&) -> Outcome
        {
            stop();
            return core::Data();
        };
        const auto go = [this](const core::Data& given) -> Outcome
        {
            const int part = getDraft()->getSong().findPart(given.get("part").getText());
            if (part < 0 || !isPlaying() || mIsPattern)
            {
                return Outcome::failure(part < 0 ? "it has no part called " + given.get("part").getText() : "the song isn't playing; \"music play\" plays it");
            }
            mPlayer.get().go(part, (music::When)findChoice(WHENS, given.get("when").getText("bar")));
            return core::Data();
        };
        const auto excite = [this](const core::Data& given) -> Outcome
        {
            mIntensity = std::clamp((float)given.get("intensity").getNumber(), 0.0f, 1.0f);
            mPlayer.get().setIntensity(mIntensity);
            return core::Data(round(mIntensity));
        };
        commands.add({ .name = "music play", .help = "Plays the song that's in front as a game would, or one of its patterns", .run = playIt, .arguments = { { "pattern", "only that one", false }, { "part", "from there on", false }, { "bar", "from there on, counted from 1", false, Kind::WHOLE }, { "intensity", "from calm at 0 to exciting at 1", false, Kind::NUMBER } }, .canRun = hasSong });
        commands.add({ .name = "music stop", .help = "Stops playing a song", .run = stopIt, .canRun = hasSong });
        commands.add({ .name = "music go", .help = "Has a song that's playing go to a part, as a game would", .run = go, .arguments = { { "part", "such as Fight" }, { "when", "at the next beat, the next bar, or the end of the part that's playing", false, Kind::TEXT, list(WHENS) } }, .canRun = hasSong });
        commands.add({ .name = "music intensity", .help = "Sets how exciting the game is thought to be while a song is tried, which some instruments go by", .run = excite, .arguments = { { "intensity", "from calm at 0 to exciting at 1", true, Kind::NUMBER } }, .canRun = hasSong });
        CORE_ASSERT(commands.find("music play") != nullptr);
        CORE_ASSERT(commands.find("music go") != nullptr);
    }

    void MusicWindow::onCommands(Commands& commands)
    {
        addFiles(commands);
        addLists(commands);
        addEdits(commands);
        addNoteEdits(commands);
        addPatternEdits(commands);
        addArranging(commands);
        addPlaying(commands);
        CORE_ASSERT(commands.find("music new") != nullptr);
        CORE_ASSERT(commands.find("music play") != nullptr);
    }
}
