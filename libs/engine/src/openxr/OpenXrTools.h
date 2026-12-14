#pragma once

#include <cstddef>

#include <openxr/openxr.h>

#include "engine/Headset.h"

// What the OpenXR files share. OpenXR's errors come from other people's software and from headsets being switched off,
// so they're logged and checked with a plain if.
namespace engine::openxr
{
    // False, with a line in the log, when a call failed
    [[nodiscard]] bool worked(XrResult result, const char* pWhat);

    XrPosef identityPose();
    Pose toPose(const XrPosef& pose);

    // Copies text into one of OpenXR's fixed size names, cutting it short if it has to
    void copyName(char* pTo, std::size_t size, const char* pFrom);
}
