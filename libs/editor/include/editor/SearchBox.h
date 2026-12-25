#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "Search.h"

namespace editor
{
    class Editor;

    // The one search, in the middle of the editor: what's typed finds commands, objects and files. A command that needs
    // something more is typed out there as on the command line, and answers there.
    class SearchBox
    {
    public:
        void open(const std::string& text = {});
        // Once a frame
        void draw(Editor& editor);
        [[nodiscard]] bool isOpen() const { return mIsOpen; }
        const std::string& getText() const { return mText; }
        const std::vector<Found>& getFound() const { return mFound; }
        // Which of those is chosen
        std::size_t getPlace() const { return mPlace; }
        // What a command that was typed there said
        const std::string& getAnswer() const { return mAnswer; }

    private:
        void drawText();
        void drawKinds();
        void drawFound(const Editor& editor);
        void drawRow(const Editor& editor, std::size_t which);
        void drawAnswer() const;
        void drawHint() const;
        void useKeys(Editor& editor);
        // When what's typed has changed, or what there is to find
        void find(Editor& editor);
        // Whether it's done with
        [[nodiscard]] bool use(Editor& editor, const Found& found, bool isOnlyShown);
        void setKind(std::size_t which);

        std::string mText;
        std::optional<std::string> mPutIn; // While something else is being typed there
        std::string mFor; // What was found was found for this
        std::vector<Found> mFound;
        std::size_t mPlace = 0; // Of the one that's chosen
        std::size_t mKind = 0; // Of the buttons above them, where the first is for everything
        std::optional<Found> mWanted; // It was clicked
        std::string mAnswer; // Of a command
        bool mIsWrong = false; // It says what went wrong
        bool mIsOpen = false;
        bool mIsNew = false; // To be shown from the next frame
        bool mNeedsKeys = false; // They go to the text from the next frame
        bool mIsMoved = false; // The one that's chosen has to be seen
    };
}
