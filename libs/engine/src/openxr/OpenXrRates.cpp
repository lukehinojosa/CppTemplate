#include "OpenXrRates.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <raylib.h>

#include <core/Assert.h>

#include "OpenXrTools.h"

namespace engine::openxr
{
    void OpenXrRates::start(XrInstance instance, XrSession session)
    {
        CORE_ASSERT(instance != XR_NULL_HANDLE && session != XR_NULL_HANDLE);
        *this = {};
        PFN_xrEnumerateDisplayRefreshRatesFB list = nullptr;
        if (XR_FAILED(findFunction(instance, "xrEnumerateDisplayRefreshRatesFB", list)) ||
            XR_FAILED(findFunction(instance, "xrRequestDisplayRefreshRateFB", mpRequest)))
        {
            return;
        }
        std::array<float, decltype(mRates)::capacity()> rates{};
        uint32_t count = 0;
        if (!worked(list(session, (uint32_t)rates.size(), &count, rates.data()), "Asking which frame rates there are"))
        {
            return;
        }
        for (uint32_t i = 0; i < count && i < rates.size(); i++)
        {
            TraceLog(LOG_INFO, "HEADSET: can run at %.0f Hz", (double)rates[i]);
            (void)mRates.push(rates[i]); // Has as much room as the list it's from
        }
        CORE_ASSERT(mRates.size() <= count);
    }

    float OpenXrRates::findFrom(float atLeast) const
    {
        CORE_ASSERT(atLeast >= 0.0f);
        float found = 0.0f;
        for (float rate : mRates)
        {
            if (rate >= atLeast && (found <= 0.0f || rate < found))
            {
                found = rate;
            }
        }
        CORE_ASSERT(found == 0.0f || found >= atLeast);
        return found;
    }

    float OpenXrRates::findNearest(float rate) const
    {
        CORE_ASSERT(rate > 0.0f);
        float nearest = 0.0f;
        for (float candidate : mRates)
        {
            if (nearest <= 0.0f || std::abs(candidate - rate) < std::abs(nearest - rate))
            {
                nearest = candidate;
            }
        }
        CORE_ASSERT(nearest >= 0.0f);
        return nearest;
    }

    void OpenXrRates::ask(XrSession session, float rate) const
    {
        if (mpRequest == nullptr || !CORE_ASSERT(session != XR_NULL_HANDLE) || !CORE_ASSERT(rate > 0.0f))
        {
            return;
        }
        (void)worked(mpRequest(session, rate), "Changing the frame rate"); // It keeps the one it has
    }
}
