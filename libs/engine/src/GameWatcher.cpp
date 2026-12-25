#include "engine/GameWatcher.h"

#include <raylib.h>

#include <core/Assert.h>

#include "engine/Game.h"

namespace engine
{
    namespace
    {
        GameWatcher*& getWatcher()
        {
            static GameWatcher* pWatcher = nullptr;
            return pWatcher;
        }
    }

    void setGameWatcher(GameWatcher* pWatcher)
    {
        CORE_ASSERT(pWatcher == nullptr || getWatcher() == nullptr);
        getWatcher() = pWatcher;
    }

    GameWatcher* getGameWatcher()
    {
        return getWatcher();
    }

    RunningGame::~RunningGame()
    {
        CORE_ASSERT(FrameCosts::getCurrent() != &mCosts);
    }

    const std::string& RunningGame::getTitle() const
    {
        return mGame.mConfig.title;
    }

    std::string RunningGame::getSceneName() const
    {
        const Scene* pScene = mGame.mScenes.getCurrent();
        return pScene != nullptr ? pScene->getName() : std::string();
    }

    objects::World* RunningGame::getWorld() const
    {
        return mGame.getWorld();
    }

    objects::World* RunningGame::getGlobalWorld() const
    {
        return mGame.getGlobalWorld();
    }

    RunningGame::Eye RunningGame::getEye() const
    {
        const Ears ears = mGame.getEars();
        CORE_ASSERT(mGame.mCamera.fovy > 0.0f);
        return { ears.position, ears.forward, ears.up, mGame.mCamera.fovy };
    }

    bool RunningGame::isInHeadset() const
    {
        return mGame.mHeadset.isShown();
    }

    void RunningGame::silence(bool isSilent) const
    {
        if (IsAudioDeviceReady())
        {
            SetMasterVolume(isSilent ? 0.0f : mGame.mAudio.getMasterVolume());
        }
    }

    void RunningGame::setHeld(bool isHeld)
    {
        if (isHeld != mIsHeld)
        {
            silence(isHeld);
        }
        mIsHeld = isHeld;
        mStepsDue = isHeld ? mStepsDue : 0;
        CORE_ASSERT(mIsHeld || mStepsDue == 0);
    }

    void RunningGame::step(int count)
    {
        if (!CORE_ASSERT(count > 0))
        {
            return;
        }
        setHeld(true);
        mStepsDue += count;
    }

    void RunningGame::setMeasuring(bool isMeasuring)
    {
        mWantsMeasuring = isMeasuring;
    }

    GameFlow RunningGame::takeFlow()
    {
        CORE_ASSERT(mStepsDue >= 0);
        if (!mIsHeld || mStepsDue == 0)
        {
            return mIsHeld ? GameFlow::HOLD : GameFlow::RUN;
        }
        mStepsDue--;
        return GameFlow::STEP;
    }

    void RunningGame::beginFrame(double seconds)
    {
        CORE_ASSERT(seconds >= 0.0);
        CORE_ASSERT(FrameCosts::getCurrent() == nullptr);
        mFrameSeconds = seconds;
        if (mWantsMeasuring != mIsMeasuring)
        {
            mCosts.forget();
            mIsMeasuring = mWantsMeasuring;
        }
        if (mIsMeasuring)
        {
            mCosts.beginFrame();
        }
    }

    void RunningGame::endFrame()
    {
        CORE_ASSERT((FrameCosts::getCurrent() == &mCosts) == mIsMeasuring);
        if (mIsMeasuring)
        {
            mCosts.endFrame();
        }
    }
}
