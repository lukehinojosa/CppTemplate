#include "engine/Game.h"

#include <algorithm>
#include <cmath>

#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>
#include <rlgl.h>

#include <core/Platform.h>
#include <core/Threads.h>

#include "HeadsetDevice.h"
#include "LiveReload.h"
#include "Platform.h"
#include "RayGuides.h"
#include "ToolLook.h"
#include "engine/CrashReports.h"
#include "engine/Display.h"
#include "engine/Input.h"
#include "engine/Touch.h"
#include "core/Assert.h"
#include "engine/FrameCosts.h"

namespace engine
{
    namespace
    {
        constexpr double MAX_FRAME_SECONDS = 0.25;
        constexpr double HEADSET_SHARE = 0.8; // Of the graphics card's time, as the headset's own software needs some too
        constexpr int FRAMES_TO_SETTLE_FILLED = 60; // After the headset starts filling in frames, as its screens change rate
        constexpr float FILLED_START = 0.8f;
        constexpr double HEADSET_SPARE = 0.02; // Of the graphics card's time, past what the headset says it needs
        constexpr int FRAMES_TO_SETTLE = 180; // After entering or leaving VR
        constexpr float LOWEST_HEADSET_RATE = 72.0f; // Slower than this makes people ill
        constexpr float RATE_STEP = 1.2f; // How much higher the next one has to be, to be worth a try
        constexpr int WINDOW_SAMPLES = 4; // What raylib gives the window for smooth edges

        // The page's size in the screen's real pixels, so the picture isn't stretched up and blurred on dense screens
        Vector2 canvasSize()
        {
            const Vector2 page = platform::pageSize();
            const float density = pixelDensity();
            return { std::max(1.0f, std::round(page.x * density)), std::max(1.0f, std::round(page.y * density)) };
        }

        // A flat one also sees what's behind it, so that it doesn't matter how near it is
        View makeCameraView(const Camera3D& camera, Rectangle area)
        {
            if (camera.projection != Projection::ORTHOGRAPHIC)
            {
                return makeView(camera, area);
            }
            const double nearest = rlGetCullDistanceNear();
            const double furthest = rlGetCullDistanceFar();
            CORE_ASSERT(furthest > 0.0);
            rlSetClipPlanes(-furthest, furthest);
            const View view = makeView(camera, area);
            rlSetClipPlanes(nearest, furthest);
            CORE_ASSERT(rlGetCullDistanceNear() == nearest);
            return view;
        }
    }

    Game::Game(GameConfig config) : mConfig(std::move(config))
    {
        mCamera.position = { 0.0f, 6.0f, 14.0f };
        mCamera.target = { 0.0f, 1.0f, 0.0f };
        mCamera.up = { 0.0f, 1.0f, 0.0f };
        mCamera.fovy = mConfig.fieldOfView;
        mCamera.projection = Projection::PERSPECTIVE;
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

    void Game::startSound()
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(!mAudio.isReady());
        mAudio.setMasterVolume(mConfig.masterVolume);
        if (!mAudio.init())
        {
            TraceLog(LOG_INFO, "GAME: carrying on without sound");
        }
    }

    void Game::startGui()
    {
        CORE_ASSERT(IsWindowReady());
        rlImGuiSetup(true);
        static std::string windowsFile; // ImGui keeps only where it is
        windowsFile = platform::writableFolder() + (mIsHosted ? "imgui_hosted.ini" : "imgui.ini");
        ImGui::GetIO().IniFilename = core::IS_WEB ? nullptr : windowsFile.c_str();
        styleTools();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void Game::init()
    {
        CORE_ASSERT(IsWindowReady() == mIsHosted);
        CORE_ASSERT(mConfig.fixedHz > 0.0);
        core::becomeMainThread();
        platform::enterGameFolder();
        startSettings();
        if (mConfig.crashReports && !mIsHosted)
        {
            startCrashReports({ mConfig.title, mConfig.version });
        }
        if (!mIsHosted)
        {
            openWindow();
        }
        if (mConfig.audio)
        {
            startSound();
        }
        startGui();
        mGpuTimer.load();
        if (mConfig.liveReload)
        {
            live::start();
        }
        useQuality(mConfig.quality);
        updateSettings(0.0f);
        mHeadset.setSharpPanel(mConfig.vrSharpPanel);
        mHeadset.setFillsFrames(mConfig.vrFillsFrames);
        if (mConfig.vr && !mHeadset.start(mConfig.vrOrigin, mConfig.vrFrameRate))
        {
            TraceLog(LOG_INFO, "GAME: carrying on without VR");
        }
        onInit();
        if (mConfig.editorLink && !mIsHosted && getGameWatcher() != nullptr)
        {
            mpRunning = std::make_unique<RunningGame>(*this);
        }
        if (mConfig.frameLog && !core::IS_WEB)
        {
            mProfiler.start(platform::writableFolder() + "frame_log.txt", mConfig.fixedHz);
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

        if (mConfig.vr)
        {
            prepareForHeadset();
        }
        listenForTouch();
        platform::prepareWindow();
        // A page, or an Android app's whole screen, is already its size, so the game starts at that rather than asking
        if (mConfig.resizable && (core::IS_WEB || core::IS_ANDROID))
        {
            const Vector2 size = canvasSize();
            mConfig.width = (int)size.x;
            mConfig.height = (int)size.y;
        }
        InitWindow(mConfig.width, mConfig.height, mConfig.title.c_str());
        platform::finishWindow();
        showIcon();
        SetExitKey(KEY_NULL); // Quitting is the game's decision, not a hardcoded Escape
        if (raylibPaces)
        {
            SetTargetFPS(mConfig.targetFps);
        }
    }

    void Game::rumbleHands()
    {
        const Rumble rumble = mInput.takeHeadsetRumble();
        if (rumble.seconds > 0.0f)
        {
            const float strength = std::max(rumble.heavy, rumble.light);
            CORE_ASSERT(strength >= 0.0f && strength <= 1.0f);
            mHeadset.rumble(Hand::LEFT, strength, rumble.seconds);
            mHeadset.rumble(Hand::RIGHT, strength, rumble.seconds);
        }
    }

    void Game::showIcon()
    {
        CORE_ASSERT(IsWindowReady());
        const bool hasOwn = core::IS_WINDOWS || core::IS_WEB || core::IS_ANDROID;
        if (!FileExists(mConfig.icon.c_str()) || hasOwn)
        {
            return; // Those have their own from when the game was built
        }
        ::Image icon = LoadImage(mConfig.icon.c_str());
        ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        if (icon.data != nullptr)
        {
            SetWindowIcon(icon);
        }
        UnloadImage(icon);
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

    void Game::updateGame(double frameDt)
    {
        const double alpha = mAccumulator / getFixedDt();
        mScenes.update(frameDt, alpha);
        onUpdate(frameDt, alpha);
        mSavedValues.update((float)frameDt);
        if (mFieldOfView.isOn && mCamera.projection == Projection::PERSPECTIVE)
        {
            mCamera.fovy = mFieldOfView.update(mSettings.getNumber(setting::FIELD_OF_VIEW), (float)frameDt);
        }
    }

    void Game::moveOrigin(Vector3 by)
    {
        if (length(by) <= 0.0f)
        {
            return;
        }
        mOrigin = mOrigin + by;
        mCamera.position -= by;
        mCamera.target -= by;
        mScreenEffects.moveOrigin(by);
        std::for_each(mUpscalings.begin(), mUpscalings.end(), [by](Upscaling& upscaling) { upscaling.moveOrigin(by); });
        mGizmos.moveOrigin(by);
        mAudio.getField().moveOrigin(by);
        mScenes.moveOrigin(by);
        onOriginMoved(by);
        CORE_ASSERT(std::isfinite(mOrigin.x + mOrigin.y + mOrigin.z));
        CORE_ASSERT(std::isfinite(length(mCamera.position)));
    }

    void Game::keepNear()
    {
        moveOrigin(findOriginMove(WorldPlace{} + mCamera.position, mConfig.originReach));
    }

    void Game::placeCamera(const WorldPlace& place, Vector3 ahead)
    {
        CORE_ASSERT(length(ahead) > 0.0f);
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        moveOrigin(findOriginMove({ place.x - mOrigin.x, place.y - mOrigin.y, place.z - mOrigin.z }, mConfig.originReach));
        mCamera.position = place - mOrigin;
        mCamera.target = mCamera.position + ahead;
    }

    void Game::frame()
    {
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(mConfig.fixedHz > 0.0))
        {
            return;
        }

        GameWatcher* pWatcher = mpRunning != nullptr ? getGameWatcher() : nullptr;
        if (pWatcher != nullptr)
        {
            pWatcher->onFrame(*mpRunning);
        }
        const GameFlow flow = pWatcher != nullptr ? mpRunning->takeFlow() : GameFlow::RUN;
        mProfiler.beginFrame();
        if (flow != GameFlow::HOLD)
        {
            keepNear();
        }
        // Clamped so a breakpoint or a dragged window doesn't trigger hundreds of catch-up steps
        const double passed = std::min(beginHeadsetFrame(), MAX_FRAME_SECONDS);
        const double frameDt = flow == GameFlow::RUN ? passed : flow == GameFlow::STEP ? getFixedDt() : 0.0;
        mProfiler.lap("headset");
        if (pWatcher != nullptr)
        {
            mpRunning->beginFrame(passed);
        }
        const int steps = flow != GameFlow::HOLD ? advance(frameDt) : 0;
        if (flow == GameFlow::HOLD)
        {
            hold();
        }
        render(frameDt);
        if (pWatcher != nullptr)
        {
            mpRunning->endFrame();
        }
        mHeadset.endFrame();
        EndDrawing();
        mProfiler.lap("present");

        static const std::string NO_SCENE;
        const Scene* pScene = mScenes.getCurrent();
        mProfiler.endFrame(steps, pScene != nullptr ? pScene->getName() : NO_SCENE);
    }

    void Game::hold()
    {
        CORE_ASSERT(IsWindowReady());
        if (mHeadset.isShown())
        {
            mPanel.letGo(); // Its menus are held as well
        }
        double unused = 0.0;
        if (mGpuTimer.isAvailable())
        {
            (void)readGpuTime(unused); // Or there'd soon be none left to time with
        }
        CORE_ASSERT(unused >= 0.0);
    }

    int Game::advance(double frameDt)
    {
        CORE_ASSERT(frameDt >= 0.0);
        CORE_ASSERT(IsWindowReady());
        {
            const CostPart part("Input", CostPart::Of::PROCESSOR);
            readInput(frameDt);
        }
        mGizmos.beginFrame(frameDt);
        live::update();
        onBeginFrame(frameDt);
        mCallbacks.update(frameDt);
        mScenes.beginFrame(frameDt);
        mProfiler.lap("begin");

        int steps = 0;
        {
            const CostPart part("Fixed steps", CostPart::Of::PROCESSOR);
            steps = runFixedSteps(frameDt);
        }
        mProfiler.lap("steps");
        {
            const CostPart part("Update", CostPart::Of::PROCESSOR);
            updateGame(frameDt);
        }
        {
            const CostPart part("Sound", CostPart::Of::PROCESSOR);
            updateSound((float)frameDt);
        }
        adjustResolution();
        mProfiler.lap("update");
        return steps;
    }

    void Game::readInput(double frameDt)
    {
        CORE_ASSERT(frameDt >= 0.0);
        CORE_ASSERT(IsWindowReady());
        fitCanvas();
        if (!mIsHosted) // Fingers are counted across the whole window
        {
            pollTouch(frameDt);
        }
        mInput.update();
        updateSettings((float)frameDt);
        mProfiler.lap("input");
        mProfiler.note("switchpro", mInput.getSwitchProSeconds());
    }

    void Game::render(double frameDt)
    {
        CORE_ASSERT(frameDt >= 0.0);
        CORE_ASSERT(IsWindowReady());
        mGpuTimer.begin();
        traceEchoes((float)frameDt);
        {
            const CostPart part("Before the picture");
            mScenes.renderOffscreen();
            onRenderOffscreen();
        }
        mProfiler.lap("offscreen");

        if (!mIsHosted) // Whatever hosts it draws too, and there's only one of these for each frame
        {
            BeginDrawing();
        }
        if (mHeadset.isShown())
        {
            drawInHeadset();
            mProfiler.lap("draw");
        }
        else
        {
            drawPicture();
            mProfiler.lap("gui");
        }
        mGpuTimer.end(mIsHosted); // What hosts it draws more in the same frame, which isn't this game's
    }

    void Game::drawPicture()
    {
        CORE_ASSERT(!mHeadset.isShown());
        CORE_ASSERT(!mIsDrawingView);
        {
            const CostPart part("Picture");
            draw();
        }
        mProfiler.lap("draw");
        const CostPart part("Menus");
        drawGui();
        mScenes.drawTransition(); // Over everything, GUI included, so a fade covers the whole screen
    }

    bool Game::readGpuTime(double& seconds)
    {
        std::array<double, graphics::MOST_TIMER_PARTS> parts{};
        CORE_ASSERT(mGpuTimer.isAvailable());
        if (!mGpuTimer.read(seconds, parts))
        {
            return false;
        }
        CORE_ASSERT(seconds >= 0.0);
        if (FrameCosts* pCosts = FrameCosts::getCurrent())
        {
            pCosts->addGraphics(seconds, parts);
        }
        return true;
    }

    double Game::beginHeadsetFrame()
    {
        mHeadset.beginFrame(mCamera);
        rumbleHands();
        setPace(mHeadset.isPacing());
        PadState pad;
        if (mHeadset.isShown())
        {
            CORE_ASSERT(mHeadset.isStarted());
            mPanel.update(mHeadset, (float)std::min(mHeadset.getFrameSeconds(), MAX_FRAME_SECONDS));
            pad = mHeadset.makePad();
            // A hand on a menu is using that, not playing
            pad.set(PadButton::START, pad.isDown(PadButton::START) && !mPanel.isUsingMenuButton());
            if (mPanel.isUsing(Hand::LEFT))
            {
                pad.set(PadButton::LEFT_TRIGGER, false);
                pad.set(PadButton::LEFT_BUMPER, false);
                pad.leftStick = {};
            }
            if (mPanel.isUsing(Hand::RIGHT))
            {
                pad.set(PadButton::RIGHT_TRIGGER, false);
                pad.set(PadButton::RIGHT_BUMPER, false);
                pad.rightStick = {};
            }
        }
        else
        {
            mPanel.reset();
        }
        mInput.setHeadsetPad(pad);
        const double seconds = mHeadset.isPacing() ? mHeadset.getFrameSeconds() : (double)GetFrameTime();
        CORE_ASSERT(seconds >= 0.0);
        return seconds;
    }

    void Game::setPace(bool isHeadset)
    {
        if (isHeadset == mIsHeadsetPacing)
        {
            return;
        }
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(mConfig.targetFps >= 0);
        mIsHeadsetPacing = isHeadset;
        // What suited the window says nothing about the headset, whose first frames are often late
        resetResolution(FRAMES_TO_SETTLE);
        startRates();
        if (core::IS_WEB || mIsHosted)
        {
            return; // The browser, or what hosts it, runs the frames either way
        }
        if (mConfig.targetFps > 0)
        {
            SetTargetFPS(isHeadset ? 0 : mConfig.targetFps);
        }
        else if (isHeadset)
        {
            ClearWindowState(FLAG_VSYNC_HINT);
        }
        else
        {
            SetWindowState(FLAG_VSYNC_HINT);
        }
    }

    void Game::useQuality(const Quality& quality)
    {
        CORE_ASSERT(quality.resolution >= LOWEST_RESOLUTION && quality.resolution <= 1.0f);
        CORE_ASSERT(quality.edgeSamples >= 1 && quality.shadowMapSize >= 0);
        CORE_ASSERT((double)quality.drawDistance > rlGetCullDistanceNear());
        mConfig.quality = quality;
        resetResolution(0);
        rlSetClipPlanes(rlGetCullDistanceNear(), (double)quality.drawDistance);
    }

    void Game::resetResolution(int framesToSettle)
    {
        const Quality& quality = mConfig.quality;
        // Anyone who chose less than the usual doesn't want more than it
        const bool canPass = quality.autoResolution && quality.resolution >= 1.0f && mIsHeadsetPacing && !mWasUpscaling;
        mScaler.reset(quality.resolution, framesToSettle, canPass ? mHeadset.getSharpest() : quality.resolution);
        CORE_ASSERT(mScaler.getScale() > 0.0f);
        CORE_ASSERT(mScaler.getScale() <= mScaler.getSharpest());
    }

    void Game::startRates()
    {
        FrameRatePicker::Rates rates;
        const bool isOurs = mIsHeadsetPacing && mConfig.vrFrameRate <= 0.0f;
        float rate = isOurs ? mHeadset.findFrameRate(LOWEST_HEADSET_RATE) : 0.0f;
        // While the headset makes every other frame, motion is smooth at the lowest too, so the time goes on sharpness
        const std::size_t most = mScreensPerFrame > 1 ? 1 : rates.capacity();
        // Bounded: stops at the most
        while (rate > 0.0f && rates.size() < most)
        {
            (void)rates.push(rate); // Just checked for room
            rate = mHeadset.findFrameRate(rate * RATE_STEP);
        }
        CORE_ASSERT(rates.empty() || isOurs);
        CORE_ASSERT(rates.size() <= rates.capacity());
        mRatePicker.start(rates);
        if (mRatePicker.getRate() > 0.0f)
        {
            mHeadset.askForFrameRate(mRatePicker.getRate());
        }
    }

    void Game::adjustFrameRate()
    {
        if (!mHeadset.isShown() || mHeadset.getBudgetSeconds() <= 0.0)
        {
            return;
        }
        const int screens = mHeadset.getScreensPerFrame();
        if (screens != mScreensPerFrame)
        {
            // There's suddenly twice or half as long for each frame
            mScreensPerFrame = screens;
            const float before = mScaler.getScale();
            resetResolution(screens > 1 ? FRAMES_TO_SETTLE_FILLED : FRAMES_TO_SETTLE);
            if (mGpuTimer.isAvailable())
            {
                TraceLog(LOG_INFO, "GAME: the headset %s", screens > 1 ? "makes every other frame now" : "shows only the game's own frames now");
                mScaler.startFrom(screens > 1 ? mScaler.getScale() : before);
            }
            else if (screens > 1)
            {
                mScaler.startFrom(mScaler.getScale() * FILLED_START); // Going up later can't be seen, while late frames can
            }
            startRates();
        }
        const float rate = mRatePicker.update(mHeadset.getFrameSeconds() / (double)screens, mHeadset.getBudgetSeconds() / (double)screens);
        CORE_ASSERT(rate >= 0.0f);
        if (rate > 0.0f)
        {
            TraceLog(LOG_INFO, "GAME: asking the headset for %.0f Hz", (double)rate);
            mHeadset.askForFrameRate(rate);
            resetResolution(FRAMES_TO_SETTLE);
        }
        CORE_ASSERT(mScaler.getScale() > 0.0f);
    }

    double Game::findHeadsetShare() const
    {
        const double left = mHeadset.isFillingFrames() ? mHeadset.getShareLeft() - HEADSET_SPARE : 0.0;
        CORE_ASSERT(left < 1.0);
        return left > 0.3 ? std::min(left, HEADSET_SHARE) : HEADSET_SHARE;
    }

    bool Game::isWaitingForFilling()
    {
        const bool wasWaiting = mIsWaitingForFilling;
        const bool hadGivenUp = mFillingWait.hasGivenUp();
        const bool isWanted = mHeadset.wantsFilledFrames() && mHeadset.isShown() && mHeadset.getBudgetSeconds() > 0.0;
        mIsWaitingForFilling = mFillingWait.update(isWanted, mHeadset.isFillingFrames(), mHeadset.getFrameSeconds(), mHeadset.getBudgetSeconds());
        if (mIsWaitingForFilling && !wasWaiting)
        {
            resetResolution(FRAMES_TO_SETTLE_FILLED);
        }
        if (mFillingWait.hasGivenUp() && !hadGivenUp)
        {
            TraceLog(LOG_WARNING, "GAME: the headset isn't making any frames, so its own Spacewarp may be turned off");
        }
        CORE_ASSERT(!mIsWaitingForFilling || mHeadset.wantsFilledFrames());
        CORE_ASSERT(!mIsWaitingForFilling || !mFillingWait.hasGivenUp());
        return mIsWaitingForFilling;
    }

    void Game::adjustResolution()
    {
        adjustFrameRate();
        if (areEyesUpscaled() != mWasUpscaling)
        {
            mWasUpscaling = !mWasUpscaling;
            resetResolution(FRAMES_TO_SETTLE);
        }
        if (!mGpuTimer.isAvailable())
        {
            // Only a headset says how long a frame should last
            if (mConfig.quality.autoResolution && mHeadset.isShown() && mHeadset.getBudgetSeconds() > 0.0)
            {
                const double budget = mHeadset.getBudgetSeconds();
                mScaler.updateWithoutTimer(mHeadset.getFrameSeconds(), budget);
                if (mHeadset.isFillingFrames())
                {
                    mScaler.noteLead(mHeadset.getLeadSeconds());
                }
                if (mHeadset.getGpuSeconds() > 0.0)
                {
                    mScaler.noteGpuTime(mHeadset.getGpuSeconds() / findHeadsetShare(), budget);
                }
            }
            return;
        }
        double gpuSeconds = 0.0;
        const bool isRead = readGpuTime(gpuSeconds);
        if (isWaitingForFilling() || !isRead || !mConfig.quality.autoResolution || isSteady())
        {
            return;
        }
        double budget = 1.0 / (double)platform::refreshRate();
        if (mHeadset.isPacing() && mHeadset.getBudgetSeconds() > 0.0)
        {
            budget = mHeadset.getBudgetSeconds();
            gpuSeconds /= HEADSET_SHARE;
        }
        else if (mConfig.targetFps > 0)
        {
            budget = std::max(budget, 1.0 / (double)mConfig.targetFps);
        }
        CORE_ASSERT(gpuSeconds >= 0.0);
        const float before = mScaler.getScale();
        mScaler.update(gpuSeconds, (double)GetFrameTime(), budget);
        if (mScaler.getScale() != before)
        {
            TraceLog(LOG_DEBUG, "GAME: drawing 3D at %.0f%% resolution", (double)(mScaler.getScale() * 100.0f));
        }
        CORE_ASSERT(mScaler.getScale() <= mConfig.quality.resolution);
    }

    void Game::updateSound(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        placeEars();
        mAudio.update(dt);
    }

    void Game::traceEchoes(float dt)
    {
        SoundField& field = mAudio.getField();
        CORE_ASSERT(dt >= 0.0f);
        if (field.getTracing() == EchoTracing::GRAPHICS_CARD)
        {
            mSoundRays.update(field.getSpace(), dt);
        }
        else
        {
            mSoundRays.rest(field.getSpace());
        }
    }

    Ears Game::getEars() const
    {
        if (mHeadset.isShown())
        {
            // From where the camera is now, so a teleport this frame moves the ears at once rather than next frame
            const Pose head = toWorld(playerSpaceOf(mCamera), mHeadset.getHeadInSpace());
            return { head.position, rotate({ 0.0f, 0.0f, -1.0f }, head.orientation), rotate({ 0.0f, 1.0f, 0.0f }, head.orientation) };
        }
        const Vector3 forward = mCamera.target - mCamera.position;
        // Nothing sensible to hear from a camera looking straight along its own up
        const bool isSensible = length(cross(forward, mCamera.up)) > 0.0f;
        CORE_ASSERT(std::isfinite(mCamera.position.x));
        return isSensible ? Ears{ mCamera.position, normalize(forward), mCamera.up } : Ears{ mCamera.position, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f } };
    }

    void Game::placeEars()
    {
        if (placesOwnEars())
        {
            return;
        }
        const Ears ears = getEars();
        CORE_ASSERT(length(ears.forward) > 0.0f);
        mAudio.setListener(ears.position, ears.forward, ears.up);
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
            mGizmos.beginStep();
            mScenes.fixedUpdate(fixedDt);
            onFixedUpdate(fixedDt);
            mAccumulator -= fixedDt;
            mTime += fixedDt;
        }
        mGizmos.endSteps();
        return steps;
    }

    void Game::draw()
    {
        ClearBackground(mConfig.clearColor);
        mViews.clear();
        (void)mViews.push(makeCameraView(mCamera, getWindowArea())); // Always fits, as the list was just emptied
        mScenes.arrangeViews(mViews);
        onArrangeViews(mViews);
        drawWindowViews();
        mScenes.draw2D();
        onDraw2D();
    }

    void Game::drawWindowViews()
    {
        CORE_ASSERT(!mIsDrawingView);
        const Quality& quality = mConfig.quality;
        const float scale = mScaler.getScale();
        CORE_ASSERT(scale > 0.0f);
        const Rectangle window = getWindowArea();
        if (drawUpscaled(window))
        {
            return;
        }
        if (quality.hasScreenEffects && drawWithEffects(window))
        {
            return;
        }
        const bool isWindowsOwn = scale >= 1.0f && quality.edgeSamples == (mConfig.msaa ? WINDOW_SAMPLES : 1);
        if (isWindowsOwn ||
            !mSceneTarget.open((int)window.width, (int)window.height, quality.resolution, scale, quality.edgeSamples, graphics::Colors::PLAIN))
        {
            drawViews(0, mViews.size(), false);
            return;
        }
        moveViewsToScene(window);
        drawViews(0, mViews.size(), false);
        mSceneTarget.show();
    }

    bool Game::drawUpscaled(Rectangle window)
    {
        const Quality& quality = mConfig.quality;
        const auto isInWindow = [](const View& view) { return view.target.id == 0; };
        const auto it = std::find_if(mViews.begin(), mViews.end(), isInWindow);
        // Views that share the window would each need one of their own
        const bool isWhole = std::count_if(mViews.begin(), mViews.end(), isInWindow) == 1 && Upscaling::canDraw(*it) && it->area.x == 0.0f && it->area.y == 0.0f &&
                             it->area.width == window.width && it->area.height == window.height;
        Upscaling::Wish wish;
        wish.upscaler = isWhole ? quality.upscaler : Upscaler::NONE;
        wish.width = (int)window.width;
        wish.height = (int)window.height;
        wish.scale = mScaler.getScale();
        wish.colors = quality.hasScreenEffects ? graphics::Colors::UNBOUNDED : graphics::Colors::PLAIN;
        wish.cleansRays = quality.rayReconstruction;
        wish.steadyScale = quality.resolution;
        if (!mUpscalings[0].open(wish))
        {
            return false;
        }
        CORE_ASSERT(isWhole);
        it->isUnbounded = quality.hasScreenEffects;
        mSceneTarget.unload(); // It isn't needed as well
        for (const View& view : mViews)
        {
            drawView(view, &view == &*it ? &mUpscalings[0] : nullptr, false);
        }
        return true;
    }

    void Game::moveViewsToScene(Rectangle window)
    {
        CORE_ASSERT(window.width > 0.0f && window.height > 0.0f);
        const RenderTexture2D target = mSceneTarget.getTarget();
        CORE_ASSERT(target.id != 0);
        // Anything the views don't cover is left plain, as it is in the window
        BeginTextureMode(target);
        ClearBackground(mConfig.clearColor);
        EndTextureMode();
        for (View& view : mViews)
        {
            if (view.target.id == 0)
            {
                view = moveView(view, window, target);
            }
        }
    }

    bool Game::drawWithEffects(Rectangle window)
    {
        const Quality& quality = mConfig.quality;
        CORE_ASSERT(quality.hasScreenEffects);
        const graphics::Colors colors = graphics::Colors::UNBOUNDED;
        if (!mSceneTarget.open((int)window.width, (int)window.height, quality.resolution, mScaler.getScale(), quality.edgeSamples, colors))
        {
            TraceLog(LOG_WARNING, "GAME: the graphics driver has no room for colours brighter than white, so there are no screen effects");
            mConfig.quality.hasScreenEffects = false;
            return false;
        }
        for (View& view : mViews)
        {
            view.isUnbounded = view.target.id == 0;
        }
        moveViewsToScene(window);
        drawViews(0, mViews.size(), false);
        const View wholeView = mViews.size() == 1 ? getMainView() : View{};
        if (!mScreenEffects.show(mSceneTarget.finish(), mSceneTarget.getPart(), mLook, mViews.size() == 1 ? &wholeView : nullptr))
        {
            mConfig.quality.hasScreenEffects = false; // Only this frame is lost
        }
        return true;
    }

    objects::World* Game::getWorld()
    {
        Scene* pScene = mScenes.getCurrent();
        return pScene != nullptr ? pScene->getWorld() : nullptr;
    }

    objects::World* Game::getGlobalWorld()
    {
        Scene* pGlobal = mScenes.getGlobal();
        return pGlobal != nullptr ? pGlobal->getWorld() : nullptr;
    }

    View Game::getMainView() const
    {
        CORE_ASSERT(IsWindowReady());
        return mHeadset.isShown() ? View{} : makeCameraView(mCamera, getWindowArea());
    }

    View Game::getWholeView() const
    {
        CORE_ASSERT(IsWindowReady());
        return mHeadset.isShown() ? mHeadset.getWideView() : getMainView();
    }

    View Game::getDrawnView() const
    {
        View view = getMainView();
        const Quality& quality = mConfig.quality;
        if (quality.upscaler != Upscaler::NONE && quality.rayReconstruction && !mHeadset.isShown())
        {
            view = mUpscalings[0].getNext(view);
            if (view.pGuides->isReady)
            {
                return view; // Just what's drawn next
            }
        }
        const float share = quality.resolution;
        CORE_ASSERT(share > 0.0f && share <= 1.0f);
        CORE_ASSERT(view.area.x == 0.0f && view.area.y == 0.0f);
        view.area.width = std::round(view.area.width * share);
        view.area.height = std::round(view.area.height * share);
        return view;
    }

    bool Game::findCleanedEyes(ViewList& views) const
    {
        CORE_ASSERT(views.size() <= mUpscalings.size());
        CORE_ASSERT(mHeadset.isShown());
        if (mConfig.quality.upscaler == Upscaler::NONE || !mConfig.quality.rayReconstruction)
        {
            return false;
        }
        ViewList cleaned;
        for (std::size_t i = 0; i < views.size(); i++)
        {
            (void)cleaned.push(mUpscalings[i].getNext(views[i])); // There's as much room as in the other list
            views[i].pGuides = cleaned[i].pGuides;
        }
        // One eye can't look different from the other
        const bool areReady = std::all_of(cleaned.begin(), cleaned.end(), [](const View& view) { return view.pGuides->isReady; });
        for (const View& view : cleaned)
        {
            view.pGuides->isReady = areReady;
        }
        if (areReady)
        {
            views = cleaned;
        }
        return areReady;
    }

    ViewList Game::getDrawnViews()
    {
        CORE_ASSERT(!mIsDrawingView);
        ViewList views;
        if (!mHeadset.isShown())
        {
            (void)views.push(getDrawnView()); // Always fits, as it's the first
            return views;
        }
        if (!graphics::hasRays() || !mHeadset.findEyes(mCamera, views))
        {
            return {};
        }
        if (findCleanedEyes(views))
        {
            return views;
        }
        const float scale = std::min(mScaler.getScale(), 1.0f);
        // Light has to settle again after each change, so small ones are left
        if (scale > mEyeRayScale * 1.2f || scale < mEyeRayScale / 1.2f || scale == 1.0f)
        {
            mEyeRayScale = scale;
        }
        const float share = std::clamp(mConfig.quality.eyeRays, 0.1f, 1.0f) * mEyeRayScale;
        for (View& view : views)
        {
            view.area.width = std::round(view.area.width * share);
            view.area.height = std::round(view.area.height * share);
        }
        CORE_ASSERT(views.size() == Headset::NUM_EYES);
        return views;
    }

    void Game::drawInHeadset()
    {
        ClearBackground(mConfig.clearColor);
        // Before the eyes, which then both see this frame's menus
        mPanel.beginLayer(mHeadset);
        mScenes.draw2D();
        onDraw2D();
        drawGui();
        mPanel.endLayer(mHeadset);

        const Quality& quality = mConfig.quality;
        const bool isSharpened = quality.sharpening && !mHeadset.isPanelSharp(); // It's the menus' text that gains from it
        const bool areUpscaled = areEyesUpscaled();
        const EyeDetail detail = { areUpscaled ? 1.0f : mScaler.getSharpest(), areUpscaled ? 1.0f : mScaler.getScale(), quality.edgeSamples, quality.foveation, isSharpened };
        // A menu may just have turned VR off
        mViews.clear();
        if (!mHeadset.isShown() || !mHeadset.openEyes(mCamera, mViews, detail))
        {
            return;
        }
        const std::size_t eyes = mViews.size(); // One when both are drawn at once
        mScenes.arrangeViews(mViews);
        onArrangeViews(mViews);
        CORE_ASSERT(mViews.size() >= eyes);
        openEyeUpscalings(eyes);
        drawViews(0, eyes, true);
        const EyePictures pictures = mHeadset.closeEyes();
        if (pictures[0].texture.id != 0)
        {
            drawMirror(pictures);
        }
        drawViews(eyes, mViews.size(), false);
        CORE_ASSERT(mHeadset.isStarted());
    }

    bool Game::areEyesUpscaled() const
    {
        graphics::UpscalerKind kind{};
        CORE_ASSERT(IsWindowReady());
        return !core::IS_ANDROID && mHeadset.isShown() && chooseUpscaler(mConfig.quality.upscaler, kind);
    }

    void Game::openEyeUpscalings(std::size_t eyes)
    {
        CORE_ASSERT(eyes <= mViews.size());
        CORE_ASSERT(eyes <= mUpscalings.size());
        mAreUpscaled = {};
        // Where there's only room for one eye's, neither has it
        const bool areCleaned = mConfig.quality.rayReconstruction &&
                                std::all_of(mUpscalings.begin(), mUpscalings.end(), [](const Upscaling& upscaling) { return upscaling.mayCleanRays(); });
        for (std::size_t i = 0; i < eyes; i++)
        {
            const View& view = mViews[i];
            Upscaling::Wish wish;
            wish.upscaler = Upscaling::canDraw(view) ? mConfig.quality.upscaler : Upscaler::NONE;
            wish.width = (int)view.area.width;
            wish.height = (int)view.area.height;
            wish.scale = mScaler.getScale();
            wish.cleansRays = areCleaned;
            wish.steadyScale = mConfig.quality.resolution;
            mAreUpscaled[i] = mUpscalings[i].open(wish);
        }
    }

    void Game::drawViews(std::size_t first, std::size_t last, bool areEyes)
    {
        CORE_ASSERT(first <= last);
        CORE_ASSERT(last <= mViews.size());
        for (std::size_t i = first; i < last && i < mViews.size(); i++)
        {
            const bool isUpscaled = areEyes && i < mUpscalings.size() && mAreUpscaled[i];
            drawView(mViews[i], isUpscaled ? &mUpscalings[i] : nullptr, areEyes);
        }
    }

    void Game::drawView(const View& view, Upscaling* pUpscaling, bool isEye)
    {
        CORE_ASSERT(!mIsDrawingView);
        CORE_ASSERT(view.area.width > 0.0f && view.area.height > 0.0f);
        mIsDrawingView = true;
        Color background = mBackground.value_or(mConfig.clearColor);
        background.a = isEye ? 255 : background.a;
        mView = pUpscaling != nullptr ? pUpscaling->begin(view) : view;
        beginView(mView, background);
        drawWorld(mView, isEye);
        if (pUpscaling != nullptr)
        {
            endView(mView);
            const Upscaling::Picture picture = pUpscaling->finish((float)std::min(isEye ? mHeadset.getFrameSeconds() : (double)GetFrameTime(), MAX_FRAME_SECONDS));
            mView = view;
            // Without the effects, colours are ready for the screen as they are
            if (view.isUnbounded && mScreenEffects.show(picture.texture, picture.part, mLook, &view))
            {
                mIsDrawingView = false;
                return;
            }
            mConfig.quality.hasScreenEffects = mConfig.quality.hasScreenEffects && !view.isUnbounded;
            beginView(mView, background);
            pUpscaling->show(picture);
        }
        if (isEye && mHeadset.isShown())
        {
            mPanel.draw(mHeadset);
            if (mScenes.getFadeAmount() > 0.0f)
            {
                tintView(mScenes.getFadeColor());
            }
        }
        endView(mView);
        mIsDrawingView = false;
    }

    void Game::drawWorld(const View& view, bool isEye)
    {
        CORE_ASSERT(mIsDrawingView);
        CORE_ASSERT(view.area.width > 0.0f);
        if (isEye)
        {
            mPanel.beginWorld();
        }
        mScenes.draw3D();
        onDraw3D();
        mGizmos.draw(view);
        if (isEye)
        {
            mPanel.endWorld();
        }
    }

    void Game::drawMirror(const EyePictures& pictures) const
    {
        const Rectangle window = getWindowArea();
        const ShownEyes shown = mHeadset.getShownEyes();
        CORE_ASSERT(window.width > 0.0f);
        CORE_ASSERT(mViews.size() >= pictures.size());
        const float half = std::floor(window.width / 2.0f);
        if (shown != ShownEyes::BOTH || half < 1.0f)
        {
            drawEyeOver(pictures, shown == ShownEyes::RIGHT ? 1 : 0, window);
            return;
        }
        drawEyeOver(pictures, 0, { window.x, window.y, half, window.height });
        drawEyeOver(pictures, 1, { window.x + half, window.y, window.width - half, window.height });
    }

    void Game::drawEyeOver(const EyePictures& pictures, std::size_t eye, const Rectangle& area) const
    {
        const EyePicture& picture = pictures[eye];
        const Rectangle& seen = picture.part;
        if (!CORE_ASSERT(seen.width > 0.0f && seen.height > 0.0f))
        {
            return;
        }
        // As much of the middle as fits the area's shape
        CORE_ASSERT(area.width > 0.0f && area.height > 0.0f);
        const float scale = std::min(seen.width / area.width, seen.height / area.height);
        const Vector2 size = { area.width * scale, area.height * scale };
        if (mPanel.isApart())
        {
            View behind = mViews[eye]; // But as much of it as is shown
            behind.target = {};
            behind.rowsFromTop = 0;
            behind.area = area;
            behind.projection = behind.projection * makeScale({ seen.width / size.x, seen.height / size.y, 1.0f });
            beginView(behind, BLANK); // What shows through the eye is added to this
            mPanel.drawBehind(mHeadset);
            endView(behind);
        }
        drawOverWindow(picture.texture,
                       { seen.x + (seen.width - size.x) / 2.0f, seen.y + (seen.height - size.y) / 2.0f, size.x, size.y }, picture.startsAtTop, mPanel.isApart(), area);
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
        useCursor();
        mScenes.gui();
        onGui();
        rlImGuiEnd();
    }

    void Game::saveChanges()
    {
        const bool isSettingsSaved = mSettings.save();
        const bool isRestSaved = mSavedValues.save();
        CORE_ASSERT(!mConfig.title.empty());
        if (!isSettingsSaved || !isRestSaved)
        {
            TraceLog(LOG_WARNING, "GAME: couldn't save the %s", isSettingsSaved ? "values it remembers" : "settings");
        }
    }

    void Game::shutdown()
    {
        CORE_ASSERT(IsWindowReady());
        if (mpRunning != nullptr && getGameWatcher() != nullptr)
        {
            getGameWatcher()->onEnd();
        }
        mpRunning.reset();
        mProfiler.stop();
        live::stop();
        onShutdown();
        mScenes.unloadAll();
        saveChanges(); // Once the scenes have left theirs
        platform::setBeforeHide(nullptr);
        mHeadset.stop();
        mPanel.unload();
        mGizmos.unload();
        mSceneTarget.unload();
        std::for_each(mUpscalings.begin(), mUpscalings.end(), [](Upscaling& upscaling) { upscaling.unload(); });
        mScreenEffects.unload();
        mGpuTimer.unload();
        mCallbacks.clear();
        mSoundRays.unload();
        mAudio.shutdown();
        rlImGuiShutdown();
        if (!mIsHosted)
        {
            CloseWindow();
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
