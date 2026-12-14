#include "Platform.h"

#include <algorithm>
#include <climits>
#include <cstdio>

#include <raylib.h>

#include <SDL3/SDL.h>

#include <core/Assert.h>

// Our addition to raylib: which of SDL's controllers is in one of its slots, or 0
extern "C" unsigned int GetGamepadSdlId(int gamepad);

namespace engine::platform
{
    namespace
    {
        constexpr int DEPTH_BITS = 24;

        // Saved text sits beside the game
        std::string pathFor(const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            return std::string(GetApplicationDirectory()) + name;
        }

        void setHint(const char* pName, const char* pValue)
        {
            CORE_ASSERT(pName != nullptr && pValue != nullptr);
            if (!CORE_ASSERT(SDL_SetHint(pName, pValue)))
            {
                TraceLog(LOG_WARNING, "SDL: couldn't set %s", pName);
            }
        }

        void SDLCALL passOnLog(void*, int, SDL_LogPriority priority, const char* pMessage)
        {
            const int level = priority >= SDL_LOG_PRIORITY_ERROR ? LOG_ERROR : priority >= SDL_LOG_PRIORITY_WARN ? LOG_WARNING : LOG_INFO;
            TraceLog(level, "%s", pMessage);
        }

        // Null when there's no controller in this slot
        SDL_Joystick* findJoystick(int gamepad)
        {
            CORE_ASSERT(gamepad >= 0);
            return SDL_GetJoystickFromID(GetGamepadSdlId(gamepad));
        }
    }

    void prepareWindow()
    {
        CORE_ASSERT(!IsWindowReady());
        SDL_SetLogOutputFunction(passOnLog, nullptr);
        SDL_SetLogPriority(SDL_LOG_CATEGORY_GPU, SDL_LOG_PRIORITY_INFO);
        setHint(SDL_HINT_JOYSTICK_HIDAPI_SWITCH, "0"); // SwitchProController talks to these itself
        setHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1"); // In VR the window often isn't the one in front
        setHint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "1");
        // raylib doesn't ask for a depth buffer's detail, and SDL's usual one is too coarse
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO) || !SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, DEPTH_BITS))
        {
            TraceLog(LOG_WARNING, "SDL: %s", SDL_GetError());
        }
    }

    void finishWindow()
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        // raylib turns this off, which would leave a touchscreen unable to press anything
        setHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "1");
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

    std::string gamepadGuid(int gamepad)
    {
        SDL_Joystick* pJoystick = findJoystick(gamepad);
        if (pJoystick == nullptr)
        {
            return {};
        }
        char text[33] = {}; // As long as SDL asks for
        SDL_GUIDToString(SDL_GetJoystickGUID(pJoystick), text, (int)sizeof(text));
        return text;
    }

    bool hasGamepadLayout(int gamepad)
    {
        const SDL_JoystickID id = GetGamepadSdlId(gamepad);
        return id != 0 && SDL_IsGamepad(id);
    }

    InputSystem::RawButtons rawButtons(int gamepad)
    {
        InputSystem::RawButtons buttons;
        SDL_Joystick* pJoystick = findJoystick(gamepad);
        const int count = pJoystick != nullptr ? SDL_GetNumJoystickButtons(pJoystick) : 0;
        for (int i = 0; i < count && !buttons.isFull(); i++)
        {
            CORE_ASSERT(buttons.push(SDL_GetJoystickButton(pJoystick, i)));
        }
        return buttons;
    }

    InputSystem::RawAxes rawAxes(int gamepad)
    {
        InputSystem::RawAxes axes;
        SDL_Joystick* pJoystick = findJoystick(gamepad);
        const int count = pJoystick != nullptr ? SDL_GetNumJoystickAxes(pJoystick) : 0;
        for (int i = 0; i < count && !axes.isFull(); i++)
        {
            CORE_ASSERT(axes.push(std::max((float)SDL_GetJoystickAxis(pJoystick, i) / SDL_JOYSTICK_AXIS_MAX, -1.0f)));
        }
        return axes;
    }

    InputSystem::RawHats rawHats(int gamepad)
    {
        InputSystem::RawHats hats;
        SDL_Joystick* pJoystick = findJoystick(gamepad);
        const int count = pJoystick != nullptr ? SDL_GetNumJoystickHats(pJoystick) : 0;
        for (int i = 0; i < count && !hats.isFull(); i++)
        {
            CORE_ASSERT(hats.push(SDL_GetJoystickHat(pJoystick, i)));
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
