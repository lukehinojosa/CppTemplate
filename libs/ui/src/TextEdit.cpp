#include "ui/TextEdit.h"

#include <algorithm>

#include <core/Assert.h>

#include "ui/Text.h"

namespace ui
{
    namespace
    {
        // All but the first byte of a letter that takes several
        bool isInside(char byte)
        {
            return ((unsigned char)byte & 0xC0) == 0x80;
        }

        bool isSpace(char byte)
        {
            return byte == ' ';
        }
    }

    std::size_t TextEdit::countLetters(std::string_view text)
    {
        return (std::size_t)std::count_if(text.begin(), text.end(), [](char byte) { return !isInside(byte); });
    }

    std::size_t TextEdit::findNext(const std::string& text, std::size_t from, int way)
    {
        CORE_ASSERT(way == 1 || way == -1);
        CORE_ASSERT(from <= text.size());
        if (way > 0)
        {
            std::size_t place = std::min(from + 1, text.size());
            for (; place < text.size() && isInside(text[place]); place++)
            {
            }
            return place;
        }
        std::size_t place = from > 0 ? from - 1 : 0;
        for (; place > 0 && isInside(text[place]); place--)
        {
        }
        return place;
    }

    std::size_t TextEdit::findWord(std::size_t from, int way) const
    {
        std::size_t place = from;
        const auto isBeside = [this, way](std::size_t at) { return way > 0 ? isSpace(mText[at]) : isSpace(mText[at - 1]); };
        const std::size_t end = way > 0 ? mText.size() : 0;
        CORE_ASSERT(way == 1 || way == -1);
        // Over the spaces before it, then the word
        for (; place != end && isBeside(place); place = findNext(mText, place, way))
        {
        }
        for (; place != end && !isBeside(place); place = findNext(mText, place, way))
        {
        }
        CORE_ASSERT(place <= mText.size());
        return place;
    }

    void TextEdit::start(const std::string& text, std::size_t mostLetters)
    {
        CORE_ASSERT(mostLetters > 0);
        mText.clear();
        mCaret = 0;
        mAnchor = 0;
        mMostLetters = std::min(mostLetters, NO_LIMIT);
        (void)insert(text); // An empty one changes nothing, which is as it should be
        CORE_ASSERT(mCaret == mText.size());
    }

    std::string TextEdit::getSelected() const
    {
        return mText.substr(getSelectionStart(), getSelectionEnd() - getSelectionStart());
    }

    void TextEdit::moveTo(std::size_t place, bool isSelecting)
    {
        mCaret = std::min(place, mText.size());
        for (; mCaret > 0 && mCaret < mText.size() && isInside(mText[mCaret]); mCaret--)
        {
        }
        mAnchor = isSelecting ? mAnchor : mCaret;
        CORE_ASSERT(mAnchor <= mText.size());
    }

    void TextEdit::selectAll()
    {
        mAnchor = 0;
        mCaret = mText.size();
    }

    bool TextEdit::insert(std::string_view text)
    {
        const std::string before = mText;
        mText.erase(getSelectionStart(), getSelectionEnd() - getSelectionStart());
        mCaret = std::min(mCaret, mAnchor);
        std::size_t letters = countLetters(mText);
        const std::string copy(text);
        const char* pText = copy.c_str();
        std::string added;
        // Bounded: each letter is past the one before, up to the end of the text
        while (letters < mMostLetters)
        {
            const int letter = readLetter(pText);
            if (letter == 0)
            {
                break;
            }
            if (letter >= 32 && letter != 127 && letter <= 0x10FFFF)
            {
                appendLetter(added, letter);
                letters++;
            }
        }
        mText.insert(mCaret, added);
        mCaret += added.size();
        mAnchor = mCaret;
        CORE_ASSERT(mCaret <= mText.size());
        CORE_ASSERT(countLetters(mText) <= mMostLetters);
        return mText != before;
    }

    bool TextEdit::erase(int way, bool isByWord)
    {
        if (!hasSelection())
        {
            mAnchor = isByWord ? findWord(mCaret, way) : findNext(mText, mCaret, way);
        }
        const std::size_t start = getSelectionStart();
        const std::size_t count = getSelectionEnd() - start;
        CORE_ASSERT(start + count <= mText.size());
        mText.erase(start, count);
        mCaret = start;
        mAnchor = start;
        CORE_ASSERT(mCaret <= mText.size());
        return count > 0;
    }

    bool TextEdit::use(const Typing& typing)
    {
        bool hasChanged = false;
        if (typing.isSelectingAll)
        {
            selectAll();
        }
        if (typing.isAtStart || typing.isAtEnd)
        {
            moveTo(typing.isAtStart ? 0 : mText.size(), typing.isSelecting);
        }
        if (typing.across != 0)
        {
            CORE_ASSERT(typing.across == 1 || typing.across == -1);
            // Leaving a selection goes to its end, not a letter past it
            const bool isLeaving = hasSelection() && !typing.isSelecting && !typing.isByWord;
            const std::size_t end = typing.across > 0 ? getSelectionEnd() : getSelectionStart();
            const std::size_t next = typing.isByWord ? findWord(mCaret, typing.across) : findNext(mText, mCaret, typing.across);
            moveTo(isLeaving ? end : next, typing.isSelecting);
        }
        if (typing.isErasing || typing.isDeleting)
        {
            hasChanged = erase(typing.isErasing ? -1 : 1, typing.isByWord);
        }
        if (!typing.letters.empty())
        {
            std::string letters;
            for (const int letter : typing.letters)
            {
                appendLetter(letters, letter);
            }
            hasChanged = insert(letters) || hasChanged;
        }
        CORE_ASSERT(mCaret <= mText.size());
        return hasChanged;
    }
}
