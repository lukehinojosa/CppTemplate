#include "editor/Player.h"

#include <algorithm>
#include <array>
#include <cstddef>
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

    bool Player::connect()
    {
        CORE_ASSERT(mState == State::STOPPED);
        stopPreview();
        if (mState != State::STOPPED || !mRemote.open())
        {
            return false;
        }
        mIsRemote = true;
        mState = State::STARTING;
        CORE_ASSERT(!mGame.isStarted());
        return true;
    }

    void Player::tellChanges(bool isGlobal, const std::vector<objects::HandChange>& changes)
    {
        if (mIsRemote)
        {
            mRemote.change(isGlobal, changes);
        }
    }

    void Player::setMeasuring(bool isMeasuring)
    {
        CORE_ASSERT(!mIsRemote || !mIsPreview);
        if (mIsRemote)
        {
            mRemote.setMeasuring(isMeasuring);
        }
        mGame.setMeasuring(isMeasuring && isPlaying() && !mIsPreview && !mIsRemote);
    }

    void Player::updateRemote()
    {
        using RemoteState = remote::RemoteGame::State;
        mRemote.update();
        if (mRemote.getState() == RemoteState::CLOSED)
        {
            stop();
            return;
        }
        if (mRemote.getState() == RemoteState::CONNECTED && mRemote.isWhole() && !(mState != State::STARTING && mRemote.isBusy()))
        {
            mState = mRemote.getStatus().isHeld ? State::PAUSED : State::PLAYING;
        }
        CORE_ASSERT(isPlaying());
    }

    void Player::stop()
    {
        if (mIsRemote)
        {
            mRemote.close();
        }
        else if (!mIsPreview)
        {
            mGame.stop();
        }
        mIsRemote = false;
        mState = State::STOPPED;
        mRewinder.clear();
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
            mGame.setVr(false); // It's of what's flat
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
            CORE_ASSERT(mGame.isStarted() || mIsRemote);
            mState = isPaused ? State::PAUSED : State::PLAYING;
            if (mIsRemote)
            {
                mRemote.setHeld(isPaused);
            }
        }
        CORE_ASSERT(mState != State::STOPPED || !mGame.isStarted() || mIsPreview);
    }

    void Player::step(int count)
    {
        if (mState == State::STOPPED || !CORE_ASSERT(count > 0))
        {
            return;
        }
        if (mIsRemote && mState != State::STARTING)
        {
            mState = State::PAUSED;
            mRemote.step(count);
            return;
        }
        setPaused(true);
        mStepsDue += count;
        CORE_ASSERT(mStepsDue > 0);
    }

    bool Player::canRewind() const
    {
        const objects::World* pWorld = getWorld();
        CORE_ASSERT(pWorld == nullptr || mGame.isStarted() || mIsRemote);
        return isPlaying() && pWorld != nullptr && mRewinder.isOf(*pWorld);
    }

    void Player::keepMoment(engine::GameFlow flow)
    {
        CORE_ASSERT(!mIsPreview);
        objects::World* pWorld = getWorld();
        if (pWorld == nullptr)
        {
            mRewinder.clear();
        }
        else if (flow != engine::GameFlow::HOLD || !mRewinder.isBack())
        {
            using Pace = objects::Rewinder::Pace;
            mRewinder.keep(*pWorld, flow == engine::GameFlow::RUN ? Pace::LIGHT : Pace::ALL);
        }
        CORE_ASSERT(pWorld != nullptr || mRewinder.getCount() == 0);
    }

    void Player::prepareRewind()
    {
        CORE_ASSERT(canRewind());
        setPaused(true);
        mStepsDue = 0;
        if (!mRewinder.isBack())
        {
            mRewinder.keepNow(*getWorld()); // To come back to
        }
        CORE_ASSERT(mRewinder.getCount() > 0);
    }

    void Player::rewindTo(double secondsBack)
    {
        CORE_ASSERT(secondsBack >= 0.0);
        if (CORE_ASSERT(canRewind()))
        {
            prepareRewind();
            mRewinder.goTo(*getWorld(), mRewinder.find(secondsBack));
        }
    }

    void Player::rewindBy(int moments)
    {
        CORE_ASSERT(moments != 0);
        if (CORE_ASSERT(canRewind()))
        {
            prepareRewind();
            const std::ptrdiff_t wanted = (std::ptrdiff_t)mRewinder.getShown() + moments;
            mRewinder.goTo(*getWorld(), (std::size_t)std::clamp<std::ptrdiff_t>(wanted, 0, (std::ptrdiff_t)mRewinder.getCount() - 1));
        }
    }

    void Player::setMuted(bool isMuted)
    {
        mIsMuted = isMuted;
        mGame.setMuted(isMuted);
    }

    void Player::setVr(bool isInVr)
    {
        mIsVrOn = isInVr;
        mGame.setVr(isInVr && !mIsPreview);
        CORE_ASSERT(!mIsPreview || !mGame.isInHeadset());
    }

    void Player::setShownEyes(engine::ShownEyes shown)
    {
        mShownEyes = shown;
        mGame.setShownEyes(shown);
    }

    void Player::update(const engine::GameArea& area)
    {
        CORE_ASSERT(area.width > 0 && area.height > 0);
        if (mIsRemote)
        {
            updateRemote();
            return;
        }
        if (mState == State::STARTING)
        {
            mFramesToStart--;
            if (mFramesToStart > 0)
            {
                return;
            }
            const engine::GameMaker makeGame = mFindGame();
            mGame.setVr(mIsVrOn);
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
        const engine::GameFlow flow = mState == State::PLAYING ? engine::GameFlow::RUN : isStepping ? engine::GameFlow::STEP : engine::GameFlow::HOLD;
        mGame.frame(area, flow);
        keepMoment(flow);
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
