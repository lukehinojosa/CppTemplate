#pragma once

#include <functional>
#include <string>
#include <vector>

#include <engine/GameHost.h>
#include <engine/Headset.h>
#include <engine/HostedGame.h>
#include <objects/EventHistory.h>
#include <objects/HandAct.h>
#include <objects/Rewinder.h>
#include <remote/RemoteGame.h>

namespace editor
{
    // Starts, pauses, steps and stops the game. Each start runs its main() again, so it has the newest settings. Or it stands
    // for a game that runs by itself, such as in a headset, once connected to one.
    class Player
    {
    public:
        enum class State
        {
            STOPPED,
            STARTING, // For a moment, so the editor can show that it's busy
            PLAYING,
            PAUSED
        };

        using GameFinder = std::function<engine::GameMaker()>;

        // With what gives the game to play, or null when there isn't one
        void open(GameFinder findGame);
        // Before the window closes
        void close();

        // With a scene file, or as the game does when that's empty
        void start(const std::string& file = {});
        // Something else than the project's game, in the same way
        void startOther(engine::GameMaker makeOther);
        // Whether it's that which plays
        [[nodiscard]] bool isOther() const { return mMakeOther != nullptr; }
        // Or lets go of the one it's connected to, which carries on by itself
        void stop();
        // Waits for a game that runs by itself, in place of starting one. False when nothing can listen here.
        [[nodiscard]] bool connect();
        // Whether it's that, connected or still waiting for it
        [[nodiscard]] bool isRemote() const { return mIsRemote; }
        remote::RemoteGame& getRemote() { return mRemote; }
        const remote::RemoteGame& getRemote() const { return mRemote; }
        // What was done by hand to the game's objects, for one that runs by itself to do as well
        void tellChanges(bool isGlobal, const std::vector<objects::HandChange>& changes);
        // Does it in the game that plays. For one that runs by itself it's only asked for, and its log says if it failed.
        [[nodiscard]] core::Result<bool> act(const objects::HandAct& act);
        // The events of the game that plays and what they led to, as far as it went back to
        const objects::EventHistory& getHistory() const { return mIsRemote ? mRemote.getHistory() : mHistory; }
        // Pauses the game after the frame in which one of those happened
        void setStops(const std::vector<objects::EventHistory::Stop>& stops);
        void setPaused(bool isPaused);
        // So many fixed steps, one a frame, leaving it paused
        void step(int count = 1);
        [[nodiscard]] bool isStepping() const { return mIsRemote ? mRemote.isBusy() : mStepsDue > 0; }
        void setMuted(bool isMuted);
        // Whether it's heard elsewhere instead, such as on a phone
        void setHeardElsewhere(bool isElsewhere) { mGame.setHeardElsewhere(isElsewhere); }

        // Whether to play in the headset, for the game that plays here and those after it
        void setVr(bool isInVr);
        [[nodiscard]] bool isVrOn() const { return mIsVrOn; }
        // Which eyes' pictures stand for the game's while it does
        void setShownEyes(engine::ShownEyes shown);
        engine::ShownEyes getShownEyes() const { return mShownEyes; }

        // Whether the scene that's playing is made of objects, and some of what they did is kept
        [[nodiscard]] bool canRewind() const;
        // Holds the game as it was so many seconds before the newest moment there is, or by so many moments from what's
        // shown, such as -1 for the one before. Once it carries on, it does from there. Only when it can.
        void rewindTo(double secondsBack);
        void rewindBy(int moments);
        // Or to right after something in its history
        void rewindAfter(const objects::EventHistory::Entry& entry);
        const objects::Rewinder& getRewinder() const { return mRewinder; }

        // Whether to work out where each frame's time goes, for getCosts(). Only while the game plays.
        void setMeasuring(bool isMeasuring);
        [[nodiscard]] bool isMeasuring() const { return mIsRemote ? mRemote.isMeasuring() : mGame.isMeasuring(); }
        const engine::FrameCosts& getCosts() const { return mIsRemote ? mRemote.getCosts() : mGame.getCosts(); }

        // What to show while nothing plays, or null for nothing
        void setPreview(engine::GameMaker makePreview);
        // It's only drawn again for a moment after this, as nothing in it moves
        void refreshPreview();
        [[nodiscard]] bool isPreviewing() const { return mIsPreview; }

        // Once a frame, between those of the window
        void update(const engine::GameArea& area);

        State getState() const { return mState; }
        [[nodiscard]] bool isPlaying() const { return mState != State::STOPPED; }
        [[nodiscard]] bool isPaused() const { return mState == State::PAUSED; }
        [[nodiscard]] bool isMuted() const { return mIsMuted; }
        // The one that runs here, which has nothing to show for one that runs by itself
        const engine::HostedGame& getGame() const { return mGame; }
        // Empty when it isn't using scenes
        std::string getSceneName() const { return mIsRemote ? mRemote.getStatus().scene : mGame.getSceneName(); }
        // Of the scene that's playing, or null
        objects::World* getWorld() const { return mIsRemote ? mRemote.getWorld() : mIsPreview ? nullptr : mGame.getWorld(); }
        // Of what's there in every scene, or null
        objects::World* getGlobalWorld() const { return mIsRemote ? mRemote.getGlobalWorld() : mIsPreview ? nullptr : mGame.getGlobalWorld(); }

    private:
        void updatePreview(const engine::GameArea& area);
        void updateRemote();
        void stopPreview();
        void keepMoment(engine::GameFlow flow);
        void prepareRewind();
        void rewindAt(std::size_t which);
        // If something happened that it should
        void stopAtEvent();
        void letGoOfHistory();

        GameFinder mFindGame;
        engine::GameMaker mMakeOther; // Or null for the project's
        engine::GameMaker mMakePreview;
        engine::HostedGame mGame;
        remote::RemoteGame mRemote;
        objects::Rewinder mRewinder;
        objects::EventHistory mHistory; // Of the one that runs here
        State mState = State::STOPPED;
        int mFramesToStart = 0;
        int mStepsDue = 0;
        int mPreviewFrames = 0; // Still to be drawn
        engine::GameArea mPreviewArea; // It was drawn for
        bool mIsPreview = false; // Whether that's what is hosted
        bool mStartsPaused = false;
        std::string mFile; // The scene to start with, or empty for the game's own
        bool mIsMuted = false;
        bool mIsVrOn = false;
        engine::ShownEyes mShownEyes = engine::ShownEyes::LEFT;
        bool mIsRemote = false;
    };

    // Such as "Paused"
    const char* getName(Player::State state);
}
