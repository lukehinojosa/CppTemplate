#include "editor/Builder.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <filesystem>

#include <core/Assert.h>

namespace editor
{
    Builder::Line Builder::read(const std::string& line)
    {
        constexpr std::array<const char*, 6> ERRORS = { ": error", ": fatal error", "CMake Error", "undefined reference", "ninja: error", "Error:" };
        Line result;
        int step = 0;
        int steps = 0;
        // NOLINTNEXTLINE(bugprone-unchecked-string-to-number-conversion): how many it found says whether they're there
        if (std::sscanf(line.c_str(), "[%d/%d]", &step, &steps) == 2 && step > 0 && steps >= step)
        {
            result.step = step;
            result.steps = steps;
            return result;
        }
        for (const char* pError : ERRORS)
        {
            if (line.find(pError) != std::string::npos)
            {
                result.level = engine::LogLevel::FAILURE;
                return result;
            }
        }
        if (line.find(": warning") != std::string::npos)
        {
            result.level = engine::LogLevel::WARNING;
        }
        CORE_ASSERT(result.step <= result.steps);
        CORE_ASSERT(result.level != engine::LogLevel::FAILURE);
        return result;
    }

    std::string Builder::shorten(std::string line, const std::string& folder)
    {
        CORE_ASSERT(!folder.empty());
        std::string windows = folder;
        std::replace(windows.begin(), windows.end(), '/', '\\');
        for (const std::string& start : { folder + "/", windows + "\\" })
        {
            std::size_t place = line.find(start);
            // Bounded: each one found is taken out
            while (place != std::string::npos)
            {
                line.erase(place, start.size());
                place = line.find(start, place);
            }
        }
        CORE_ASSERT(line.find(folder + "/") == std::string::npos);
        return line;
    }

    bool Builder::start(const Workplace& workplace, const Project& project)
    {
        CORE_ASSERT(!project.target.empty());
        if (!CORE_ASSERT(!isBuilding()) || workplace.cmake.empty())
        {
            return false;
        }
        mStep = 0;
        mSteps = 0;
        mNeedsEngine = false;
        mMistakes.clear();
        mFolder = workplace.folder;
        mEngineFile = std::filesystem::path(workplace.engine).filename().string();
        const std::vector<std::string> arguments = { workplace.cmake, "--build", workplace.buildFolder, "--target", project.target + "_game" };
        const bool isStarted = mProgram.start(arguments, workplace.variables);
        mState = isStarted ? State::BUILDING : State::IDLE;
        return isStarted;
    }

    Builder::State Builder::update(LogKeeper& log)
    {
        if (mState != State::BUILDING)
        {
            mState = State::IDLE;
            return mState;
        }
        for (const std::string& line : mProgram.readLines())
        {
            const Line about = read(line);
            if (about.steps > 0)
            {
                mStep = about.step;
                mSteps = about.steps;
            }
            const bool isFailure = about.level == engine::LogLevel::FAILURE;
            mNeedsEngine = mNeedsEngine || (isFailure && line.find("LNK1") != std::string::npos && line.find(mEngineFile) != std::string::npos);
            if (isFailure)
            {
                mMistakes.push_back(shorten(line, mFolder));
            }
            if (!line.empty())
            {
                log.onLine(about.level, ("BUILD: " + shorten(line, mFolder)).c_str());
            }
        }
        if (mProgram.isRunning())
        {
            return mState;
        }
        mState = mProgram.getExitCode() == 0 ? State::BUILT : State::FAILED;
        if (mState == State::FAILED && mNeedsEngine)
        {
            mMistakes.emplace_back("the engine itself has changed, and it's in use. Close the editor, build, and open it again.");
            log.onLine(engine::LogLevel::WARNING, ("BUILD: " + mMistakes.back()).c_str());
        }
        else if (mState == State::FAILED && mMistakes.empty())
        {
            mMistakes.emplace_back("CMake gave up without saying why; the Console has all it said");
        }
        CORE_ASSERT(!isBuilding());
        CORE_ASSERT(mMistakes.empty() || mState == State::FAILED);
        return mState;
    }

    std::string Builder::getProgress() const
    {
        CORE_ASSERT(mStep <= mSteps);
        return mSteps > 0 ? std::to_string(mStep) + " of " + std::to_string(mSteps) : std::string();
    }
}
