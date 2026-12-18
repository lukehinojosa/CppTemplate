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

    bool canFillScreen()
    {
        return platform::canFillScreen();
    }

    WindowMode getWindowMode()
    {
        return platform::getWindowMode();
    }

    void setWindowMode(WindowMode mode)
    {
        if (CORE_ASSERT(mode <= WindowMode::FULLSCREEN) && CORE_ASSERT(IsWindowReady()) && mode != getWindowMode())
        {
            platform::setWindowMode(mode);
        }
    }

    std::vector<std::string> getMonitors()
    {
        return platform::monitors();
    }

    void moveToMonitor(int monitor)
    {
        if (CORE_ASSERT(IsWindowReady()) && CORE_ASSERT(monitor >= 0))
        {
            platform::moveToMonitor(monitor);
        }
    }

    float pixelDensity()
    {
        return platform::pixelDensity();
    }
}
