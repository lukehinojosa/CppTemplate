#include "editor/LogKeeper.h"

#include <algorithm>
#include <array>
#include <ctime>
#include <string_view>
#include <utility>

#include <core/Assert.h>
#include <core/Threads.h>

namespace editor
{
    namespace
    {
        // How raylib starts its lines about each file and mesh, which would bury what the game says
        constexpr std::array<std::string_view, 16> CHATTER = { "    >", "VAO: ", "FBO: ", "FILEIO: ", "TEXTURE: ", "IMAGE: ", "MODEL: ", "MESH: ", "MATERIAL: ", "WAVE: ", "SOUND: ", "STREAM: ", "SHADER: ", "FONT: ", "Supported raylib", "Platform backend" };

        bool isChatter(std::string_view text)
        {
            const auto startsIt = [text](std::string_view start) { return text.substr(0, start.size()) == start; };
            return std::any_of(CHATTER.begin(), CHATTER.end(), startsIt);
        }

        std::string getTimeOfDay()
        {
            const std::time_t now = std::time(nullptr);
            const std::tm* pTime = std::localtime(&now);
            std::array<char, 16> text{};
            if (!CORE_ASSERT(pTime != nullptr) || !CORE_ASSERT(std::strftime(text.data(), text.size(), "%H:%M:%S", pTime) > 0))
            {
                return {};
            }
            return text.data();
        }
    }

    void LogKeeper::onLine(engine::LogLevel level, const char* pText)
    {
        CORE_ASSERT((std::size_t)level < LEVELS);
        const std::lock_guard<std::mutex> lock(mMutex);
        if (CORE_ASSERT(pText != nullptr) && mWaiting.size() < MOST_LINES)
        {
            const bool isDetail = level == engine::LogLevel::INFO && isChatter(pText);
            mWaiting.push_back({ isDetail ? engine::LogLevel::DETAIL : level, pText, getTimeOfDay() });
        }
    }

    void LogKeeper::update()
    {
        CORE_ASSERT(core::isMainThread());
        std::vector<Line> waiting;
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            waiting.swap(mWaiting);
        }
        for (Line& line : waiting)
        {
            keep(std::move(line));
        }
        const int failed = core::getNumFailedAsserts();
        for (int i = mFailedChecks; i < std::min(failed, core::MAX_KEPT_ASSERTS); i++)
        {
            const core::FailedAssert check = core::getFailedAssert(i);
            keep({ engine::LogLevel::FAILURE, std::string("Check failed: ") + check.pCondition + "\n" + check.pFile + ":" + std::to_string(check.line), getTimeOfDay() });
        }
        if (failed > core::MAX_KEPT_ASSERTS && mFailedChecks <= core::MAX_KEPT_ASSERTS)
        {
            keep({ engine::LogLevel::FAILURE, "More checks failed than are kept, so the rest aren't listed", getTimeOfDay() });
        }
        mFailedChecks = failed;
        CORE_ASSERT(mLines.size() <= MOST_LINES);
    }

    void LogKeeper::keep(Line line)
    {
        CORE_ASSERT((std::size_t)line.level < LEVELS);
        mCounts[(std::size_t)line.level]++;
        mLines.push_back(std::move(line));
        if (mLines.size() > MOST_LINES)
        {
            mCounts[(std::size_t)mLines.front().level]--;
            mLines.pop_front();
            mDropped++;
        }
        mVersion++;
        CORE_ASSERT(mLines.size() <= MOST_LINES);
    }

    void LogKeeper::clear()
    {
        mDropped += (std::int64_t)mLines.size();
        mLines.clear();
        mCounts = {};
        mVersion++;
    }
}
