#include "engine/Game.h"

#include <algorithm>
#include <cmath>

#include <imgui.h>
#include <rlImGui.h>

#include <core/EventSystem.h>
#include <core/Platform.h>

#include "Platform.h"
#include "engine/Display.h"
#include "engine/Touch.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr double MAX_FRAME_SECONDS = 0.25;

        // The page's size in the screen's real pixels, so the picture isn't stretched up and blurred on dense screens
        Vector2 canvasSize()
        {
            const Vector2 page = platform::pageSize();
            const float density = pixelDensity();
            return { std::max(1.0f, std::round(page.x * density)), std::max(1.0f, std::round(page.y * density)) };
        }
    }

    Game::Game(GameConfig config) : mConfig(std::move(config))
    {
        mCamera.position = { 0.0f, 6.0f, 14.0f };
        mCamera.target = { 0.0f, 1.0f, 0.0f };
        mCamera.up = { 0.0f, 1.0f, 0.0f };
        mCamera.fovy = 45.0f;
        mCamera.projection = CAMERA_PERSPECTIVE;
    }

    Game::~Game() = default;

    void Game::run()
    {
        if (!CORE_ASSERT(!mShouldQuit))
        {
            return;
        }
        init();
        platform::giveLoopToBrowser(&Game::webFrame, this);
        // Bounded: ends when the game or the player asks to quit
        while (!mShouldQuit && !WindowShouldClose())
        {
            frame();
        }
        shutdown();
    }

    void Game::init()
    {
        CORE_ASSERT(!IsWindowReady());
        CORE_ASSERT(mConfig.fixedHz > 0.0);
        if (core::EventSystem::getInstance() == nullptr)
        {
            core::EventSystem::createInstance();
            core::EventSystem::getInstance()->init();
            mOwnsEventSystem = true;
        }
        openWindow();
        if (mConfig.audio)
        {
            mAudio.setMasterVolume(mConfig.masterVolume);
            if (!mAudio.init())
            {
                TraceLog(LOG_INFO, "GAME: carrying on without sound");
            }
        }
        rlImGuiSetup(true);
        onInit();
        if (mConfig.frameLog && !core::IS_WEB)
        {
            mProfiler.start(std::string(GetApplicationDirectory()) + "frame_log.txt", mConfig.fixedHz);
        }
    }

    void Game::openWindow()
    {
        CORE_ASSERT(mConfig.targetFps >= 0);
        CORE_ASSERT(mConfig.width > 0);
        CORE_ASSERT(mConfig.height > 0);
        // On the web, raylib's own resizing would shrink the canvas to browser pixels, so fitCanvas() does it instead.
        // The browser also paces frames itself, and raylib's frame wait would need ASYNCIFY there.
        const bool raylibResizes = mConfig.resizable && !core::IS_WEB;
        const bool raylibPaces = mConfig.targetFps > 0 && !core::IS_WEB;
        unsigned int flags = 0;
        flags |= raylibResizes ? FLAG_WINDOW_RESIZABLE : 0;
        flags |= mConfig.msaa ? FLAG_MSAA_4X_HINT : 0;
        flags |= mConfig.targetFps <= 0 ? FLAG_VSYNC_HINT : 0;
        SetConfigFlags(flags);
        if (mConfig.resizable && core::IS_WEB)
        {
            const Vector2 size = canvasSize();
            mConfig.width = (int)size.x;
            mConfig.height = (int)size.y;
        }

        listenForTouch();
        InitWindow(mConfig.width, mConfig.height, mConfig.title.c_str());
        SetExitKey(KEY_NULL); // Quitting is the game's decision, not a hardcoded Escape
        if (raylibPaces)
        {
            SetTargetFPS(mConfig.targetFps);
        }
    }

    void Game::fitCanvas()
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        if (!mConfig.resizable || !core::IS_WEB)
        {
            return;
        }
        const Vector2 size = canvasSize();
        if ((int)size.x != GetScreenWidth() || (int)size.y != GetScreenHeight())
        {
            SetWindowSize((int)size.x, (int)size.y);
        }
    }

    void Game::frame()
    {
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(mConfig.fixedHz > 0.0))
        {
            return;
        }

        mProfiler.beginFrame();
        // Clamped so a breakpoint or a dragged window doesn't trigger hundreds of catch-up steps
        const double frameDt = std::min((double)GetFrameTime(), MAX_FRAME_SECONDS);
        fitCanvas();
        pollTouch(frameDt);
        mInput.update();
        mProfiler.lap("input");
        mProfiler.note("switchpro", mInput.getSwitchProSeconds());
        onBeginFrame(frameDt);
        mAudio.update();
        mCallbacks.update(frameDt);
        mScenes.beginFrame(frameDt);
        mProfiler.lap("begin");

        const int steps = runFixedSteps(frameDt);
        mProfiler.lap("steps");
        const double alpha = mAccumulator / getFixedDt();
        mScenes.update(frameDt, alpha);
        onUpdate(frameDt, alpha);
        mProfiler.lap("update");
        mScenes.renderOffscreen();
        onRenderOffscreen();
        mProfiler.lap("offscreen");

        BeginDrawing();
        draw();
        mProfiler.lap("draw");
        drawGui();
        mProfiler.lap("gui");
        EndDrawing();
        mProfiler.lap("present");

        static const std::string NO_SCENE;
        const Scene* pScene = mScenes.getCurrent();
        mProfiler.endFrame(steps, pScene != nullptr ? pScene->getName() : NO_SCENE);
    }

    int Game::runFixedSteps(double frameDt)
    {
        if (!CORE_ASSERT(mAccumulator >= 0.0))
        {
            return 0;
        }

        const double fixedDt = getFixedDt();
        if (!CORE_ASSERT(fixedDt > 0.0) || !CORE_ASSERT(frameDt >= 0.0))
        {
            return 0;
        }
        mAccumulator += frameDt;
        const int mostSteps = (int)(MAX_FRAME_SECONDS / fixedDt) + 2;
        int steps = 0;
        for (; steps < mostSteps && mAccumulator >= fixedDt; steps++)
        {
            mScenes.fixedUpdate(fixedDt);
            onFixedUpdate(fixedDt);
            mAccumulator -= fixedDt;
            mTime += fixedDt;
        }
        return steps;
    }

    void Game::draw()
    {
        ClearBackground(mConfig.clearColor);
        drawViews();
        mScenes.draw2D();
        onDraw2D();
    }

    void Game::drawViews()
    {
        CORE_ASSERT(!mIsDrawingView);
        mViews.clear();
        (void)mViews.push(makeView(mCamera, getWindowArea())); // Always fits, as the list was just emptied
        mScenes.arrangeViews(mViews);
        onArrangeViews(mViews);

        mIsDrawingView = true;
        for (const View& view : mViews)
        {
            mView = view;
            beginView(view, mConfig.clearColor);
            mScenes.draw3D();
            onDraw3D();
            endView(view);
        }
        mIsDrawingView = false;
    }

    const View& Game::getView() const
    {
        CORE_ASSERT(mIsDrawingView);
        return mView;
    }

    void Game::drawGui()
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        if (!CORE_ASSERT(ImGui::GetCurrentContext() != nullptr))
        {
            return;
        }
        rlImGuiSetScale(uiScale());
        if (touch().pointer().visible)
        {
            ImGui::GetIO().AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
        }
        rlImGuiBegin();
        mScenes.gui();
        onGui();
        rlImGuiEnd();
        // Over everything, GUI included, so a fade covers the whole screen
        mScenes.drawTransition();
    }

    void Game::shutdown()
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(!mOwnsEventSystem || core::EventSystem::getInstance() != nullptr);
        mProfiler.stop();
        onShutdown();
        mScenes.unloadAll();
        mCallbacks.clear();
        mAudio.shutdown();
        rlImGuiShutdown();
        CloseWindow();

        if (mOwnsEventSystem)
        {
            core::EventSystem::getInstance()->removeListenerFromAllEvents(this);
            core::EventSystem::destroyInstance();
            mOwnsEventSystem = false;
        }
    }

    void Game::webFrame(void* pGame)
    {
        if (CORE_ASSERT(pGame != nullptr))
        {
            static_cast<Game*>(pGame)->frame();
        }
    }
}
