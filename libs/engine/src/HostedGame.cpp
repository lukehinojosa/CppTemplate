#include "engine/HostedGame.h"

#include <algorithm>
#include <array>
#include <cmath>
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
        BeginWindowStandIn(area.x, area.y, area.width, area.height, area.scale, frameSeconds, area.hasKeys, area.hasMouse);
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
        silence(false); // Or nothing else would be heard afterwards
        mLoudness = 0.0f;
        mpGame->shutdown();
        lockMouse(false);
        mpGame.reset();
        leave();
        keepMouseFree(false);
        mFarMouse.reset();
        mFarWishes = {};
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
        used.pFar = isHeld ? nullptr : area.pFar;
        const bool hasFarMouse = used.pFar != nullptr && used.pFar->mouse.has_value();
        used.hasMouse = area.hasMouse && !isHeld && !hasFarMouse;
        keepMouseFree(!used.hasKeys);
        if (!enter(used, seconds))
        {
            return;
        }
        if (used.pFar != nullptr)
        {
            takeFar(*used.pFar);
        }
        else if (!isHeld)
        {
            mFarMouse.reset();
            game.mInput.setFarPads({});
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
        if (hasFarMouse && !used.pFar->mouse->isFinger)
        {
            showCursor();
        }
        noteWishes(used);
        fillOpacity();
        leave();
        mPicture = mTarget.finish();
        if (area.scale > 1.0f)
        {
            graphics::smoothWhenShrunk(mPicture.id); // Or thin things would flicker as they move
        }
        mLoudness = flow == GameFlow::RUN ? mpGame->mAudio.getMasterVolume() : 0.0f;
        silence(mIsMuted || mIsElsewhere || flow != GameFlow::RUN);
        mSeconds = GetTime() - start;
    }

    void HostedGame::takeFar(const FarInput& far)
    {
        CORE_ASSERT(mpGame != nullptr);
        CORE_ASSERT(far.repeats.size() <= far.keys.size());
        FocusWindowStandIn();
        for (const Key key : far.keys)
        {
            HoldWindowStandInKey((int)key, std::find(far.repeats.begin(), far.repeats.end(), key) != far.repeats.end());
        }
        for (const int letter : far.letters)
        {
            TypeIntoWindowStandIn(letter);
        }
        mpGame->mInput.setFarPads(far.pads);
        if (far.mouse.has_value())
        {
            pointFrom(*far.mouse);
        }
        else
        {
            mFarMouse.reset();
        }
    }

    void HostedGame::pointFrom(const FarMouse& mouse)
    {
        const Vector2 size = { (float)GetScreenWidth(), (float)GetScreenHeight() };
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        const bool isNew = !mFarMouse.has_value();
        const Vector2 before = mFarMouse.value_or(size * 0.5f);
        const Vector2 from = mouse.at.has_value() ? Vector2{ mouse.at->x * size.x, mouse.at->y * size.y } : before;
        const Vector2 to = { std::clamp(from.x + mouse.moved.x, 0.0f, size.x - 1.0f), std::clamp(from.y + mouse.moved.y, 0.0f, size.y - 1.0f) };
        const bool isTurning = isMouseLocked(); // Which has no edges
        const Vector2 stays = isTurning && !mouse.at.has_value() ? before : to;
        const Vector2 moved = isTurning ? from - before + mouse.moved : isNew && mouse.at.has_value() ? Vector2{} : to - before;
        PointWindowStandIn(stays.x, stays.y, moved.x, moved.y, mouse.wheel.x, mouse.wheel.y);
        for (std::size_t i = 0; i < mouse.buttons.size(); i++)
        {
            if (mouse.buttons[i])
            {
                HoldWindowStandInButton((int)i);
            }
        }
        mFarMouse = stays;
        CORE_ASSERT(std::isfinite(stays.x) && std::isfinite(stays.y));
    }

    void HostedGame::showCursor() const
    {
        CORE_ASSERT(mFarMouse.has_value());
        if (isMouseLocked())
        {
            return;
        }
        constexpr std::array<Vector2, 7> ARROW = { { { 0.0f, 0.0f }, { 0.0f, 0.76f }, { 0.17f, 0.6f }, { 0.29f, 0.88f }, { 0.41f, 0.83f }, { 0.29f, 0.55f }, { 0.53f, 0.53f } } };
        constexpr std::array<std::array<std::size_t, 3>, 5> PARTS = { { { 0, 1, 2 }, { 0, 2, 5 }, { 0, 5, 6 }, { 2, 3, 4 }, { 2, 4, 5 } } };
        constexpr float SHARE = 0.035f; // Of the picture's shorter side, as that's small on a phone
        const float size = std::max((float)std::min(GetScreenWidth(), GetScreenHeight()) * SHARE, 12.0f);
        const Vector2 at = GetMousePosition(); // Where the game may have put it
        for (std::size_t i = 0; i < ARROW.size(); i++)
        {
            DrawLineEx(at + ARROW[i] * size, at + ARROW[(i + 1) % ARROW.size()] * size, size * 0.12f, BLACK);
        }
        for (const std::array<std::size_t, 3>& part : PARTS)
        {
            DrawTriangle(at + ARROW[part[0]] * size, at + ARROW[part[1]] * size, at + ARROW[part[2]] * size, WHITE);
        }
        CORE_ASSERT(size > 0.0f);
    }

    void HostedGame::noteWishes(const GameArea& area)
    {
        mFarWishes = {};
        if (area.pFar == nullptr)
        {
            return;
        }
        const InputSystem& input = mpGame->mInput;
        for (int i = 0; i < InputSystem::MAX_FAR_PADS; i++)
        {
            const Rumble rumble = input.getFarRumble(i);
            mFarWishes.shakes[(std::size_t)i] = { rumble.heavy, rumble.light };
            CORE_ASSERT(rumble.heavy >= 0.0f && rumble.heavy <= 1.0f);
        }
        mFarWishes.isMotionWanted = input.isMotionUsed();
        if (mFarMouse.has_value() && !isMouseLocked())
        {
            mFarMouse = GetMousePosition();
        }
        CORE_ASSERT(mpGame != nullptr);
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
