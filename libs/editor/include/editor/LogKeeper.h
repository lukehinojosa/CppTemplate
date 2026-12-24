#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <mutex>
#include <string>
#include <vector>

#include <engine/LogListener.h>

namespace editor
{
    // The last few thousand lines of the log, for the Console
    class LogKeeper : public engine::LogListener
    {
    public:
        static constexpr std::size_t MOST_LINES = 5000; // Older ones are dropped
        static constexpr std::size_t LEVELS = 4;

        struct Line
        {
            engine::LogLevel level = engine::LogLevel::INFO;
            std::string text;
            std::string time; // Of day
        };

        // From any thread
        void onLine(engine::LogLevel level, const char* pText) override;

        // Once a frame, on the main thread, which is where everything below belongs too. Brings in what was said since,
        // and any failed checks, which don't go to the log themselves.
        void update();
        const std::deque<Line>& getLines() const { return mLines; }
        // How many were dropped from the front, so a line's number can stay the same
        std::int64_t getDropped() const { return mDropped; }
        int getCount(engine::LogLevel level) const { return mCounts[(std::size_t)level]; }
        // Changes whenever the lines do
        int getVersion() const { return mVersion; }
        void clear();

    private:
        void keep(Line line);

        std::mutex mMutex;
        std::vector<Line> mWaiting;
        std::deque<Line> mLines;
        std::array<int, LEVELS> mCounts{};
        std::int64_t mDropped = 0;
        int mFailedChecks = 0; // Seen so far
        int mVersion = 0;
    };
}
