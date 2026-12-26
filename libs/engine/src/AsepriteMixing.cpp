#include "AsepriteMixing.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // The ways that take each of red, green and blue by itself. All are from 0 to 1.
        float mixPart(int way, float below, float above)
        {
            const auto hardLight = [](float under, float over) { return over < 0.5f ? 2.0f * under * over : 1.0f - 2.0f * (1.0f - under) * (1.0f - over); };
            switch (way)
            {
            case 1: // Multiply
                return below * above;
            case 2: // Screen
                return below + above - below * above;
            case 3: // Overlay
                return hardLight(above, below);
            case 4: // Darken
                return std::min(below, above);
            case 5: // Lighten
                return std::max(below, above);
            case 6: // Color Dodge
                return below <= 0.0f ? 0.0f : above >= 1.0f ? 1.0f : std::min(1.0f, below / (1.0f - above));
            case 7: // Color Burn
                return below >= 1.0f ? 1.0f : above <= 0.0f ? 0.0f : 1.0f - std::min(1.0f, (1.0f - below) / above);
            case 8: // Hard Light
                return hardLight(below, above);
            case 9: // Soft Light
            {
                const float lit = below <= 0.25f ? ((16.0f * below - 12.0f) * below + 4.0f) * below : std::sqrt(below);
                return above <= 0.5f ? below - (1.0f - 2.0f * above) * below * (1.0f - below) : below + (2.0f * above - 1.0f) * (lit - below);
            }
            case 10: // Difference
                return std::abs(below - above);
            case 11: // Exclusion
                return below + above - 2.0f * below * above;
            case 16: // Addition
                return std::min(1.0f, below + above);
            case 17: // Subtract
                return std::max(0.0f, below - above);
            case 18: // Divide
                return below <= 0.0f ? 0.0f : below >= above ? 1.0f : below / above;
            default:
                return above;
            }
        }

        struct Parts
        {
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
        };

        float getLight(const Parts& color)
        {
            return 0.3f * color.r + 0.59f * color.g + 0.11f * color.b;
        }

        float getStrength(const Parts& color)
        {
            return std::max({ color.r, color.g, color.b }) - std::min({ color.r, color.g, color.b });
        }

        Parts setLight(const Parts& color, float light)
        {
            const float by = light - getLight(color);
            Parts lit = { color.r + by, color.g + by, color.b + by };
            const float least = std::min({ lit.r, lit.g, lit.b });
            const float most = std::max({ lit.r, lit.g, lit.b });
            const auto pull = [light](float part, float share) { return light + (part - light) * share; };
            if (least < 0.0f && light > least)
            {
                const float share = light / (light - least);
                lit = { pull(lit.r, share), pull(lit.g, share), pull(lit.b, share) };
            }
            if (most > 1.0f && most > light)
            {
                const float share = (1.0f - light) / (most - light);
                lit = { pull(lit.r, share), pull(lit.g, share), pull(lit.b, share) };
            }
            return lit;
        }

        Parts setStrength(const Parts& color, float strength)
        {
            const float least = std::min({ color.r, color.g, color.b });
            const float range = getStrength(color);
            CORE_ASSERT(strength >= 0.0f);
            return range <= 0.0f ? Parts{} : Parts{ (color.r - least) * strength / range, (color.g - least) * strength / range, (color.b - least) * strength / range };
        }

        Parts mixColor(int way, const Parts& below, const Parts& above)
        {
            constexpr int HUE = 12;
            constexpr int SATURATION = 13;
            constexpr int COLOR = 14;
            constexpr int LUMINOSITY = 15;
            switch (way)
            {
            case HUE:
                return setLight(setStrength(above, getStrength(below)), getLight(below));
            case SATURATION:
                return setLight(setStrength(below, getStrength(above)), getLight(below));
            case COLOR:
                return setLight(above, getLight(below));
            case LUMINOSITY:
                return setLight(below, getLight(above));
            default:
                return { mixPart(way, below.r, above.r), mixPart(way, below.g, above.g), mixPart(way, below.b, above.b) };
            }
        }

        Color mixPixel(Color below, Color above, const Mixing& mixing)
        {
            const float over = (float)above.a / 255.0f * (float)mixing.strength / 255.0f;
            if (over <= 0.0f)
            {
                return below;
            }
            const float under = (float)below.a / 255.0f;
            const float solid = over + under - over * under;
            const Parts from = { (float)below.r / 255.0f, (float)below.g / 255.0f, (float)below.b / 255.0f };
            const Parts to = { (float)above.r / 255.0f, (float)above.g / 255.0f, (float)above.b / 255.0f };
            const Parts mixed = mixColor(mixing.way, from, to);
            CORE_ASSERT(solid > 0.0f);
            const auto join = [over, under, solid](float low, float high, float both)
            {
                const float wanted = high + (both - high) * under; // Where nothing is below, it's as it was drawn
                const float part = (low * under * (1.0f - over) + wanted * over) / solid;
                return (unsigned char)std::lround(std::clamp(part, 0.0f, 1.0f) * 255.0f);
            };
            return { join(from.r, to.r, mixed.r), join(from.g, to.g, mixed.g), join(from.b, to.b, mixed.b), (unsigned char)std::lround(solid * 255.0f) };
        }
    }

    void mixOver(Image& below, const Image& above, const Mixing& mixing)
    {
        CORE_ASSERT(&below != &above);
        CORE_ASSERT(mixing.strength >= 0 && mixing.strength <= 255);
        const int left = std::max(mixing.x, 0);
        const int right = std::min(mixing.x + above.getWidth(), below.getWidth());
        const int top = std::max(mixing.y, 0);
        const int bottom = std::min(mixing.y + above.getHeight(), below.getHeight());
        const std::span<Color> places = below.getPixels();
        for (int y = top; y < bottom; y++)
        {
            for (int x = left; x < right; x++)
            {
                Color& place = places[(std::size_t)y * (std::size_t)below.getWidth() + (std::size_t)x];
                place = mixPixel(place, above.getPixel(x - mixing.x, y - mixing.y), mixing);
            }
        }
    }
}
