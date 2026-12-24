#pragma once

#include <string>

#include <engine/GameHost.h>
#include <engine/HostedGame.h>

namespace editor
{
    // Starts, pauses, steps and stops the game. Each start makes a new one from the settings main() read.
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

        void open(engine::GameMaker makeGame);
        // Before the window closes
        void close();

        void start();
        void stop();
        void setPaused(bool isPaused);
        // One fixed step, leaving it paused
        void step();
        void setMuted(bool isMuted);

        // Once a frame, between those of the window
        void update(const engine::GameArea& area);

        State getState() const { return mState; }
        [[nodiscard]] bool isPlaying() const { return mState != State::STOPPED; }
        [[nodiscard]] bool isPaused() const { return mState == State::PAUSED; }
        [[nodiscard]] bool isMuted() const { return mIsMuted; }
        const engine::HostedGame& getGame() const { return mGame; }

    private:
        engine::GameMaker mMakeGame;
        engine::HostedGame mGame;
        State mState = State::STOPPED;
        int mFramesToStart = 0;
        int mStepsDue = 0;
        bool mStartsPaused = false;
        bool mIsMuted = false;
    };

    // Such as "Paused"
    const char* getName(Player::State state);
}
