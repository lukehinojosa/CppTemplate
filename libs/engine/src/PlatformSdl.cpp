#include "Platform.h"
#include "SdlWindows.h"
#include "engine/Storage.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <memory>
#include <mutex>
#include <system_error>
#include <utility>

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

        // What was chosen in the computer's window for files, which can answer on another thread
        struct ChosenFiles
        {
            std::mutex mutex;
            std::vector<std::string> paths;
            std::string problem;
            std::string label; // What it shows, which it reads until it's closed
            std::string endings;
            SDL_DialogFileFilter filters[2]{};
            bool isOpen = false;
        };

        ChosenFiles& getChosenFiles()
        {
            static ChosenFiles files;
            return files;
        }

        void SDLCALL noteChosen(void* /*pData*/, const char* const* pPaths, int /*filter*/)
        {
            ChosenFiles& files = getChosenFiles();
            const std::lock_guard<std::mutex> lock(files.mutex);
            files.isOpen = false;
            files.problem = pPaths == nullptr ? SDL_GetError() : "";
            for (int i = 0; pPaths != nullptr && pPaths[i] != nullptr; i++)
            {
                files.paths.emplace_back(pPaths[i]);
            }
        }

        std::string& getMaker()
        {
            static std::string maker;
            return maker;
        }

        std::string& getGameName()
        {
            static std::string name;
            return name;
        }

        // Without what folders can't be called
        std::string cleanName(const std::string& name)
        {
            std::string clean;
            for (const char letter : name)
            {
                const bool isBad = (unsigned char)letter < 32 || std::strchr("<>:\"/\\|?*", letter) != nullptr;
                clean += isBad ? '_' : letter;
            }
            // Windows drops dots and spaces at the end
            const std::size_t end = clean.find_last_not_of(" .");
            CORE_ASSERT(clean.size() == name.size());
            return end == std::string::npos ? std::string() : clean.substr(0, end + 1);
        }

        // The list of live files is only there where the game was built
        bool isBeingMade()
        {
            return FileExists((std::string(GetApplicationDirectory()) + "live_reload.txt").c_str());
        }

        std::string findPlayersFolder()
        {
            // Android has it all in the app's own storage, whatever the names
            const std::string maker = core::IS_ANDROID ? "CppTemplate" : getMaker();
            const std::string game = core::IS_ANDROID ? "game" : getGameName();
            CORE_ASSERT(!game.empty());
            const std::unique_ptr<char, SdlFree> pPath(SDL_GetPrefPath(maker.c_str(), game.c_str()));
            if (pPath == nullptr)
            {
                TraceLog(LOG_WARNING, "SDL: %s", SDL_GetError());
                return {};
            }
            return pPath.get();
        }

        Vector2 heldPlace{}; // Where the mouse was when it was held, in the window it was in
        SDL_WindowID heldWindow = 0;

        // The one that's in use as it's held, and the same one again to let go
        SDL_Window* findHeldWindow(bool isHeld)
        {
            heldWindow = isHeld ? SDL_GetWindowID(GetSdlWindowInUse()) : heldWindow;
            SDL_Window* pWindow = SDL_GetWindowFromID(heldWindow);
            return pWindow != nullptr ? pWindow : GetMainSdlWindow();
        }

        // With the main one first
        std::vector<SDL_DisplayID> findDisplays()
        {
            int count = 0;
            const std::unique_ptr<SDL_DisplayID, SdlFree> pDisplays(SDL_GetDisplays(&count));
            std::vector<SDL_DisplayID> displays;
            for (int i = 0; pDisplays != nullptr && i < count; i++)
            {
                displays.push_back(pDisplays.get()[i]);
            }
            const auto it = std::find(displays.begin(), displays.end(), SDL_GetPrimaryDisplay());
            if (it != displays.end())
            {
                std::rotate(displays.begin(), it, it + 1);
            }
            CORE_ASSERT(displays.size() <= (std::size_t)std::max(count, 0));
            return displays;
        }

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

        std::function<void()>& getBeforeHide()
        {
            static std::function<void()> beforeHide;
            return beforeHide;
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
                if (getBeforeHide() != nullptr)
                {
                    getBeforeHide()();
                }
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

        // The same, for those with a known layout
        SDL_Gamepad* findGamepad(int gamepad)
        {
            CORE_ASSERT(gamepad >= 0);
            return SDL_GetGamepadFromID(GetGamepadSdlId(gamepad));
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

    bool canFillScreen()
    {
        return !core::IS_ANDROID;
    }

    WindowMode getWindowMode()
    {
        SDL_Window* pWindow = GetMainSdlWindow();
        if (pWindow == nullptr || (SDL_GetWindowFlags(pWindow) & SDL_WINDOW_FULLSCREEN) == 0)
        {
            return WindowMode::WINDOW;
        }
        return SDL_GetWindowFullscreenMode(pWindow) == nullptr ? WindowMode::BORDERLESS : WindowMode::FULLSCREEN;
    }

    void setWindowMode(WindowMode mode)
    {
        SDL_Window* pWindow = GetMainSdlWindow();
        if (!CORE_ASSERT(pWindow != nullptr) || !canFillScreen())
        {
            return;
        }
        const bool isFilling = mode != WindowMode::WINDOW;
        const SDL_DisplayMode* pMode = mode == WindowMode::FULLSCREEN ? SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(pWindow)) : nullptr;
        bool hasWorked = !isFilling || SDL_SetWindowFullscreenMode(pWindow, pMode);
        hasWorked = SDL_SetWindowFullscreen(pWindow, isFilling) && hasWorked;
        if (!hasWorked)
        {
            TraceLog(LOG_WARNING, "SDL: couldn't change how the window fills the screen: %s", SDL_GetError());
        }
        (void)SDL_SyncWindow(pWindow); // Taking longer than usual is fine, as the size arrives by itself
        CORE_ASSERT(pMode == nullptr || isFilling);
    }

    std::vector<std::string> monitors()
    {
        std::vector<std::string> names;
        if (core::IS_ANDROID)
        {
            return names;
        }
        for (const SDL_DisplayID display : findDisplays())
        {
            const char* pName = SDL_GetDisplayName(display);
            const std::string name = pName != nullptr ? pName : "Monitor";
            // Two of the same kind need telling apart
            std::string unique = name;
            for (int number = 2; std::find(names.begin(), names.end(), unique) != names.end(); number++)
            {
                unique = name + " " + std::to_string(number);
            }
            names.push_back(unique);
        }
        CORE_ASSERT(names.size() < 64);
        return names;
    }

    void moveToMonitor(int monitor)
    {
        SDL_Window* pWindow = GetMainSdlWindow();
        const std::vector<SDL_DisplayID> displays = findDisplays();
        if (!CORE_ASSERT(pWindow != nullptr) || !CORE_ASSERT(monitor >= 0) || (std::size_t)monitor >= displays.size())
        {
            return;
        }
        const SDL_DisplayID display = displays[(std::size_t)monitor];
        if (SDL_GetDisplayForWindow(pWindow) == display)
        {
            return;
        }
        // It goes there as a window, as filling one screen and then another isn't possible everywhere
        const WindowMode mode = platform::getWindowMode();
        platform::setWindowMode(WindowMode::WINDOW);
        const int middle = (int)SDL_WINDOWPOS_CENTERED_DISPLAY(display);
        if (!SDL_SetWindowPosition(pWindow, middle, middle))
        {
            TraceLog(LOG_WARNING, "SDL: couldn't move the window: %s", SDL_GetError());
        }
        (void)SDL_SyncWindow(pWindow); // As above
        platform::setWindowMode(mode);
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

    void setGameName(const std::string& maker, const std::string& game)
    {
        getMaker() = cleanName(maker);
        getGameName() = cleanName(game);
        CORE_ASSERT(!getGameName().empty());
    }

    void enterGameFolder()
    {
        // Players can start it from anywhere, such as a folder where something else keeps its assets
        const bool isThereAlready = DirectoryExists("assets") || DirectoryExists("config");
        if (core::IS_ANDROID || (isBeingMade() && isThereAlready))
        {
            return;
        }
        const std::string folder = GetApplicationDirectory();
        CORE_ASSERT(!folder.empty());
        const bool isThere = DirectoryExists((folder + "assets").c_str()) || DirectoryExists((folder + "config").c_str());
        if (isThere && ChangeDirectory(folder.c_str()) != 0)
        {
            TraceLog(LOG_WARNING, "STORAGE: couldn't go to %s, so the game's files won't be found", folder.c_str());
        }
    }

    const std::string& writableFolder()
    {
        static std::string folder;
        if (!folder.empty())
        {
            return folder;
        }
        // Programs that aren't games, such as tests, never say what they're called
        if (core::IS_ANDROID || (!getGameName().empty() && !isBeingMade()))
        {
            folder = findPlayersFolder();
        }
        if (folder.empty())
        {
            folder = core::IS_ANDROID ? "./" : GetApplicationDirectory();
        }
        CORE_ASSERT(!folder.empty() && (folder.back() == '/' || folder.back() == '\\'));
        return folder;
    }

    namespace
    {
        std::string& getOtherFolder()
        {
            static std::string folder;
            return folder;
        }
    }

    const std::string& sharedFolder()
    {
        CORE_ASSERT(getOtherFolder().empty() || getOtherFolder().back() == '/');
        return getOtherFolder().empty() ? writableFolder() : getOtherFolder();
    }

    void setSharedFolder(const std::string& folder)
    {
        CORE_ASSERT(!folder.empty());
        getOtherFolder() = folder + "/";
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
        return writeText(pathFor(name), text);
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

    void setBeforeHide(std::function<void()> act)
    {
        getBeforeHide() = std::move(act);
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

    bool hasMotion(int gamepad)
    {
        SDL_Gamepad* pGamepad = findGamepad(gamepad);
        return pGamepad != nullptr && SDL_GamepadHasSensor(pGamepad, SDL_SENSOR_GYRO);
    }

    void useMotion(int gamepad, bool isUsed)
    {
        SDL_Gamepad* pGamepad = findGamepad(gamepad);
        for (const SDL_SensorType sensor : { SDL_SENSOR_GYRO, SDL_SENSOR_ACCEL })
        {
            if (pGamepad != nullptr && SDL_GamepadHasSensor(pGamepad, sensor) && !SDL_SetGamepadSensorEnabled(pGamepad, sensor, isUsed))
            {
                TraceLog(LOG_WARNING, "INPUT: a controller doesn't say how it's moved: %s", SDL_GetError());
            }
        }
    }

    PadMotion readMotion(int gamepad)
    {
        SDL_Gamepad* pGamepad = findGamepad(gamepad);
        const auto read = [pGamepad](SDL_SensorType sensor)
        {
            std::array<float, 3> values{};
            const bool isThere = pGamepad != nullptr && SDL_GamepadSensorEnabled(pGamepad, sensor) && SDL_GetGamepadSensorData(pGamepad, sensor, values.data(), (int)values.size());
            return isThere ? Vector3{ values[0], values[1], values[2] } : Vector3{};
        };
        return { read(SDL_SENSOR_GYRO), read(SDL_SENSOR_ACCEL) };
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

    void showKeyboard(bool isShown)
    {
        SDL_Window* pWindow = isTouchPrimary() ? GetMainSdlWindow() : nullptr; // On desktop typing is always on
        if (pWindow == nullptr)
        {
            return;
        }
        const bool hasWorked = isShown ? SDL_StartTextInput(pWindow) : SDL_StopTextInput(pWindow);
        if (!hasWorked)
        {
            TraceLog(LOG_WARNING, "SDL: %s", SDL_GetError());
        }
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

    bool openOutside(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const bool isOpened = SDL_OpenURL(path.c_str());
        if (!isOpened)
        {
            TraceLog(LOG_WARNING, "SYSTEM: %s can't be opened: %s", path.c_str(), SDL_GetError());
        }
        return isOpened;
    }

    void askForFiles(const std::string& label, const std::string& endings)
    {
        ChosenFiles& files = getChosenFiles();
        CORE_ASSERT(!label.empty());
        CORE_ASSERT(!endings.empty());
        {
            const std::lock_guard<std::mutex> lock(files.mutex);
            if (files.isOpen)
            {
                return; // One at a time
            }
            files.isOpen = true;
            files.label = label;
            files.endings = endings;
            files.filters[0] = { files.label.c_str(), files.endings.c_str() };
            files.filters[1] = { "All files", "*" };
        }
        SDL_ShowOpenFileDialog(noteChosen, nullptr, GetMainSdlWindow(), files.filters, 2, nullptr, true); // Which can answer before it returns
    }

    std::vector<std::string> takeChosenFiles()
    {
        ChosenFiles& files = getChosenFiles();
        const std::lock_guard<std::mutex> lock(files.mutex);
        const std::string problem = std::exchange(files.problem, {});
        if (!problem.empty())
        {
            TraceLog(LOG_WARNING, "SYSTEM: files can't be chosen here: %s", problem.c_str());
        }
        return std::exchange(files.paths, {});
    }

    void holdMouse(bool isHeld)
    {
        SDL_Window* pWindow = findHeldWindow(isHeld);
        if (isHeld)
        {
            SDL_GetMouseState(&heldPlace.x, &heldPlace.y);
        }
        else
        {
            SDL_WarpMouseInWindow(pWindow, heldPlace.x, heldPlace.y); // SDL shows it again where it counts it as being
        }
        if (CORE_ASSERT(pWindow != nullptr) && !SDL_SetWindowRelativeMouseMode(pWindow, isHeld))
        {
            TraceLog(LOG_WARNING, "INPUT: the mouse can't be held: %s", SDL_GetError());
        }
    }

    Vector2 readHeldMouse()
    {
        Vector2 moved{};
        SDL_GetRelativeMouseState(&moved.x, &moved.y);
        SDL_Window* pWindow = SDL_GetWindowFromID(heldWindow);
        if (pWindow != nullptr && SDL_GetWindowRelativeMouseMode(pWindow))
        {
            SDL_WarpMouseInWindow(pWindow, heldPlace.x, heldPlace.y); // It counts itself as moving on, even past other things
        }
        return moved;
    }

    bool askForText(const char*, std::string&)
    {
        return false;
    }
}
