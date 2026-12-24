#pragma once

#include <memory>
#include <string>
#include <vector>

#include <engine/HostWindow.h>

#include "Builder.h"
#include "Commands.h"
#include "GameCode.h"
#include "Layouts.h"
#include "LogKeeper.h"
#include "Player.h"
#include "Projects.h"
#include "Window.h"

namespace editor
{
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
        // From the next frame. False when there's no project by that name.
        [[nodiscard]] bool openProject(const std::string& name);
        // Builds the open project beside everything else, and then swaps its code for the new one
        [[nodiscard]] bool buildProject();
        const Builder& getBuilder() const { return mBuilder; }

        // Runs a command for a menu or a button, saying why in the log if it fails
        void use(std::string_view command, const core::Data& given = core::Data::makeGroup());

        const std::vector<std::unique_ptr<Window>>& getWindows() const { return mWindows; }
        Window* find(std::string_view title) const;
        // Opens it, or brings it to the front
        void show(Window& window);

        // Where every window is, to go back to with useLayout()
        core::Data describeLayout() const;
        void useLayout(const core::Data& layout);

    private:
        [[nodiscard]] bool open();
        void makeWindows();
        // One made by the editor or a game. It's left out when its title is taken.
        void addWindow(std::unique_ptr<Window> pWindow);
        void loadState();
        void saveState();

        // In EditorCommands.cpp
        void addCommands();
        void addPlayCommands();
        void addProjectCommands();
        void addWindowCommands();
        void addLayoutCommands();

        // In EditorProjects.cpp
        void updateProject();
        void switchProject(const Project& project);
        [[nodiscard]] bool loadGame();
        void takeBuild();
        void addGameWindows();
        // Before the game's code changes. What they'd keep is kept.
        void removeGameWindows();
        void keepGameWindows();
        void showTitle();
        void drawProjectMenu();

        void updateFrame();
        void drawFrame();
        void drawMenus();
        void drawLayoutMenu();
        void drawToolbar();
        void drawPlayButtons();
        void drawStatus();
        void drawDocks();
        void drawWindow(Window& window);
        void drawNaming();
        void runShortcuts();

        Workplace mWorkplace;
        std::string mFolder; // Where the editor keeps layouts and what was open
        std::vector<Project> mProjects;
        const Project* mpProject = nullptr; // Of those, or null when none is open
        std::string mNextProject; // To open before the next frame
        engine::HostWindow mHost;
        GameCode mCode;
        Builder mBuilder;
        Player mPlayer;
        LogKeeper mLog;
        Commands mCommands;
        Layouts mLayouts;
        std::vector<std::unique_ptr<Window>> mWindows; // The editor's own, then the game's
        std::size_t mOwnWindows = 0;
        std::size_t mOwnCommands = 0;
        core::Data mKept; // What the windows of each project should still know, by its target
        std::string mNextPlaces; // Of the windows, for before the next frame
        std::string mNewName; // Being typed for a layout
        bool mIsNaming = false;
        bool mNeedsFirstLayout = false;
        bool mIsClosing = false;
    };

    // The whole program: opens the editor with a project, and gives what main() should return
    int runEditor(const std::string& project);
}
