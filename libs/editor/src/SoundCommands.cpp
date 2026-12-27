#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iterator>
#include <optional>
#include <utility>

#include <core/Assert.h>
#include <core/Numbers.h>
#include <engine/Tools.h>

#include "SoundWindow.h"
#include "StarterSounds.h"
#include "editor/Editor.h"

// Commands for sounds: their files, cutting them, and what can be done to them
namespace editor
{
    using Outcome = core::Result<core::Data>;
    using Done = SoundDraft::Done;

    namespace
    {
        const Argument IN = { "in", "the sound's file, or the one in front unless given", false };
        const Argument TRACK = { "track", "its name or its number from 1, or the chosen ones unless given", false };
        const Argument FROM = { "from", "seconds, or what's chosen unless given", false, Argument::Kind::NUMBER };
        const Argument TO = { "to", "seconds, or its end unless given", false, Argument::Kind::NUMBER };
        constexpr const char* NEW_FOLDER = "assets/sounds/";

        std::size_t toFrame(double seconds, const SoundMix& mix)
        {
            constexpr double MOST = 86400.0;
            CORE_ASSERT(mix.rate > 0);
            return (std::size_t)std::llround(std::clamp(seconds, 0.0, MOST) * mix.rate);
        }

        double toSeconds(std::size_t frame, const SoundMix& mix)
        {
            CORE_ASSERT(mix.rate > 0);
            return std::round((double)frame / mix.rate * 10000.0) / 10000.0;
        }

        // Chooses what a command names, and leaves the rest as it was
        Done chooseGiven(SoundDraft& draft, const core::Data& given)
        {
            const SoundMix& mix = draft.getMix();
            SoundDraft::Chosen chosen = draft.getChosen();
            const std::string name = given.get("track").getText();
            if (name == "all")
            {
                chosen.first = 0;
                chosen.last = (int)mix.tracks.size() - 1;
            }
            else if (!name.empty())
            {
                const core::Result<int> track = draft.find(name);
                if (!track.isOk())
                {
                    return Done::failure(track.getError());
                }
                chosen.first = track.getValue();
                chosen.last = track.getValue();
            }
            if (given.has("from") || given.has("to"))
            {
                chosen.from = toFrame(given.get("from").getNumber(), mix);
                chosen.to = given.has("to") ? toFrame(given.get("to").getNumber(), mix) : std::max(mix.countFrames(), chosen.from);
            }
            if (chosen.from > chosen.to)
            {
                return Done::failure("it has to end after it starts");
            }
            draft.choose(chosen);
            CORE_ASSERT(draft.getChosen().from <= draft.getChosen().to);
            return true;
        }

        core::Data describeTrack(const SoundMix& mix, const SoundMix::Track& track)
        {
            core::Data shown = core::Data::makeGroup();
            shown.set("name", track.name);
            shown.set("volume", (double)track.gain);
            shown.set("side", (double)track.side);
            shown.set("off", track.isMuted);
            core::Data pieces = core::Data::makeList();
            for (const SoundMix::Clip& clip : track.clips)
            {
                core::Data piece = core::Data::makeGroup();
                piece.set("from", toSeconds(clip.at, mix));
                piece.set("to", toSeconds(clip.getEnd(), mix));
                clip.fadeIn > 0 ? piece.set("fadeIn", toSeconds(clip.fadeIn, mix)) : void();
                clip.fadeOut > 0 ? piece.set("fadeOut", toSeconds(clip.fadeOut, mix)) : void();
                pieces.add(std::move(piece));
            }
            shown.set("pieces", std::move(pieces));
            CORE_ASSERT(shown.isGroup());
            return shown;
        }

        // Where nothing can be heard for a while, to know what to cut
        core::Data listSilent(const SoundMix& mix)
        {
            constexpr float QUIET = 0.004f;
            constexpr double LEAST = 0.1; // Seconds
            const synth::Sides sides = mix.render(SoundMix::Hearing::ALL);
            const std::size_t least = toFrame(LEAST, mix);
            const std::size_t count = sides.front().size();
            core::Data silent = core::Data::makeList();
            std::size_t start = 0;
            for (std::size_t i = 0; i <= count; i++)
            {
                const bool isHeard = i == count || std::any_of(sides.begin(), sides.end(), [i](const std::vector<float>& side) { return std::abs(side[i]) > QUIET; });
                if (isHeard && i - start >= least)
                {
                    core::Data each = core::Data::makeGroup();
                    each.set("from", toSeconds(start, mix));
                    each.set("to", toSeconds(i, mix));
                    silent.add(std::move(each));
                }
                start = isHeard ? i + 1 : start;
            }
            CORE_ASSERT(least > 0);
            return silent;
        }

        core::Data explainChanges()
        {
            core::Data all = core::Data::makeGroup();
            for (const synth::Change& change : synth::listChanges())
            {
                core::Data shown = core::Data::makeGroup();
                shown.set("help", std::string(change.pHelp));
                for (const synth::ChangeSetting& setting : change.settings)
                {
                    core::Data each = core::Data::makeGroup();
                    each.set("help", std::string(setting.pHelp));
                    each.set("low", (double)setting.low);
                    each.set("high", (double)setting.high);
                    each.set("usual", (double)setting.usual);
                    shown["settings"].set(std::string(setting.name), std::move(each));
                }
                all.set(std::string(change.name), std::move(shown));
            }
            CORE_ASSERT(all.getCount() == synth::listChanges().size());
            return all;
        }

        // Such as "late=0.2 loud=0.6", with the usual ones for all others
        core::Result<std::vector<float>> readValues(const synth::Change& change, const std::string& text)
        {
            using Read = core::Result<std::vector<float>>;
            std::vector<float> values = synth::listUsual(change);
            CORE_ASSERT(values.size() == change.settings.size());
            for (const std::string& word : splitWords(text))
            {
                const std::size_t middle = word.find('=');
                const std::string name = word.substr(0, middle);
                const auto it = std::find_if(change.settings.begin(), change.settings.end(), [&name](const synth::ChangeSetting& setting) { return setting.name == name; });
                const std::optional<float> value = middle != std::string::npos ? core::readFraction(word.substr(middle + 1)) : std::nullopt;
                if (it == change.settings.end() || !value.has_value() || *value < it->low || *value > it->high)
                {
                    std::string wanted;
                    std::for_each(change.settings.begin(), change.settings.end(), [&wanted](const synth::ChangeSetting& setting) { wanted += (wanted.empty() ? "" : ", ") + std::string(setting.name) + "=" + core::Data((double)setting.low).write() + " to " + core::Data((double)setting.high).write(); });
                    return Read::failure(word + " isn't something it has. " + (wanted.empty() ? "It has no settings" : "It takes " + wanted));
                }
                values[(std::size_t)(it - change.settings.begin())] = *value;
            }
            return values;
        }
    }

    core::Result<SoundFiles::Open*> Editor::findSound(const core::Data& given)
    {
        using Found = core::Result<SoundFiles::Open*>;
        const std::string path = ProjectFiles::tidy(given.get("in").getText());
        CORE_ASSERT(mpProject != nullptr);
        if (!path.empty())
        {
            return mSounds.open(path);
        }
        return mSounds.getShown() != nullptr ? Found(mSounds.getShown()) : Found::failure("no sound is open; \"sound open\" opens one, and \"sound new\" makes one");
    }

    core::Data Editor::describeSound(const SoundFiles::Open& sound) const
    {
        const SoundMix& mix = sound.draft.getMix();
        const SoundDraft::Chosen& chosen = sound.draft.getChosen();
        core::Data shown = core::Data::makeGroup();
        shown.set("path", sound.path);
        shown.set("saved", sound.draft.isSaved());
        shown.set("front", mSounds.getShown() == &sound);
        shown.set("seconds", toSeconds(mix.countFrames(), mix));
        core::Data tracks = core::Data::makeList();
        std::for_each(mix.tracks.begin(), mix.tracks.end(), [&tracks](const SoundMix::Track& track) { tracks.add(track.name); });
        shown.set("tracks", std::move(tracks));
        shown["chosen"].set("track", chosen.first < (int)mix.tracks.size() ? mix.tracks[(std::size_t)chosen.first].name : std::string());
        shown["chosen"].set("from", toSeconds(chosen.from, mix));
        shown["chosen"].set("to", toSeconds(chosen.to, mix));
        CORE_ASSERT(shown.isGroup());
        return shown;
    }

    SoundWindow& Editor::getSoundWindow()
    {
        Window* pWindow = find(SoundWindow::TITLE);
        CORE_ASSERT(pWindow != nullptr);
        return static_cast<SoundWindow&>(*pWindow);
    }

    Outcome Editor::openSound(const std::string& path)
    {
        const core::Result<SoundFiles::Open*> opened = getSoundWindow().isRecording() ? core::Result<SoundFiles::Open*>::failure("it's recording, so stop that first") : mSounds.open(path);
        if (!opened.isOk())
        {
            return Outcome::failure(opened.getError());
        }
        CORE_ASSERT(mSounds.getShown() == opened.getValue());
        show(getSoundWindow());
        return describeSound(*opened.getValue());
    }

    void Editor::startSound(const std::string& name, const std::string& thing)
    {
        CORE_ASSERT(mpProject != nullptr);
        getSoundWindow().startNew(name, thing);
        show(getSoundWindow());
    }

    Outcome Editor::addSound(const std::string& name, const SoundMix& mix, const std::string& thing)
    {
        const std::string path = ProjectFiles::tidy((name.starts_with("assets/") ? "" : NEW_FOLDER) + name + (SoundMix::canSave(name) ? "" : ".wav"));
        const core::Result<const Thing*> looked = thing.empty() ? core::Result<const Thing*>(nullptr) : mLibrary.findNamed(thing);
        const core::Result<bool> added = looked.isOk() ? mSounds.add(path, mix) : core::Result<bool>::failure(looked.getError());
        CORE_ASSERT(!name.empty());
        if (!added.isOk())
        {
            return Outcome::failure(added.getError());
        }
        if (!thing.empty())
        {
            core::Data next = core::Data::makeGroup();
            next.set("name", thing);
            next.set("part", "sounds");
            next.set("what", path);
            use("thing add", next);
        }
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return openSound(path);
    }

    Outcome Editor::makeSound(const core::Data& given)
    {
        const std::string name = given.get("name").getText();
        const std::string from = given.get("from").getText();
        const StarterSound* pStarter = findStarterSound(from);
        const bool isCopied = pStarter == nullptr && SoundFiles::isOne(from);
        if (name.empty() || (!from.empty() && pStarter == nullptr && !isCopied))
        {
            return Outcome::failure(name.empty() ? "it needs a name, such as door" : "there's no ready-made sound called " + from + "; \"sound starters\" lists them");
        }
        SoundMix mix;
        mix.tracks.push_back({ .name = "Track 1" });
        if (isCopied)
        {
            const core::Result<SoundMix> read = SoundMix::load(mFiles.getFolder() + "/" + ProjectFiles::tidy(from));
            if (!read.isOk())
            {
                return Outcome::failure("couldn't read " + from + ": " + read.getError());
            }
            mix = read.getValue();
        }
        if (pStarter != nullptr)
        {
            const SoundWay way = { .steps = (float)given.get("pitch").getNumber(), .length = (float)given.get("length").getNumber(1.0), .bright = (float)given.get("bright").getNumber(), .crunchy = (float)given.get("crunchy").getNumber(), .seed = (std::uint32_t)std::clamp<std::int64_t>(given.get("seed").getWhole(), 0, 1000000) };
            mix.tracks.front().name = pStarter->pLabel;
            SoundMix::put(mix.tracks.front(), 0, makeStarter(*pStarter, way));
        }
        CORE_ASSERT(!mix.tracks.empty());
        return addSound(name, mix, given.get("for").getText());
    }

    // One that isn't a .wav becomes one, wherever it's used
    Outcome Editor::saveSound(SoundFiles::Open& sound)
    {
        const std::string from = sound.path;
        const std::string to = std::filesystem::path(from).replace_extension(".wav").generic_string();
        CORE_ASSERT(!from.empty());
        if (!SoundMix::canSave(from))
        {
            const Outcome moved = moveAsset(from, to);
            if (!moved.isOk())
            {
                return moved;
            }
        }
        const core::Result<bool> saved = mSounds.save(sound);
        if (!saved.isOk())
        {
            return Outcome::failure(saved.getError());
        }
        engine::FileChoices choices = mImporter.getChoices(sound.path);
        if (choices.loudness != 1.0f) // Which is in the sound itself from now on
        {
            choices.loudness = 1.0f;
            const core::Result<bool> chosen = mImporter.choose(sound.path, choices);
            chosen.isOk() ? void() : engine::logWarning("EDITOR: %s", chosen.getError().c_str());
        }
        CORE_ASSERT(sound.draft.isSaved());
        return core::Data(sound.path);
    }

    Outcome Editor::saveSounds(const core::Data& given)
    {
        std::vector<SoundFiles::Open*> wanted;
        if (given.get("all").getFlag())
        {
            const std::vector<std::string> unsaved = mSounds.listUnsaved();
            std::transform(unsaved.begin(), unsaved.end(), std::back_inserter(wanted), [this](const std::string& path) { return mSounds.find(path); });
        }
        else
        {
            const core::Result<SoundFiles::Open*> found = findSound(given);
            if (!found.isOk())
            {
                return Outcome::failure(found.getError());
            }
            wanted.push_back(found.getValue());
        }
        core::Data paths = core::Data::makeList();
        for (SoundFiles::Open* pSound : wanted)
        {
            const Outcome saved = saveSound(*pSound);
            if (!saved.isOk())
            {
                return saved;
            }
            paths.add(saved.getValue());
        }
        CORE_ASSERT(paths.getCount() == wanted.size());
        return paths;
    }

    Outcome Editor::changeSound(const core::Data& given, const SoundChange& change)
    {
        const core::Result<SoundFiles::Open*> found = findSound(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        SoundDraft& draft = found.getValue()->draft;
        const Done chosen = chooseGiven(draft, given);
        const Done done = chosen.isOk() ? change(draft, given) : chosen;
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        return done.isOk() ? Outcome(describeSound(*found.getValue())) : Outcome::failure(done.getError());
    }

    Outcome Editor::showSound(const core::Data& given)
    {
        const core::Result<SoundFiles::Open*> found = findSound(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const SoundMix& mix = found.getValue()->draft.getMix();
        core::Data shown = describeSound(*found.getValue());
        const auto round = [](float value) { return std::round((double)value * 100.0) / 100.0; };
        shown.set("rate", mix.rate);
        shown.set("sides", mix.countSides());
        shown.set("loudness", round(SoundDraft::measure(mix)));
        shown.set("usualLoudness", round(SoundDraft::USUAL_LOUDNESS));
        shown.set("peak", round(synth::findPeak(mix.render(SoundMix::Hearing::ALL))));
        shown.set("silent", listSilent(mix));
        core::Data tracks = core::Data::makeList();
        std::for_each(mix.tracks.begin(), mix.tracks.end(), [&mix, &tracks](const SoundMix::Track& track) { tracks.add(describeTrack(mix, track)); });
        shown.set("tracks", std::move(tracks));
        CORE_ASSERT(shown.isGroup());
        return shown;
    }

    void Editor::addSoundCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto hasSound = [this]() { return mSounds.getShown() != nullptr; };
        const auto start = [this](const core::Data& given) -> Outcome
        {
            startSound(given.get("name").getText(), given.get("for").getText());
            return core::Data();
        };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeList();
            std::for_each(mSounds.getAll().begin(), mSounds.getAll().end(), [this, &all](const std::unique_ptr<SoundFiles::Open>& pSound) { all.add(describeSound(*pSound)); });
            return all;
        };
        const auto close = [this](const core::Data& given) -> Outcome
        {
            const core::Result<SoundFiles::Open*> found = findSound(given);
            if (!found.isOk() || (!found.getValue()->draft.isSaved() && !given.get("discard").getFlag()))
            {
                return Outcome::failure(found.isOk() ? found.getValue()->path + " has changes that aren't saved. Save them with \"sound save\", or give them up with --discard" : found.getError());
            }
            const std::string path = found.getValue()->path;
            mSounds.close(path);
            return core::Data(path);
        };
        const auto starters = [](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            std::for_each(listStarterSounds().begin(), listStarterSounds().end(), [&all](const StarterSound& starter) { all.set(std::string(starter.name), std::string(starter.pHelp)); });
            return all;
        };
        const std::vector<Argument> making = { { "name", "such as door, which is put in " + std::string(NEW_FOLDER) + ", or a whole path" }, { "from", "a ready-made one to begin with, as \"sound starters\" lists them, or the file of another", false }, { "pitch", "higher or deeper than the ready-made one, by so many keys of a piano", false, Argument::Kind::NUMBER }, { "length", "times as long", false, Argument::Kind::NUMBER }, { "bright", "from -1 to 1", false, Argument::Kind::NUMBER }, { "crunchy", "from 0 to 1", false, Argument::Kind::NUMBER }, { "seed", "any whole number, for another like it", false, Argument::Kind::WHOLE }, { "for", "something in the Library that it's added to", false } };
        mCommands.add({ .name = "sound new", .help = "Makes a sound in the project and opens it in the Sound Editor", .run = [this](const core::Data& given) { return makeSound(given); }, .arguments = making, .canRun = hasProject });
        mCommands.add({ .name = "sound start", .help = "Shows what a new sound can begin with, in the Sound Editor", .run = start, .arguments = { { "name", "to begin with", false }, { "for", "something in the Library that it's added to", false } }, .menu = "File/New Sound...", .canRun = hasProject });
        mCommands.add({ .name = "sound starters", .help = "Lists the ready-made sounds that a new one can begin with", .run = starters });
        mCommands.add({ .name = "sound changes", .help = "Lists what can be done to a sound, for \"sound change\"", .run = [](const core::Data&) -> Outcome { return explainChanges(); } });
        mCommands.add({ .name = "sound open", .help = "Opens a sound in the Sound Editor", .run = [this](const core::Data& given) { return openSound(ProjectFiles::tidy(given.get("path").getText())); }, .arguments = { { "path", "the file's, such as assets/sounds/door.wav" } }, .canRun = hasProject });
        mCommands.add({ .name = "sound list", .help = "Lists the sounds that are open", .run = list, .canRun = hasProject });
        mCommands.add({ .name = "sound close", .help = "Closes a sound", .run = close, .arguments = { IN, { "discard", "whether to give up changes that aren't saved", false, Argument::Kind::FLAG } }, .canRun = hasSound });
        mCommands.add({ .name = "sound save", .help = "Saves a sound, which the game has from then on. One that isn't a .wav becomes one, wherever it's used", .run = [this](const core::Data& given) { return saveSounds(given); }, .arguments = { IN, { "all", "whether to save all that are open", false, Argument::Kind::FLAG } }, .canRun = hasProject });
        mCommands.add({ .name = "sound show", .help = "Shows a sound's tracks, how loud it is, and where nothing is heard", .run = [this](const core::Data& given) { return showSound(given); }, .arguments = { IN }, .canRun = hasProject });
        addSoundEdits();
        addSoundTracks();
        addSoundPlaying();
        CORE_ASSERT(mCommands.find("sound new") != nullptr);
        CORE_ASSERT(mCommands.find("sound change") != nullptr);
    }

    void Editor::addSoundEdit(const char* pName, const char* pHelp, std::vector<Argument> arguments, const SoundChange& act)
    {
        CORE_ASSERT(pName != nullptr);
        CORE_ASSERT(act != nullptr);
        arguments.push_back(IN);
        mCommands.add({ .name = pName, .help = pHelp, .run = [this, act](const core::Data& given) { return changeSound(given, act); }, .arguments = std::move(arguments), .canRun = [this]() { return mpProject != nullptr; } });
    }

    void Editor::addSoundEdits()
    {
        const auto copy = [this](SoundDraft& draft, const core::Data&)
        {
            getSoundWindow().keepCopied(draft.copy(), draft.getMix().rate);
            return draft.findPart().isPart() ? Done(true) : Done::failure("there's nothing there to copy");
        };
        const auto cut = [copy](SoundDraft& draft, const core::Data& given)
        {
            const Done copied = copy(draft, given);
            return copied.isOk() ? draft.remove() : copied;
        };
        const auto paste = [this](SoundDraft& draft, const core::Data& given)
        {
            const std::size_t at = toFrame(given.get("at").getNumber(), draft.getMix());
            given.has("at") ? draft.choose({ draft.getChosen().first, draft.getChosen().first, at, at }) : void();
            return getSoundWindow().paste(draft);
        };
        const auto split = [](SoundDraft& draft, const core::Data& given)
        {
            const std::size_t at = toFrame(given.get("at").getNumber(), draft.getMix());
            given.has("at") ? draft.choose({ draft.getChosen().first, draft.getChosen().last, at, at }) : void();
            return draft.split();
        };
        const auto apply = [](SoundDraft& draft, const core::Data& given)
        {
            const std::string name = given.get("what").getText();
            const synth::Change* pChange = synth::findChange(name);
            const core::Result<std::vector<float>> values = pChange != nullptr ? readValues(*pChange, given.get("with").getText()) : core::Result<std::vector<float>>::failure("nothing is called " + name + "; \"sound changes\" lists what can be done");
            draft.endTrial(); // As each command is one by itself
            return values.isOk() ? draft.apply(*pChange, values.getValue()) : Done::failure(values.getError());
        };
        const auto undo = [](SoundDraft& draft, const core::Data&) { return draft.undo() ? Done(true) : Done::failure("there's nothing to undo"); };
        const auto redo = [](SoundDraft& draft, const core::Data&) { return draft.redo() ? Done(true) : Done::failure("there's nothing to do again"); };
        const Argument at = { "at", "seconds, or where it's chosen unless given", false, Argument::Kind::NUMBER };
        addSoundEdit("sound choose", "Chooses a part of a sound, which the others then change", { TRACK, FROM, TO }, [](SoundDraft&, const core::Data&) { return Done(true); });
        addSoundEdit("sound cut", "Cuts a part out and keeps it for pasting. What follows moves up", { TRACK, FROM, TO }, cut);
        addSoundEdit("sound copy", "Keeps a part for pasting", { TRACK, FROM, TO }, copy);
        addSoundEdit("sound paste", "Puts what was cut or copied there. What follows moves along if there's no room", { TRACK, at }, paste);
        addSoundEdit("sound delete", "Takes a part out. What follows moves up", { TRACK, FROM, TO }, [](SoundDraft& draft, const core::Data&) { return draft.remove(); });
        addSoundEdit("sound keep", "Cuts off all that's before and after a part", { FROM, TO }, [](SoundDraft& draft, const core::Data&) { return draft.keepOnly(); });
        addSoundEdit("sound silence", "Takes a part out and leaves the gap", { TRACK, FROM, TO }, [](SoundDraft& draft, const core::Data&) { return draft.silence(); });
        addSoundEdit("sound split", "Makes two pieces of one", { TRACK, at }, split);
        addSoundEdit("sound change", "Does something to a part of a sound, or to all of a track, such as an echo", { { "what", "such as echo, pitch, noise or fade-out; \"sound changes\" lists them" }, { "with", "its settings, such as \"late=0.2 loud=0.6\", or the usual ones", false }, TRACK, FROM, TO }, apply);
        addSoundEdit("sound match", "Makes it as loud as a game's other sounds", {}, [](SoundDraft& draft, const core::Data&) { return draft.matchLoudness(); });
        addSoundEdit("sound undo", "Undoes the last change to a sound", {}, undo);
        addSoundEdit("sound redo", "Does again what was undone", {}, redo);
        CORE_ASSERT(mCommands.find("sound change") != nullptr);
    }

    void Editor::addSoundTracks()
    {
        const auto add = [this](SoundDraft& draft, const core::Data& given)
        {
            const std::string path = ProjectFiles::tidy(given.get("path").getText());
            const std::size_t at = toFrame(given.get("at").getNumber(), draft.getMix());
            if (path.empty())
            {
                draft.addTrack(given.get("name").getText(), {}, draft.getMix().rate);
                return Done(true);
            }
            const core::Result<SoundMix> read = mFiles.find(path) != nullptr && SoundFiles::isOne(path) ? SoundMix::load(mFiles.getFolder() + "/" + path) : core::Result<SoundMix>::failure("there's no sound at " + path);
            if (!read.isOk())
            {
                return Done::failure(read.getError());
            }
            draft.addTrack(given.get("name").getText(SoundFiles::getName(path)), read.getValue().render(SoundMix::Hearing::ALL), read.getValue().rate, at);
            return Done(true);
        };
        const auto move = [](SoundDraft& draft, const core::Data& given)
        {
            const int track = draft.getChosen().first;
            const std::vector<SoundMix::Clip>& clips = draft.getMix().tracks[(std::size_t)track].clips;
            const std::int64_t piece = given.get("piece").getWhole(1);
            const core::Result<int> to = given.has("onto") ? draft.find(given.get("onto").getText()) : core::Result<int>(track);
            if (!to.isOk() || piece < 1 || piece > (std::int64_t)clips.size())
            {
                return Done::failure(to.isOk() ? "that track has " + std::to_string(clips.size()) + " pieces" : to.getError());
            }
            const std::size_t at = given.has("at") ? toFrame(given.get("at").getNumber(), draft.getMix()) : clips[(std::size_t)piece - 1].at;
            draft.moveClip(track, (std::size_t)piece - 1, to.getValue(), at);
            return Done(true);
        };
        const auto set = [](SoundDraft& draft, const core::Data& given)
        {
            const int track = draft.getChosen().first;
            SoundMix::Track settings = draft.getMix().tracks[(std::size_t)track];
            settings.name = given.get("name").getText(settings.name);
            settings.gain = (float)given.get("volume").getNumber(settings.gain);
            settings.side = (float)given.get("side").getNumber(settings.side);
            settings.isMuted = given.get("off").getFlag(settings.isMuted);
            draft.setTrack(track, settings, "Track");
            return Done(true);
        };
        const auto remove = [](SoundDraft& draft, const core::Data&)
        {
            const bool canGo = draft.getMix().tracks.size() > 1;
            canGo ? draft.removeTrack(draft.getChosen().first) : void();
            return canGo ? Done(true) : Done::failure("it's the only track");
        };
        const Argument one = { "track", "its name or its number from 1, or the chosen one unless given", false };
        addSoundEdit("sound add", "Adds a track, with another of the project's sounds on it if one is given", { { "path", "the other sound's file", false }, { "at", "seconds from the start", false, Argument::Kind::NUMBER }, { "name", "the track's", false } }, add);
        addSoundEdit("sound move", "Moves a piece of a sound, as near to there as there's room", { { "at", "seconds from the start", false, Argument::Kind::NUMBER }, one, { "piece", "its number from 1, on that track", false, Argument::Kind::WHOLE }, { "onto", "another track", false } }, move);
        addSoundEdit("sound set", "Changes a track", { one, { "volume", "times as loud", false, Argument::Kind::NUMBER }, { "side", "from -1, only on the left, to 1", false, Argument::Kind::NUMBER }, { "name", "what it's called", false }, { "off", "true so that it isn't heard", false, Argument::Kind::FLAG } }, set);
        addSoundEdit("sound remove", "Takes a track out", { one }, remove);
        CORE_ASSERT(mCommands.find("sound add") != nullptr);
    }

    void Editor::addSoundPlaying()
    {
        const auto hasSound = [this]() { return mSounds.getShown() != nullptr; };
        const auto toOutcome = [](const Done& done) { return done.isOk() ? Outcome(core::Data()) : Outcome::failure(done.getError()); };
        const auto play = [this, toOutcome](const core::Data& given) -> Outcome
        {
            const SoundFiles::Open* pSound = mSounds.getShown();
            CORE_ASSERT(pSound != nullptr);
            const SoundMix& mix = pSound->draft.getMix();
            given.has("loop") ? getSoundWindow().setLooping(given.get("loop").getFlag()) : void();
            if (!given.has("from") && !given.has("to"))
            {
                return toOutcome(getSoundWindow().play());
            }
            const std::size_t end = given.has("to") ? toFrame(given.get("to").getNumber(), mix) : mix.countFrames();
            return toOutcome(getSoundWindow().play(std::pair<std::size_t, std::size_t>(toFrame(given.get("from").getNumber(), mix), end)));
        };
        const auto stop = [this](const core::Data&) -> Outcome
        {
            SoundWindow& window = getSoundWindow();
            window.isRecording() ? window.stopRecording() : window.stop();
            return core::Data();
        };
        const auto record = [this, toOutcome](const core::Data&) -> Outcome
        {
            show(getSoundWindow());
            return toOutcome(getSoundWindow().startRecording());
        };
        mCommands.add({ .name = "sound play", .help = "Plays the sound that's in front, or what's chosen in it", .run = play, .arguments = { FROM, TO, { "loop", "whether it goes round and round", false, Argument::Kind::FLAG } }, .canRun = hasSound });
        mCommands.add({ .name = "sound stop", .help = "Stops playing a sound, or recording one", .run = stop, .canRun = [this]() { return mpProject != nullptr; } });
        mCommands.add({ .name = "sound record", .help = "Records with the microphone, onto a track of the sound that's in front or as a new one, until \"sound stop\"", .run = record, .canRun = [this]() { return mpProject != nullptr; } });
        CORE_ASSERT(mCommands.find("sound record") != nullptr);
    }
}
