#pragma once

#include <functional>
#include <string>
#include <vector>

#include "Thumbnails.h"
#include "editor/ProjectFiles.h"
#include "editor/Window.h"

namespace editor
{
    // The project's files as pictures or a list, to open, move, rename, and drag into the scene, the Hierarchy or a value
    class ProjectWindow : public Window
    {
    public:
        using Entry = ProjectFiles::Entry;

        ProjectWindow();

        void onUpdate(float dt) override;
        void onDraw() override;
        void onCommands(Commands& commands) override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;
        void onCodeGoes() override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;

        // Copies files that were dropped from other programs into the folder it shows
        void take(const std::vector<std::string>& files);

        // The one in that file, or else an icon, for other windows as well
        void drawPicture(const std::string& path, engine::Rectangle place) { drawPicture(Entry{ .path = path }, place); }

        // Where the picture that was made of it is kept, or empty when there's none yet
        std::string findPictureFile(const std::string& path) const;

    private:
        friend struct EditorTester;
        // In ProjectWindow.cpp
        void drawBar();
        void drawCrumbs();
        void drawFolders();
        void drawFiles();
        void drawTiles();
        void drawTile(const Entry& entry, float high);
        void drawRow(const Entry& entry);
        void drawPicture(const Entry& entry, engine::Rectangle place);
        void drawDetails() const;
        [[nodiscard]] bool isList() const;
        void findEntries();
        // Opens the folder that something is in, and has it be seen
        void show(const std::string& path);
        void goTo(const std::string& folder);

        // In ProjectActions.cpp
        void useEntry(const Entry& entry);
        void click(const Entry& entry);
        void dragFrom(const Entry& entry);
        // Whatever was just drawn stands for that folder, so files and objects can be dropped on it
        void dropOn(const std::string& folder);
        void drawName(const Entry& entry, float width);
        void startRenaming(const std::string& path);
        void drawDrawingItems(const std::string& path);
        void drawChangeItems(const std::string& path);
        void drawMenu(const Entry* pEntry);
        void drawNewMenu();
        void useKeys();
        void stepBy(int by);
        void open(const std::string& path);
        void removeChosen();
        void copyChosen();
        void moveAll(const std::vector<std::string>& paths, const std::string& folder);
        void makeFolder();
        void makePrefabIn(const std::string& folder);
        // Runs a command that gives a path, or says why it can't in the log and gives nothing
        std::string runFor(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values);
        // The one it shows, or the assets folder when nothing can be added there
        std::string findTarget() const;
        [[nodiscard]] bool isChosen(const std::string& path) const;

        Thumbnails mThumbnails;
        std::string mProject; // Whose files they are
        std::string mFolder = ProjectFiles::ASSETS;
        std::string mSearch;
        float mSize = 0.0f; // Of each picture, or the least for a list
        std::vector<Entry> mEntries; // Those shown
        std::string mListed; // What they were found for
        std::vector<std::string> mChosen; // Paths
        std::string mFrom; // Where choosing a range starts
        std::string mSought; // To be scrolled to
        std::string mRenamed;
        std::string mNewName;
        bool mIsRenameNew = false;
        int mColumns = 1;
        std::vector<std::function<void()>> mLater; // What was asked for while drawing, for after it
    };
}
