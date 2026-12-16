#pragma once

#include <string>

#include <engine/Font.h>

#include "Look.h"

namespace ui
{
    enum class TextAlign
    {
        LEFT,
        MIDDLE,
        RIGHT
    };

    // How letters are laid out, with distances in GUI units
    struct TextSpec
    {
        float size = 18.0f;
        float letterGap = 0.0f; // Extra room between them, as a part of the size
        bool isUpper = false; // Shown in capitals, whatever the text has
        TextAlign align = TextAlign::LEFT;
        float lineHeight = 1.25f; // As a part of the size
    };

    // The next letter's Unicode number, moving past it; 0 at the end
    int readLetter(const char*& pText);
    void appendLetter(std::string& text, int letter);
    // For the Latin, Greek and Cyrillic letters
    int toUpper(int letter);

    struct TextLine
    {
        const char* pStart = nullptr;
        const char* pEnd = nullptr;
        float width = 0.0f;
    };

    // One line, moving on to the next. It breaks between words when the text is wider than the most allowed, if that
    // isn't 0. False once there's no text left. A font that isn't loaded gives a rough width.
    [[nodiscard]] bool readLine(const engine::Font3D& font, const TextSpec& spec, const char*& pText, float mostWidth, TextLine& line);

    // How much room it takes up
    Vector2 measureText(const engine::Font3D& font, const TextSpec& spec, const char* pText, float mostWidth = 0.0f);
}
