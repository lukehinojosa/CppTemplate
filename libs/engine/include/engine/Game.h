#pragma once

#include <array>
#include <memory>
#include <string>

#include <core/CallbackManager.h>
#include <core/Trackable.h>

#include "Audio.h"
#include "Bindings.h"
#include "Camera.h"
#include "Color.h"
#include "Display.h"
#include "DrawTarget.h"
#include "FieldOfView.h"
#include "FrameFilling.h"
#include "FrameProfiler.h"
#include "FrameRatePicker.h"
#include "Gizmos.h"
#include "GameWatcher.h"
#include "GpuTimer.h"
#include "Headset.h"
#include "HeadsetPanel.h"
#include "InputSystem.h"
#include "Quality.h"
#include "SavedValues.h"
#include "SceneManager.h"
#include "ScreenEffects.h"
#include "Settings.h"
#include "SoundRays.h"
#include "Upscaling.h"
#include "View.h"
#include "WorldPlace.h"

namespace engine
{
    // Where the player hears from
    struct Ears
    {
        Vector3 position{};
        Vector3 forward = { 0.0f, 0.0f, -1.0f };
        Vector3 up = { 0.0f, 1.0f, 0.0f };
    };

    struct GameConfig
    {
        std::string title = "CppTemplate";
        std::string version = "1.0"; // For crash reports
        std::string globalScene{}; // A scene file that's there alongside every other, such as "assets/global.scene"; see objects::GlobalScene
        std::string maker{}; // You or your studio, which players find their saves under once the game is packaged
        std::string icon = "assets/icon.png"; // The window's on Linux, if it's there. On Windows it's the program's own.
        int width = 1280;
        int height = 720;
        double fixedHz = 50.0; // Physics rate, independent of the frame rate
        int targetFps = 0; // 0 goes at the screen's own rate, with vsync
        WindowMode windowMode = WindowMode::WINDOW; // Until the player chooses another
        bool keepsSettings = true; // Saves what the player changes in getSettings(), and getSavedValues(), for next time
        // Metres the camera gets from where numbers start before they start again beside it, so that nothing shakes far away.
        // 0 never does. A game that uses it needs onOriginMoved().
        float originReach = 0.0f;
        bool altEnter = true; // Fills the screen, or goes back to a window, on a computer
        bool resizable = true;
        bool msaa = true; // Smooth edges in 2D; 3D goes by Quality::edgeSamples
        float fieldOfView = 45.0f; // Degrees from top to bottom, until the player chooses another
        Quality quality{}; // What it starts with; see Game::setQuality()
        bool audio = true;
        float masterVolume = 1.0f;
        bool liveReload = true; // Edited files show while the game runs, on a computer; see WatchedFiles.h
        bool crashReports = true; // Writes what happened to the crashes folder beside the game; see CrashReports.h
        bool editorLink = true; // Lets the editor look into the game while it runs, over a developer's cable or on the same computer
        bool frameLog = false; // Writes slow frames and where their time went to frame_log.txt beside the game (desktop only)
        bool vr = false; // Starts in a VR headset if one is connected; see Headset for starting it later
        HeadsetOrigin vrOrigin = HeadsetOrigin::SEATED;
        bool vrSharpPanel = true; // See Headset::setSharpPanel()
        bool vrFillsFrames = false; // See Headset::setFillsFrames()
        float vrFrameRate = 0.0f; // For Quest apps and browsers, which use the nearest they have; 0 for the highest
        Color clearColor = { 30, 30, 36, 255 };
        Bindings controls{}; // Which keys and buttons do what, from the settings file; see Game::getBindings()
    };

    // Subclass and override the on* hooks, or add scenes to getScenes() and let it drive them; run() owns the window,
    // ImGui, and the frame loop. Each frame the current scene runs first, then the game's own hook.
    class Game : public core::Trackable
    {
    public:
        explicit Game(GameConfig config = {});
        virtual ~Game();
        Game(const Game&) = delete;
        Game& operator=(const Game&) = delete;

        // Blocks until quit on desktop; on the web it hands the loop to the browser and returns
        void run();
        void requestQuit() { mShouldQuit = true; }
        const GameConfig& getConfig() const { return mConfig; }

    protected:
        virtual void onInit() {}
        virtual void onShutdown() {}

        // Once per frame, right after input is polled and before any scene or fixed step runs
        virtual void onBeginFrame(double /*frameDt*/) {}

        // With GameConfig::originReach, when everything has to be moved back by this much to stay where it is. The camera,
        // and so the player in a headset, already has been. Between frames, so nothing's seen to move.
        virtual void onOriginMoved(Vector3 /*by*/) {}

        // Called zero or more times per frame with a constant dt
        virtual void onFixedUpdate(double /*dt*/) {}

        // Called once per frame; alpha is how far between the last two fixed steps we are (0 to 1)
        virtual void onUpdate(double /*frameDt*/, double /*alpha*/) {}

        // Before the frame starts drawing: render-to-texture passes such as shadow maps go here
        virtual void onRenderOffscreen() {}

        // The views the 3D scene is drawn into, in order. It starts as one, the camera over the whole window; change it
        // for split screen, a map in a corner, or drawing into a texture. In VR it starts with the player's two eyes,
        // which have to stay first, and any views of the window are drawn over what the left one sees.
        virtual void onArrangeViews(ViewList& /*views*/) {}

        // Once for each view, so only draw here; getView() is the one being drawn
        virtual void onDraw3D() {}
        virtual void onDraw2D() {}
        virtual void onGui() {}
        // True for a game that calls getAudio().setListener() itself, such as one in 2D with its own camera
        [[nodiscard]] virtual bool placesOwnEars() const { return false; }

        // The objects of the scene it's in, for the editor to look into. A game without scenes can give its own.
        virtual objects::World* getWorld();
        // Those of the Global scene, or null when there's none
        virtual objects::World* getGlobalWorld();

        Camera3D& getCamera() { return mCamera; }
        // Where numbers start now, in the whole world. Add a Vector3 for its place there, or take this from one for where to draw it.
        const WorldPlace& getOrigin() const { return mOrigin; }
        // Puts the camera anywhere in the whole world, looking ahead of it, as exactly as if it were near
        void placeCamera(const WorldPlace& place, Vector3 ahead);
        // For what depends on where it's seen from, such as Lighting::apply(). Only while 3D is being drawn.
        const View& getView() const;
        InputSystem& getInput() { return mInput; }
        // Which keys and buttons do what: those the settings file lists under "controls", any that bind() adds, and whatever
        // the player has changed, which is saved by itself
        Bindings& getBindings() { return mBindings; }
        Headset& getHeadset() { return mHeadset; }
        // The head in a headset, so turning it counts, and otherwise the camera. Either follows the camera at once.
        Ears getEars() const;
        // The panel in front of the player with the menus on it, while the headset is shown
        HeadsetPanel& getHeadsetPanel() { return mPanel; }
        AudioManager& getAudio() { return mAudio; }
        // How many rays the graphics card follows for echoes, when the sound field is set to use it
        SoundRays& getSoundRays() { return mSoundRays; }
        SceneManager& getScenes() { return mScenes; }
        // Lines and labels for seeing what the game is doing, drawn after everything else in 3D
        Gizmos& getGizmos() { return mGizmos; }
        core::CallbackManager& getCallbacks() { return mCallbacks; }
        // What the player can change, whatever menu shows it. Those in setting:: are applied as soon as they change.
        Settings& getSettings() { return mSettings; }
        // What the game remembers between runs by name, such as the best score
        SavedValues& getSavedValues() { return mSavedValues; }
        // How much detail to draw with, which can be changed at any time
        const Quality& getQuality() const { return mConfig.quality; }
        // How the 3D scene is shown, such as its bloom; change it whenever you like
        ScreenLook& getLook() { return mLook; }
        // What's behind everything where there's no sky, in place of the one in GameConfig, or that one again when it's given none
        void setBackground(std::optional<Color> color) { mBackground = color; }
        // Widens or narrows how much getCamera() sees of what the player chose, at any moment
        FieldOfView& getFieldOfView() { return mFieldOfView; }
        // What getCamera() sees in the whole window, for Lighting::renderNooks(). Empty in a headset.
        View getMainView() const;
        // The same, or in a headset all that either eye sees, for Lighting::renderShadows() and renderMist()
        View getWholeView() const;
        // What's about to be drawn, for Lighting::renderRays(): the window, or each of a headset's eyes. It's at the resolution
        // the player chose for rays, as following them takes longest of all. Empty where they can't be followed in a headset.
        ViewList getDrawnViews();
        // What it is until the player chooses a level themselves; see setting::QUALITY
        void setQuality(const Quality& quality);
        // What the 3D scene is drawn at right now, which Quality::autoResolution changes
        float getResolution() const { return isSteady() ? mConfig.quality.resolution : mScaler.getScale(); }
        // What makes up for that, such as "DLSS" or "DLSS Ray Reconstruction", or empty while nothing does. See Quality::upscaler.
        const char* getUpscaler() const { return mUpscalings[0].getName(); }
        double getFixedDt() const { return 1.0 / mConfig.fixedHz; }
        double getTime() const { return mTime; }

    private:
        friend class HostedGame; // Runs it inside something else, such as the editor
        friend class RunningGame; // Looks into it while it runs by itself
        friend class Scene;

        void init();
        void openWindow();
        void startSound();
        void startGui();
        void showIcon();
        // What was asked of every controller goes to the headset's as well
        void rumbleHands();
        void frame();
        // Everything up to drawing, returning how many fixed steps that took
        int advance(double frameDt);
        void render(double frameDt);
        // In place of advance() while it's held
        void hold();

        // In GameSettings.cpp
        void startSettings();
        void updateSettings(float dt);
        // To their files, as the game ends or is hidden, which can be the last it hears
        void saveChanges();
        void applyWindow();
        void applyQuality();
        void useQuality(const Quality& quality);
        void useFrameRate(int perSecond);
        // Puts the setting right when the page stops filling the screen by itself, or the browser won't let it
        void followPage(float dt);

        // Keeps the browser's canvas the size of the page, in the screen's real pixels so it isn't blurred
        void fitCanvas();
        // Puts the player's ears where they see from
        void updateSound(float dt);
        void placeEars();
        void traceEchoes(float dt);
        // Runs as many fixed steps as the time passed calls for, and returns how many
        int runFixedSteps(double frameDt);
        // Reads the headset, if there is one, and returns how long the last frame took
        double beginHeadsetFrame();
        // The window waits for the monitor, except while a headset is setting the pace
        void setPace(bool isHeadset);
        // Lowers or raises the resolution to suit what the last few frames took
        void startRates();
        void adjustFrameRate();
        void resetResolution(int framesToSettle);
        void adjustResolution();
        // Of the graphics card's time, how much there is for the game
        [[nodiscard]] double findHeadsetShare() const;
        // The next one there is, which goes to FrameCosts as well
        [[nodiscard]] bool readGpuTime(double& seconds);
        void readInput(double frameDt);
        void updateGame(double frameDt);
        void keepNear();
        void moveOrigin(Vector3 by);
        void drawPicture();
        void draw();
        // Draws the window's views, at another resolution or smoothness if the quality asks for it
        void drawWindowViews();
        void moveViewsToScene(Rectangle window);
        [[nodiscard]] bool drawWithEffects(Rectangle window);
        [[nodiscard]] bool drawUpscaled(Rectangle window);
        // Whether the headset's eyes are, for which it has to be known how sharp they'll be
        [[nodiscard]] bool areEyesUpscaled() const;
        // What cleans up rays can only do so from one resolution
        [[nodiscard]] bool isSteady() const { return mUpscalings[0].isCleaningRays(); }
        void openEyeUpscalings(std::size_t eyes);
        void drawView(const View& view, Upscaling* pUpscaling, bool isEye);
        void drawWorld(const View& view, bool isEye);
        // Whether to stay sharp until the headset starts filling in frames
        [[nodiscard]] bool isWaitingForFilling();
        View getDrawnView() const;
        // Whether an upscaler cleans up both eyes' rays, with the views to follow them for if so
        [[nodiscard]] bool findCleanedEyes(ViewList& views) const;
        void drawInHeadset();
        void drawViews(std::size_t first, std::size_t last, bool areEyes);
        // What the headset's left eye sees, filling the window
        // What the eyes see, in the window
        void drawMirror(const EyePictures& pictures) const;
        void drawEyeOver(const EyePictures& pictures, std::size_t eye, const Rectangle& area) const;
        void drawGui();
        void shutdown();
        static void webFrame(void* pGame);

        GameConfig mConfig;
        std::unique_ptr<RunningGame> mpRunning; // Null without a watcher
        Camera3D mCamera{};
        WorldPlace mOrigin;
        ViewList mViews;
        View mView; // The one being drawn
        bool mIsDrawingView = false;
        InputSystem mInput;
        Bindings mBindings;
        Headset mHeadset;
        HeadsetPanel mPanel;
        bool mIsHeadsetPacing = false;
        int mScreensPerFrame = 1; // See Headset::getScreensPerFrame()
        FillingWait mFillingWait;
        bool mIsWaitingForFilling = false;
        AudioManager mAudio;
        SoundRays mSoundRays;
        core::CallbackManager mCallbacks;
        SceneManager mScenes{ *this };
        FrameProfiler mProfiler;
        Gizmos mGizmos;
        GpuTimer mGpuTimer;
        ResolutionScaler mScaler;
        FrameRatePicker mRatePicker;
        SceneTarget mSceneTarget;
        float mEyeRayScale = 1.0f; // The part of the resolution that rays have followed so far
        std::array<Upscaling, Headset::NUM_EYES> mUpscalings; // One for each eye, or the first for the window
        std::array<bool, Headset::NUM_EYES> mAreUpscaled{}; // Of the views in the list
        bool mWasUpscaling = false;
        ScreenEffects mScreenEffects;
        ScreenLook mLook;
        std::optional<Color> mBackground;
        FieldOfView mFieldOfView;
        Settings mSettings;
        SavedValues mSavedValues;
        int mSettingsVersion = 0; // Applied last, as are these
        int mUsedLevel = 0;
        float mUsedResolution = 1.0f;
        Upscaler mUsedUpscaler = Upscaler::NONE;
        int mUsedMonitor = 0;
        int mUsedWindowMode = 0;
        int mFillingMode = (int)WindowMode::BORDERLESS; // What Alt and Enter go to
        float mPageDiffers = 0.0f; // For how many seconds
        double mAccumulator = 0.0;
        double mTime = 0.0;
        bool mShouldQuit = false;
        bool mIsHosted = false; // The window is something else's
    };
}
