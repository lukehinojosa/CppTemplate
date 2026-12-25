#pragma once

#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

#include <imgui.h>

#include <objects/GameObject.h>

#include "editor/Edits.h"
#include "editor/Window.h"

namespace editor
{
    // Every object that's Global and every one in the scene, each under the one it's inside, to choose, rename, and drag into
    // one another
    class HierarchyWindow : public Window
    {
    public:
        HierarchyWindow();

        void onDraw() override;
        void onCommands(Commands& commands) override;

    private:
        friend struct EditorTester; // Which has to find the rows

        struct Row
        {
            objects::GameObject* pObject = nullptr;
            int depth = 0;
        };

        // What's asked for while the rows are drawn, done once they all have been
        struct Wish
        {
            std::string command;
            core::Data given = core::Data::makeGroup(); // For that
            std::vector<std::string> files{}; // To add where something would be moved to
            int adds = -1; // One of the kinds in the .cpp
            objects::Id inside{}; // This one, or none
            objects::Id moveTo{}; // What's dragged goes inside this one
            std::size_t moveBefore = 0;
            bool isMoving = false;
            bool isGlobal = false; // Whether that's in the Global scene
        };

        void drawBar();
        void drawNothing();
        // What's Global, or what's in the scene, under a line with its name when both are there
        void drawPart(bool isGlobal);
        void drawHeader(bool isGlobal);
        void drawRows(Edits& edits, const std::vector<Row>& rows);
        // Below all of the scene's, to choose nothing or to put something outside all others
        void drawRest();
        void drawRow(Edits& edits, const Row& row);
        void drawName(Edits& edits, const Row& row);
        // While a prefab is open, to go back to the scene
        void drawPrefabBar();
        void drawMenu(const objects::GameObject* pObject, bool isGlobal);
        void drawPrefabMenu(const objects::GameObject& object);
        void drawAddMenu(objects::Id inside, bool isGlobal);
        void dragRow(Edits& edits, const Row& row);
        // An object or a file, onto whatever was just drawn. Whether there was one.
        [[nodiscard]] bool acceptDragged(ImGuiDragDropFlags flags);
        void clickRow(Edits& edits, const objects::GameObject& object);
        [[nodiscard]] bool isGlobal(const objects::GameObject& object) const;
        void grantWish();
        void addWished(const Wish& wish);
        // Where to put something that has to be on a canvas, which is added when there's none
        static objects::Id findCanvas(Edits& edits, objects::Id inside);
        // Those that can be seen, as closed ones hide what's inside. While something is searched for, those that match.
        void findRows(const Edits& edits, std::vector<Row>& rows) const;
        // So that whatever was chosen elsewhere can be seen
        void reveal();

        std::string mSearch;
        std::vector<Row> mRows;
        std::vector<Row> mGlobalRows;
        bool mHasGlobal = false; // Whether both parts are there
        bool mIsClosed = false; // All of the scene
        bool mIsGlobalClosed = false;
        std::unordered_set<std::uint64_t> mClosed; // By their Ids
        Edits::Ids mShown; // What was chosen the last time
        objects::Id mFrom{}; // Where choosing a range starts
        objects::Id mRenamed{};
        std::string mNewName;
        bool mIsRenameNew = false;
        Wish mWish;
    };
}
