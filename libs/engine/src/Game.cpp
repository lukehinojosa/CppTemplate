#include "engine/Game.h"

#include <algorithm>
#include <cmath>

#include <imgui.h>
#include <rlImGui.h>

#include <core/EventSystem.h>

#include "engine/Display.h"
#include "engine/Touch.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>

EM_JS(int, jsViewportWidth, (), {
    return window.innerWidth;
});

EM_JS(int, jsViewportHeight, (), {
    return window.innerHeight;
});

namespace
{
    // The page's size in the screen's real pixels, so the picture isn't stretched up and blurred on dense screens
    int canvasWidth()
    {
        return std::max(1, (int)std::lround((float)jsViewportWidth() * engine::pixelDensity()));
    }

    int canvasHeight()
    {
        return std::max(1, (int)std::lround((float)jsViewportHeight() * engine::pixelDensity()));
    }
}
#endif

namespace engine
{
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
        init();

#ifdef __EMSCRIPTEN__
        // The browser drives frames; this call never returns
        emscripten_set_main_loop_arg(&Game::webFrame, this, 0, true);
#else
        while (!mShouldQuit && !WindowShouldClose())
        {
            frame();
        }
        shutdown();
#endif
    }

    void Game::init()
    {
        if (core::EventSystem::getInstance() == nullptr)
        {
            core::EventSystem::createInstance();
            core::EventSystem::getInstance()->init();
            mOwnsEventSystem = true;
        }

        unsigned int flags = 0;
#ifndef __EMSCRIPTEN__
        // On the web, raylib's own resizing would shrink the canvas to browser pixels, so frame() does it instead
        if (mConfig.resizable)
        {
            flags |= FLAG_WINDOW_RESIZABLE;
        }
#endif
        if (mConfig.msaa)
        {
            flags |= FLAG_MSAA_4X_HINT;
        }
        if (mConfig.targetFps <= 0)
        {
            flags |= FLAG_VSYNC_HINT;
        }
        SetConfigFlags(flags);
#ifdef __EMSCRIPTEN__
        // In the browser the canvas fills the page in device pixels, whatever size the config asks for
        if (mConfig.resizable)
        {
            mConfig.width = canvasWidth();
            mConfig.height = canvasHeight();
        }
#endif
        listenForTouch();
        InitWindow(mConfig.width, mConfig.height, mConfig.title.c_str());
        SetExitKey(KEY_NULL); // Quitting is the game's decision, not a hardcoded Escape
#ifndef __EMSCRIPTEN__
        // The browser paces frames itself, and raylib's frame wait would need ASYNCIFY there
        if (mConfig.targetFps > 0)
        {
            SetTargetFPS(mConfig.targetFps);
        }
#endif

        if (mConfig.audio)
        {
            mAudio.setMasterVolume(mConfig.masterVolume);
            mAudio.init();
        }

        rlImGuiSetup(true);
        onInit();
#ifndef __EMSCRIPTEN__
        if (mConfig.frameLog)
        {
            mProfiler.start(std::string(GetApplicationDirectory()) + "frame_log.txt", mConfig.fixedHz);
        }
#endif
    }

    void Game::frame()
    {
        mProfiler.beginFrame();
        // Clamped so a breakpoint or a dragged window doesn't trigger hundreds of catch-up steps
        double frameDt = std::min((double)GetFrameTime(), 0.25);
        const double fixedDt = getFixedDt();

#ifdef __EMSCRIPTEN__
        // raylib doesn't follow the browser window, so keep the canvas matched to it in the screen's real pixels.
        // The page stretches it over the window, and the mouse comes back in canvas pixels.
        if (mConfig.resizable)
        {
            int width = canvasWidth();
            int height = canvasHeight();
            if (width != GetScreenWidth() || height != GetScreenHeight())
            {
                SetWindowSize(width, height);
            }
        }
#endif

        pollTouch(frameDt);
        mInput.update();
        mProfiler.lap("input");
        mProfiler.note("switchpro", mInput.getSwitchProSeconds());
        onBeginFrame(frameDt);
        mAudio.update();
        mCallbacks.update(frameDt);
        mScenes.beginFrame(frameDt);
        mProfiler.lap("begin");

        mAccumulator += frameDt;
        int steps = 0;
        while (mAccumulator >= fixedDt)
        {
            mScenes.fixedUpdate(fixedDt);
            onFixedUpdate(fixedDt);
            mAccumulator -= fixedDt;
            mTime += fixedDt;
            ++steps;
        }
        mProfiler.lap("steps");
        mScenes.update(frameDt, mAccumulator / fixedDt);
        onUpdate(frameDt, mAccumulator / fixedDt);
        mProfiler.lap("update");
        mScenes.renderOffscreen();
        onRenderOffscreen();
        mProfiler.lap("offscreen");

        BeginDrawing();
        ClearBackground(mConfig.clearColor);

        BeginMode3D(mCamera);
        mScenes.draw3D();
        onDraw3D();
        EndMode3D();

        mScenes.draw2D();
        onDraw2D();
        mProfiler.lap("draw");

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
        mProfiler.lap("gui");

        EndDrawing();
        mProfiler.lap("present");
        Scene* pScene = mScenes.getCurrent();
        mProfiler.endFrame(steps, pScene != nullptr ? pScene->getName() : std::string());
    }

    void Game::shutdown()
    {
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
        static_cast<Game*>(pGame)->frame();
    }
}
