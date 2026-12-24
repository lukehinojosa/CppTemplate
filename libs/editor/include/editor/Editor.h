#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <engine/HostWindow.h>
#include <engine/Loader.h>
#include <engine/Texture.h>

#include "Builder.h"
#include "Commands.h"
#include "GameCode.h"
#include "Layouts.h"
#include "Edits.h"
#include "Listener.h"
#include "LogKeeper.h"
#include "OpenScene.h"
#include "Player.h"
#include "ProjectFiles.h"
#include "Projects.h"
#include "Window.h"

namespace editor
{
    class SceneRenderer;

    // The editor itself: one window with everything docked in it, and the game of the project that's open running inside.
    // See "The editor" in the README.
    class Editor
    {
    public:
        explicit Editor(Workplace workplace);
        ~Editor();
        Editor(const Editor&) = delete;
        Editor& operator=(const Editor&) = delete;

        // Until it's closed. Opens a project by its name, or the last one when there's no name. False if there's no window.
        [[nodiscard]] bool run(const std::string& project);
        void close() { mIsClosing = true; }

        Commands& getCommands() { return mCommands; }
        Player& getPlayer() { return mPlayer; }
        LogKeeper& getLog() { return mLog; }

        const std::vector<Project>& getProjects() const { return mProjects; }
        // Null when none is open
        const Project* getProject() const { return mpProject; }
        // From the next frame, unless it's open already. False when there's no project by that name.
        [[nodiscard]] bool openProject(const std::string& name);
        // Builds the open project beside everything else, and then swaps its code for the new one
        [[nodiscard]] bool buildProject();
        const Builder& getBuilder() const { return mBuilder; }

        // The scene file that's being worked on, if one is
        OpenScene& getScene() { return mScene; }
        // Changes what the Hierarchy and the Inspector show: that scene, or the objects of the game while it plays, whose
        // changes are gone once it stops
        Edits& getEdits();
        // Those of the project that's open
        ProjectFiles& getFiles() { return mFiles; }
        // The one a command names, or what's chosen when it doesn't
        core::Result<Edits::Ids> findNamed(const std::string& name);
        engine::HostWindow& getHost() { return mHost; }
        // Where it keeps layouts, pictures and what was open
        const std::string& getFolder() const { return mFolder; }
        // Whether the game's own components are there to be used
        [[nodiscard]] bool hasCode() const { return mCode.isLoaded(); }
        // Adds what's in a file where the Scene view looks
        void placeInView(const std::string& path);
        // One of the project's, with the computer's own program for them
        void openFolder(const std::string& path);
        // Says in the log where a file is named
        void logUses(const std::string& path);
        // Asks for a name, and then runs a command with it, after what it's to start with, such as a folder
        void askName(const std::string& title, const std::string& command, const std::string& start = {});
        // Asks whether to go on, and then runs some commands
        struct Planned
        {
            std::string command;
            core::Data given;
        };
        void askFirst(const std::string& title, const std::string& text, const std::string& button, std::vector<Planned> orders);
        // Asks first, saying what still uses them
        void askToDelete(const std::vector<std::string>& paths);

        // Runs a command for a menu or a button, saying why in the log if it fails. It asks first if changes would be lost.
        void use(std::string_view command, const core::Data& given = core::Data::makeGroup());

        const std::vector<std::unique_ptr<Window>>& getWindows() const { return mWindows; }
        Window* find(std::string_view title) const;
        // Opens it, or brings it to the front
        void show(Window& window);

        // Where every window is, to go back to with useLayout()
        core::Data describeLayout() const;
        void useLayout(const core::Data& layout);

    private:
        friend struct EditorTester; // Which draws it without a window, in tests/EditorSceneTests.cpp

        // A command that was started, whose end is still to come
        struct Unfinished
        {
            int id = 0; // Of the request it's for, or 0 when nobody asked to be told
            std::string command;
            core::Data started;
        };

        // A picture of the editor that's still to be taken
        struct Capture
        {
            std::string path;
            std::string title; // The window's, or empty for all of them
            int largest = 0; // In pixels, or 0 for as it is
            int frames = 0; // It has waited for
            bool wasClosed = false;
            std::vector<std::string> seen; // Windows that were before, so those it covers can be brought back
            std::string focused; // The window that had the keyboard
            bool isShot = false; // Drawn for it alone, rather than taken from the window
            bool isTaken = false;
            std::optional<core::Result<core::Data>> outcome{}; // Once it has been saved
        };

        // A picture of the scene that's being drawn, which takes a few frames to settle
        struct Shot
        {
            std::string path; // Of its Capture
            engine::Camera3D camera{};
            int width = 0;
            int height = 0;
            bool hasGrid = false;
            int framesLeft = 0;
        };

        // A command that waits for an answer
        struct Asked
        {
            std::string title;
            std::string command;
            core::Data given = core::Data::makeGroup();
            std::string name; // Being typed
            bool isNew = false; // It hasn't been asked yet
            std::string start{}; // Of the name, which isn't typed
        };

        // Commands that do, all at once
        struct Doubt
        {
            std::string title;
            std::string text;
            std::string button;
            std::vector<Planned> orders;
            bool isNew = false;
        };

        [[nodiscard]] bool open();
        void makeWindows();
        // One made by the editor or a game. It's left out when its title is taken.
        void addWindow(std::unique_ptr<Window> pWindow);
        void loadState();
        void saveState();

        // In EditorCommands.cpp
        void addCommands();
        void addPlayCommands();
        void addPauseCommands();
        void addProjectCommands();
        void addWindowCommands();
        void addLayoutCommands();
        core::Data describeStatus() const;
        // With the open scene as it is, saved or not
        void startPlaying();
        // Of the open project, once it has ended
        std::optional<core::Result<core::Data>> finishBuild(bool isOnlyOpening) const;

        // In SceneCommands.cpp
        void addSceneCommands();
        void addEditCommands();
        void addObjectCommands();
        void addChosenCommands();
        void addComponentCommands();
        core::Result<core::Data> withNamed(const core::Data& given, const std::function<Edits::Outcome(Edits&, const Edits::Ids&)>& act);
        core::Result<core::Data> describeObject(const core::Data& given);
        core::Result<core::Data> setValue(const core::Data& given);

        // In PrefabCommands.cpp
        void addPrefabCommands();
        core::Result<objects::Id> findOne(const core::Data& given, bool isForFile);
        core::Result<core::Data> makePrefab(const core::Data& given);
        core::Result<core::Data> changePrefab(const core::Data& given, bool isApplied);

        // In AssetCommands.cpp
        void addAssetCommands();
        void addFileCommands();
        ProjectFiles::Open describeOpen();
        core::Result<core::Data> moveAsset(const std::string& from, const std::string& to);
        core::Result<core::Data> removeAsset(const core::Data& given);
        core::Result<core::Data> openAsset(const core::Data& given);
        core::Result<core::Data> placeAsset(const core::Data& given);

        // In EditorRequests.cpp
        void answerRequests();
        void finishRequests();
        void answer(const Listener::Request& request);
        void stopListening();

        // In EditorCaptures.cpp
        void addCaptureCommands();
        core::Result<core::Data> startCapture(const std::string& title, const core::Data& given);
        core::Result<core::Data> captureGame(const core::Data& given);
        void addShotCommand();
        core::Result<core::Data> captureScene(const core::Data& given);
        // One after another
        void drawShots();
        // Brings what's wanted to the front. Whether this frame's picture is needed.
        [[nodiscard]] bool updateCaptures();
        void takeCapture(const engine::Image& picture);
        void saveCapture(Capture& capture, engine::Image picture);
        std::optional<core::Result<core::Data>> finishCapture(const core::Data& started);
        // Where one goes when nobody has said
        std::string nameCapture(const std::string& what);

        // In EditorProjects.cpp
        void updateProject();
        void switchProject(const Project& project);
        [[nodiscard]] bool loadGame();
        void takeBuild();
        void addGameWindows();
        // Before the game's code changes. What they'd keep is kept.
        void removeGameWindows();
        void keepGameWindows();
        // The one that was open last, or the project's first
        void openLastScene();
        void updateScene();
        void showTitle();
        void drawProjectMenu();
        void drawSceneMenu();

        void updateFrame();
        void drawFrame();
        void drawMenus();
        void drawLayoutMenu();
        void drawToolbar();
        void drawPlayButtons();
        void drawStatus();
        void drawDocks();
        void drawWindow(Window& window);
        void runShortcuts();

        // In EditorQuestions.cpp
        [[nodiscard]] bool losesChanges(const Command& command, const core::Data& given) const;
        void drawQuestions();
        void drawNaming();
        void drawUnsaved();
        void drawDoubt();

        Workplace mWorkplace;
        std::string mFolder; // Where the editor keeps layouts and what was open
        std::vector<Project> mProjects;
        const Project* mpProject = nullptr; // Of those, or null when none is open
        std::string mNextProject; // To open before the next frame
        engine::HostWindow mHost;
        GameCode mCode;
        Builder mBuilder;
        Player mPlayer;
        OpenScene mScene;
        ProjectFiles mFiles;
        std::vector<std::string> mChangedFiles; // That the scene is still to be told of
        Edits mPlayEdits; // Of the game's objects, while it plays
        std::string mShownTitle;
        int mShownVersion = -1; // Of the scene, in the Game window while nothing plays
        LogKeeper mLog;
        Commands mCommands;
        Listener mListener;
        std::vector<Unfinished> mUnfinished;
        std::vector<Capture> mCaptures;
        std::vector<Shot> mShots;
        std::unique_ptr<SceneRenderer> mpShotRenderer; // While there are any, and for a moment after
        int mShotsRested = 0; // Frames since the last one
        engine::Loader mSaver; // Of those
        std::vector<std::string> mShownNext; // Windows to bring back in front, one a frame
        Layouts mLayouts;
        std::vector<std::unique_ptr<Window>> mWindows; // The editor's own, then the game's
        std::size_t mOwnWindows = 0;
        std::size_t mOwnCommands = 0;
        core::Data mKept; // What the windows of each project should still know, by its target
        std::string mNextPlaces; // Of the windows, for before the next frame
        core::Data mLastScenes; // Which one each project had open, by its target
        Asked mNaming;
        Asked mUnsaved; // For what would lose changes
        Doubt mDoubt;
        bool mNeedsFirstLayout = false;
        bool mIsClosing = false;
    };

    // The whole program: opens the editor with a project, and gives what main() should return
    int runEditor(const std::string& project);
}
