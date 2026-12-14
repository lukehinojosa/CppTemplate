#pragma once

#include <array>
#include <cstdio>
#include <string>

#include <core/FixedVector.h>

namespace engine
{
    // Times each part of every frame and writes slow frames, with where their time went, to a log file
    class FrameProfiler
    {
    public:
        static constexpr int MAX_LAPS = 10;

        FrameProfiler() = default;
        ~FrameProfiler();
        FrameProfiler(const FrameProfiler&) = delete;
        FrameProfiler& operator=(const FrameProfiler&) = delete;

        // Starts a log at this path, replacing any old one; nothing is recorded until this is called
        void start(const std::string& path, double fixedHz);
        void stop();
        [[nodiscard]] bool isRunning() const { return mpLog != nullptr; }

        void beginFrame();

        // Ends the current section, naming it; sections run back to back from beginFrame
        void lap(const char* pName);

        // A slice of an earlier section worth showing on its own, such as one system inside input
        void note(const char* pName, double seconds);

        void endFrame(int fixedSteps, const std::string& scene);

    private:
        struct Section
        {
            const char* pName = "";
            double seconds = 0.0;
        };

        struct Totals
        {
            const char* pName = "";
            double sum = 0.0;
            double max = 0.0;
        };

        // Adds this frame's laps to the totals, and returns how long they took together
        double addLapsToTotals();
        Totals* totalsFor(const char* pName);
        void writeSlowFrame(double now, double frameTime, double tracked, int fixedSteps, const std::string& scene);
        void writeSummary(double now);
        void clearSummary(double now);
        double expectedInterval() const;

        std::FILE* mpLog = nullptr;
        double mFrameStart = 0.0;
        double mLastEnd = -1.0;
        double mLapStart = 0.0;
        std::array<Section, MAX_LAPS> mLaps{};
        int mLapCount = 0;
        std::array<Section, 4> mNotes{};
        int mNoteCount = 0;
        bool mWroteLastFrame = false;
        double mRefreshHz = 60.0;

        double mSummaryStart = 0.0;
        int mFrames = 0;
        int mSlowFrames = 0;
        double mIntervalSum = 0.0;
        double mIntervalMax = 0.0;
        std::array<int, 4> mStepCounts{};
        core::FixedVector<Totals, MAX_LAPS * 2> mTotals;
    };
}
