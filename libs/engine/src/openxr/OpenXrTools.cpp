#include "OpenXrTools.h"

#include <algorithm>
#include <cstring>

#include <raylib.h>

#include <core/Assert.h>

namespace engine::openxr
{
    bool worked(XrResult result, const char* pWhat)
    {
        CORE_ASSERT(pWhat != nullptr);
        if (XR_SUCCEEDED(result))
        {
            return true;
        }
        TraceLog(LOG_WARNING, "HEADSET: %s failed with OpenXR error %d", pWhat, (int)result);
        return false;
    }

    XrPosef identityPose()
    {
        return { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } };
    }

    Pose toPose(const XrPosef& pose)
    {
        return { { pose.position.x, pose.position.y, pose.position.z },
                 { pose.orientation.x, pose.orientation.y, pose.orientation.z, pose.orientation.w } };
    }

    XrPosef toXrPose(const Pose& pose)
    {
        return { { pose.orientation.x, pose.orientation.y, pose.orientation.z, pose.orientation.w },
                 { pose.position.x, pose.position.y, pose.position.z } };
    }

    void copyName(char* pTo, std::size_t size, const char* pFrom)
    {
        if (!CORE_ASSERT(pTo != nullptr && pFrom != nullptr) || !CORE_ASSERT(size > 0))
        {
            return;
        }
        const std::size_t length = std::min(std::strlen(pFrom), size - 1);
        std::memcpy(pTo, pFrom, length);
        pTo[length] = '\0';
    }
}
