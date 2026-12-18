#pragma once

#include <cstddef>
#include <string>
#include <string_view>

#include <core/FixedVector.h>

namespace ui
{
    // What the player does to a text box this frame
    struct Typing
    {
        core::FixedVector<int, 32> letters; // As Unicode numbers
        int across = 0; // -1 for the left arrow, 1 for the right
        bool isByWord = false; // With Ctrl held
        bool isSelecting = false; // With Shift held
        bool isAtStart = false; // Home
        bool isAtEnd = false;
        bool isErasing = false; // Backspace
        bool isDeleting = false;
        bool isSelectingAll = false;
        bool isCopying = false;
        bool isCutting = false;
        bool isPasting = false;
        bool isDone = false; // Enter, or a controller's accept button
        bool isLeaving = false; // Escape, or its back button
    };

    // One line of text being changed: where the caret is, what's selected, and what each key does to them. Places are
    // counted in bytes and always fall between letters.
    class TextEdit
    {
    public:
        static constexpr std::size_t NO_LIMIT = 4096;

        // Puts the caret at the end. Anything past the most letters is left out.
        void start(const std::string& text, std::size_t mostLetters = NO_LIMIT);
        // Everything but the clipboard. True when the text has changed.
        [[nodiscard]] bool use(const Typing& typing);

        // In place of whatever is selected, leaving out line breaks and the like. True when the text has changed.
        [[nodiscard]] bool insert(std::string_view text);
        // What's selected, or the letter or word that way when nothing is
        [[nodiscard]] bool erase(int way, bool isByWord = false);

        // To the place nearest this one
        void moveTo(std::size_t place, bool isSelecting);
        void selectAll();

        const std::string& getText() const { return mText; }
        std::size_t getCaret() const { return mCaret; }
        [[nodiscard]] bool hasSelection() const { return mCaret != mAnchor; }
        std::size_t getSelectionStart() const { return mCaret < mAnchor ? mCaret : mAnchor; }
        std::size_t getSelectionEnd() const { return mCaret < mAnchor ? mAnchor : mCaret; }
        std::string getSelected() const;

        // The next place a caret can be that way, or the same one at the end
        static std::size_t findNext(const std::string& text, std::size_t from, int way);
        static std::size_t countLetters(std::string_view text);

    private:
        std::size_t findWord(std::size_t from, int way) const;

        std::string mText;
        std::size_t mCaret = 0;
        std::size_t mAnchor = 0; // The other end of what's selected
        std::size_t mMostLetters = NO_LIMIT;
    };
}
