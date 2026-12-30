#pragma once

#include <functional>
#include <string>
#include <vector>

#include <raylib.h>

#include "engine/Display.h"
#include "engine/InputSystem.h"
#include "engine/Touch.h"

// What the engine asks of the browser, or of SDL on desktop and Android. PlatformWeb.cpp and PlatformSdl.cpp each answer
// all of it, and only one of them is built, so nothing else needs to check which platform it's on.
namespace engine::platform
{
    // Hands the frame loop to the browser and never returns. On desktop it does nothing, leaving the loop to the caller.
    void giveLoopToBrowser(void (*pFrame)(void* pGame), void* pGame);

    // Runs one frame of the loop the browser was given, for when a headset decides when frames come
    void runFrame();

    // Settings raylib leaves alone, from just before and just after it opens the window
    void prepareWindow();
    void finishWindow();

    // The page's size in its own pixels, or the window's on desktop
    Vector2 pageSize();
    float pixelDensity();

    // As in Display.h. The order of the monitors stays the same while none is plugged in or out.
    [[nodiscard]] bool canFillScreen();
    WindowMode getWindowMode();
    void setWindowMode(WindowMode mode);
    std::vector<std::string> monitors();
    void moveToMonitor(int monitor);

    // What a shader needs at its top to compile here
    const char* shaderHeader();

    // Whether the graphics card can say how long it took, which only some browsers pass on
    [[nodiscard]] bool hasGpuTimer();
    // How often the screen changes, per second. Browsers don't say, so there it's the usual 60.
    int refreshRate();

    // To wherever this platform shows a program's log, with what kind of line it is in front
    void printLog(int level, const char* pLevel, const char* pText);

    // What the player's device is set to, such as "en-GB", with the one they like most first
    std::vector<std::string> languages();

    // Names the folder that a finished game writes to, before anything asks where that is
    void setGameName(const std::string& maker, const std::string& game);
    // Goes to the folder the program is in when the game's files are there and not here, as when a shortcut starts it
    void enterGameFolder();

    // Where the game can write files, ending in a slash: the player's own folder for it on desktop, or beside the program
    // while it's being made, and the app's own storage on Android
    const std::string& writableFolder();

    // Where other programs can leave files for it, ending in a slash. The same folder, unless the start of an Android app has
    // said otherwise.
    const std::string& sharedFolder();
    void setSharedFolder(const std::string& folder);

    [[nodiscard]] bool saveText(const std::string& name, const std::string& text);
    std::string loadText(const std::string& name);
    void removeText(const std::string& name);
    // Called as a phone puts the app away or a browser hides the page, after which either can end it without a word
    void setBeforeHide(std::function<void()> act);

    // Empty when the controller has no ID, as in the browser
    std::string gamepadGuid(int gamepad);
    [[nodiscard]] bool hasGamepadLayout(int gamepad);
    InputSystem::RawButtons rawButtons(int gamepad);
    InputSystem::RawAxes rawAxes(int gamepad);
    InputSystem::RawHats rawHats(int gamepad);
    // What tells how it's moved, which is off until it's to be used
    [[nodiscard]] bool hasMotion(int gamepad);
    void useMotion(int gamepad, bool isUsed);
    PadMotion readMotion(int gamepad);

    // Must come before the window opens, so raylib doesn't handle fingers as well
    void listenForFingers();
    [[nodiscard]] bool isTouchPrimary();
    // The one that comes up on a phone's screen, to type with
    void showKeyboard(bool isShown);

    // Each finger on the screen, placed from 0 to 1 across it.
    using FingerList = core::FixedVector<Touch::Contact, Touch::MAX_FINGERS>;
    FingerList readFingers();

    // Passes a mouse event on to raylib, such as "mousedown", with the position from 0 to 1 across the screen
    void sendMouse(const char* pType, Vector2 position);

    // With whatever program the computer has for it, or its browser
    [[nodiscard]] bool openOutside(const std::string& path);
    // Shows the computer's own window for choosing files, those with one of these endings, such as "png;wav", or any others
    void askForFiles(const std::string& label, const std::string& endings);
    // Those that were chosen there since this was last asked
    std::vector<std::string> takeChosenFiles();

    // Hides the mouse and keeps it where it is, while how far it's moved still counts
    void holdMouse(bool isHeld);
    // Since this was last asked, in the window's own units
    Vector2 readHeldMouse();

    // False when the player cancelled, or there's no browser to ask
    [[nodiscard]] bool askForText(const char* pPrompt, std::string& text);
}
