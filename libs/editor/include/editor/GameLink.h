#pragma once

#include <string>

#include <core/Result.h>
#include <engine/ChildProgram.h>
#include <remote/Wire.h>

#include "LogKeeper.h"
#include "Projects.h"

namespace editor
{
    // Lets a game that runs by itself know where the editor listens: one on this computer by a file beside it, and one on a
    // headset or phone over its cable, which tools/android.py sees to.
    class GameLink
    {
    public:
        // Fails with the reason
        [[nodiscard]] core::Result<bool> start(const Workplace& workplace, const Project& project, const remote::Door& door, bool isOnDevice);
        // Once a frame
        void update(float dt, LogKeeper& log);
        // Takes back what it left, without waiting for that
        void stop();

        [[nodiscard]] bool isOn() const { return !mPath.empty(); }
        [[nodiscard]] bool isOnDevice() const { return mIsOnDevice; }
        // Since the game could have found it
        float getSeconds() const { return mSeconds; }
        // Why it can't, or empty
        const std::string& getTrouble() const { return mTrouble; }

    private:
        [[nodiscard]] bool runTool(const char* pWhat);

        engine::ChildProgram mProgram;
        std::string mPython;
        std::string mTool;
        std::string mTarget;
        std::string mPath; // Of the file, or empty while it's off
        remote::Door mDoor;
        std::string mLastLine;
        std::string mTrouble;
        float mSeconds = 0.0f;
        bool mIsOnDevice = false;
    };
}
