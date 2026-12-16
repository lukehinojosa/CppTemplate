#include "ui/Text.h"

#include <algorithm>

#include <core/Assert.h>

namespace ui
{
    namespace
    {
        constexpr float ROUGH_WIDTH = 0.5f; // Of a letter whose font isn't loaded, as a part of its size

        float getAdvance(const engine::Font3D& font, const TextSpec& spec, int letter)
        {
            const float gap = spec.letterGap * spec.size;
            if (!font.isLoaded())
            {
                return ROUGH_WIDTH * spec.size + gap;
            }
            return font.getLetter(spec.isUpper ? toUpper(letter) : letter).advance * spec.size / font.getLineHeight() + gap;
        }
    }

    int readLetter(const char*& pText)
    {
        if (!CORE_ASSERT(pText != nullptr) || *pText == '\0')
        {
            return 0;
        }
        const unsigned char first = (unsigned char)*pText;
        pText++;
        if (first < 0x80)
        {
            return first;
        }
        // The first byte says how many more there are
        const int more = first >= 0xF0 ? 3 : first >= 0xE0 ? 2 : 1;
        int letter = first & (0x3F >> more);
        for (int i = 0; i < more && ((unsigned char)*pText & 0xC0) == 0x80; i++)
        {
            letter = letter << 6 | ((unsigned char)*pText & 0x3F);
            pText++;
        }
        CORE_ASSERT(letter >= 0);
        return std::max(letter, 1);
    }

    int toUpper(int letter)
    {
        const bool isPlain = letter >= 'a' && letter <= 'z';
        const bool isAccented = letter >= 0xE0 && letter <= 0xFE && letter != 0xF7;
        return isPlain || isAccented ? letter - 32 : letter;
    }

    bool readLine(const engine::Font3D& font, const TextSpec& spec, const char*& pText, float mostWidth, TextLine& line)
    {
        if (!CORE_ASSERT(pText != nullptr) || *pText == '\0')
        {
            return false;
        }
        line = { pText, pText, 0.0f };
        TextLine toLastWord;
        const char* pNext = pText;
        int letter = readLetter(pNext);
        // Bounded: each letter is read once, up to the end of the text
        while (letter != 0 && letter != '\n')
        {
            if (letter == ' ' && line.pEnd != line.pStart)
            {
                toLastWord = line;
            }
            const float width = line.width + getAdvance(font, spec, letter);
            if (mostWidth > 0.0f && width > mostWidth && toLastWord.pEnd != nullptr)
            {
                line = toLastWord;
                pText = line.pEnd + 1; // Past the space
                return true;
            }
            line.width = width;
            line.pEnd = pNext;
            letter = readLetter(pNext);
        }
        CORE_ASSERT(line.pEnd >= line.pStart);
        pText = pNext;
        return true;
    }

    Vector2 measureText(const engine::Font3D& font, const TextSpec& spec, const char* pText, float mostWidth)
    {
        if (!CORE_ASSERT(pText != nullptr) || !CORE_ASSERT(spec.size > 0.0f))
        {
            return {};
        }
        Vector2 size{};
        TextLine line;
        const char* pNext = pText;
        // Bounded: every line takes at least one letter
        while (readLine(font, spec, pNext, mostWidth, line))
        {
            size.x = std::max(size.x, line.width);
            size.y += spec.size * spec.lineHeight;
        }
        return size;
    }
}
