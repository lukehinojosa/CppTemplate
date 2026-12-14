#include "engine/GpuTimer.h"

#include <OpenGl.h>
#include <raylib.h>
#include <rlgl.h>

#include "Platform.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr GLenum TIME_ELAPSED = 0x88BF; // Missing from the browser's header, where it's an extension
        constexpr double SECONDS_PER_TICK = 1e-9;
    }

    void GpuTimer::load()
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(!mIsLoaded);
        if (!platform::hasGpuTimer())
        {
            TraceLog(LOG_INFO, "GPU TIMER: not available here, so the resolution stays as it's set");
            return;
        }
        glGenQueries((GLsizei)mQueries.size(), mQueries.data());
        mIsLoaded = mQueries[0] != 0;
    }

    void GpuTimer::unload()
    {
        CORE_ASSERT(!mIsTiming);
        if (mIsLoaded)
        {
            CORE_ASSERT(IsWindowReady());
            glDeleteQueries((GLsizei)mQueries.size(), mQueries.data());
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
        glBeginQuery(TIME_ELAPSED, mQueries[mStarted % NUM_QUERIES]);
        mIsTiming = true;
    }

    void GpuTimer::end()
    {
        if (!mIsTiming)
        {
            return;
        }
        CORE_ASSERT(mIsLoaded);
        CORE_ASSERT(mStarted - mRead < NUM_QUERIES);
        rlDrawRenderBatchActive();
        glEndQuery(TIME_ELAPSED);
        mStarted++;
        mIsTiming = false;
    }

    bool GpuTimer::read(double& seconds)
    {
        CORE_ASSERT(mRead <= mStarted);
        if (!mIsLoaded || mRead == mStarted)
        {
            return false;
        }
        const GLuint query = mQueries[mRead % NUM_QUERIES];
        GLuint isReady = 0;
        glGetQueryObjectuiv(query, GL_QUERY_RESULT_AVAILABLE, &isReady);
        if (isReady == 0)
        {
            return false;
        }
        GLuint ticks = 0;
        glGetQueryObjectuiv(query, GL_QUERY_RESULT, &ticks);
        mRead++;
        seconds = (double)ticks * SECONDS_PER_TICK;
        CORE_ASSERT(seconds >= 0.0);
        return true;
    }
}
