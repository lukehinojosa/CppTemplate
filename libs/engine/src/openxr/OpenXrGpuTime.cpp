#include "OpenXrGpuTime.h"

#include <raylib.h>

#include <core/Assert.h>

#include "OpenXrTools.h"

namespace engine::openxr
{
    void OpenXrGpuTime::start(XrInstance instance, XrSession session)
    {
        CORE_ASSERT(instance != XR_NULL_HANDLE && session != XR_NULL_HANDLE);
        *this = {};
        PFN_xrSetPerformanceMetricsStateMETA turnOn = nullptr;
        PFN_xrQueryPerformanceMetricsCounterMETA read = nullptr;
        if (XR_FAILED(findFunction(instance, "xrSetPerformanceMetricsStateMETA", turnOn)) ||
            XR_FAILED(findFunction(instance, "xrQueryPerformanceMetricsCounterMETA", read)))
        {
            return;
        }
        XrPerformanceMetricsStateMETA state{};
        state.type = XR_TYPE_PERFORMANCE_METRICS_STATE_META;
        state.enabled = XR_TRUE;
        if (!worked(xrStringToPath(instance, "/perfmetrics_meta/app/gpu_frametime", &mCounter), "Naming the graphics card's time") ||
            !worked(turnOn(session, &state), "Asking to be told the graphics card's time"))
        {
            return;
        }
        TraceLog(LOG_INFO, "HEADSET: says how long the graphics card takes");
        mpRead = read;
        CORE_ASSERT(mCounter != XR_NULL_PATH);
    }

    bool OpenXrGpuTime::read(XrSession session, double& seconds)
    {
        CORE_ASSERT(session != XR_NULL_HANDLE);
        XrPerformanceMetricsCounterMETA counter{};
        counter.type = XR_TYPE_PERFORMANCE_METRICS_COUNTER_META;
        if (mpRead == nullptr || XR_FAILED(mpRead(session, mCounter, &counter)) ||
            (counter.counterFlags & XR_PERFORMANCE_METRICS_COUNTER_FLOAT_VALUE_VALID_BIT_META) == 0 ||
            counter.counterUnit != XR_PERFORMANCE_METRICS_COUNTER_UNIT_MILLISECONDS_META)
        {
            return false;
        }
        if (counter.floatValue <= 0.0f || counter.floatValue == mLatest)
        {
            return false;
        }
        mLatest = counter.floatValue;
        seconds = (double)mLatest / 1000.0;
        return true;
    }
}
