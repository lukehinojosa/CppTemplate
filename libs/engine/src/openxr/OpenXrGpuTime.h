#pragma once

#include <openxr/openxr.h>

namespace engine::openxr
{
    // How long the graphics card took over a frame, from headsets whose software says so
    class OpenXrGpuTime
    {
    public:
        // Finds nothing when the headset doesn't say
        void start(XrInstance instance, XrSession session);

        [[nodiscard]] bool isAvailable() const { return mpRead != nullptr; }
        // False until there's something new, which is about once a second
        [[nodiscard]] bool read(XrSession session, double& seconds);

    private:
        PFN_xrQueryPerformanceMetricsCounterMETA mpRead = nullptr;
        XrPath mCounter = XR_NULL_PATH;
        float mLatest = 0.0f;
    };
}
