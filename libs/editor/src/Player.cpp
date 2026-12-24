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
        constexpr int PREVIEW_FRAMES = 40; // Until shadows, reflections and smoothed edges have settled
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
        setPreview(nullptr);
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
        stopPreview();
        mState = State::STARTING;
        mFramesToStart = FRAMES_BEFORE;
        mStepsDue = 0;
        mStartsPaused = false;
        CORE_ASSERT(!mGame.isStarted());
    }

    void Player::stop()
    {
        if (!mIsPreview)
        {
            mGame.stop();
        }
        mState = State::STOPPED;
        CORE_ASSERT(mGame.isStarted() == mIsPreview);
    }

    void Player::setPreview(engine::GameMaker makePreview)
    {
        stopPreview();
        mMakePreview = std::move(makePreview);
        CORE_ASSERT(!mIsPreview);
    }

    void Player::refreshPreview()
    {
        mPreviewFrames = PREVIEW_FRAMES;
    }

    void Player::stopPreview()
    {
        if (mIsPreview)
        {
            CORE_ASSERT(mState == State::STOPPED);
            mGame.stop();
        }
        mIsPreview = false;
        CORE_ASSERT(mState != State::STOPPED || !mGame.isStarted());
    }

    void Player::updatePreview(const engine::GameArea& area)
    {
        if (mMakePreview == nullptr)
        {
            return;
        }
        if (!mIsPreview)
        {
            if (!mGame.start(mMakePreview, area))
            {
                mMakePreview = nullptr; // Rather than trying each frame
                return;
            }
            mIsPreview = true;
            refreshPreview();
        }
        if (area.width != mPreviewArea.width || area.height != mPreviewArea.height)
        {
            refreshPreview();
        }
        mPreviewArea = area;
        if (mPreviewFrames > 0)
        {
            mPreviewFrames--;
            mGame.frame(area, engine::GameFlow::RUN);
        }
        CORE_ASSERT(mGame.isStarted());
        CORE_ASSERT(mPreviewFrames >= 0);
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
        CORE_ASSERT(mState != State::STOPPED || !mGame.isStarted() || mIsPreview);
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
            mStepsDue = mStartsPaused && mStepsDue == 0 ? 1 : mStepsDue; // So that there's something to see
        }
        if (mState == State::STOPPED)
        {
            updatePreview(area);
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
