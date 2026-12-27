#pragma once

#include <optional>
#include <string>

namespace engine
{
    // Red, green, blue and how solid it is, each from 0 to 255. Plain so raylib can share it; see Math.h.
    struct Color
    {
        unsigned char r;
        unsigned char g;
        unsigned char b;
        unsigned char a;

        friend bool operator==(const Color&, const Color&) = default;
    };

    inline namespace colors
    {
        constexpr Color LIGHTGRAY = { 200, 200, 200, 255 };
        constexpr Color GRAY = { 130, 130, 130, 255 };
        constexpr Color DARKGRAY = { 80, 80, 80, 255 };
        constexpr Color YELLOW = { 253, 249, 0, 255 };
        constexpr Color GOLD = { 255, 203, 0, 255 };
        constexpr Color ORANGE = { 255, 161, 0, 255 };
        constexpr Color PINK = { 255, 109, 194, 255 };
        constexpr Color RED = { 230, 41, 55, 255 };
        constexpr Color MAROON = { 190, 33, 55, 255 };
        constexpr Color GREEN = { 0, 228, 48, 255 };
        constexpr Color LIME = { 0, 158, 47, 255 };
        constexpr Color DARKGREEN = { 0, 117, 44, 255 };
        constexpr Color SKYBLUE = { 102, 191, 255, 255 };
        constexpr Color BLUE = { 0, 121, 241, 255 };
        constexpr Color DARKBLUE = { 0, 82, 172, 255 };
        constexpr Color PURPLE = { 200, 122, 255, 255 };
        constexpr Color VIOLET = { 135, 60, 190, 255 };
        constexpr Color DARKPURPLE = { 112, 31, 126, 255 };
        constexpr Color BEIGE = { 211, 176, 131, 255 };
        constexpr Color BROWN = { 127, 106, 79, 255 };
        constexpr Color DARKBROWN = { 76, 63, 47, 255 };
        constexpr Color WHITE = { 255, 255, 255, 255 };
        constexpr Color BLACK = { 0, 0, 0, 255 };
        constexpr Color BLANK = { 0, 0, 0, 0 };
        constexpr Color MAGENTA = { 255, 0, 255, 255 };
        constexpr Color RAYWHITE = { 245, 245, 245, 255 };
    }

    // The same colour this solid, from 0 to 1
    Color fade(Color color, float solidity);
    // Towards white above 0 and towards black below, from -1 to 1
    Color brighten(Color color, float amount);
    // Hue goes from 0 to 360, the others from 0 to 1
    Color colorFromHsv(float hue, float saturation, float value);
    // Such as "#ffd9a0", with two more letters when it isn't solid, and back again, or nothing when it isn't one
    std::string writeColor(Color color);
    std::optional<Color> parseColor(const std::string& text);
}
