#include "editor/SongDraft.h"

#include <algorithm>
#include <iterator>
#include <utility>

#include <core/Assert.h>
#include <music/Sounds.h>

namespace editor
{
    using Done = SongDraft::Done;

    namespace
    {
        // A name that nothing has yet, such as "Beat 2"
        template <typename Named>
        std::string makeOther(const std::vector<Named>& all, const std::string& name)
        {
            std::string other = name;
            const auto isTaken = [&other](const Named& each) { return each.name == other; };
            // Bounded: one of so many numbers is free
            for (std::size_t i = 2; std::any_of(all.begin(), all.end(), isTaken) && i < all.size() + 3; i++)
            {
                other = name + " " + std::to_string(i);
            }
            CORE_ASSERT(!other.empty());
            return other;
        }

        template <typename Named>
        Done checkName(const std::vector<Named>& all, const std::string& name, int except)
        {
            for (std::size_t i = 0; i < all.size(); i++)
            {
                if ((int)i != except && all[i].name == name)
                {
                    return Done::failure("there's one called " + name + " already");
                }
            }
            CORE_ASSERT(except < (int)all.size());
            return name.empty() ? Done::failure("it needs a name") : Done(true);
        }
    }

    music::Song SongDraft::makeEmpty()
    {
        music::Song song;
        song.scale = { 0, "" };
        song.instruments = { { .name = "Drums", .sound = "drums", .room = 0.08f }, { .name = "Bass", .sound = "bass", .room = 0.0f }, { .name = "Piano", .sound = "piano" } };
        song.patterns = { { .name = "Pattern 1", .bars = 2 } };
        song.blocks = { { .pattern = 0, .bar = 0, .bars = 4 } };
        CORE_ASSERT(song.countBars() == 4);
        return song;
    }

    void SongDraft::keepChoice()
    {
        mInstrument = std::clamp(mInstrument, mSong.instruments.empty() ? -1 : 0, (int)mSong.instruments.size() - 1);
        const int before = mPattern;
        mPattern = std::clamp(mPattern, mSong.patterns.empty() ? -1 : 0, (int)mSong.patterns.size() - 1);
        const std::size_t count = mPattern >= 0 ? mSong.patterns[(std::size_t)mPattern].notes.size() : 0;
        before != mPattern ? mNotes.clear() : (void)std::erase_if(mNotes, [count](std::size_t note) { return note >= count; });
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        CORE_ASSERT(mInstrument < (int)mSong.instruments.size());
    }

    void SongDraft::change(music::Song song, const std::string& what, unsigned int gesture)
    {
        CORE_ASSERT(!what.empty());
        const bool isSame = gesture != 0 && gesture == mGesture && !mPast.empty();
        if (!isSame)
        {
            mPast.push_back(take(what));
            mPast.size() > MOST_STEPS ? (void)mPast.erase(mPast.begin()) : void();
        }
        mGesture = gesture;
        mSong = std::move(song);
        mFuture.clear();
        mVersion++;
        mLast++;
        mStep = mLast;
        keepChoice();
        CORE_ASSERT(!mPast.empty());
    }

    void SongDraft::restore(Step step)
    {
        CORE_ASSERT(step.step <= mLast);
        mSong = std::move(step.song);
        mInstrument = step.instrument;
        mPattern = step.pattern;
        mStep = step.step;
        mNotes.clear();
        mGesture = 0;
        mVersion++;
        keepChoice();
        CORE_ASSERT(mVersion > 0);
    }

    bool SongDraft::undo()
    {
        CORE_ASSERT(mPast.size() <= MOST_STEPS + 1);
        if (mPast.empty())
        {
            return false;
        }
        Step step = std::move(mPast.back());
        mPast.pop_back();
        mFuture.push_back(take(step.what));
        restore(std::move(step));
        CORE_ASSERT(!mFuture.empty());
        return true;
    }

    bool SongDraft::redo()
    {
        CORE_ASSERT(mStep <= mLast);
        if (mFuture.empty())
        {
            return false;
        }
        Step step = std::move(mFuture.back());
        mFuture.pop_back();
        mPast.push_back(take(step.what));
        restore(std::move(step));
        CORE_ASSERT(!mPast.empty());
        return true;
    }

    void SongDraft::chooseInstrument(int instrument)
    {
        mInstrument = instrument;
        mNotes.clear();
        keepChoice();
        CORE_ASSERT(mNotes.empty());
    }

    void SongDraft::choosePattern(int pattern)
    {
        mPattern = pattern;
        mNotes.clear();
        keepChoice();
        CORE_ASSERT(mNotes.empty());
    }

    void SongDraft::chooseNotes(std::vector<std::size_t> notes)
    {
        std::sort(notes.begin(), notes.end());
        notes.erase(std::unique(notes.begin(), notes.end()), notes.end());
        mNotes = std::move(notes);
        keepChoice();
        CORE_ASSERT(std::is_sorted(mNotes.begin(), mNotes.end()));
    }

    bool SongDraft::isChosen(std::size_t note) const
    {
        return std::binary_search(mNotes.begin(), mNotes.end(), note);
    }

    core::Result<int> SongDraft::findInstrument(const std::string& name) const
    {
        const int found = name.empty() ? mInstrument : mSong.findInstrument(name);
        CORE_ASSERT(found < (int)mSong.instruments.size());
        return found >= 0 ? core::Result<int>(found) : core::Result<int>::failure(name.empty() ? "it has no instruments" : "it has no instrument called " + name);
    }

    core::Result<int> SongDraft::findPattern(const std::string& name) const
    {
        const int found = name.empty() ? mPattern : mSong.findPattern(name);
        CORE_ASSERT(found < (int)mSong.patterns.size());
        return found >= 0 ? core::Result<int>(found) : core::Result<int>::failure(name.empty() ? "it has no patterns" : "it has no pattern called " + name);
    }

    Done SongDraft::addInstrument(const std::string& name, const std::string& sound)
    {
        CORE_ASSERT(mInstrument < (int)mSong.instruments.size());
        const music::SoundKind* pKind = music::findSound(sound);
        if (sound.empty())
        {
            return Done::failure("it needs a sound, such as piano");
        }
        music::Song song = mSong;
        const std::string usual = pKind != nullptr ? pKind->pLabel : sound.substr(sound.find_last_of('/') + 1);
        const bool isLow = pKind != nullptr && (pKind->isDrums || pKind->high < 60);
        song.instruments.push_back({ .name = makeOther(song.instruments, name.empty() ? usual : name), .sound = pKind != nullptr ? pKind->pName : sound, .room = isLow ? 0.05f : 0.2f });
        change(std::move(song), "New Instrument");
        chooseInstrument((int)mSong.instruments.size() - 1);
        CORE_ASSERT(mInstrument >= 0);
        return true;
    }

    Done SongDraft::setInstrument(int which, const music::Instrument& instrument, unsigned int gesture)
    {
        if (!CORE_ASSERT(which >= 0 && which < (int)mSong.instruments.size()))
        {
            return Done::failure("there's no such instrument");
        }
        Done named = checkName(mSong.instruments, instrument.name, which);
        if (!named.isOk() || instrument == mSong.instruments[(std::size_t)which])
        {
            return named;
        }
        music::Song song = mSong;
        music::Instrument& set = song.instruments[(std::size_t)which];
        set = instrument;
        set.volume = std::clamp(set.volume, 0.0f, 2.0f);
        set.side = std::clamp(set.side, -1.0f, 1.0f);
        set.room = std::clamp(set.room, 0.0f, 1.0f);
        set.bright = std::clamp(set.bright, -1.0f, 1.0f);
        set.soft = std::clamp(set.soft, -1.0f, 1.0f);
        set.ring = std::clamp(set.ring, -1.0f, 1.0f);
        set.from = std::clamp(set.from, 0.0f, 1.0f);
        change(std::move(song), "Instrument", gesture);
        CORE_ASSERT(!mSong.instruments.empty());
        return true;
    }

    Done SongDraft::removeInstrument(int which)
    {
        CORE_ASSERT(mInstrument < (int)mSong.instruments.size());
        if (which < 0 || which >= (int)mSong.instruments.size())
        {
            return Done::failure("there's no such instrument");
        }
        music::Song song = mSong;
        song.removeInstrument(which);
        change(std::move(song), "Remove Instrument");
        mNotes.clear();
        CORE_ASSERT(mInstrument < (int)mSong.instruments.size());
        return true;
    }

    Done SongDraft::addPattern(const std::string& name, int bars)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (bars < 1 || bars > music::Song::MOST_BARS)
        {
            return Done::failure("it can have 1 to " + std::to_string(music::Song::MOST_BARS) + " bars");
        }
        music::Song song = mSong;
        song.patterns.push_back({ .name = makeOther(song.patterns, name.empty() ? "Pattern " + std::to_string(song.patterns.size() + 1) : name), .bars = bars });
        change(std::move(song), "New Pattern");
        choosePattern((int)mSong.patterns.size() - 1);
        CORE_ASSERT(mPattern >= 0);
        return true;
    }

    Done SongDraft::copyPattern(int which, const std::string& name)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (which < 0 || which >= (int)mSong.patterns.size())
        {
            return Done::failure("there's no such pattern");
        }
        music::Song song = mSong;
        music::Pattern copy = song.patterns[(std::size_t)which];
        copy.name = makeOther(song.patterns, name.empty() ? copy.name : name);
        song.patterns.push_back(std::move(copy));
        change(std::move(song), "Copy Pattern");
        choosePattern((int)mSong.patterns.size() - 1);
        CORE_ASSERT(mPattern >= 0);
        return true;
    }

    Done SongDraft::setPattern(int which, const std::string& name, int bars, float tight, unsigned int gesture)
    {
        if (!CORE_ASSERT(which >= 0 && which < (int)mSong.patterns.size()))
        {
            return Done::failure("there's no such pattern");
        }
        Done named = checkName(mSong.patterns, name, which);
        const music::Pattern& before = mSong.patterns[(std::size_t)which];
        if (!named.isOk() || (before.name == name && before.bars == bars && before.tight == tight))
        {
            return named;
        }
        music::Song song = mSong;
        music::Pattern& pattern = song.patterns[(std::size_t)which];
        pattern.name = name;
        pattern.bars = std::clamp(bars, 1, music::Song::MOST_BARS);
        pattern.tight = std::clamp(tight, 0.0f, 1.0f);
        change(std::move(song), "Pattern", gesture);
        CORE_ASSERT(mPattern >= 0);
        return true;
    }

    Done SongDraft::removePattern(int which)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (which < 0 || which >= (int)mSong.patterns.size())
        {
            return Done::failure("there's no such pattern");
        }
        music::Song song = mSong;
        song.removePattern(which);
        change(std::move(song), "Remove Pattern");
        mNotes.clear();
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        return true;
    }

    Done SongDraft::changeNotes(music::Song song, const std::string& what, unsigned int gesture, const std::vector<music::Note>& changed, bool isReplacing)
    {
        CORE_ASSERT(mPattern >= 0);
        std::vector<music::Note>& notes = song.patterns[(std::size_t)mPattern].notes;
        const auto isCovered = [&changed](const music::Note& note) { return std::any_of(changed.begin(), changed.end(), [&note](const music::Note& each) { return each.start == note.start && each.key == note.key && each.instrument == note.instrument; }); };
        isReplacing ? (void)std::erase_if(notes, isCovered) : void();
        notes.insert(notes.end(), changed.begin(), changed.end());
        song.sortNotes(mPattern);
        std::vector<std::size_t> chosen;
        for (std::size_t i = 0; i < notes.size(); i++)
        {
            std::find(changed.begin(), changed.end(), notes[i]) != changed.end() ? chosen.push_back(i) : void();
        }
        change(std::move(song), what, gesture);
        chooseNotes(std::move(chosen));
        CORE_ASSERT(mNotes.size() <= mSong.patterns[(std::size_t)mPattern].notes.size());
        return true;
    }

    Done SongDraft::putNotes(const std::vector<music::Note>& notes, const std::string& what, unsigned int gesture)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (mPattern < 0 || notes.empty())
        {
            return Done::failure(mPattern < 0 ? "add a pattern first" : "there are no notes to put");
        }
        const int end = mSong.patterns[(std::size_t)mPattern].bars * mSong.meter.getBar();
        const bool isFine = std::all_of(notes.begin(), notes.end(), [this, end](const music::Note& note) { return note.instrument >= 0 && note.instrument < (int)mSong.instruments.size() && note.start >= 0 && note.start < end && note.length > 0 && note.key >= 0 && note.key < 128; });
        CORE_ASSERT(end > 0);
        return isFine ? changeNotes(mSong, what, gesture, notes, true) : Done::failure("they have to start inside the pattern");
    }

    Done SongDraft::moveNotes(int ticks, int keys, unsigned int gesture)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (mNotes.empty() || mPattern < 0)
        {
            return Done::failure("choose some notes first");
        }
        music::Song song = mSong;
        std::vector<music::Note>& notes = song.patterns[(std::size_t)mPattern].notes;
        const int end = song.patterns[(std::size_t)mPattern].bars * song.meter.getBar();
        int least = end;
        int most = 0;
        int low = 127;
        int high = 0;
        for (const std::size_t which : mNotes)
        {
            least = std::min(least, notes[which].start);
            most = std::max(most, notes[which].start);
            low = std::min(low, notes[which].key);
            high = std::max(high, notes[which].key);
        }
        const int along = std::clamp(ticks, -least, std::max(end - 1 - most, 0));
        const int up = std::clamp(keys, -low, 127 - high);
        if (along == 0 && up == 0)
        {
            return true;
        }
        std::vector<music::Note> moved;
        for (std::size_t i = mNotes.size(); i-- > 0;)
        {
            music::Note note = notes[mNotes[i]];
            note.start += along;
            note.key += up;
            moved.push_back(note);
            notes.erase(notes.begin() + (std::ptrdiff_t)mNotes[i]);
        }
        CORE_ASSERT(!moved.empty());
        return changeNotes(std::move(song), "Move Notes", gesture, moved, gesture == 0); // While they're dragged they only pass over others
    }

    Done SongDraft::stretchNotes(int ticks, unsigned int gesture)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (mNotes.empty() || mPattern < 0)
        {
            return Done::failure("choose some notes first");
        }
        music::Song song = mSong;
        const std::vector<std::size_t> chosen = mNotes;
        for (const std::size_t which : chosen)
        {
            music::Note& note = song.patterns[(std::size_t)mPattern].notes[which];
            note.length = std::max(note.length + ticks, music::BEAT / 16);
        }
        change(std::move(song), "Note Lengths", gesture);
        CORE_ASSERT(mNotes == chosen);
        return true;
    }

    Done SongDraft::setLoudness(float loud, unsigned int gesture)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (mNotes.empty() || mPattern < 0)
        {
            return Done::failure("choose some notes first");
        }
        music::Song song = mSong;
        for (const std::size_t which : mNotes)
        {
            song.patterns[(std::size_t)mPattern].notes[which].loud = std::clamp(loud, 0.01f, 1.0f);
        }
        change(std::move(song), "How Hard", gesture);
        CORE_ASSERT(!mNotes.empty());
        return true;
    }

    Done SongDraft::removeNotes()
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (mNotes.empty() || mPattern < 0)
        {
            return Done::failure("choose some notes first");
        }
        music::Song song = mSong;
        std::vector<music::Note>& notes = song.patterns[(std::size_t)mPattern].notes;
        for (std::size_t i = mNotes.size(); i-- > 0;)
        {
            CORE_ASSERT(mNotes[i] < notes.size());
            notes.erase(notes.begin() + (std::ptrdiff_t)mNotes[i]);
        }
        change(std::move(song), "Delete Notes");
        mNotes.clear();
        return true;
    }

    Done SongDraft::clear(int pattern, int instrument)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (pattern < 0 || pattern >= (int)mSong.patterns.size())
        {
            return Done::failure("there's no such pattern");
        }
        music::Song song = mSong;
        const std::size_t gone = std::erase_if(song.patterns[(std::size_t)pattern].notes, [instrument](const music::Note& note) { return note.instrument == instrument; });
        CORE_ASSERT(instrument < (int)mSong.instruments.size());
        gone > 0 ? change(std::move(song), "Clear") : void();
        mNotes.clear();
        return true;
    }

    Done SongDraft::putMeant(const music::Song& before, const music::Meant& meant, int instrument, bool isOver, unsigned int gesture)
    {
        CORE_ASSERT(mInstrument < (int)mSong.instruments.size());
        if (meant.notes.empty() || instrument < 0 || instrument >= (int)mSong.instruments.size() || mPattern < 0 || mPattern >= (int)before.patterns.size())
        {
            return Done::failure(meant.notes.empty() ? "nothing was played" : "it needs an instrument and a pattern to go in");
        }
        music::Song song = mSong;
        const auto hasNotes = [](const music::Pattern& pattern) { return !pattern.notes.empty(); };
        // The first beat sets the song's own speed and swing. After that it's the song that counts.
        const bool isFirst = std::none_of(before.patterns.begin(), before.patterns.end(), hasNotes);
        song.tempo = isFirst ? std::clamp(meant.tempo, music::Song::SLOWEST, music::Song::FASTEST) : song.tempo;
        song.swing = isFirst ? meant.swing : song.swing;
        music::Pattern& pattern = song.patterns[(std::size_t)mPattern];
        pattern.notes = before.patterns[(std::size_t)mPattern].notes;
        std::erase_if(pattern.notes, [&song](const music::Note& note) { return note.instrument >= (int)song.instruments.size(); });
        pattern.bars = before.patterns[(std::size_t)mPattern].bars;
        pattern.bars = isOver ? pattern.bars : std::min(meant.bars, music::Song::MOST_BARS);
        isOver ? 0 : std::erase_if(pattern.notes, [instrument](const music::Note& note) { return note.instrument == instrument; });
        const int end = pattern.bars * song.meter.getBar();
        for (music::Note note : meant.notes)
        {
            note.instrument = instrument;
            note.late = note.late == 0 ? 1 : note.late; // So it's known to have been played in
            note.start %= end;
            std::erase_if(pattern.notes, [&note](const music::Note& each) { return each.start == note.start && each.key == note.key && each.instrument == note.instrument; });
            pattern.notes.push_back(note);
        }
        song.sortNotes(mPattern);
        change(std::move(song), "Play In", gesture);
        mNotes.clear();
        CORE_ASSERT(end > 0);
        return true;
    }

    Done SongDraft::lineUp(int instrument, float busy, unsigned int gesture)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (mPattern < 0)
        {
            return Done::failure("it has no patterns");
        }
        music::Song song = mSong;
        music::lineUpAgain(song, mPattern, instrument, std::clamp(busy, 0.0f, 1.0f));
        song != mSong ? change(std::move(song), "Line Up", gesture) : void();
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        return true;
    }

    Done SongDraft::putBlock(const music::Block& block)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (block.pattern < 0 || block.pattern >= (int)mSong.patterns.size() || block.bar < 0 || block.bars < 1 || block.getEnd() > music::Song::MOST_BARS || block.row < 0)
        {
            return Done::failure("it needs one of the song's patterns, and a bar from 1 to " + std::to_string(music::Song::MOST_BARS));
        }
        music::Song song = mSong;
        std::erase_if(song.blocks, [&block](const music::Block& other) { return other.row == block.row && other.bar < block.getEnd() && block.bar < other.getEnd(); });
        song.blocks.push_back(block);
        change(std::move(song), "Put Pattern");
        CORE_ASSERT(!mSong.blocks.empty());
        return true;
    }

    Done SongDraft::moveBlock(std::size_t which, const music::Block& block, unsigned int gesture)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (which >= mSong.blocks.size() || block.bar < 0 || block.bars < 1 || block.row < 0 || block.getEnd() > music::Song::MOST_BARS)
        {
            return Done::failure("it can't go there");
        }
        for (std::size_t i = 0; i < mSong.blocks.size(); i++)
        {
            const music::Block& other = mSong.blocks[i];
            if (i != which && other.row == block.row && other.bar < block.getEnd() && block.bar < other.getEnd())
            {
                return Done::failure("there's another in the way");
            }
        }
        if (block == mSong.blocks[which])
        {
            return true;
        }
        music::Song song = mSong;
        song.blocks[which] = block;
        change(std::move(song), "Move Pattern", gesture);
        CORE_ASSERT(mSong.blocks[which] == block);
        return true;
    }

    Done SongDraft::removeBlock(std::size_t which)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        if (which >= mSong.blocks.size())
        {
            return Done::failure("nothing is played there");
        }
        music::Song song = mSong;
        song.blocks.erase(song.blocks.begin() + (std::ptrdiff_t)which);
        change(std::move(song), "Take Pattern Out");
        CORE_ASSERT(which <= mSong.blocks.size());
        return true;
    }

    Done SongDraft::setPart(const std::string& name, const music::Part& part, unsigned int gesture)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        const auto it = std::find_if(mSong.parts.begin(), mSong.parts.end(), [&name](const music::Part& each) { return each.name == name; });
        const std::ptrdiff_t which = it != mSong.parts.end() ? it - mSong.parts.begin() : -1;
        const Done named = checkName(mSong.parts, part.name, (int)which);
        if (!named.isOk() || part.bar < 0 || part.bars < 1 || part.getEnd() > music::Song::MOST_BARS)
        {
            return named.isOk() ? Done::failure("it has to be inside the song") : named;
        }
        for (const music::Part& other : mSong.parts)
        {
            if (other.name != name && other.bar < part.getEnd() && part.bar < other.getEnd())
            {
                return Done::failure(other.name + " is there already");
            }
        }
        music::Song song = mSong;
        which >= 0 ? (void)(song.parts[(std::size_t)which] = part) : song.parts.push_back(part);
        for (music::Part& other : song.parts)
        {
            other.to = other.to == name ? part.name : other.to; // They go on to it by its new name
        }
        std::sort(song.parts.begin(), song.parts.end(), [](const music::Part& a, const music::Part& b) { return a.bar < b.bar; });
        change(std::move(song), "Part", gesture);
        CORE_ASSERT(!mSong.parts.empty());
        return true;
    }

    Done SongDraft::removePart(const std::string& name)
    {
        CORE_ASSERT(mPattern < (int)mSong.patterns.size());
        music::Song song = mSong;
        const std::size_t gone = std::erase_if(song.parts, [&name](const music::Part& part) { return part.name == name; });
        CORE_ASSERT(gone <= 1);
        if (gone == 0)
        {
            return Done::failure("it has no part called " + name);
        }
        change(std::move(song), "Remove Part");
        return true;
    }
}
