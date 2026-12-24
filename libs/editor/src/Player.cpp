#include "editor/Player.h"

#include <array>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

namespace editor
{
    namespace
    {
        constexpr int FRAMES_BEFORE = 2; // Until the editor's own picture says that the game is starting
    }

    void Player::open(GameFinder findGame)
    {
        CORE_ASSERT(mFindGame == nullptr);
        CORE_ASSERT(findGame != nullptr);
        mFindGame = std::move(findGame);
    }

    void Player::close()
    {
        stop();
        mGame.unload();
        mFindGame = nullptr;
        CORE_ASSERT(mState == State::STOPPED);
    }

    void Player::start()
    {
        if (!CORE_ASSERT(mFindGame != nullptr) || mState != State::STOPPED)
        {
            return;
        }
        mState = State::STARTING;
        mFramesToStart = FRAMES_BEFORE;
        mStepsDue = 0;
        mStartsPaused = false;
        CORE_ASSERT(!mGame.isStarted());
    }

    void Player::stop()
    {
        mGame.stop();
        mState = State::STOPPED;
        CORE_ASSERT(!mGame.isStarted());
    }

    void Player::setPaused(bool isPaused)
    {
        if (mState == State::STARTING)
        {
            mStartsPaused = isPaused;
        }
        else if (mState != State::STOPPED)
        {
            CORE_ASSERT(mGame.isStarted());
            mState = isPaused ? State::PAUSED : State::PLAYING;
        }
        CORE_ASSERT(mState != State::STOPPED || !mGame.isStarted());
    }

    void Player::step(int count)
    {
        if (mState == State::STOPPED || !CORE_ASSERT(count > 0))
        {
            return;
        }
        setPaused(true);
        mStepsDue += count;
        CORE_ASSERT(mStepsDue > 0);
    }

    void Player::setMuted(bool isMuted)
    {
        mIsMuted = isMuted;
        mGame.setMuted(isMuted);
    }

    void Player::update(const engine::GameArea& area)
    {
        CORE_ASSERT(area.width > 0 && area.height > 0);
        if (mState == State::STARTING)
        {
            mFramesToStart--;
            if (mFramesToStart > 0)
            {
                return;
            }
            const engine::GameMaker makeGame = mFindGame();
            if (makeGame == nullptr || !mGame.start(makeGame, area))
            {
                engine::logWarning("EDITOR: the game couldn't start");
                mState = State::STOPPED;
                return;
            }
            mState = mStartsPaused ? State::PAUSED : State::PLAYING;
        }
        if (mState == State::STOPPED)
        {
            return;
        }
        const bool isStepping = mState == State::PAUSED && mStepsDue > 0;
        mStepsDue = isStepping ? mStepsDue - 1 : 0;
        mGame.frame(area, mState == State::PLAYING ? engine::GameFlow::RUN : isStepping ? engine::GameFlow::STEP : engine::GameFlow::HOLD);
        if (mGame.hasQuit())
        {
            engine::logInfo("EDITOR: the game closed itself");
            stop();
        }
        CORE_ASSERT(mGame.isStarted() == isPlaying());
    }

    const char* getName(Player::State state)
    {
        constexpr std::array<const char*, 4> NAMES = { "Stopped", "Starting", "Playing", "Paused" };
        CORE_ASSERT((std::size_t)state < NAMES.size());
        return NAMES[(std::size_t)state];
    }
}
