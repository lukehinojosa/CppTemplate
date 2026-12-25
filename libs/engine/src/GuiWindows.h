#pragma once

#include <memory>

#include "engine/Texture.h"

namespace engine
{
    // Lets ImGui's windows be dragged out of the main one, each into a window of its own from the system, such as on another
    // monitor. Everything is still counted from the main window's corner. GuiWindowsSdl.cpp does it on a computer, and
    // GuiWindowsNone.cpp stands in for it elsewhere.
    class GuiWindows
    {
    public:
        GuiWindows();
        ~GuiWindows();
        GuiWindows(const GuiWindows&) = delete;
        GuiWindows& operator=(const GuiWindows&) = delete;

        // Once ImGui is set up. Where the system or the graphics can't, they stay inside.
        void start();
        // Before ImGui is shut down
        void stop();
        // Before ImGui's own, with how many pixels each of its units is
        void beginFrame(float scale);
        // Opens and closes windows for what ImGui now has, and draws what's in them. After ImGui's frame, and ahead of what's
        // in the main window.
        void draw();
        // Once the main window has been shown
        void show();

        // What's in the one ImGui calls this, or nothing if it isn't one of these
        Image read(unsigned int id) const;

    private:
        struct State;
        std::unique_ptr<State> mpState;
    };
}
