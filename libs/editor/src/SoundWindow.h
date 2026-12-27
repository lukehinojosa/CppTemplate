#pragma once

#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <imgui.h>

#include "Microphone.h"
#include "SoundPlayer.h"
#include "StarterSounds.h"
#include "editor/SoundFiles.h"
#include "editor/Window.h"

namespace editor
{
    // For recording, cutting and changing sounds: those that are open, with their tracks, and what can be done to them
    class SoundWindow : public Window
    {
    public:
        static constexpr const char* TITLE = "Sound Editor";
        using Done = SoundDraft::Done;

        SoundWindow();

        void onDraw() override;
        void onUpdate(float dt) override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // Lets someone pick what to begin with, and what in the Library it's for
        void startNew(const std::string& name, const std::string& thing);

        // The one in front, between two of its frames, or what's chosen in it, or all from where it was clicked
        [[nodiscard]] Done play(std::optional<std::pair<std::size_t, std::size_t>> part = {});
        void stop();
        void setLooping(bool isLooping);
        [[nodiscard]] bool isPlaying() const { return mPlayer.isPlaying(); }

        [[nodiscard]] Done startRecording();
        // It becomes a track of the sound that's in front. Without one it's kept until it has a name.
        void stopRecording();
        [[nodiscard]] bool isRecording() const { return mMicrophone.isRecording(); }

        // What was cut or copied last
        void keepCopied(std::vector<synth::Sides> pieces, int rate);
        [[nodiscard]] Done paste(SoundDraft& draft) const { return draft.paste(mCopied, mCopiedRate); }

    private:
        friend struct SoundTester; // In tests/EditorSoundTests.cpp

        using Open = SoundFiles::Open;

        SoundFiles& getSounds() const;
        void useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values);
        // What couldn't be done is shown for a moment
        void tell(const Done& done);
        // Goes on being heard as it is now
        void updateHeard(const Open& sound);
        // Before something else is done with its file
        std::string saveLater(const Open& sound);

        // In SoundWindow.cpp
        void drawTabs();
        void drawTab(Open& sound, bool isMoved, const std::string& shown);
        void drawFileButtons(const Open& sound);
        void drawGiving(const Open& sound);
        void drawOpen();
        void drawOthers(const std::string& command);
        void drawElsewhere(Open& sound);
        void drawWork(Open& sound);
        void drawPlaying(const Open& sound);
        void drawMeter(float level) const;
        void drawEdits(SoundDraft& draft);
        void readKeys(Open& sound);
        void readEditKeys(SoundDraft& draft);

        // In SoundGallery.cpp
        void drawStart();
        void drawRecorded();
        void drawRecording();
        void drawGallery();
        void drawWay();
        void drawNew();
        void hearStarter();
        void useNew();

        // In SoundTracks.cpp
        void drawTracks(SoundDraft& draft);
        void drawRuler(SoundDraft& draft);
        void drawTrack(SoundDraft& draft, int track);
        void drawHeader(SoundDraft& draft, int track);
        void drawClip(const SoundMix& mix, const SoundMix::Track& track, const SoundMix::Clip& clip, ImVec2 corner, float tall);
        void drawLines(int track, const SoundDraft& draft, ImVec2 corner, float tall);
        void drawBelow(SoundDraft& draft);
        void takeDropped(SoundDraft& draft);
        void hold(SoundDraft& draft, int track, ImVec2 corner);
        void drag(SoundDraft& draft, int track);
        void moveView(const SoundDraft& draft);

        // In SoundPanel.cpp
        void drawPanel(SoundDraft& draft);
        void drawLoudness(SoundDraft& draft);
        void drawChanges(SoundDraft& draft);
        void drawTrial(SoundDraft& draft);
        void apply(SoundDraft& draft, const synth::Change& change, const std::vector<float>& values);

        // Which part of it is seen
        struct View
        {
            double start = 0.0; // Seconds
            double wide = 0.0; // Pixels for each second
            bool isAll = true; // Whether all of it is seen, however large the window is
            float left = 0.0f; // On the screen
            float across = 1.0f; // Pixels

            float findX(double seconds) const { return left + (float)((seconds - start) * wide); }
            double findSeconds(float x) const { return start + (double)(x - left) / wide; }
        };

        enum class Hold
        {
            NOTHING,
            CHOICE,
            CLIP,
            FADE_IN,
            FADE_OUT,
            START,
            END
        };

        // What the mouse has in its hand
        struct Held
        {
            Hold what = Hold::NOTHING;
            int track = 0;
            std::size_t clip = 0;
            std::size_t from = 0; // Where the mouse took it
            std::size_t at = 0; // Where the piece was
        };

        SoundPlayer mPlayer;
        Microphone mMicrophone;
        std::string mPlayed; // Whose sound is heard
        int mPlayedVersion = 0;
        std::pair<std::size_t, std::size_t> mPlayedPart;
        std::size_t mRecordedAt = 0;
        bool mIsLooping = false;
        float mLevel = 0.0f;

        std::vector<synth::Sides> mCopied;
        int mCopiedRate = SoundMix::USUAL_RATE;

        View mView;
        std::string mViewed; // The one it was last set for
        Held mHeld;
        unsigned int mGesture = 1; // Another once nothing is held

        float mLoudness = 0.0f;
        std::string mMeasured;
        int mMeasuredVersion = -1;
        int mSeenVersion = -1;
        float mSettled = 0.0f; // Seconds since anything changed

        std::vector<float> mValues; // Of the change that's being tried
        bool mIsSlow = false; // To work out, so that it waits until a slider is let go of

        std::vector<std::function<void()>> mLater; // Until everything is drawn, as they can close what's being drawn
        bool mIsStarting = false; // Picking something to begin with, though others are open
        bool mIsNewWanted = false;
        std::string mNewName;
        std::string mNewThing;
        const StarterSound* mpNew = nullptr; // Of the ready-made ones, or null for nothing
        SoundWay mWay;
        synth::Sides mStarter; // As it was last made
        std::vector<float> mRecorded; // Without a name yet
        bool mIsNaming = false; // That one, rather than something ready-made
        std::string mSearch;
        std::string mShownTab; // Which was in front, to notice another
        bool mHasFocus = false;
        std::string mTold;
        float mToldFor = 0.0f; // Seconds left
    };
}
