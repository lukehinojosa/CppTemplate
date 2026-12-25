#include "engine/GpuTimer.h"

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"
#include "engine/Graphics.h"

namespace engine
{
    void GpuTimer::load()
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(!mIsLoaded);
        if (!graphics::hasTimers())
        {
            TraceLog(LOG_INFO, "GPU TIMER: not available here");
            return;
        }
        mIsLoaded = graphics::makeTimers(mQueries.data(), mQueries.size());
    }

    void GpuTimer::unload()
    {
        CORE_ASSERT(!mIsTiming);
        if (mIsLoaded)
        {
            CORE_ASSERT(IsWindowReady());
            graphics::freeTimers(mQueries.data(), mQueries.size());
        }
        *this = {};
    }

    void GpuTimer::begin()
    {
        if (!CORE_ASSERT(!mIsTiming) || !mIsLoaded || mStarted - mRead >= NUM_QUERIES)
        {
            return;
        }
        CORE_ASSERT(mStarted >= mRead);
        rlDrawRenderBatchActive();
        graphics::beginTimer(mQueries[mStarted % NUM_QUERIES]);
        mIsTiming = true;
    }

    void GpuTimer::end(bool isHere)
    {
        if (!mIsTiming)
        {
            return;
        }
        CORE_ASSERT(mIsLoaded);
        CORE_ASSERT(mStarted - mRead < NUM_QUERIES);
        rlDrawRenderBatchActive();
        graphics::endTimer(isHere);
        mStarted++;
        mIsTiming = false;
    }

    bool GpuTimer::read(double& seconds, std::span<double> parts)
    {
        CORE_ASSERT(mRead <= mStarted);
        if (!mIsLoaded || mRead == mStarted || !graphics::readTimer(mQueries[mRead % NUM_QUERIES], seconds, parts))
        {
            return false;
        }
        mRead++;
        CORE_ASSERT(seconds >= 0.0);
        return true;
    }
}
