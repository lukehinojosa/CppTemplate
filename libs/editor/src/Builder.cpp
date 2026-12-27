#include "editor/Builder.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <optional>
#include <string_view>
#include <utility>

#include <core/Assert.h>
#include <core/Numbers.h>

namespace editor
{
    Builder::Line Builder::read(const std::string& line)
    {
        constexpr std::array<const char*, 6> ERRORS = { ": error", ": fatal error", "CMake Error", "undefined reference", "ninja: error", "Error:" };
        Line result;
        // How far it is comes first, as in "[12/340] Building"
        const std::size_t end = line.starts_with('[') ? line.find(']') : std::string::npos;
        const std::optional<std::pair<int, int>> steps = end != std::string::npos ? core::readPair(std::string_view(line).substr(1, end - 1), '/') : std::nullopt;
        if (steps.has_value() && steps->first > 0 && steps->second >= steps->first)
        {
            result.step = steps->first;
            result.steps = steps->second;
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
        if (workplace.cmake.empty())
        {
            return false;
        }
        return start(workplace, { { workplace.cmake, "--build", workplace.buildFolder, "--target", project.target + "_game" } });
    }

    bool Builder::start(const Workplace& workplace, std::vector<Step> steps)
    {
        if (!CORE_ASSERT(!isBuilding()) || !CORE_ASSERT(!steps.empty()))
        {
            return false;
        }
        mNeedsEngine = false;
        mMistakes.clear();
        mFolder = workplace.folder;
        mEngineFile = std::filesystem::path(workplace.engine).filename().string();
        mVariables = workplace.variables;
        mSteps = std::move(steps);
        std::reverse(mSteps.begin(), mSteps.end());
        mState = startNext() ? State::BUILDING : State::IDLE;
        return mState == State::BUILDING;
    }

    bool Builder::startNext()
    {
        CORE_ASSERT(!mSteps.empty());
        const Step step = std::move(mSteps.back());
        mSteps.pop_back();
        mDone = 0;
        mInAll = 0;
        CORE_ASSERT(!step.empty());
        return mProgram.start(step, mVariables);
    }

    void Builder::stop()
    {
        mProgram.stop();
        mSteps.clear();
        mState = State::IDLE;
        CORE_ASSERT(!isBuilding());
    }

    void Builder::readLine(LogKeeper& log, const std::string& line)
    {
        const Line about = read(line);
        if (about.steps > 0)
        {
            mDone = about.step;
            mInAll = about.steps;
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
        CORE_ASSERT(mDone <= mInAll);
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
            readLine(log, line);
        }
        if (mProgram.isRunning())
        {
            return mState;
        }
        const bool isFine = mProgram.getExitCode() == 0;
        if (isFine && !mSteps.empty() && startNext())
        {
            return mState;
        }
        mState = isFine && mSteps.empty() ? State::BUILT : State::FAILED;
        mSteps.clear();
        mNeedsEngine = mNeedsEngine && mState == State::FAILED;
        if (mNeedsEngine)
        {
            mMistakes.emplace_back("the engine itself has changed, and the editor is using it. \"editor rebuild\" closes the editor, builds both and opens it again.");
            log.onLine(engine::LogLevel::WARNING, ("BUILD: " + mMistakes.back()).c_str());
        }
        else if (mState == State::FAILED && mMistakes.empty())
        {
            mMistakes.emplace_back("CMake gave up without saying why; the Console has all it said");
        }
        CORE_ASSERT(!isBuilding());
        return mState;
    }

    std::string Builder::getProgress() const
    {
        CORE_ASSERT(mDone <= mInAll);
        return mInAll > 0 ? std::to_string(mDone) + " of " + std::to_string(mInAll) : std::string();
    }
}
