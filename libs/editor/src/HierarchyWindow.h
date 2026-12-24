#pragma once

#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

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
        void drawMenu(const objects::GameObject* pObject);
        void drawAddMenu(objects::Id inside);
        void dragRow(Edits& edits, const Row& row);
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
