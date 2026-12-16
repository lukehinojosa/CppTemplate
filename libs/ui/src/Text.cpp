#include "ui/Text.h"

#include <algorithm>
#include <array>

#include <core/Assert.h>

namespace ui
{
    namespace
    {
        constexpr float ROUGH_WIDTH = 0.5f; // Of a letter whose font isn't loaded, as a part of its size

        // Small letters, and how far before them their capitals are
        struct Capitals
        {
            int first = 0;
            int last = 0;
            int shift = 0;
        };
        constexpr std::array<Capitals, 20> CAPITALS = { { { 'a', 'z', 32 },
                                                          { 0xE0, 0xFE, 32 },
                                                          { 0xFF, 0xFF, 0xFF - 0x178 },
                                                          { 0x101, 0x12F, 1 },
                                                          { 0x131, 0x131, 0x131 - 'I' },
                                                          { 0x133, 0x137, 1 },
                                                          { 0x13A, 0x148, 1 },
                                                          { 0x14B, 0x177, 1 },
                                                          { 0x17A, 0x17E, 1 },
                                                          { 0x3AC, 0x3AC, 0x3AC - 0x391 }, // Greek capitals lose their accents
                                                          { 0x3AD, 0x3AD, 0x3AD - 0x395 },
                                                          { 0x3AE, 0x3AE, 0x3AE - 0x397 },
                                                          { 0x3AF, 0x3AF, 0x3AF - 0x399 },
                                                          { 0x3C2, 0x3C2, 31 },
                                                          { 0x3B1, 0x3CB, 32 },
                                                          { 0x3CC, 0x3CC, 0x3CC - 0x39F },
                                                          { 0x3CD, 0x3CD, 0x3CD - 0x3A5 },
                                                          { 0x3CE, 0x3CE, 0x3CE - 0x3A9 },
                                                          { 0x430, 0x44F, 32 },
                                                          { 0x450, 0x45F, 80 } } };

        // Chinese and Japanese have no spaces, so a line can end after nearly any letter
        [[nodiscard]] bool canEndLineBefore(int letter)
        {
            const bool isEastern = (letter >= 0x3041 && letter <= 0x9FFF) || (letter >= 0x20000 && letter <= 0x3FFFF);
            const bool isDash = letter == 0x30FC; // Makes the sound before it longer, so it stays with it
            return isEastern && !isDash;
        }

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

    void appendLetter(std::string& text, int letter)
    {
        CORE_ASSERT(letter > 0 && letter <= 0x10FFFF);
        const std::size_t before = text.size();
        if (letter < 0x80)
        {
            text += (char)letter;
            return;
        }
        // As many bytes as it needs, the first of which says how many there are
        const int more = letter >= 0x10000 ? 3 : letter >= 0x800 ? 2 : 1;
        constexpr std::array<int, 4> STARTS = { 0, 0xC0, 0xE0, 0xF0 };
        text += (char)(STARTS[(std::size_t)more] | (letter >> (6 * more)));
        for (int i = more - 1; i >= 0; i--)
        {
            text += (char)(0x80 | ((letter >> (6 * i)) & 0x3F));
        }
        CORE_ASSERT(text.size() == before + (std::size_t)more + 1);
    }

    int toUpper(int letter)
    {
        CORE_ASSERT(letter >= 0);
        for (const Capitals& range : CAPITALS)
        {
            if (letter >= range.first && letter <= range.last && letter != 0xF7) // Which is a division sign
            {
                // In some parts of the alphabet a capital comes right before each small letter
                return range.shift != 1 || (letter - range.first) % 2 == 0 ? letter - range.shift : letter;
            }
        }
        return letter;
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
            if ((letter == ' ' || canEndLineBefore(letter)) && line.pEnd != line.pStart)
            {
                toLastWord = line;
            }
            const float width = line.width + getAdvance(font, spec, letter);
            if (mostWidth > 0.0f && width > mostWidth && toLastWord.pEnd != nullptr)
            {
                line = toLastWord;
                pText = *line.pEnd == ' ' ? line.pEnd + 1 : line.pEnd;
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
