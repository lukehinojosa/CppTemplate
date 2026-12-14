#include "engine/Display.h"

#include <algorithm>

#include <raylib.h>

#include "Platform.h"
#include "engine/Touch.h"
#include "core/Assert.h"

namespace engine
{
    float uiScaleFor(int width, int height, Pointer pointer)
    {
        if (!CORE_ASSERT(width >= 0) || !CORE_ASSERT(height >= 0))
        {
            return 1.0f;
        }
        if (width <= 0 || height <= 0)
        {
            return 1.0f;
        }
        const bool isTouch = pointer == Pointer::FINGER;
        return std::min((float)width / (isTouch ? TOUCH_UI_WIDTH : UI_WIDTH), (float)height / (isTouch ? TOUCH_UI_HEIGHT : UI_HEIGHT));
    }

    float uiScale()
    {
        return uiScaleFor(GetScreenWidth(), GetScreenHeight(), touch().isPrimary() ? Pointer::FINGER : Pointer::MOUSE);
    }

    float pixelDensity()
    {
        return platform::pixelDensity();
    }
}
