#include "editor/GameLink.h"

#include <filesystem>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <remote/Answerer.h>

namespace editor
{
    core::Result<bool> GameLink::start(const Workplace& workplace, const Project& project, const remote::Door& door, bool isOnDevice)
    {
        using Outcome = core::Result<bool>;
        CORE_ASSERT(!isOn());
        CORE_ASSERT(!door.key.empty());
        if (isOnDevice && workplace.python.empty())
        {
            return Outcome::failure("Python wasn't found when the editor was built, which reaching a headset takes");
        }
        if (mProgram.isRunning())
        {
            return Outcome::failure("it's still letting go of the last game; try again in a moment");
        }
        const std::string beside = std::filesystem::path(workplace.gamesFolder).parent_path().generic_string();
        const std::string path = (isOnDevice ? workplace.folder + "/.editor/" : beside + "/") + remote::getDoorName(project.target);
        if (!remote::writeDoorFile(path, door))
        {
            return Outcome::failure("couldn't write " + path);
        }
        mPath = path;
        mDoor = door;
        mTarget = project.target;
        mPython = workplace.python;
        mTool = workplace.folder + "/tools/android.py";
        mIsOnDevice = isOnDevice;
        mSeconds = 0.0f;
        mTrouble.clear();
        mLastLine.clear();
        if (isOnDevice && !runTool("link"))
        {
            stop();
            return Outcome::failure("Python couldn't be started");
        }
        CORE_ASSERT(isOn());
        return true;
    }

    bool GameLink::runTool(const char* pWhat)
    {
        CORE_ASSERT(!mTarget.empty());
        CORE_ASSERT(!mProgram.isRunning());
        return mProgram.start({ mPython, "-u", mTool, pWhat, "--game", mTarget, "--door", mPath }, {});
    }

    void GameLink::update(float dt, LogKeeper& log)
    {
        CORE_ASSERT(dt >= 0.0f);
        const bool wasRunning = mProgram.isRunning();
        for (const std::string& line : mProgram.readLines())
        {
            if (!line.empty())
            {
                log.onLine(engine::LogLevel::INFO, line.c_str());
                mLastLine = line;
            }
        }
        if (!isOn() || mProgram.isRunning())
        {
            return;
        }
        if (wasRunning && mProgram.getExitCode() != 0)
        {
            mTrouble = mLastLine.empty() ? "the headset or phone couldn't be reached" : mLastLine;
        }
        mSeconds += dt;
        CORE_ASSERT(!mPath.empty());
    }

    void GameLink::stop()
    {
        if (!isOn())
        {
            return;
        }
        mProgram.stop();
        if (mIsOnDevice)
        {
            if (!runTool("unlink")) // It takes the file away as well
            {
                engine::logWarning("EDITOR: Python couldn't be started");
            }
        }
        else
        {
            remote::removeDoorFile(mPath, mDoor);
        }
        mPath.clear();
        CORE_ASSERT(!isOn());
    }
}
