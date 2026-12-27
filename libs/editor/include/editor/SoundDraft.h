#pragma once

#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include <core/Result.h>

#include "SoundMix.h"

namespace editor
{
    // A sound that's being worked on, with what's chosen in it and all that was done to it so that it can be undone
    class SoundDraft
    {
    public:
        using Done = core::Result<bool>;

        static constexpr std::size_t MOST_STEPS = 200; // That can be undone
        static constexpr std::size_t MOST_KEPT = std::size_t{ 1 } << 28; // Samples in all of those together, about a gigabyte
        static constexpr float USUAL_LOUDNESS = -20.0f; // Of a game's sounds, as synth::loudness() measures them

        // Some tracks next to each other, and a stretch of them, or only a place when that has no length
        struct Chosen
        {
            int first = 0;
            int last = 0;
            std::size_t from = 0;
            std::size_t to = 0;

            [[nodiscard]] bool isPart() const { return to > from; }
            [[nodiscard]] bool has(int track) const { return track >= first && track <= last; }
        };

        // Something from synth::listChanges() that can still be changed, until anything else is done
        struct Trial
        {
            const synth::Change* pChange = nullptr;
            std::vector<float> values;
            SoundMix before;
            Chosen part;
            Chosen chosen; // As it was
            unsigned int gesture = 0;
        };

        explicit SoundDraft(SoundMix mix) : mMix(std::move(mix)) {}

        const SoundMix& getMix() const { return mMix; }
        // Another number each time it changes
        int getVersion() const { return mVersion; }

        const Chosen& getChosen() const { return mChosen; }
        void choose(Chosen chosen);
        // By its name or its number from 1
        core::Result<int> find(const std::string& name) const;
        // What a change is done to: what's chosen, or else all there is on those tracks
        Chosen findPart() const;

        // Changes with the same gesture are undone together, such as all that comes of one drag. 0 is one by itself.
        void change(SoundMix mix, const std::string& what, unsigned int gesture = 0);

        // One for each chosen track
        std::vector<synth::Sides> copy() const;
        [[nodiscard]] Done remove(); // What follows moves up
        [[nodiscard]] Done silence();
        [[nodiscard]] Done keepOnly();
        [[nodiscard]] Done split();
        // Over what's chosen or at that place, with what follows moving along when there's no room
        [[nodiscard]] Done paste(const std::vector<synth::Sides>& pieces, int rate);

        // The same one again, one after another, is still one change with other values
        [[nodiscard]] Done apply(const synth::Change& change, std::span<const float> values);
        const Trial* getTrial() const { return mTrial.has_value() ? &*mTrial : nullptr; }
        void endTrial() { mTrial.reset(); }
        // As loud as a game's other sounds
        [[nodiscard]] Done matchLoudness();

        // Below the others, and chosen from then on
        void addTrack(const std::string& name, synth::Sides sides, int rate, std::size_t at = 0);
        void removeTrack(int track);
        // All but its pieces
        void setTrack(int track, const SoundMix::Track& settings, const std::string& what, unsigned int gesture = 0);
        // While it's worked on. It isn't saved, nor undone.
        void setAlone(int track, bool isAlone);
        // To another place, as near to that as there's room. Gives which one of that track's it is then.
        std::size_t moveClip(int track, std::size_t clip, int to, std::size_t at, unsigned int gesture = 0);
        void fadeClip(int track, std::size_t clip, std::size_t in, std::size_t out, unsigned int gesture = 0);
        // Shows more or less of its recording. Both are where it starts and ends.
        void trimClip(int track, std::size_t clip, std::size_t from, std::size_t to, unsigned int gesture = 0);

        [[nodiscard]] bool undo();
        [[nodiscard]] bool redo();
        // What would be, such as "Echo", or empty when there's nothing
        std::string getUndoName() const { return mPast.empty() ? std::string() : mPast.back().what; }
        std::string getRedoName() const { return mFuture.empty() ? std::string() : mFuture.back().what; }

        [[nodiscard]] bool isSaved() const { return mSaved == mStep; }
        void noteSaved() { mSaved = mStep; }

        // At its loudest moment, or far below nought when it's silent
        static float measure(const SoundMix& mix);

    private:
        struct Step
        {
            SoundMix mix; // As it is without it
            std::string what;
            Chosen chosen;
            int number = 0; // Of how it is without it
        };

        void put(Step& step);
        void forget();
        [[nodiscard]] bool isClip(int track, std::size_t clip) const;

        static constexpr unsigned int TRIALS = 1U << 31; // Those gestures and up are this class's own

        SoundMix mMix;
        std::vector<Step> mPast;
        std::vector<Step> mFuture;
        Chosen mChosen;
        std::optional<Trial> mTrial;
        int mVersion = 0;
        int mStep = 0; // Which of the ways it has been this is
        int mLast = 0;
        int mSaved = 0;
        unsigned int mGesture = 0;
        unsigned int mTrials = TRIALS;
    };
}
