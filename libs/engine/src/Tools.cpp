#include "engine/Tools.h"

#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstdio>

#include <raylib.h>

#include <core/Assert.h>

#include "Platform.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MAX_TEXT = 4096; // Longer text is cut short

        std::string formatList(const char* pFormat, va_list values)
        {
            if (!CORE_ASSERT(pFormat != nullptr))
            {
                return {};
            }
            std::array<char, MAX_TEXT> text{};
            const int length = std::vsnprintf(text.data(), text.size(), pFormat, values);
            if (!CORE_ASSERT(length >= 0))
            {
                return {};
            }
            return { text.data(), std::min((std::size_t)length, text.size() - 1) };
        }
    }

    int randomInt(int lowest, int highest)
    {
        CORE_ASSERT(lowest <= highest);
        return GetRandomValue(lowest, highest);
    }

    void setRandomSeed(unsigned int seed)
    {
        SetRandomSeed(seed);
    }

    std::string format(const char* pFormat, ...)
    {
        va_list values{};
        va_start(values, pFormat);
        std::string text = formatList(pFormat, values);
        va_end(values);
        return text;
    }

    void logInfo(const char* pFormat, ...)
    {
        va_list values{};
        va_start(values, pFormat);
        TraceLog(LOG_INFO, "%s", formatList(pFormat, values).c_str());
        va_end(values);
    }

    void logWarning(const char* pFormat, ...)
    {
        va_list values{};
        va_start(values, pFormat);
        TraceLog(LOG_WARNING, "%s", formatList(pFormat, values).c_str());
        va_end(values);
    }

    bool isWindowOpen()
    {
        return IsWindowReady();
    }

    int getWindowWidth()
    {
        return GetScreenWidth();
    }

    int getWindowHeight()
    {
        return GetScreenHeight();
    }

    int getFps()
    {
        return GetFPS();
    }

    double getTime()
    {
        return GetTime();
    }

    std::string getWritableFolder()
    {
        return platform::writableFolder();
    }
}
