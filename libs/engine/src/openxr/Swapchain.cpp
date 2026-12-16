#include "Swapchain.h"

#include <algorithm>
#include <array>

#include <raylib.h>

#include <core/Assert.h>

#include "OpenXrTools.h"

namespace engine::openxr
{
    namespace
    {
        constexpr uint32_t MAX_FORMATS = 128;
        constexpr XrDuration MAX_WAIT = 1000000000; // A second, in OpenXR's units
    }

    // raylib's colours are ready for the screen already, which headsets only take to be so of this kind of picture
    int64_t chooseFormat(XrSession session)
    {
        std::array<int64_t, MAX_FORMATS> formats{};
        uint32_t count = 0;
        if (!worked(xrEnumerateSwapchainFormats(session, MAX_FORMATS, &count, formats.data()), "Listing kinds of picture"))
        {
            return 0;
        }
        CORE_ASSERT(count > 0);
        CORE_ASSERT(count <= MAX_FORMATS);
        const int64_t wanted = getSrgbFormat();
        const bool isThere = std::find(formats.begin(), formats.end(), wanted) != formats.end();
        if (!isThere)
        {
            TraceLog(LOG_WARNING, "HEADSET: it takes none of the kinds of picture we can draw");
        }
        return isThere ? wanted : 0;
    }

    XrSwapchainCreateInfo describePictures(int64_t format, uint32_t width, uint32_t height)
    {
        CORE_ASSERT(format != 0);
        CORE_ASSERT(width > 0 && height > 0);
        XrSwapchainCreateInfo info{};
        info.type = XR_TYPE_SWAPCHAIN_CREATE_INFO;
        info.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT | getPictureRules().extraUsage;
        info.format = format;
        info.sampleCount = 1;
        info.width = width;
        info.height = height;
        info.faceCount = 1;
        info.arraySize = 1;
        info.mipCount = 1;
        return info;
    }

    Swapchain::~Swapchain()
    {
        destroy();
    }

    bool Swapchain::create(XrSession session, const XrSwapchainCreateInfo& info)
    {
        CORE_ASSERT(mHandle == XR_NULL_HANDLE);
        CORE_ASSERT(session != XR_NULL_HANDLE);
        if (!worked(xrCreateSwapchain(session, &info, &mHandle), "Making the pictures for the headset"))
        {
            mHandle = XR_NULL_HANDLE;
            return false;
        }
        return worked(listTextures(mHandle, info, mTextures), "Getting the pictures for the headset");
    }

    void Swapchain::destroy()
    {
        CORE_ASSERT(mHandle != XR_NULL_HANDLE || mTextures.empty());
        if (mHandle != XR_NULL_HANDLE)
        {
            forgetTextures(mTextures);
            (void)worked(xrDestroySwapchain(mHandle), "Letting go of the pictures"); // They go with the session anyway
        }
        mHandle = XR_NULL_HANDLE;
        mTextures.clear();
        mCurrent = 0;
        mIsTaken = false;
        mIsReady = false;
    }

    bool Swapchain::take()
    {
        CORE_ASSERT(mHandle != XR_NULL_HANDLE);
        CORE_ASSERT(mIsTaken || !mIsReady);
        if (!mIsTaken)
        {
            XrSwapchainImageAcquireInfo acquireInfo{};
            acquireInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO;
            mIsTaken = worked(xrAcquireSwapchainImage(mHandle, &acquireInfo, &mCurrent), "Taking a picture to draw on");
        }
        if (!mIsTaken || mIsReady)
        {
            return mIsReady;
        }
        XrSwapchainImageWaitInfo waitInfo{};
        waitInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO;
        waitInfo.timeout = MAX_WAIT;
        const XrResult result = xrWaitSwapchainImage(mHandle, &waitInfo);
        if (result == XR_TIMEOUT_EXPIRED)
        {
            TraceLog(LOG_WARNING, "HEADSET: the next picture isn't free yet, so this frame is skipped");
            return false; // OpenXR counts this as a success
        }
        mIsReady = worked(result, "Waiting for a picture to draw on");
        return mIsReady;
    }

    void Swapchain::release()
    {
        CORE_ASSERT(mHandle != XR_NULL_HANDLE);
        CORE_ASSERT(mIsTaken && mIsReady);
        mIsTaken = false;
        mIsReady = false;
        finishDrawing(mTextures[mCurrent]);
        XrSwapchainImageReleaseInfo info{};
        info.type = XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO;
        (void)worked(xrReleaseSwapchainImage(mHandle, &info), "Handing over a picture"); // Ending the frame says if it's lost
    }
}
