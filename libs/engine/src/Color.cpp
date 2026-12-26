#include "engine/Color.h"

#include <array>
#include <cmath>
#include <cstdlib>

#include <raylib.h>

#include <core/Assert.h>

#include "engine/Light.h"
#include "engine/Tools.h"

namespace engine
{
    Vector3 toLight(Color color, float intensity)
    {
        CORE_ASSERT(intensity >= 0.0f);
        const auto part = [intensity](unsigned char shown)
        {
            const float value = (float)shown / 255.0f;
            return (value <= 0.04045f ? value / 12.92f : std::pow((value + 0.055f) / 1.055f, 2.4f)) * intensity;
        };
        return { part(color.r), part(color.g), part(color.b) };
    }

    Color fade(Color color, float solidity)
    {
        return ColorAlpha(color, solidity);
    }

    Color brighten(Color color, float amount)
    {
        return ColorBrightness(color, amount);
    }

    Color colorFromHsv(float hue, float saturation, float value)
    {
        CORE_ASSERT(hue >= 0.0f && hue <= 360.0f);
        return ColorFromHSV(hue, saturation, value);
    }

    std::string writeColor(Color color)
    {
        const std::string text = format("#%02x%02x%02x", (unsigned)color.r, (unsigned)color.g, (unsigned)color.b);
        CORE_ASSERT(text.size() == 7);
        return color.a == 255 ? text : text + format("%02x", (unsigned)color.a);
    }

    std::optional<Color> parseColor(const std::string& text)
    {
        constexpr int HEXADECIMAL = 16;
        const bool isLongEnough = text.size() == 7 || text.size() == 9;
        if (!isLongEnough || text.front() != '#' || text.find_first_not_of("0123456789abcdefABCDEF", 1) != std::string::npos)
        {
            return std::nullopt;
        }
        std::array<unsigned char, 4> parts = { 0, 0, 0, 255 };
        CORE_ASSERT((text.size() - 1) / 2 <= parts.size());
        for (std::size_t i = 0; i < (text.size() - 1) / 2; i++)
        {
            parts[i] = (unsigned char)std::strtol(text.substr(1 + i * 2, 2).c_str(), nullptr, HEXADECIMAL);
        }
        return Color{ parts[0], parts[1], parts[2], parts[3] };
    }
}
