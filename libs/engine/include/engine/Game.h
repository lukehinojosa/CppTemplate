#pragma once

#include <string>

#include <raylib.h>

#include <core/CallbackManager.h>
#include <core/EventListener.h>

#include "Audio.h"
#include "FrameProfiler.h"
#include "InputSystem.h"
#include "SceneManager.h"
#include "View.h"

namespace engine
{
    struct GameConfig
    {
        std::string title = "CppTemplate";
        int width = 1280;
        int height = 720;
        double fixedHz = 50.0; // Physics rate, independent of the frame rate
        int targetFps = 0; // 0 leaves it to vsync
        bool resizable = true;
        bool msaa = true;
        bool audio = true;
        float masterVolume = 1.0f;
        bool frameLog = false; // Writes slow frames and where their time went to frame_log.txt beside the game (desktop only)
        Color clearColor = { 30, 30, 36, 255 };
    };

    // Subclass and override the on* hooks, or add scenes to getScenes() and let it drive them; run() owns the window,
    // ImGui, and the frame loop. Each frame the current scene runs first, then the game's own hook.
    class Game : public core::EventListener
    {
    public:
        explicit Game(GameConfig config = {});
        ~Game() override;

        // Blocks until quit on desktop; on the web it hands the loop to the browser and returns
        void run();
        void requestQuit() { mShouldQuit = true; }

    protected:
        virtual void onInit() {}
        virtual void onShutdown() {}

        // Once per frame, right after input is polled and before any scene or fixed step runs
        virtual void onBeginFrame(double /*frameDt*/) {}

        // Called zero or more times per frame with a constant dt
        virtual void onFixedUpdate(double /*dt*/) {}

        // Called once per frame; alpha is how far between the last two fixed steps we are (0 to 1)
        virtual void onUpdate(double /*frameDt*/, double /*alpha*/) {}

        // Before the frame starts drawing: render-to-texture passes such as shadow maps go here
        virtual void onRenderOffscreen() {}

        // The views the 3D scene is drawn into, in order. It starts as one, the camera over the whole window; change it
        // for split screen, a map in a corner, or drawing into a texture.
        virtual void onArrangeViews(ViewList& /*views*/) {}

        // Once for each view, so only draw here; getView() is the one being drawn
        virtual void onDraw3D() {}
        virtual void onDraw2D() {}
        virtual void onGui() {}

        void handleEvent(const core::Event& /*theEvent*/) override {}

        const GameConfig& getConfig() const { return mConfig; }
        Camera3D& getCamera() { return mCamera; }
        // For what depends on where it's seen from, such as Lighting::apply(). Only while 3D is being drawn.
        const View& getView() const;
        InputSystem& getInput() { return mInput; }
        AudioManager& getAudio() { return mAudio; }
        SceneManager& getScenes() { return mScenes; }
        core::CallbackManager& getCallbacks() { return mCallbacks; }
        double getFixedDt() const { return 1.0 / mConfig.fixedHz; }
        double getTime() const { return mTime; }

    private:
        friend class Scene;

        void init();
        void openWindow();
        void frame();
        // Keeps the browser's canvas the size of the page, in the screen's real pixels so it isn't blurred
        void fitCanvas();
        // Runs as many fixed steps as the time passed calls for, and returns how many
        int runFixedSteps(double frameDt);
        void draw();
        void drawViews();
        void drawGui();
        void shutdown();
        static void webFrame(void* pGame);

        GameConfig mConfig;
        Camera3D mCamera{};
        ViewList mViews;
        View mView; // The one being drawn
        bool mIsDrawingView = false;
        InputSystem mInput;
        AudioManager mAudio;
        core::CallbackManager mCallbacks;
        SceneManager mScenes{ *this };
        FrameProfiler mProfiler;
        double mAccumulator = 0.0;
        double mTime = 0.0;
        bool mShouldQuit = false;
        bool mOwnsEventSystem = false;
    };
}
