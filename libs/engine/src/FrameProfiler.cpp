#include "engine/FrameProfiler.h"

#include <algorithm>
#include <cstring>

#include <raylib.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        const double kSummaryInterval = 10.0;
        const double kSlowFactor = 1.5;
    }

    FrameProfiler::~FrameProfiler()
    {
        // The window is gone by now, so there's no time to write a summary with
        if (mpLog != nullptr)
        {
            std::fclose(mpLog);
        }
    }

    void FrameProfiler::start(const std::string& path, double fixedHz)
    {
        if (!CORE_ASSERT(!path.empty()))
        {
            return;
        }

        CORE_ASSERT(fixedHz > 0.0);
        stop();
        mpLog = std::fopen(path.c_str(), "w");
        if (mpLog == nullptr)
        {
            return;
        }
        const int refresh = GetMonitorRefreshRate(GetCurrentMonitor());
        mRefreshHz = refresh > 0 ? refresh : 60.0;
        std::fprintf(mpLog, "Frame profile\n  monitor %d Hz, window %dx%d, fixed steps at %g Hz\n", refresh, GetScreenWidth(),
                     GetScreenHeight(), fixedHz);
        std::fprintf(mpLog,
                     "  A frame is listed when it took over %.1f ms. Times are in ms. 'present' includes waiting for vsync, so a big "
                     "present with little else\n"
                     "  points at the driver or Windows; big numbers elsewhere point at the game.\n\n",
                     expectedInterval() * kSlowFactor * 1000.0);
        std::fflush(mpLog);
        mLastEnd = -1.0;
        clearSummary(GetTime());
    }

    void FrameProfiler::stop()
    {
        if (mpLog == nullptr)
        {
            return;
        }
        writeSummary(GetTime());
        std::fclose(mpLog);
        mpLog = nullptr;
    }

    double FrameProfiler::expectedInterval() const
    {
        return 1.0 / mRefreshHz;
    }

    void FrameProfiler::beginFrame()
    {
        CORE_ASSERT(mLastEnd <= GetTime());
        double now = GetTime();
        mFrameStart = mLastEnd >= 0.0 ? mLastEnd : now;
        mLapStart = mFrameStart;
        mLapCount = 0;
        mNoteCount = 0;
        lap("between"); // Since the last frame ended: the window loop and this profiler's own log writes
    }

    void FrameProfiler::lap(const char* pName)
    {
        if (!CORE_ASSERT(pName != nullptr))
        {
            return;
        }
        double now = GetTime();
        if (mLapCount < MAX_LAPS)
        {
            mLaps[mLapCount] = { pName, now - mLapStart };
            ++mLapCount;
        }
        mLapStart = now;
    }

    void FrameProfiler::note(const char* pName, double seconds)
    {
        if (!CORE_ASSERT(pName != nullptr) || !CORE_ASSERT(seconds >= 0.0))
        {
            return;
        }
        if (mNoteCount < (int)mNotes.size())
        {
            mNotes[mNoteCount] = { pName, seconds };
            ++mNoteCount;
        }
    }

    FrameProfiler::Totals* FrameProfiler::totalsFor(const char* pName)
    {
        if (!CORE_ASSERT(pName != nullptr))
        {
            return nullptr;
        }
        for (Totals& totals : mTotals)
        {
            if (std::strcmp(totals.pName, pName) == 0)
            {
                return &totals;
            }
        }
        return !mTotals.isFull() && mTotals.push({ pName, 0.0, 0.0 }) ? mTotals.end() - 1 : nullptr;
    }

    double FrameProfiler::addLapsToTotals()
    {
        CORE_ASSERT(mLapCount >= 0);
        CORE_ASSERT(mLapCount <= MAX_LAPS);
        double tracked = 0.0;
        for (int i = 0; i < mLapCount; i++)
        {
            const Section& section = mLaps[i];
            tracked += section.seconds;
            Totals* pTotals = totalsFor(section.pName);
            if (pTotals == nullptr)
            {
                continue;
            }
            pTotals->sum += section.seconds;
            pTotals->max = std::max(pTotals->max, section.seconds);
        }
        return tracked;
    }

    void FrameProfiler::endFrame(int fixedSteps, const std::string& scene)
    {
        if (!CORE_ASSERT(mLapCount <= MAX_LAPS))
        {
            return;
        }
        if (mpLog == nullptr || !CORE_ASSERT(fixedSteps >= 0))
        {
            return;
        }
        const double tracked = addLapsToTotals();
        const double now = GetTime();
        const double frameTime = now - mFrameStart;
        ++mFrames;
        mIntervalSum += frameTime;
        mIntervalMax = std::max(mIntervalMax, frameTime);
        ++mStepCounts[std::min(fixedSteps, 3)];

        const bool isSlow = frameTime > expectedInterval() * kSlowFactor;
        if (isSlow)
        {
            writeSlowFrame(now, frameTime, tracked, fixedSteps, scene);
        }
        CORE_ASSERT(mSlowFrames <= mFrames);
        const bool isSummaryDue = now - mSummaryStart >= kSummaryInterval;
        if (isSummaryDue)
        {
            writeSummary(now);
        }
        mWroteLastFrame = isSlow || isSummaryDue;
        if (mWroteLastFrame)
        {
            std::fflush(mpLog);
        }
        mLastEnd = GetTime();
    }

    void FrameProfiler::writeSlowFrame(double now, double frameTime, double tracked, int fixedSteps, const std::string& scene)
    {
        if (!CORE_ASSERT(frameTime >= 0.0) || !CORE_ASSERT(fixedSteps >= 0))
        {
            return;
        }
        if (!CORE_ASSERT(mpLog != nullptr) || !CORE_ASSERT(mNoteCount <= (int)mNotes.size()))
        {
            return;
        }
        ++mSlowFrames;
        std::fprintf(mpLog, "%8.2fs  %-14s %6.1f  steps %d |", now, scene.c_str(), frameTime * 1000.0, fixedSteps);
        for (int i = 0; i < mLapCount; i++)
        {
            std::fprintf(mpLog, "  %s %.1f", mLaps[i].pName, mLaps[i].seconds * 1000.0);
        }
        std::fprintf(mpLog, "  untracked %.1f", (frameTime - tracked) * 1000.0);
        for (int i = 0; i < mNoteCount; i++)
        {
            std::fprintf(mpLog, " | %s %.1f", mNotes[i].pName, mNotes[i].seconds * 1000.0);
        }
        std::fputs(mWroteLastFrame ? " | log written just before\n" : "\n", mpLog);
    }

    void FrameProfiler::writeSummary(double now)
    {
        CORE_ASSERT(now >= mSummaryStart);
        CORE_ASSERT(mSlowFrames <= mFrames);
        if (mFrames == 0 || !CORE_ASSERT(mpLog != nullptr))
        {
            return;
        }
        std::fprintf(mpLog,
                     "%8.2fs  -- %d frames, %.1f fps, average %.2f ms, worst %.1f ms, %d slow. Steps per frame 0:%d 1:%d 2:%d 3+:%d\n", now,
                     mFrames, mFrames / std::max(now - mSummaryStart, 0.001), mIntervalSum / mFrames * 1000.0, mIntervalMax * 1000.0,
                     mSlowFrames, mStepCounts[0], mStepCounts[1], mStepCounts[2], mStepCounts[3]);
        std::fputs("     --", mpLog);
        for (const Totals& totals : mTotals)
        {
            std::fprintf(mpLog, "  %s avg %.2f max %.1f", totals.pName, totals.sum / mFrames * 1000.0, totals.max * 1000.0);
        }
        std::fputs("\n", mpLog);
        clearSummary(now);
    }

    void FrameProfiler::clearSummary(double now)
    {
        mSummaryStart = now;
        mFrames = 0;
        mSlowFrames = 0;
        mIntervalSum = 0.0;
        mIntervalMax = 0.0;
        mStepCounts = {};
        mTotals.clear();
    }
}
