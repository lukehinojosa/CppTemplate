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
    EyeImages::~EyeImages()
    {
        CORE_ASSERT(IsWindowReady());
        for (Eye& eye : mEyes)
        {
            graphics::freeFramebuffers(eye.framebuffers.data(), eye.framebuffers.size());
            eye.draw.unload();
            bothEyes::freeDepth(eye.depth);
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
        mSession = session.getSession();
        if (mAreTogether)
        {
            mFoveation.start(session.getInstance(), mSession);
        }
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

    bool EyeImages::createEye(XrSession session, int64_t format, const XrViewConfigurationView& size, Eye& eye)
    {
        CORE_ASSERT(eye.pictures.getHandle() == XR_NULL_HANDLE);
        CORE_ASSERT(size.recommendedImageRectWidth > 0 && size.recommendedImageRectHeight > 0);
        const uint32_t width = std::min((uint32_t)std::ceil((float)size.recommendedImageRectWidth * mSharpest), size.maxImageRectWidth);
        const uint32_t height = std::min((uint32_t)std::ceil((float)size.recommendedImageRectHeight * mSharpest), size.maxImageRectHeight);
        XrSwapchainCreateInfo info = describePictures(format, width, height);
        info.arraySize = mAreTogether ? (uint32_t)Headset::NUM_EYES : 1;
        if (mFoveation.isAvailable())
        {
            mFoveation.prepare(info);
        }
        eye.width = (int)info.width;
        eye.height = (int)info.height;
        if (!eye.pictures.create(session, info))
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
        for (unsigned int texture : eye.pictures.getTextures())
        {
            const unsigned int framebuffer = graphics::wrapHeadsetTexture(texture);
            if (framebuffer == 0)
            {
                return false;
            }
            (void)eye.framebuffers.push(framebuffer); // Has as much room as the list of textures
        }
        CORE_ASSERT(eye.pictures.getTextures().size() == eye.framebuffers.size());
        return !eye.pictures.getTextures().empty();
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
        for (unsigned int texture : eye.pictures.getTextures())
        {
            const unsigned int framebuffer = bothEyes::wrapPictures(texture, eye.depth, samples);
            if (framebuffer == 0)
            {
                return false;
            }
            (void)eye.framebuffers.push(framebuffer); // Has as much room as the list of textures
        }
        eye.samples = samples;
        CORE_ASSERT(eye.pictures.getTextures().size() == eye.framebuffers.size());
        return true;
    }

    bool EyeImages::openEye(Eye& eye, const EyeDetail& detail)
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
        // In the middle, where foveation is sharpest, and as headsets on computers differ on which way up they count.
        // OpenGL ES can only copy a smoothed picture to the same place in another, so one that's copied is in the corner.
        const bool isInCorner = core::IS_ANDROID && !mAreTogether;
        eye.part.offset.x = isInCorner ? 0 : (eye.width - eye.part.extent.width) / 2;
        eye.part.offset.y = isInCorner ? 0 : (eye.height - eye.part.extent.height) / 2;
        mFoveation.set(mSession, eye.pictures.getHandle(), detail.foveation);
        return eye.pictures.take();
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
                targets[i].id = eye.framebuffers[eye.pictures.getCurrent()];
                targets[i].texture.width = eye.width;
                targets[i].texture.height = eye.height;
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

    Rectangle EyeImages::getArea(std::size_t eye) const
    {
        CORE_ASSERT(mAreOpen);
        CORE_ASSERT(eye < mEyes.size());
        const Eye& used = mEyes[mAreTogether ? 0 : eye];
        const XrRect2Di& part = used.part;
        Rectangle area = { 0.0f, 0.0f, (float)part.extent.width, (float)part.extent.height };
        if (mAreTogether)
        {
            area.x = (float)part.offset.x;
            area.y = (float)(used.height - part.offset.y - part.extent.height);
        }
        return area;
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
            eye.draw.copyTo(eye.framebuffers[eye.pictures.getCurrent()], part.extent.width, part.extent.height, part.offset.x, part.offset.y);
        }
        const Eye& left = mEyes[0];
        CORE_ASSERT(left.pictures.getTextures().size() > left.pictures.getCurrent());
        return { { left.pictures.getTextures()[left.pictures.getCurrent()], left.width, left.height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 },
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
            eye.pictures.release();
        }
    }

    XrSwapchainSubImage EyeImages::describe(std::size_t eye) const
    {
        CORE_ASSERT(eye < mEyes.size());
        XrSwapchainSubImage image{};
        const Eye& used = mEyes[mAreTogether ? 0 : eye];
        image.swapchain = used.pictures.getHandle();
        image.imageRect = used.part;
        image.imageArrayIndex = mAreTogether ? (uint32_t)eye : 0;
        return image;
    }
}
