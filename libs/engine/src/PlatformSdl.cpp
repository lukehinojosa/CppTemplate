#include "Platform.h"

#include <algorithm>
#include <climits>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <system_error>

#include <raylib.h>

#include <SDL3/SDL.h>

#include <core/Assert.h>
#include <core/Platform.h>

// Our addition to raylib: which of SDL's controllers is in one of its slots, or 0
extern "C" unsigned int GetGamepadSdlId(int gamepad);
// From SDL_main.h, which would also rename main() if included
extern "C" SDL_DECLSPEC void SDLCALL SDL_SetMainReady();

namespace engine::platform
{
    namespace
    {
        constexpr int DEPTH_BITS = 24;
        constexpr SDL_EventType FINGER_EVENTS[] = { SDL_EVENT_FINGER_DOWN, SDL_EVENT_FINGER_UP, SDL_EVENT_FINGER_MOTION, SDL_EVENT_FINGER_CANCELED };

        // Frees what SDL hands over, such as a list
        struct SdlFree
        {
            void operator()(void* pMemory) const
            {
                SDL_free(pMemory);
            }
        };

        std::string pathFor(const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            return writableFolder() + name;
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

        // Sound would otherwise carry on while the app is in the background, where SDL holds up the game's loop
        bool SDLCALL quietenInBackground(void*, SDL_Event* pEvent)
        {
            static float volumeBefore = 1.0f;
            if (!CORE_ASSERT(pEvent != nullptr))
            {
                return true;
            }
            if (pEvent->type == SDL_EVENT_WILL_ENTER_BACKGROUND)
            {
                volumeBefore = GetMasterVolume();
                SetMasterVolume(0.0f);
            }
            else if (pEvent->type == SDL_EVENT_DID_ENTER_FOREGROUND)
            {
                SetMasterVolume(volumeBefore);
            }
            return true;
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
        if (!core::IS_ANDROID) // Where it's the other way round; see printLog()
        {
            SDL_SetLogOutputFunction(passOnLog, nullptr);
        }
        SDL_SetLogPriority(SDL_LOG_CATEGORY_GPU, SDL_LOG_PRIORITY_INFO);
        SDL_SetMainReady(); // Android's SDL asks for this, which games would otherwise get from including SDL_main.h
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
        if (!CORE_ASSERT(SDL_AddEventWatch(quietenInBackground, nullptr)))
        {
            TraceLog(LOG_WARNING, "SDL: %s", SDL_GetError());
        }
        if (!isTouchPrimary())
        {
            // raylib turns this off, which would leave a touchscreen unable to press anything
            setHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "1");
            return;
        }
        // Touch.cpp reads the fingers and works the mouse itself, so raylib doesn't see fingers as well
        for (const SDL_EventType type : FINGER_EVENTS)
        {
            SDL_SetEventEnabled(type, false);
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
        if (IsWindowReady() || !core::IS_ANDROID)
        {
            return { (float)GetScreenWidth(), (float)GetScreenHeight() };
        }
        // Before the window opens, the screen it will fill
        const SDL_DisplayMode* pMode = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());
        if (pMode == nullptr)
        {
            TraceLog(LOG_WARNING, "SDL: %s", SDL_GetError());
            return { 1.0f, 1.0f };
        }
        CORE_ASSERT(pMode->w > 0 && pMode->h > 0);
        return { (float)pMode->w, (float)pMode->h };
    }

    float pixelDensity()
    {
        return 1.0f;
    }

    const char* shaderHeader()
    {
        if (core::IS_ANDROID)
        {
            return "#version 300 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\n"
                   "precision highp sampler2DShadow;\n";
        }
        return "#version 330\n";
    }

    const std::string& writableFolder()
    {
        static std::string folder;
        if (!folder.empty())
        {
            return folder;
        }
        if (core::IS_ANDROID)
        {
            // There it's the app's own storage, whatever the names
            const std::unique_ptr<char, SdlFree> pPath(SDL_GetPrefPath("CppTemplate", "game"));
            folder = CORE_ASSERT(pPath != nullptr) ? pPath.get() : "./";
        }
        else
        {
            folder = GetApplicationDirectory();
        }
        CORE_ASSERT(!folder.empty() && (folder.back() == '/' || folder.back() == '\\'));
        return folder;
    }

    void printLog(int level, const char* pLevel, const char* pText)
    {
        CORE_ASSERT(pLevel != nullptr && pText != nullptr);
        if (core::IS_ANDROID) // SDL's log is the one that reaches the system's
        {
            const SDL_LogPriority priority = level >= LOG_ERROR ? SDL_LOG_PRIORITY_ERROR : level >= LOG_WARNING ? SDL_LOG_PRIORITY_WARN : SDL_LOG_PRIORITY_INFO;
            SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, priority, "%s", pText);
            return;
        }
        std::printf("%s%s\n", pLevel, pText);
        std::fflush(stdout);
    }

    std::vector<std::string> languages()
    {
        std::vector<std::string> codes;
        int count = 0;
        SDL_Locale** ppLocales = SDL_GetPreferredLocales(&count);
        for (int i = 0; ppLocales != nullptr && i < count; i++)
        {
            const SDL_Locale& locale = *ppLocales[i];
            CORE_ASSERT(locale.language != nullptr);
            codes.push_back(locale.country != nullptr ? std::string(locale.language) + "-" + locale.country : locale.language);
        }
        SDL_free(static_cast<void*>(ppLocales));
        CORE_ASSERT(codes.size() <= (std::size_t)std::max(count, 0));
        return codes;
    }

    bool saveText(const std::string& name, const std::string& text)
    {
        if (!CORE_ASSERT(text.size() <= (std::size_t)INT_MAX))
        {
            return false;
        }
        // Written next to the old one, which it then replaces whole, so being cut off halfway can't lose both
        const std::string path = pathFor(name);
        const std::string unfinished = path + ".new";
        std::string copy = text; // SaveFileData asks for data it could change, though it doesn't
        if (!SaveFileData(unfinished.c_str(), copy.data(), (int)copy.size()))
        {
            return false;
        }
        std::error_code error;
        std::filesystem::rename(unfinished, path, error);
        if (error)
        {
            TraceLog(LOG_WARNING, "STORAGE: couldn't replace %s", path.c_str());
        }
        return !error;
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
        // Phone graphics report its times wrongly, the Quest's even giving negative ones
        return !core::IS_ANDROID;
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
        return core::IS_ANDROID;
    }

    FingerList readFingers()
    {
        FingerList fingers;
        if (!isTouchPrimary())
        {
            return fingers;
        }
        int deviceCount = 0;
        const std::unique_ptr<SDL_TouchID, SdlFree> pDevices(SDL_GetTouchDevices(&deviceCount));
        for (int device = 0; pDevices != nullptr && device < deviceCount; device++)
        {
            int count = 0;
            const std::unique_ptr<SDL_Finger*, SdlFree> pFingers(SDL_GetTouchFingers(pDevices.get()[device], &count));
            for (int i = 0; pFingers != nullptr && i < count && !fingers.isFull(); i++)
            {
                const SDL_Finger& finger = *pFingers.get()[i];
                CORE_ASSERT(fingers.push({ (int)finger.id, { finger.x, finger.y } }));
            }
        }
        CORE_ASSERT(deviceCount >= 0);
        return fingers;
    }

    void sendMouse(const char* pType, Vector2 position)
    {
        if (!CORE_ASSERT(pType != nullptr) || !isTouchPrimary())
        {
            return;
        }
        const std::string type = pType;
        SDL_Event event = {};
        const float x = position.x * (float)GetScreenWidth();
        const float y = position.y * (float)GetScreenHeight();
        if (type == "mousemove")
        {
            event.type = SDL_EVENT_MOUSE_MOTION;
            event.motion.x = x;
            event.motion.y = y;
        }
        else
        {
            const bool isDown = type == "mousedown";
            CORE_ASSERT(isDown || type == "mouseup");
            event.type = isDown ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
            event.button.button = SDL_BUTTON_LEFT;
            event.button.down = isDown;
            event.button.x = x;
            event.button.y = y;
        }
        if (!SDL_PushEvent(&event))
        {
            TraceLog(LOG_WARNING, "SDL: %s", SDL_GetError());
        }
    }

    bool askForText(const char*, std::string&)
    {
        return false;
    }
}
