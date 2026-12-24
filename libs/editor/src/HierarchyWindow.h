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
    // Every object in the scene, each under the one it's inside, to choose, rename, and drag into one another
    class HierarchyWindow : public Window
    {
    public:
        HierarchyWindow();

        void onDraw() override;
        void onCommands(Commands& commands) override;

    private:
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
        };

        void drawBar(Edits& edits);
        void drawNothing();
        void drawRows(Edits& edits);
        void drawRow(Edits& edits, const Row& row);
        void drawName(Edits& edits, const Row& row);
        // While a prefab is open, to go back to the scene
        void drawPrefabBar();
        void drawMenu(const objects::GameObject* pObject);
        void drawPrefabMenu(const objects::GameObject& object);
        void drawAddMenu(objects::Id inside);
        void dragRow(Edits& edits, const Row& row);
        // An object or a file, onto whatever was just drawn. Whether there was one.
        [[nodiscard]] bool acceptDragged(ImGuiDragDropFlags flags);
        void clickRow(Edits& edits, const objects::GameObject& object);
        void grantWish(Edits& edits);
        // Those that can be seen, as closed ones hide what's inside. While something is searched for, those that match.
        void findRows(const objects::World& world);
        // So that whatever was chosen elsewhere can be seen
        void reveal(const Edits& edits);

        std::string mSearch;
        std::vector<Row> mRows;
        std::unordered_set<std::uint64_t> mClosed; // By their Ids
        Edits::Ids mShown; // What was chosen the last time
        objects::Id mFrom{}; // Where choosing a range starts
        objects::Id mRenamed{};
        std::string mNewName;
        bool mIsRenameNew = false;
        Wish mWish;
    };
}
