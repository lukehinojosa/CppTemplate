#include "engine/HostedGame.h"

#include <algorithm>
#include <filesystem>

#include <raylib.h>
#include <rlImGui.h>
#include <rlgl.h>

#include <core/Assert.h>

#include "MouseLock.h"
#include "WindowStandIn.h"
#include "engine/Game.h"
#include "engine/Graphics.h"
#include "engine/Input.h"

namespace engine
{
    namespace
    {
        constexpr int GAMES_GUI = 0; // See rlImGuiUseGui()
        constexpr int HOSTS_GUI = 1;
        constexpr int SMOOTH = 4; // As many samples for each pixel as a game's own window has
        constexpr double MOST_SECONDS = 0.25; // A game's own window has the same limit for one frame

        GameHost*& getHost()
        {
            static GameHost* pHost = nullptr;
            return pHost;
        }
    }

    void setGameHost(GameHost* pHost)
    {
        CORE_ASSERT(pHost == nullptr || getHost() == nullptr);
        getHost() = pHost;
    }

    GameHost* getGameHost()
    {
        return getHost();
    }

    HostedGame::HostedGame() = default;

    HostedGame::~HostedGame()
    {
        CORE_ASSERT(mpGame == nullptr);
    }

    bool HostedGame::enter(const GameArea& area, double frameSeconds)
    {
        CORE_ASSERT(mpGame != nullptr);
        CORE_ASSERT(area.width > 0 && area.height > 0 && area.scale > 0.0f);
        const int samples = mpGame->getConfig().msaa ? SMOOTH : 1;
        if (!mTarget.open(area.width, area.height, 1.0f, 1.0f, samples, graphics::Colors::PLAIN))
        {
            return false;
        }
        rlImGuiUseGui(GAMES_GUI);
        if (!graphics::setWindowStandIn(mTarget.getTarget().id))
        {
            rlImGuiUseGui(HOSTS_GUI);
            return false;
        }
        BeginWindowStandIn(area.x, area.y, area.width, area.height, area.scale, frameSeconds, area.hasKeys, area.hasMouse && !area.pointer.has_value());
        if (area.pointer.has_value())
        {
            PointWindowStandIn(area.pointer->x * (float)area.width, area.pointer->y * (float)area.height, area.pointer->isDown);
        }
        return true;
    }

    void HostedGame::leave()
    {
        CORE_ASSERT(IsWindowReady());
        rlDrawRenderBatchActive();
        const bool isBack = graphics::setWindowStandIn(0);
        CORE_ASSERT(isBack);
        EndWindowStandIn();
        rlImGuiUseGui(HOSTS_GUI);
    }

    bool HostedGame::start(const GameMaker& makeGame, const GameArea& area)
    {
        if (!CORE_ASSERT(mpGame == nullptr) || !CORE_ASSERT(makeGame != nullptr))
        {
            return false;
        }
        mpGame = makeGame();
        mpGame->mIsHosted = true;
        mpGame->mConfig.vr = mWantsVr;
        mpGame->mConfig.frameLog = false;
        mpGame->mHeadset.setAllowed(mWantsVr);
        mpGame->mHeadset.setShownEyes(mShownEyes);
        mHadVr = mWantsVr;
        mpGame->mAudio.setKeepsDevice(true);
        ResetWindowStandIn();
        if (!enter(area, 0.0))
        {
            TraceLog(LOG_WARNING, "GAME: there's no way to show it inside this window");
            mpGame.reset();
            return false;
        }
        mCosts.forget();
        mpGame->init();
        leave();
        mIsSilent = false;
        CORE_ASSERT(isStarted());
        return true;
    }

    bool HostedGame::startWith(const std::string& file)
    {
        CORE_ASSERT(!file.empty());
        return CORE_ASSERT(isStarted()) && mpGame->mScenes.startWith(file);
    }

    void HostedGame::stop()
    {
        if (mpGame == nullptr)
        {
            return;
        }
        GameArea area;
        area.width = std::max(1, mPicture.width);
        area.height = std::max(1, mPicture.height);
        const bool isInside = enter(area, 0.0);
        CORE_ASSERT(isInside);
        mpGame->shutdown();
        lockMouse(false);
        mpGame.reset();
        leave();
        keepMouseFree(false);
        CORE_ASSERT(!isStarted());
    }

    bool HostedGame::hasQuit() const
    {
        return mpGame != nullptr && mpGame->mShouldQuit;
    }

    void HostedGame::frame(const GameArea& area, GameFlow flow)
    {
        if (!CORE_ASSERT(mpGame != nullptr))
        {
            return;
        }
        Game& game = *mpGame;
        const bool isHeld = flow == GameFlow::HOLD;
        const double seconds = isHeld ? 0.0 : flow == GameFlow::STEP ? game.getFixedDt() : std::min((double)GetFrameTime(), MOST_SECONDS);
        CORE_ASSERT(seconds >= 0.0);
        GameArea used = area;
        used.hasKeys = area.hasKeys && !isHeld;
        used.hasMouse = area.hasMouse && !isHeld;
        if (isHeld)
        {
            used.pointer.reset();
        }
        keepMouseFree(!used.hasKeys);
        if (!enter(used, seconds))
        {
            return;
        }
        followVr();
        const double passed = waitForHeadset(flow, seconds);
        const double start = GetTime();
        if (mIsMeasuring)
        {
            mCosts.beginFrame();
        }
        run(flow, passed);
        if (mIsMeasuring)
        {
            mCosts.endFrame();
        }
        game.mHeadset.endFrame(); // Before the rest of the window, which would only make it late
        fillOpacity();
        leave();
        mPicture = mTarget.finish();
        if (area.scale > 1.0f)
        {
            graphics::smoothWhenShrunk(mPicture.id); // Or thin things would flicker as they move
        }
        silence(mIsMuted || flow != GameFlow::RUN);
        mSeconds = GetTime() - start;
    }

    void HostedGame::followVr()
    {
        Headset& headset = mpGame->mHeadset;
        const GameConfig& config = mpGame->getConfig();
        CORE_ASSERT(IsWindowReady());
        headset.setShownEyes(mShownEyes);
        if (mWantsVr == mHadVr)
        {
            return;
        }
        mHadVr = mWantsVr;
        headset.setAllowed(mWantsVr);
        if (!mWantsVr)
        {
            headset.stop();
        }
        else if (!headset.start(config.vrOrigin, config.vrFrameRate))
        {
            TraceLog(LOG_INFO, "GAME: carrying on without VR");
        }
        CORE_ASSERT(mWantsVr || !headset.isStarted());
    }

    double HostedGame::waitForHeadset(GameFlow flow, double seconds)
    {
        Game& game = *mpGame;
        CORE_ASSERT(seconds >= 0.0);
        if (flow != GameFlow::HOLD)
        {
            game.keepNear();
        }
        const double passed = std::min(game.beginHeadsetFrame(), MOST_SECONDS); // Held as well, so the player can look around
        CORE_ASSERT(passed >= 0.0);
        return flow == GameFlow::RUN && game.mHeadset.isPacing() ? passed : seconds;
    }

    bool HostedGame::hasHeadset() const
    {
        return mpGame != nullptr && mpGame->mHeadset.isStarted();
    }

    bool HostedGame::isInHeadset() const
    {
        return mpGame != nullptr && mpGame->mHeadset.isShown();
    }

    bool HostedGame::isPacedByHeadset() const
    {
        return mpGame != nullptr && mpGame->mHeadset.isPacing();
    }

    float HostedGame::getHeadsetRate() const
    {
        const float rate = isInHeadset() ? mpGame->mHeadset.getDrawnRate() : 0.0f;
        CORE_ASSERT(rate >= 0.0f);
        return rate;
    }

    RunningGame::Eye HostedGame::getEye() const
    {
        if (!CORE_ASSERT(mpGame != nullptr))
        {
            return {};
        }
        return RunningGame(*mpGame).getEye();
    }

    void HostedGame::run(GameFlow flow, double seconds)
    {
        Game& game = *mpGame;
        CORE_ASSERT(seconds >= 0.0);
        CORE_ASSERT(IsWindowReady());
        if (flow != GameFlow::HOLD)
        {
            (void)game.advance(seconds);
        }
        else
        {
            game.hold();
        }
        game.render(seconds);
    }

    void HostedGame::setMeasuring(bool isMeasuring)
    {
        CORE_ASSERT(FrameCosts::getCurrent() == nullptr);
        if (isMeasuring != mIsMeasuring)
        {
            mCosts.forget();
        }
        mIsMeasuring = isMeasuring;
    }

    // Its picture is put over others, where a window would be solid whatever was drawn to it
    void HostedGame::fillOpacity()
    {
        CORE_ASSERT(IsWindowReady());
        rlDrawRenderBatchActive();
        rlSetBlendFactorsSeparate(RL_ZERO, RL_ONE, RL_ONE, RL_ZERO, RL_FUNC_ADD, RL_FUNC_ADD);
        BeginBlendMode(BLEND_CUSTOM_SEPARATE);
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), WHITE);
        EndBlendMode();
        CORE_ASSERT(GetScreenWidth() > 0);
    }

    void HostedGame::silence(bool isSilent)
    {
        CORE_ASSERT(mpGame != nullptr);
        if (!IsAudioDeviceReady() || (!isSilent && !mIsSilent))
        {
            return;
        }
        mIsSilent = isSilent;
        SetMasterVolume(isSilent ? 0.0f : mpGame->mAudio.getMasterVolume());
    }

    void HostedGame::unload()
    {
        CORE_ASSERT(mpGame == nullptr);
        CORE_ASSERT(IsWindowReady());
        mTarget.unload();
        mPicture = {};
    }

    Image HostedGame::readPicture() const
    {
        return engine::readPicture(mPicture, true);
    }

    const std::string& HostedGame::getTitle() const
    {
        static const std::string NOTHING;
        return mpGame != nullptr ? mpGame->getConfig().title : NOTHING;
    }

    objects::World* HostedGame::getWorld() const
    {
        return mpGame != nullptr ? mpGame->getWorld() : nullptr;
    }

    objects::World* HostedGame::getGlobalWorld() const
    {
        return mpGame != nullptr ? mpGame->getGlobalWorld() : nullptr;
    }

    SavedValues* HostedGame::getSavedValues() const
    {
        return mpGame != nullptr ? &mpGame->mSavedValues : nullptr;
    }

    std::string HostedGame::getSceneName() const
    {
        const Scene* pScene = mpGame != nullptr ? mpGame->mScenes.getCurrent() : nullptr;
        const std::string file = pScene != nullptr ? pScene->getFile() : std::string();
        CORE_ASSERT(mpGame != nullptr || pScene == nullptr);
        return !file.empty() ? std::filesystem::path(file).stem().string() : pScene != nullptr ? pScene->getName() : std::string();
    }
}
