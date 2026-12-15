#include "OpenXrFoveation.h"

#include <raylib.h>

#include <core/Assert.h>

#include "OpenXrTools.h"

namespace engine::openxr
{
    namespace
    {
        XrFoveationLevelFB toLevel(Foveation level)
        {
            switch (level)
            {
            case Foveation::LOW:
                return XR_FOVEATION_LEVEL_LOW_FB;
            case Foveation::MEDIUM:
                return XR_FOVEATION_LEVEL_MEDIUM_FB;
            case Foveation::HIGH:
                return XR_FOVEATION_LEVEL_HIGH_FB;
            case Foveation::NONE:
                break;
            }
            return XR_FOVEATION_LEVEL_NONE_FB;
        }
    }

    void OpenXrFoveation::start(XrInstance instance, XrSession session)
    {
        CORE_ASSERT(instance != XR_NULL_HANDLE && session != XR_NULL_HANDLE);
        *this = {};
        PFN_xrUpdateSwapchainFB update = nullptr;
        if (XR_FAILED(findFunction(instance, "xrCreateFoveationProfileFB", mpCreate)) ||
            XR_FAILED(findFunction(instance, "xrDestroyFoveationProfileFB", mpDestroy)) ||
            XR_FAILED(findFunction(instance, "xrUpdateSwapchainFB", update)))
        {
            return;
        }
        mpUpdate = update;
        TraceLog(LOG_INFO, "HEADSET: can draw less finely towards the edges");
        CORE_ASSERT(mLevel == Foveation::NONE);
    }

    void OpenXrFoveation::prepare(XrSwapchainCreateInfo& info)
    {
        CORE_ASSERT(isAvailable());
        CORE_ASSERT(info.next == nullptr);
        mReady.type = XR_TYPE_SWAPCHAIN_CREATE_INFO_FOVEATION_FB;
        mReady.flags = XR_SWAPCHAIN_CREATE_FOVEATION_SCALED_BIN_BIT_FB;
        info.next = &mReady;
    }

    void OpenXrFoveation::set(XrSession session, XrSwapchain pictures, Foveation level)
    {
        if (!isAvailable() || level == mLevel || !CORE_ASSERT(pictures != XR_NULL_HANDLE))
        {
            return;
        }
        mLevel = level; // Even if it fails, as trying again each frame wouldn't help
        XrFoveationLevelProfileCreateInfoFB wanted{};
        wanted.type = XR_TYPE_FOVEATION_LEVEL_PROFILE_CREATE_INFO_FB;
        wanted.level = toLevel(level);
        wanted.dynamic = XR_FOVEATION_DYNAMIC_DISABLED_FB;
        XrFoveationProfileCreateInfoFB info{};
        info.type = XR_TYPE_FOVEATION_PROFILE_CREATE_INFO_FB;
        info.next = &wanted;
        XrFoveationProfileFB profile = XR_NULL_HANDLE;
        if (!worked(mpCreate(session, &info, &profile), "Choosing how finely to draw the edges"))
        {
            return;
        }
        CORE_ASSERT(profile != XR_NULL_HANDLE);
        XrSwapchainStateFoveationFB state{};
        state.type = XR_TYPE_SWAPCHAIN_STATE_FOVEATION_FB;
        state.profile = profile;
        (void)worked(mpUpdate(pictures, reinterpret_cast<const XrSwapchainStateBaseHeaderFB*>(&state)), "Drawing the edges less finely");
        (void)worked(mpDestroy(profile), "Letting go of how finely to draw"); // The pictures keep what it said
    }
}
