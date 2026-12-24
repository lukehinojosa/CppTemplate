#pragma once

#include <memory>
#include <string>
#include <vector>

#include <engine/GameHost.h>
#include <engine/HostWindow.h>

#include "Commands.h"
#include "Layouts.h"
#include "LogKeeper.h"
#include "Player.h"
#include "Window.h"

namespace editor
{
    // The editor itself: one window with everything docked in it, and a game that runs inside. Each game's <name>_editor
    // program makes one of these; see "The editor" in the README.
    class Editor : public engine::GameHost
    {
    public:
        struct Settings
        {
            std::string game; // What it's called
            std::string folder; // Where the editor keeps layouts and what was open, for all of a project's games
        };

        explicit Editor(Settings settings);
        ~Editor() override;

        // Until it's closed
        void run(const engine::GameMaker& makeGame) override;
        void close() { mIsClosing = true; }

        Commands& getCommands() { return mCommands; }
        Player& getPlayer() { return mPlayer; }
        LogKeeper& getLog() { return mLog; }
        const std::string& getGameName() const { return mSettings.game; }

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
        void loadState();
        void saveState() const;

        // In EditorCommands.cpp
        void addCommands();
        void addPlayCommands();
        void addWindowCommands();
        void addLayoutCommands();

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

        Settings mSettings;
        engine::HostWindow mHost;
        Player mPlayer;
        LogKeeper mLog;
        Commands mCommands;
        Layouts mLayouts;
        std::vector<std::unique_ptr<Window>> mWindows;
        std::string mNextPlaces; // Of the windows, for before the next frame
        std::string mNewName; // Being typed for a layout
        bool mIsNaming = false;
        bool mNeedsFirstLayout = false;
        bool mIsClosing = false;
    };
}
