#pragma once

#include <optional>
#include <string>
#include <vector>

#include <objects/Id.h>

#include "editor/Edits.h"

namespace editor
{
    class Editor;

    // A list to find what's to be done about an event: something that one object can do, or that any can
    class ActionPicker
    {
    public:
        struct Picked
        {
            objects::Id object{};
            std::string action{};
            std::string event{}; // To announce instead, for anyone
        };

        // Only what that object can do, or everything when it's none. With events when one can be announced.
        void open(Editor& editor, objects::Id only, bool canAnnounce);
        // Once a frame, where ImGui's Ids are the same each time. What was picked, once.
        std::optional<Picked> draw();
        [[nodiscard]] bool isOpen() const { return mIsOpen; }

    private:
        friend struct EditorTester;

        struct Row
        {
            Picked picked;
            const char* pIcon = nullptr;
            std::string name; // Of the object, or empty when it's always the same one
            std::string label;
            std::string help{};
            bool isUsual = false; // Something that everything can do, which comes last
            int score = 0;
        };

        void addActions(objects::GameObject& object, const std::string& name, bool canAnnounce);
        void find();
        void drawRow(const Row& row, bool isFirst, std::optional<Picked>& picked) const;

        std::vector<Row> mRows;
        std::vector<Row> mFound; // Of those, for what's typed
        std::string mTitle;
        std::string mText;
        bool mCanAnnounce = false;
        bool mIsOpen = false;
        bool mIsNew = false;
    };
}
