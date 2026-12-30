#include "Platform.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <utility>

#include <raylib.h>

#include <emscripten/em_js.h>
#include <emscripten/emscripten.h>
#include <emscripten/html5.h>
#include <emscripten/html5_webgl.h>

#include <core/Assert.h>

EM_JS(int, jsViewportWidth, (), {
    return window.innerWidth;
});

EM_JS(int, jsViewportHeight, (), {
    return window.innerHeight;
});

EM_JS(double, jsPixelDensity, (), {
    return Math.min(Math.max(window.devicePixelRatio || 1, 1), 3);
});

// Named by the page's folder, since every game on one host shares the same storage
EM_JS(char*, jsLoadText, (const char* pName), {
    var text = "";
    try {
        text = window.localStorage.getItem(location.pathname.slice(0, location.pathname.lastIndexOf("/") + 1) + UTF8ToString(pName)) || "";
    } catch (e) {
    }
    return stringToNewUTF8(text);
});

EM_JS(int, jsSaveText, (const char* pName, const char* pText), {
    try {
        window.localStorage.setItem(location.pathname.slice(0, location.pathname.lastIndexOf("/") + 1) + UTF8ToString(pName), UTF8ToString(pText));
    } catch (e) {
        return 0;
    }
    return 1;
});

EM_JS(char*, jsLanguages, (), {
    return stringToNewUTF8((navigator.languages || [navigator.language || ""]).join(","));
});

EM_JS(void, jsRemoveText, (const char* pName), {
    try {
        window.localStorage.removeItem(location.pathname.slice(0, location.pathname.lastIndexOf("/") + 1) + UTF8ToString(pName));
    } catch (e) {
    }
});

// Captured before GLFW and raylib, which would take a second finger for the right mouse button. A finger that has
// lifted stays in the list until it's been read, so a quick tap between two frames isn't missed.
EM_JS(void, jsListenForTouch, (), {
    var canvas = Module['canvas'];
    var fingers = Module['fingers'] = [];
    var nextId = 0;
    var handle = function(event) {
        event.preventDefault();
        event.stopImmediatePropagation();
        for (var i = 0; i < event.changedTouches.length; i++) {
            var changed = event.changedTouches[i];
            var finger = fingers.find(function(f) { return !f.lifted && f.browserId === changed.identifier; });
            if (event.type === 'touchstart' && !finger) {
                finger = { browserId: changed.identifier, id: nextId++, lifted: false };
                fingers.push(finger);
            }
            if (finger) {
                finger.x = changed.clientX;
                finger.y = changed.clientY;
                finger.lifted = event.type === 'touchend' || event.type === 'touchcancel';
            }
        }
    };
    ['touchstart', 'touchmove', 'touchend', 'touchcancel'].forEach(function(type) {
        canvas.addEventListener(type, handle, { capture: true, passive: false });
    });
});

EM_JS(int, jsCanFillScreen, (), {
    return document.fullscreenEnabled ? 1 : 0;
});

EM_JS(int, jsFillsScreen, (), {
    return document.fullscreenElement ? 1 : 0;
});

// Refused unless the player has just done something, which changes nothing
EM_JS(void, jsFillScreen, (int isFilling), {
    var done = isFilling ? document.documentElement.requestFullscreen() : document.exitFullscreen();
    done.catch(function (reason) { console.warn("Couldn't change how the page fills the screen: " + reason); });
});

EM_JS(int, jsTouchIsPrimary, (), {
    return window.matchMedia('(pointer: coarse)').matches ? 1 : 0;
});

EM_JS(int, jsReadFingers, (float* pOut, int limit), {
    var fingers = Module['fingers'];
    var box = Module['canvas'].getBoundingClientRect();
    var count = Math.min(fingers.length, limit);
    for (var i = 0; i < count; i++) {
        HEAPF32[(pOut >> 2) + i * 3] = fingers[i].id;
        HEAPF32[(pOut >> 2) + i * 3 + 1] = (fingers[i].x - box.left) / box.width;
        HEAPF32[(pOut >> 2) + i * 3 + 2] = (fingers[i].y - box.top) / box.height;
    }
    Module['fingers'] = fingers;
    for (var i = fingers.length - 1; i >= 0; i--) {
        if (fingers[i].lifted) {
            fingers.splice(i, 1);
        }
    }
    return count;
});

EM_JS(void, jsMouse, (const char* pType, float x, float y), {
    var canvas = Module['canvas'];
    var box = canvas.getBoundingClientRect();
    canvas.dispatchEvent(new MouseEvent(UTF8ToString(pType), {
        bubbles: true, cancelable: true, button: 0, clientX: box.left + x * box.width, clientY: box.top + y * box.height
    }));
});

EM_JS(int, jsAskForText, (const char* pPrompt, const char* pCurrent, char* pOut, int size), {
    var answer = window.prompt(UTF8ToString(pPrompt), UTF8ToString(pCurrent));
    if (answer === null) {
        return 0;
    }
    stringToUTF8(answer, pOut, size);
    return 1;
});

EM_JS_DEPS(enginePlatform, "$UTF8ToString,$stringToUTF8,$stringToNewUTF8");

namespace engine::platform
{
    namespace
    {
        struct Loop
        {
            void (*pFrame)(void* pGame) = nullptr;
            void* pGame = nullptr;
        };
        Loop gLoop;

        std::function<void()>& getBeforeHide()
        {
            static std::function<void()> beforeHide;
            return beforeHide;
        }

        EM_BOOL onVisibility(int, const EmscriptenVisibilityChangeEvent* pEvent, void*)
        {
            if (CORE_ASSERT(pEvent != nullptr) && pEvent->hidden && getBeforeHide() != nullptr)
            {
                getBeforeHide()();
            }
            return EM_FALSE;
        }
    }

    void giveLoopToBrowser(void (*pFrame)(void* pGame), void* pGame)
    {
        if (!CORE_ASSERT(pFrame != nullptr) || !CORE_ASSERT(pGame != nullptr))
        {
            return;
        }
        gLoop = { pFrame, pGame };
        emscripten_set_main_loop_arg(pFrame, pGame, 0, true);
    }

    void prepareWindow()
    {
    }

    void finishWindow()
    {
    }

    void runFrame()
    {
        if (CORE_ASSERT(gLoop.pFrame != nullptr))
        {
            gLoop.pFrame(gLoop.pGame);
        }
    }

    Vector2 pageSize()
    {
        return { (float)jsViewportWidth(), (float)jsViewportHeight() };
    }

    float pixelDensity()
    {
        return (float)jsPixelDensity();
    }

    const char* shaderHeader()
    {
        return "#version 300 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\n"
               "precision highp sampler2DShadow;\n";
    }

    bool canFillScreen()
    {
        return jsCanFillScreen() != 0;
    }

    WindowMode getWindowMode()
    {
        return jsFillsScreen() != 0 ? WindowMode::BORDERLESS : WindowMode::WINDOW;
    }

    void setWindowMode(WindowMode mode)
    {
        if (canFillScreen())
        {
            jsFillScreen(mode != WindowMode::WINDOW ? 1 : 0);
        }
    }

    std::vector<std::string> monitors()
    {
        return {};
    }

    void moveToMonitor(int)
    {
    }

    void setGameName(const std::string&, const std::string&)
    {
    }

    void enterGameFolder()
    {
    }

    void showKeyboard(bool)
    {
    }

    const std::string& writableFolder()
    {
        static const std::string FOLDER = "/"; // In memory, gone when the page closes; saveText() keeps things
        return FOLDER;
    }

    const std::string& sharedFolder()
    {
        return writableFolder();
    }

    void setSharedFolder(const std::string& folder)
    {
        CORE_ASSERT(!folder.empty()); // There's no other in a browser
    }

    bool saveText(const std::string& name, const std::string& text)
    {
        return jsSaveText(name.c_str(), text.c_str()) != 0;
    }

    std::string loadText(const std::string& name)
    {
        const std::unique_ptr<char, decltype(&std::free)> pText(jsLoadText(name.c_str()), &std::free);
        return CORE_ASSERT(pText != nullptr) ? std::string(pText.get()) : std::string();
    }

    void setBeforeHide(std::function<void()> act)
    {
        const EMSCRIPTEN_RESULT result = emscripten_set_visibilitychange_callback(nullptr, EM_FALSE, act != nullptr ? onVisibility : nullptr);
        CORE_ASSERT(result == EMSCRIPTEN_RESULT_SUCCESS);
        getBeforeHide() = std::move(act);
    }

    void removeText(const std::string& name)
    {
        jsRemoveText(name.c_str());
    }

    std::string gamepadGuid(int)
    {
        return {};
    }

    bool hasGamepadLayout(int gamepad)
    {
        return IsGamepadAvailable(gamepad);
    }

    InputSystem::RawButtons rawButtons(int)
    {
        return {};
    }

    InputSystem::RawAxes rawAxes(int)
    {
        return {};
    }

    InputSystem::RawHats rawHats(int)
    {
        return {};
    }

    // Browsers don't say
    bool hasMotion(int)
    {
        return false;
    }

    void useMotion(int, bool) {}

    PadMotion readMotion(int)
    {
        return {};
    }

    void printLog(int, const char* pLevel, const char* pText)
    {
        CORE_ASSERT(pLevel != nullptr && pText != nullptr);
        std::printf("%s%s\n", pLevel, pText);
    }

    std::vector<std::string> languages()
    {
        std::vector<std::string> codes;
        char* pList = jsLanguages();
        const std::string list = pList != nullptr ? pList : "";
        std::free(pList);
        std::size_t start = 0;
        // Bounded: each time moves past another comma
        while (start < list.size())
        {
            const std::size_t end = std::min(list.find(',', start), list.size());
            CORE_ASSERT(end >= start);
            codes.push_back(list.substr(start, end - start));
            start = end + 1;
        }
        CORE_ASSERT(codes.size() <= list.size());
        return codes;
    }

    void listenForFingers()
    {
        jsListenForTouch();
    }

    bool hasGpuTimer()
    {
        return emscripten_webgl_enable_extension(emscripten_webgl_get_current_context(), "EXT_disjoint_timer_query_webgl2");
    }

    int refreshRate()
    {
        return 60;
    }

    bool isTouchPrimary()
    {
        return jsTouchIsPrimary() != 0;
    }

    FingerList readFingers()
    {
        constexpr int LIMIT = Touch::MAX_FINGERS;
        float values[LIMIT * 3] = {};
        const int count = jsReadFingers(values, LIMIT);
        FingerList fingers;
        if (!CORE_ASSERT(count >= 0) || !CORE_ASSERT(count <= LIMIT))
        {
            return fingers;
        }
        for (int i = 0; i < count && !fingers.isFull(); i++)
        {
            CORE_ASSERT(fingers.push({ (int)values[i * 3], { values[i * 3 + 1], values[i * 3 + 2] } }));
        }
        return fingers;
    }

    void sendMouse(const char* pType, Vector2 position)
    {
        if (!CORE_ASSERT(pType != nullptr))
        {
            return;
        }
        jsMouse(pType, position.x, position.y);
    }

    bool openOutside(const std::string&)
    {
        return false; // Only for tools as well
    }

    void askForFiles(const std::string&, const std::string&) {} // The same

    std::vector<std::string> takeChosenFiles()
    {
        return {};
    }

    void holdMouse(bool) {} // Only for tools, which don't run in browsers

    Vector2 readHeldMouse()
    {
        return {};
    }

    bool askForText(const char* pPrompt, std::string& text)
    {
        char answer[256] = {};
        if (!CORE_ASSERT(pPrompt != nullptr) || jsAskForText(pPrompt, text.c_str(), answer, sizeof(answer)) == 0)
        {
            return false;
        }
        text = answer;
        return true;
    }
}
