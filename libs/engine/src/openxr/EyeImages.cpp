#include "EyeImages.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include <core/Assert.h>
#include <core/Platform.h>

#include "../BothEyes.h"
#include "OpenXrTools.h"
#include "engine/Graphics.h"

namespace engine::openxr
{
    namespace
    {
        constexpr uint32_t MAX_FORMATS = 128;
        constexpr XrDuration MAX_WAIT = 1000000000; // A second, in OpenXR's units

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
    }

    EyeImages::~EyeImages()
    {
        CORE_ASSERT(IsWindowReady());
        for (Eye& eye : mEyes)
        {
            graphics::freeFramebuffers(eye.framebuffers.data(), eye.framebuffers.size());
            eye.draw.unload();
            bothEyes::freeDepth(eye.depth);
            CORE_ASSERT(eye.swapchain != XR_NULL_HANDLE || eye.textures.empty());
            if (eye.swapchain != XR_NULL_HANDLE)
            {
                (void)worked(xrDestroySwapchain(eye.swapchain), "Letting go of the pictures"); // They go with the session anyway
            }
        }
    }

    bool EyeImages::start(const OpenXrSession& session, float sharpest)
    {
        if (!CORE_ASSERT(session.getSession() != XR_NULL_HANDLE) || !CORE_ASSERT(sharpest >= 1.0f))
        {
            return false;
        }
        std::array<XrViewConfigurationView, Headset::NUM_EYES> sizes{};
        for (XrViewConfigurationView& size : sizes)
        {
            size.type = XR_TYPE_VIEW_CONFIGURATION_VIEW;
        }
        uint32_t count = 0;
        const int64_t format = chooseFormat(session.getSession());
        if (format == 0 || !worked(xrEnumerateViewConfigurationViews(session.getInstance(), session.getSystem(),
                                                                    XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, (uint32_t)sizes.size(),
                                                                    &count, sizes.data()),
                                   "Asking how large to draw"))
        {
            return false;
        }
        CORE_ASSERT(count == sizes.size());
        mAreTogether = bothEyes::isPossible();
        mSharpest = sharpest;
        const std::span<Eye> eyes = getUsed();
        for (std::size_t i = 0; i < eyes.size(); i++)
        {
            if (!createEye(session.getSession(), format, sizes[i], eyes[i]))
            {
                return false;
            }
        }
        TraceLog(LOG_INFO, "HEADSET: drawing up to %dx%d for each eye", mEyes[0].width, mEyes[0].height);
        return true;
    }

    bool EyeImages::createEye(XrSession session, int64_t format, const XrViewConfigurationView& size, Eye& eye) const
    {
        CORE_ASSERT(eye.swapchain == XR_NULL_HANDLE);
        CORE_ASSERT(size.recommendedImageRectWidth > 0 && size.recommendedImageRectHeight > 0);
        XrSwapchainCreateInfo info{};
        info.type = XR_TYPE_SWAPCHAIN_CREATE_INFO;
        info.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT;
        info.format = format;
        info.sampleCount = 1;
        info.width = std::min((uint32_t)std::ceil((float)size.recommendedImageRectWidth * mSharpest), size.maxImageRectWidth);
        info.height = std::min((uint32_t)std::ceil((float)size.recommendedImageRectHeight * mSharpest), size.maxImageRectHeight);
        info.faceCount = 1;
        info.arraySize = mAreTogether ? (uint32_t)Headset::NUM_EYES : 1;
        info.mipCount = 1;
        eye.width = (int)info.width;
        eye.height = (int)info.height;
        if (!worked(xrCreateSwapchain(session, &info, &eye.swapchain), "Making the pictures for the headset"))
        {
            eye.swapchain = XR_NULL_HANDLE;
            return false;
        }
        if (!worked(listTextures(eye.swapchain, eye.textures), "Getting the pictures for the headset"))
        {
            return false;
        }
        if (mAreTogether)
        {
            eye.depth = bothEyes::makeDepth({ eye.width, eye.height });
            return eye.depth != 0; // The framebuffers wait until it's known how smooth edges should be
        }
        return wrapTextures(eye);
    }

    bool EyeImages::wrapTextures(Eye& eye)
    {
        CORE_ASSERT(eye.framebuffers.empty());
        for (unsigned int texture : eye.textures)
        {
            const unsigned int framebuffer = graphics::wrapHeadsetTexture(texture);
            if (framebuffer == 0)
            {
                return false;
            }
            (void)eye.framebuffers.push(framebuffer); // Has as much room as the list of textures
        }
        CORE_ASSERT(eye.textures.size() == eye.framebuffers.size());
        return !eye.textures.empty();
    }

    bool EyeImages::wrapTogether(Eye& eye, int samples)
    {
        CORE_ASSERT(samples >= 1);
        if (eye.samples == samples)
        {
            return true;
        }
        graphics::freeFramebuffers(eye.framebuffers.data(), eye.framebuffers.size());
        eye.framebuffers.clear();
        eye.samples = 0;
        for (unsigned int texture : eye.textures)
        {
            const unsigned int framebuffer = bothEyes::wrapPictures(texture, eye.depth, samples);
            if (framebuffer == 0)
            {
                return false;
            }
            (void)eye.framebuffers.push(framebuffer); // Has as much room as the list of textures
        }
        eye.samples = samples;
        CORE_ASSERT(eye.textures.size() == eye.framebuffers.size());
        return true;
    }

    bool EyeImages::openEye(Eye& eye, const EyeDetail& detail) const
    {
        CORE_ASSERT(eye.width > 0 && eye.height > 0);
        CORE_ASSERT(detail.scale > 0.0f && detail.scale <= detail.highest && detail.highest <= mSharpest);
        const float wide = (float)eye.width / mSharpest;
        const float high = (float)eye.height / mSharpest;
        const int mostWide = std::clamp((int)std::ceil(wide * detail.highest), 1, eye.width);
        const int mostHigh = std::clamp((int)std::ceil(high * detail.highest), 1, eye.height);
        if (mAreTogether ? !wrapTogether(eye, detail.samples)
                         : !eye.draw.fit(mostWide, mostHigh, detail.samples, graphics::Colors::SRGB))
        {
            return false;
        }
        eye.part.extent.width = std::clamp((int)std::round(wide * detail.scale), 1, mostWide);
        eye.part.extent.height = std::clamp((int)std::round(high * detail.scale), 1, mostHigh);
        // In the middle, as headsets on computers differ on which way up they count. OpenGL ES can only copy a smoothed
        // picture to the same place in another, so there it's in the corner.
        eye.part.offset.x = core::IS_ANDROID ? 0 : (eye.width - eye.part.extent.width) / 2;
        eye.part.offset.y = core::IS_ANDROID ? 0 : (eye.height - eye.part.extent.height) / 2;
        return takePicture(eye);
    }

    bool EyeImages::takePicture(Eye& eye)
    {
        CORE_ASSERT(eye.swapchain != XR_NULL_HANDLE);
        CORE_ASSERT(eye.isTaken || !eye.isReady);
        if (!eye.isTaken)
        {
            XrSwapchainImageAcquireInfo acquireInfo{};
            acquireInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO;
            eye.isTaken = worked(xrAcquireSwapchainImage(eye.swapchain, &acquireInfo, &eye.current), "Taking a picture to draw on");
        }
        if (!eye.isTaken || eye.isReady)
        {
            return eye.isReady;
        }
        XrSwapchainImageWaitInfo waitInfo{};
        waitInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO;
        waitInfo.timeout = MAX_WAIT;
        const XrResult result = xrWaitSwapchainImage(eye.swapchain, &waitInfo);
        if (result == XR_TIMEOUT_EXPIRED)
        {
            TraceLog(LOG_WARNING, "HEADSET: the next picture isn't free yet, so this frame is skipped");
            return false; // OpenXR counts this as a success
        }
        eye.isReady = worked(result, "Waiting for a picture to draw on");
        return eye.isReady;
    }

    bool EyeImages::open(Targets& targets, const EyeDetail& detail)
    {
        if (!CORE_ASSERT(!mAreOpen))
        {
            return false;
        }
        for (Eye& eye : getUsed())
        {
            if (!openEye(eye, detail))
            {
                return false;
            }
        }
        for (std::size_t i = 0; i < mEyes.size(); i++)
        {
            const Eye& eye = mEyes[mAreTogether ? 0 : i];
            const XrExtent2Di& size = eye.part.extent;
            if (mAreTogether)
            {
                targets[i] = {};
                targets[i].id = eye.framebuffers[eye.current];
                targets[i].texture.width = size.width;
                targets[i].texture.height = size.height;
            }
            else
            {
                targets[i] = eye.draw.getPart(size.width, size.height);
            }
        }
        mAreOpen = true;
        CORE_ASSERT(targets[0].id != 0);
        return true;
    }

    EyePicture EyeImages::finish()
    {
        if (!CORE_ASSERT(mAreOpen))
        {
            return {};
        }
        if (mAreTogether)
        {
            return {}; // Already in the headset's own pictures, and only headsets without a window draw this way
        }
        for (const Eye& eye : mEyes)
        {
            const XrRect2Di& part = eye.part;
            eye.draw.copyTo(eye.framebuffers[eye.current], part.extent.width, part.extent.height, part.offset.x, part.offset.y);
        }
        const Eye& left = mEyes[0];
        CORE_ASSERT(left.textures.size() > left.current);
        return { { left.textures[left.current], left.width, left.height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 },
                 { (float)left.part.offset.x, (float)left.part.offset.y, (float)left.part.extent.width, (float)left.part.extent.height } };
    }

    void EyeImages::release()
    {
        if (!mAreOpen)
        {
            return;
        }
        rlDrawRenderBatchActive();
        mAreOpen = false;
        for (Eye& eye : getUsed())
        {
            CORE_ASSERT(eye.swapchain != XR_NULL_HANDLE);
            CORE_ASSERT(eye.isTaken && eye.isReady);
            eye.isTaken = false;
            eye.isReady = false;
            XrSwapchainImageReleaseInfo info{};
            info.type = XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO;
            (void)worked(xrReleaseSwapchainImage(eye.swapchain, &info), "Handing over a picture"); // Ending the frame says if it's lost
        }
    }

    XrSwapchainSubImage EyeImages::describe(std::size_t eye) const
    {
        CORE_ASSERT(eye < mEyes.size());
        XrSwapchainSubImage image{};
        const Eye& used = mEyes[mAreTogether ? 0 : eye];
        image.swapchain = used.swapchain;
        image.imageRect = used.part;
        image.imageArrayIndex = mAreTogether ? (uint32_t)eye : 0;
        return image;
    }
}
