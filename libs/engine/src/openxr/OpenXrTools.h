#pragma once

#include <cstddef>

#include <openxr/openxr.h>

#include <core/Assert.h>

#include "engine/Headset.h"

// What the OpenXR files share. OpenXR's errors come from other people's software and from headsets being switched off,
// so they're logged and checked with a plain if.
namespace engine::openxr
{
    // False, with a line in the log, when a call failed
    [[nodiscard]] bool worked(XrResult result, const char* pWhat);

    // Functions that extensions add aren't exported by the loader, so they're looked up
    template <typename Function>
    XrResult findFunction(XrInstance instance, const char* pName, Function& function)
    {
        CORE_ASSERT(pName != nullptr);
        PFN_xrVoidFunction pFound = nullptr;
        const XrResult result = xrGetInstanceProcAddr(instance, pName, &pFound);
        function = reinterpret_cast<Function>(pFound);
        return XR_SUCCEEDED(result) && pFound == nullptr ? XR_ERROR_FUNCTION_UNSUPPORTED : result;
    }

    XrPosef identityPose();
    Pose toPose(const XrPosef& pose);
    XrPosef toXrPose(const Pose& pose);

    // Copies text into one of OpenXR's fixed size names, cutting it short if it has to
    void copyName(char* pTo, std::size_t size, const char* pFrom);
}
