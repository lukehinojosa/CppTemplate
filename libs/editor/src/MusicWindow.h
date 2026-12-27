#pragma once

#include <array>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <imgui.h>

#include <music/Midi.h>
#include <music/Timing.h>

#include "SongPlayer.h"
#include "StarterSongs.h"
#include "editor/Commands.h"
#include "editor/SongFiles.h"
#include "editor/Window.h"

namespace editor
{
    // For making music: patterns of notes that are drawn, played or tapped in, the song that they make, and how that follows
    // the game
    class MusicWindow : public Window
    {
    public:
        static constexpr const char* TITLE = "Music Maker";
        using Done = SongDraft::Done;

        MusicWindow();

        void onDraw() override;
        void onUpdate(float dt) override;
        void onCommands(Commands& commands) override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // Lets someone pick what to begin with
        void startNew(const std::string& name);

        // Shows it as well. A MIDI file becomes a song first.
        core::Result<core::Data> openSong(const std::string& path);

        // From a bar, the chosen pattern or the whole song
        [[nodiscard]] Done play(bool isPattern, int bar = 0);
        void stop();
        [[nodiscard]] bool isPlaying() const { return mPlayer.get().getPlace().isPlaying; }

    private:
        friend struct MusicTester; // In tests/EditorMusicTests.cpp

        using Open = SongFiles::Open;

        // Playing notes in, by hand
        struct Tapping
        {
            enum class Stage
            {
                OFF,
                READY,
                GOING,
                DONE // It's in the pattern, and can still be heard another way
            };

            Stage stage = Stage::OFF;
            bool hasClick = true;
            bool isOver = false; // Round and round, over what's in the pattern
            int key = 38; // That the space bar plays
            double zero = 0.0; // When the first beat was
            bool isZeroKnown = false;
            std::vector<music::Tap> taps;
            std::map<int, std::size_t> held; // Which of those a key is still held for
            float busy = 0.5f;
            float speed = 1.0f;
            music::Meant meant;
            unsigned int gesture = 0;
            music::Song before; // As the song was, to line it up again from
            int pattern = 0; // That it goes in
        };

        // Which part of a pattern is seen
        struct View
        {
            double start = 0.0; // Ticks
            double wide = 0.2; // Pixels for each tick
            float top = 0.0f; // Rows
            bool isAll = true; // Whether the whole pattern is seen
            ImVec2 corner = {};
            ImVec2 size = {};
            float tall = 16.0f; // Pixels for each row

            float findX(double tick) const { return corner.x + (float)((tick - start) * wide); }
            double findTick(float x) const { return start + (double)(x - corner.x) / wide; }
        };

        enum class Hold
        {
            NOTHING,
            MOVE,
            STRETCH,
            BOX,
            LOUDNESS,
            BLOCK,
            BLOCK_END,
            PART,
            PART_END
        };

        struct Held
        {
            Hold what = Hold::NOTHING;
            int tick = 0; // Where the mouse took it
            int key = 60;
            int movedTicks = 0;
            int movedKeys = 0;
            ImVec2 from = {};
            std::size_t block = 0;
            music::Block blockWas;
            std::string part;
            music::Part partWas;
        };

        SongFiles& getSongs() const;
        SongDraft* getDraft() const;
        void useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values);
        void tell(const Done& done);
        void hear(const SongDraft& draft); // As it is now
        [[nodiscard]] bool isDrums(const SongDraft& draft) const;

        // In MusicWindow.cpp
        void drawTabs();
        void drawTab(Open& song, bool isMoved, const std::string& shown);
        void drawFileButtons(const Open& song);
        void drawOpen();
        void drawElsewhere(Open& song);
        void drawWork(Open& song);
        void drawTransport(SongDraft& draft);
        void drawTiming(SongDraft& draft);
        void readKeys(Open& song);
        void readNoteKeys(SongDraft& draft);
        [[nodiscard]] Done pasteNotes(SongDraft& draft);

        // In MusicStart.cpp
        void drawStart();
        void drawStarters();
        void drawNew();
        void hearStarter(const StarterSong& starter);

        // In MusicTapping.cpp
        void startTapping(bool isReady);
        void goTapping();
        void finishTapping();
        void cancelTapping();
        void lineUpTaps(SongDraft& draft);
        void noteDown(SongDraft& draft, int key, float loud, double ago);
        void noteUp(const SongDraft& draft, int key, double ago);
        void readPlaying(SongDraft& draft);
        void readMidi(SongDraft& draft);
        int findTypedKey(const SongDraft& draft, int place) const;
        void updateClock();
        void drawTapping(SongDraft& draft);
        void drawTappingButtons(SongDraft& draft);
        void drawTapped(SongDraft& draft);
        void drawTaps(const SongDraft& draft, ImVec2 size);

        // In MusicPattern.cpp
        void drawPatterns(SongDraft& draft);
        void drawPatternMenu(SongDraft& draft, int which);
        void drawNotesBar(SongDraft& draft);
        void drawNotes(SongDraft& draft);
        void drawKeys(SongDraft& draft, ImVec2 corner);
        void listRows(const SongDraft& draft);
        void drawRows(const SongDraft& draft);
        void drawGrid(const SongDraft& draft);
        void drawNote(const SongDraft& draft, std::size_t which, bool isGhost);
        void drawLoudness(SongDraft& draft, ImVec2 corner, ImVec2 size);
        void moveView(const SongDraft& draft);
        void clickNotes(SongDraft& draft);
        void dragNotes(SongDraft& draft);
        void showHovered(const SongDraft& draft);
        void putNew(SongDraft& draft, int tick, int key);
        std::optional<std::size_t> findNote(const SongDraft& draft, ImVec2 at) const;
        int findRow(int key) const;
        int snap(double tick, bool isNearest) const;

        // In MusicTimeline.cpp
        void drawTimeline(SongDraft& draft);
        void drawBlock(const SongDraft& draft, std::size_t which, ImVec2 corner, float wide);
        void drawParts(SongDraft& draft, ImVec2 corner, float wide, int bars);
        void drawPartMenu(SongDraft& draft);
        void finishPart(SongDraft& draft);
        void clickTimeline(SongDraft& draft, ImVec2 corner, float wide);
        void dragTimeline(SongDraft& draft, ImVec2 corner, float wide);

        // In MusicPanel.cpp
        void drawInstruments(SongDraft& draft);
        void drawInstrument(SongDraft& draft, int which);
        void drawSounds(SongDraft& draft);
        void hearSound(const std::string& sound);
        void drawPanel(SongDraft& draft);
        void drawLining(SongDraft& draft);
        void drawScale(SongDraft& draft);
        void drawSound(SongDraft& draft);
        void drawGame(SongDraft& draft);

        // In MusicCommands.cpp
        using SongChange = std::function<Done(SongDraft& draft, const core::Data& given)>;

        [[nodiscard]] core::Result<Open*> findSong(const core::Data& given) const;
        core::Data describe(const Open& song) const;
        core::Result<core::Data> showFile(const std::string& path);
        core::Result<core::Data> makeSong(const core::Data& given);
        core::Result<core::Data> saveSongs(const core::Data& given);
        core::Result<core::Data> closeSong(const core::Data& given);
        core::Result<core::Data> showSong(const core::Data& given) const;
        core::Result<core::Data> exportSong(const core::Data& given);
        void addFiles(Commands& commands);
        void addLists(Commands& commands);
        void addEdit(Commands& commands, const char* pName, const char* pHelp, std::vector<Argument> arguments, const SongChange& act);
        void addEdits(Commands& commands);
        void addNoteEdits(Commands& commands);
        [[nodiscard]] static Done chooseGiven(SongDraft& draft, const core::Data& given);
        void addPatternEdits(Commands& commands);
        void addArranging(Commands& commands);
        void addPlaying(Commands& commands);

        SongPlayer mPlayer;
        std::unique_ptr<music::MidiInput> mpMidi;
        float mSinceMidi = 100.0f;
        int mFilesVersion = 0; // Of the project's, whose sounds instruments may play
        int mTimesDrawn = 0; // A song, until its sound is ready
        bool mHasMidi = true; // Whether to listen for any
        std::vector<music::MidiPress> mPresses;

        std::string mHeard; // Whose song is ready to be heard
        int mHeardVersion = -1;
        int mHeardPattern = -1;
        bool mIsPattern = true; // Rather than the whole song
        bool mIsRound = true;
        bool mHasClick = false;
        int mAlone = -1; // The only instrument that's heard
        float mIntensity = 1.0f;
        std::map<int, int> mSounding; // By the key that's held, which note it plays
        std::vector<int> mHeldKeys; // Those that the mouse plays
        int mOctave = 0; // Of the letters, up from the middle

        Tapping mTapping;
        View mView;
        std::vector<int> mRows; // The key of each, from the top
        std::string mViewed; // What the view was last set for
        Held mHeld;
        unsigned int mGesture = 1; // Another once nothing is held
        bool mIsChoosing = false; // With the mouse, rather than drawing
        bool mIsFolded = false; // Showing only keys that fit
        int mStep = music::BEAT / 4; // That the mouse goes by, or 0 for any place
        int mLength = music::BEAT / 2; // Of the next note
        float mLoud = 0.8f;
        int mChord = 0; // What a click puts: a note, or one of the kinds of chords
        std::vector<music::Note> mCopied;
        float mBusy = 0.5f;

        std::string mPartMenu; // The one whose menu is open
        std::string mPartName;
        std::string mNamed; // What's being given another name
        std::string mNewName;

        std::vector<std::function<void()>> mLater; // Until everything is drawn, as they can close what's being drawn
        bool mIsStarting = false; // Picking something to begin with, though others are open
        bool mIsNewWanted = false;
        bool mIsTapWanted = false; // Tapping as soon as the new one is there
        const StarterSong* mpNew = nullptr; // Of the ready-made ones, or null for nothing
        const StarterSong* mpHeard = nullptr; // Of those, which is being listened to
        std::string mSearch;
        std::string mShownTab; // Which was in front, to notice another
        bool mHasFocus = false;
        std::string mTold;
        float mToldFor = 0.0f; // Seconds left
    };
}
