#include "Platform.h"

#include <climits>
#include <cstdio>

#include <raylib.h>

#define GLFW_INCLUDE_NONE // Only the joystick calls are needed, not OpenGL's headers
#include <GLFW/glfw3.h>

#include <core/Assert.h>

namespace engine::platform
{
    namespace
    {
        // Saved text sits beside the game
        std::string pathFor(const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            return std::string(GetApplicationDirectory()) + name;
        }
    }

    void giveLoopToBrowser(void (*)(void*), void*)
    {
    }

    void runFrame()
    {
    }

    Vector2 pageSize()
    {
        return { (float)GetScreenWidth(), (float)GetScreenHeight() };
    }

    float pixelDensity()
    {
        return 1.0f;
    }

    const char* shaderHeader()
    {
        return "#version 330\n";
    }

    bool saveText(const std::string& name, const std::string& text)
    {
        if (!CORE_ASSERT(text.size() <= (std::size_t)INT_MAX))
        {
            return false;
        }
        std::string copy = text; // SaveFileData asks for data it could change, though it doesn't
        return SaveFileData(pathFor(name).c_str(), copy.data(), (int)copy.size());
    }

    std::string loadText(const std::string& name)
    {
        const std::string path = pathFor(name);
        if (!FileExists(path.c_str()))
        {
            return {};
        }
        int size = 0;
        unsigned char* pData = LoadFileData(path.c_str(), &size);
        if (pData == nullptr)
        {
            return {};
        }
        CORE_ASSERT(size >= 0);
        std::string text((const char*)pData, (std::size_t)size);
        UnloadFileData(pData);
        return text;
    }

    void removeText(const std::string& name)
    {
        if (!CORE_ASSERT(!name.empty()))
        {
            return;
        }
        const std::string path = pathFor(name);
        if (FileExists(path.c_str()) && std::remove(path.c_str()) != 0)
        {
            TraceLog(LOG_WARNING, "STORAGE: couldn't remove %s", path.c_str());
        }
    }

    const char* gamepadGuid(int gamepad)
    {
        // raylib numbers gamepads the same way GLFW numbers joysticks
        return glfwGetJoystickGUID(gamepad);
    }

    bool hasGamepadLayout(int gamepad)
    {
        return glfwJoystickIsGamepad(gamepad) == GLFW_TRUE;
    }

    InputSystem::RawButtons rawButtons(int gamepad)
    {
        if (!CORE_ASSERT(gamepad >= 0))
        {
            return {};
        }
        InputSystem::RawButtons buttons;
        int count = 0;
        const unsigned char* pButtons = glfwGetJoystickButtons(gamepad, &count);
        for (int i = 0; pButtons != nullptr && i < count && !buttons.isFull(); i++)
        {
            CORE_ASSERT(buttons.push(pButtons[i] == GLFW_PRESS));
        }
        return buttons;
    }

    InputSystem::RawAxes rawAxes(int gamepad)
    {
        if (!CORE_ASSERT(gamepad >= 0))
        {
            return {};
        }
        InputSystem::RawAxes axes;
        int count = 0;
        const float* pAxes = glfwGetJoystickAxes(gamepad, &count);
        for (int i = 0; pAxes != nullptr && i < count && !axes.isFull(); i++)
        {
            CORE_ASSERT(axes.push(pAxes[i]));
        }
        return axes;
    }

    InputSystem::RawHats rawHats(int gamepad)
    {
        if (!CORE_ASSERT(gamepad >= 0))
        {
            return {};
        }
        InputSystem::RawHats hats;
        int count = 0;
        const unsigned char* pHats = glfwGetJoystickHats(gamepad, &count);
        for (int i = 0; pHats != nullptr && i < count && !hats.isFull(); i++)
        {
            CORE_ASSERT(hats.push(pHats[i]));
        }
        return hats;
    }

    bool hasGpuTimer()
    {
        return true;
    }

    int refreshRate()
    {
        const int rate = GetMonitorRefreshRate(GetCurrentMonitor());
        return rate > 0 ? rate : 60;
    }

    void listenForFingers()
    {
    }

    bool isTouchPrimary()
    {
        return false;
    }

    FingerList readFingers()
    {
        return {};
    }

    void sendMouse(const char*, Vector2)
    {
    }

    bool askForText(const char*, std::string&)
    {
        return false;
    }
}
