#pragma once

#include <functional>
#include <string>

#include <engine/GameHost.h>
#include <engine/HostedGame.h>

namespace editor
{
    // Starts, pauses, steps and stops the game. Each start runs its main() again, so it has the newest settings.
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

        void start();
        void stop();
        void setPaused(bool isPaused);
        // So many fixed steps, one a frame, leaving it paused
        void step(int count = 1);
        [[nodiscard]] bool isStepping() const { return mStepsDue > 0; }
        void setMuted(bool isMuted);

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
        const engine::HostedGame& getGame() const { return mGame; }
        // Of the scene that's playing, or null
        objects::World* getWorld() const { return mIsPreview ? nullptr : mGame.getWorld(); }
        // Of what's there in every scene, or null
        objects::World* getGlobalWorld() const { return mIsPreview ? nullptr : mGame.getGlobalWorld(); }

    private:
        void updatePreview(const engine::GameArea& area);
        void stopPreview();

        GameFinder mFindGame;
        engine::GameMaker mMakePreview;
        engine::HostedGame mGame;
        State mState = State::STOPPED;
        int mFramesToStart = 0;
        int mStepsDue = 0;
        int mPreviewFrames = 0; // Still to be drawn
        engine::GameArea mPreviewArea; // It was drawn for
        bool mIsPreview = false; // Whether that's what is hosted
        bool mStartsPaused = false;
        bool mIsMuted = false;
    };

    // Such as "Paused"
    const char* getName(Player::State state);
}
