#pragma once

namespace engine
{
    enum class LogLevel
    {
        DETAIL,
        INFO,
        WARNING,
        FAILURE
    };

    // Hears every line that goes to the log, as the editor's console does. Lines can come from any thread.
    class LogListener
    {
    public:
        virtual ~LogListener() = default;
        virtual void onLine(LogLevel level, const char* pText) = 0;
    };

    // One at a time, or null for none. It's called once crash reports have started; see CrashReports.h.
    void setLogListener(LogListener* pListener);
}
