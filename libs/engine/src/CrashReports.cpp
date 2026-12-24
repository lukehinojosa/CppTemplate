#include "engine/CrashReports.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <system_error>
#include <utility>

#include <raylib.h>

#include "CrashNotes.h"
#include "Platform.h"
#include "core/Assert.h"
#include "core/Platform.h"
#include "engine/LogListener.h"
#include "engine/Storage.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MAX_REPORTS = 5; // Older ones are deleted

        // Browsers have nowhere for files, so there it's one report in the page's storage
        std::string getStoredName(const std::string& folder)
        {
            return folder + ".txt";
        }

        // What each kind of line starts with, as raylib has it
        const char* getLevelName(int level)
        {
            constexpr std::array<const char*, 7> NAMES = { "", "TRACE: ", "DEBUG: ", "INFO: ", "WARNING: ", "ERROR: ", "FATAL: " };
            const bool isKnown = CORE_ASSERT(level >= 0 && level < (int)NAMES.size());
            return NAMES[isKnown ? (std::size_t)level : 0];
        }

        std::atomic<LogListener*>& getListener()
        {
            static std::atomic<LogListener*> pListener = nullptr;
            return pListener;
        }

        LogLevel toLogLevel(int level)
        {
            CORE_ASSERT(level >= 0);
            return level >= LOG_ERROR ? LogLevel::FAILURE : level == LOG_WARNING ? LogLevel::WARNING : level == LOG_INFO ? LogLevel::INFO : LogLevel::DETAIL;
        }

        void keepLine(int level, const char* pFormat, va_list values)
        {
            std::array<char, 1024> line{};
            const int length = std::vsnprintf(line.data(), line.size(), pFormat, values);
            CORE_ASSERT(length >= 0);
            const char* pLevel = getLevelName(level);
            CORE_ASSERT(pLevel != nullptr);
            getCrashNotes().addLine(pLevel, line.data());
            platform::printLog(level, pLevel, line.data());
            if (LogListener* pListener = getListener().load())
            {
                pListener->onLine(toLogLevel(level), line.data());
            }
            if (level == LOG_FATAL && !core::IS_ANDROID)
            {
                std::exit(EXIT_FAILURE); // As raylib does, with nothing left to carry on with
            }
        }

        std::string getDate(const char* pFormat)
        {
            const std::time_t now = std::time(nullptr);
            const std::tm* pTime = std::localtime(&now);
            std::array<char, 64> text{};
            CORE_ASSERT(pFormat != nullptr);
            if (!CORE_ASSERT(pTime != nullptr) || std::strftime(text.data(), text.size(), pFormat, pTime) == 0)
            {
                return "unknown";
            }
            return text.data();
        }

        void put(std::array<char, 512>& to, const std::string& text)
        {
            CORE_ASSERT(text.size() < to.size());
            const std::size_t length = std::min(text.size(), to.size() - 1);
            std::copy_n(text.data(), length, to.begin());
            to[length] = '\0';
        }

        // Names in order, the oldest first
        std::vector<std::string> listReports(const std::string& folder)
        {
            std::vector<std::string> names;
            std::error_code error;
            std::filesystem::directory_iterator it(platform::writableFolder() + folder, error);
            // Bounded: by how many files there are
            while (!error && it != std::filesystem::directory_iterator())
            {
                if (it->path().extension() == ".txt")
                {
                    names.push_back(it->path().stem().string());
                }
                it.increment(error);
            }
            std::sort(names.begin(), names.end());
            CORE_ASSERT(std::is_sorted(names.begin(), names.end()));
            return names;
        }

        void removeReport(const std::string& folder, const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            const std::filesystem::path place = std::filesystem::path(platform::writableFolder() + folder) / name;
            for (const char* pEnd : { ".txt", ".dmp" })
            {
                std::error_code error; // Not every report has both
                std::filesystem::remove(std::filesystem::path(place).concat(pEnd), error);
            }
        }
    }

    void setLogListener(LogListener* pListener)
    {
        getListener().store(pListener);
    }

    void startCrashReports(const CrashSettings& settings)
    {
        CORE_ASSERT(!settings.folder.empty());
        getCrashNotes().begin(settings.title.c_str(), settings.version.c_str(), getDate("%Y-%m-%d %H:%M:%S").c_str());
        SetTraceLogCallback(keepLine);
        CrashPlace place;
        if (core::IS_WEB)
        {
            put(place.file, getStoredName(settings.folder));
            watchForCrashes(place);
            return;
        }
        std::vector<std::string> before = listReports(settings.folder);
        for (std::size_t i = 0; i + MAX_REPORTS <= before.size(); i++)
        {
            removeReport(settings.folder, before[i]);
        }
        const std::string folder = platform::writableFolder() + settings.folder;
        const std::string name = folder + "/crash_" + getDate("%Y-%m-%d_%H-%M-%S");
        put(place.folder, folder);
        put(place.file, name + ".txt");
        put(place.dump, name + ".dmp");
        watchForCrashes(place);
    }

    void noteForCrash(const std::string& name, const std::string& value)
    {
        getCrashNotes().setFact(name.c_str(), value.c_str());
    }

    std::vector<CrashReport> findCrashReports(const std::string& folder)
    {
        std::vector<CrashReport> reports;
        CORE_ASSERT(!folder.empty());
        if (core::IS_WEB)
        {
            const std::string text = loadText(getStoredName(folder));
            if (!text.empty())
            {
                reports.push_back({ getStoredName(folder), text });
            }
            return reports;
        }
        std::vector<std::string> names = listReports(folder);
        std::reverse(names.begin(), names.end());
        const std::string start = platform::writableFolder() + folder + "/";
        reports.reserve(names.size());
        for (const std::string& name : names)
        {
            CrashReport report = { name + ".txt", {} };
            report.text = readText(start + report.name);
            reports.push_back(std::move(report));
        }
        CORE_ASSERT(reports.size() == names.size());
        return reports;
    }

    void removeCrashReports(const std::string& folder)
    {
        CORE_ASSERT(!folder.empty());
        if (core::IS_WEB)
        {
            removeText(getStoredName(folder));
            return;
        }
        for (const std::string& name : listReports(folder))
        {
            removeReport(folder, name);
        }
        std::error_code error; // It stays if the player put something else in it
        std::filesystem::remove(platform::writableFolder() + folder, error);
    }

    void crashOnPurpose()
    {
        TraceLog(LOG_INFO, "CRASH: on purpose");
        std::abort();
    }
}
