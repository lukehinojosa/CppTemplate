#pragma once

#include <string>
#include <vector>

namespace engine
{
    // How the game takes up the screen. Games usually leave this to the player: see setting::WINDOW_MODE.
    enum class WindowMode
    {
        WINDOW,
        BORDERLESS, // All of the screen, and quick to switch away from
        FULLSCREEN // All of it, with the screen given over to the game, which can be a little smoother
    };

    // False where it can't change, such as on a phone, or in a browser that doesn't let pages fill the screen
    [[nodiscard]] bool canFillScreen();
    WindowMode getWindowMode();
    // Browsers have only one way to fill the screen, and only do it just after a click or a key
    void setWindowMode(WindowMode mode);

    // By name, with the main one first. Empty in browsers and on phones.
    std::vector<std::string> getMonitors();
    // Moves the window to the middle of one, numbered as in that list
    void moveToMonitor(int monitor);

    enum class Pointer
    {
        MOUSE,
        FINGER // Bigger, so fingers can hit things
    };

    // The window size the GUI is laid out for. Other sizes scale the whole GUI to take up the same share of the screen.
    constexpr float UI_WIDTH = 1280.0f;
    constexpr float UI_HEIGHT = 720.0f;

    // The same on phones, where everything is bigger on the screen so fingers can hit it
    constexpr float TOUCH_UI_WIDTH = 960.0f;
    constexpr float TOUCH_UI_HEIGHT = 540.0f;

    // Screen pixels per GUI unit. ImGui works in GUI units throughout; raylib's mouse and screen size are in pixels.
    float uiScale();

    // The same for a screen of a given size, limited by whichever way it's tighter
    float uiScaleFor(int width, int height, Pointer pointer = Pointer::MOUSE);

    // Canvas pixels per browser pixel: above 1 on phones and other dense screens, up to 3 so huge ones don't cost too
    // much to fill. Always 1 on desktop.
    float pixelDensity();
}
