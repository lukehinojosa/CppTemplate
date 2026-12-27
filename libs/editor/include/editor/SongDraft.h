#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include <core/Result.h>
#include <music/Harmony.h>
#include <music/Song.h>
#include <music/Timing.h>

namespace editor
{
    // A song that's being worked on, with each change it can go back over
    class SongDraft
    {
    public:
        using Done = core::Result<bool>;

        explicit SongDraft(music::Song song) : mSong(std::move(song)) {}

        // One with a few instruments and an empty pattern, to start from nothing
        static music::Song makeEmpty();

        const music::Song& getSong() const { return mSong; }
        // Goes up with every change
        int getVersion() const { return mVersion; }
        [[nodiscard]] bool isSaved() const { return mStep == mSavedStep; }
        void noteSaved() { mSavedStep = mStep; }

        // Those with the same gesture, other than 0, are one step to undo, such as while something is dragged
        void change(music::Song song, const std::string& what, unsigned int gesture = 0);
        [[nodiscard]] bool undo();
        [[nodiscard]] bool redo();
        // What that would undo, or empty
        std::string getUndoName() const { return mPast.empty() ? std::string() : mPast.back().what; }
        std::string getRedoName() const { return mFuture.empty() ? std::string() : mFuture.back().what; }

        // What's worked on. Each is -1 when there are none.
        int getInstrument() const { return mInstrument; }
        int getPattern() const { return mPattern; }
        void chooseInstrument(int instrument);
        void choosePattern(int pattern);
        // Of the chosen pattern, by their places in it
        const std::vector<std::size_t>& getNotes() const { return mNotes; }
        void chooseNotes(std::vector<std::size_t> notes);
        [[nodiscard]] bool isChosen(std::size_t note) const;
        // By name or number, or the chosen one when that's empty
        [[nodiscard]] core::Result<int> findInstrument(const std::string& name) const;
        [[nodiscard]] core::Result<int> findPattern(const std::string& name) const;

        [[nodiscard]] Done addInstrument(const std::string& name, const std::string& sound);
        [[nodiscard]] Done setInstrument(int which, const music::Instrument& instrument, unsigned int gesture = 0);
        [[nodiscard]] Done removeInstrument(int which);

        [[nodiscard]] Done addPattern(const std::string& name, int bars);
        [[nodiscard]] Done copyPattern(int which, const std::string& name);
        // Its name, how long it is and how tightly it's played
        [[nodiscard]] Done setPattern(int which, const std::string& name, int bars, float tight, unsigned int gesture = 0);
        [[nodiscard]] Done removePattern(int which);

        // Into the chosen pattern, which are chosen then. One that's there already at the same place and key makes way.
        [[nodiscard]] Done putNotes(const std::vector<music::Note>& notes, const std::string& what, unsigned int gesture = 0);
        // The chosen ones, by so many ticks and keys, as far as there's room
        [[nodiscard]] Done moveNotes(int ticks, int keys, unsigned int gesture = 0);
        [[nodiscard]] Done stretchNotes(int ticks, unsigned int gesture = 0);
        [[nodiscard]] Done setLoudness(float loud, unsigned int gesture = 0);
        [[nodiscard]] Done removeNotes();
        // All that an instrument plays in a pattern
        [[nodiscard]] Done clear(int pattern, int instrument);

        // What was tapped, as it was meant, into the pattern as it was before that. Over what's there it goes round, or else
        // the pattern becomes as long as that.
        [[nodiscard]] Done putMeant(const music::Song& before, const music::Meant& meant, int instrument, bool isOver, unsigned int gesture = 0);
        [[nodiscard]] Done lineUp(int instrument, float busy, unsigned int gesture = 0);

        // Over any others that are in its way on that row
        [[nodiscard]] Done putBlock(const music::Block& block);
        [[nodiscard]] Done moveBlock(std::size_t which, const music::Block& block, unsigned int gesture = 0);
        [[nodiscard]] Done removeBlock(std::size_t which);

        // Adds it unless there's one by that name
        [[nodiscard]] Done setPart(const std::string& name, const music::Part& part, unsigned int gesture = 0);
        [[nodiscard]] Done removePart(const std::string& name);

    private:
        struct Step
        {
            music::Song song;
            std::string what;
            int instrument = 0;
            int pattern = 0;
            int step = 0;
        };

        static constexpr std::size_t MOST_STEPS = 300;

        Step take(const std::string& what) const { return { mSong, what, mInstrument, mPattern, mStep }; }
        void restore(Step step);
        void keepChoice(); // Within what there is
        // Puts notes into a song that takes the place of this one. Any at the same place and key can make way.
        [[nodiscard]] Done changeNotes(music::Song song, const std::string& what, unsigned int gesture, const std::vector<music::Note>& changed, bool isReplacing);

        music::Song mSong;
        std::vector<Step> mPast;
        std::vector<Step> mFuture;
        unsigned int mGesture = 0;
        int mVersion = 0;
        int mStep = 0; // Which state this is, so that going back to the saved one is noticed
        int mSavedStep = 0;
        int mLast = 0;
        int mInstrument = 0;
        int mPattern = 0;
        std::vector<std::size_t> mNotes;
    };
}
