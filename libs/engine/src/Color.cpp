#include "engine/Color.h"

#include <cmath>

#include <raylib.h>

#include <core/Assert.h>

#include "engine/Light.h"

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
}
