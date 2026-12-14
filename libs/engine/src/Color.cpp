#include "engine/Color.h"

#include <raylib.h>

#include <core/Assert.h>

namespace engine
{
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
