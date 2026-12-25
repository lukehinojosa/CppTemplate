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
        constexpr float SMALL = 0.75f; // For when the graphics card can't keep up
    }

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
        mSession = session.getSession();
        if (mAreTogether)
        {
            mFoveation.start(session.getInstance(), mSession);
        }
        const std::array<float, MOST_SIZES> scales = { SMALL, 1.0f, sharpest };
        mSizeCount = sharpest > 1.0f ? MOST_SIZES : MOST_SIZES - 1;
        const std::size_t total = mAreTogether ? mSizeCount : Headset::NUM_EYES;
        for (std::size_t i = 0; i < total; i++)
        {
            mEyes[i].highest = mAreTogether ? scales[i] : sharpest;
            if (!createEye(session.getSession(), format, sizes[mAreTogether ? 0 : i], mEyes[i]))
            {
                return false;
            }
        }
        TraceLog(LOG_INFO, "HEADSET: drawing up to %dx%d for each eye", mEyes[total - 1].width, mEyes[total - 1].height);
        return true;
    }

    bool EyeImages::createEye(XrSession session, int64_t format, const XrViewConfigurationView& size, Eye& eye)
    {
        CORE_ASSERT(eye.pictures.getHandle() == XR_NULL_HANDLE);
        CORE_ASSERT(size.recommendedImageRectWidth > 0 && size.recommendedImageRectHeight > 0);
        const uint32_t width = std::min((uint32_t)std::ceil((float)size.recommendedImageRectWidth * eye.highest), size.maxImageRectWidth);
        const uint32_t height = std::min((uint32_t)std::ceil((float)size.recommendedImageRectHeight * eye.highest), size.maxImageRectHeight);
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

    std::size_t EyeImages::findSize(float scale) const
    {
        CORE_ASSERT(scale > 0.0f);
        CORE_ASSERT(mSizeCount > 0 && mSizeCount <= mEyes.size());
        std::size_t size = 0;
        // Bounded: stops at the last size
        while (size + 1 < mSizeCount && mEyes[size].highest < scale - 0.001f)
        {
            size++;
        }
        return size;
    }

    bool EyeImages::openEye(Eye& eye, const EyeDetail& detail)
    {
        CORE_ASSERT(eye.width > 0 && eye.height > 0);
        CORE_ASSERT(detail.scale > 0.0f && detail.scale <= detail.highest);
        const float wide = (float)eye.width / eye.highest;
        const float high = (float)eye.height / eye.highest;
        const int mostWide = std::clamp((int)std::ceil(wide * detail.highest), 1, eye.width);
        const int mostHigh = std::clamp((int)std::ceil(high * detail.highest), 1, eye.height);
        if (mAreTogether ? !wrapTogether(eye, detail.samples)
                         : !eye.draw.fit(mostWide, mostHigh, detail.samples, graphics::Colors::SRGB))
        {
            return false;
        }
        if (!mAreTogether)
        {
            matchRows(eye.draw.getPart(mostWide, mostHigh).id);
        }
        eye.rows = mAreTogether ? eye.height : mostHigh;
        eye.part.extent.width = std::clamp((int)std::round(wide * detail.scale), 1, mostWide);
        eye.part.extent.height = std::clamp((int)std::round(high * detail.scale), 1, mostHigh);
        // In the middle, where foveation is sharpest, and as headsets on computers differ on which way up they count.
        // OpenGL ES can only copy a smoothed picture to the same place in another, so one that's copied is in the corner.
        const bool isInCorner = core::IS_ANDROID && !mAreTogether;
        eye.part.offset.x = isInCorner ? 0 : (eye.width - eye.part.extent.width) / 2;
        eye.part.offset.y = isInCorner ? 0 : (eye.height - eye.part.extent.height) / 2;
        if (eye.foveation != detail.foveation)
        {
            eye.foveation = detail.foveation; // Even if it fails, as trying again each frame wouldn't help
            mFoveation.set(mSession, eye.pictures.getHandle(), detail.foveation);
            useFoveation(eye.pictures.getTextures(), detail.foveation != Foveation::NONE);
        }
        return eye.pictures.take();
    }

    bool EyeImages::open(Targets& targets, const EyeDetail& detail, bool isFilling)
    {
        if (!CORE_ASSERT(!mAreOpen))
        {
            return false;
        }
        mSize = mAreTogether ? findSize(isFilling ? std::max(detail.scale, 1.0f) : detail.scale) : 0;
        for (Eye& eye : getUsed())
        {
            if (!openEye(eye, detail))
            {
                return false;
            }
        }
        for (std::size_t i = 0; i < targets.size(); i++)
        {
            const Eye& eye = getEye(i);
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

    Vector2 EyeImages::getUsualSize(std::size_t eye) const
    {
        CORE_ASSERT(eye < Headset::NUM_EYES);
        const Eye& used = getEye(eye);
        CORE_ASSERT(used.width > 0 && used.highest > 0.0f);
        return { std::round((float)used.width / used.highest), std::round((float)used.height / used.highest) };
    }

    int EyeImages::getRows(std::size_t eye) const
    {
        CORE_ASSERT(eye < Headset::NUM_EYES);
        CORE_ASSERT(getEye(eye).rows > 0);
        return getEye(eye).rows;
    }

    Rectangle EyeImages::getArea(std::size_t eye) const
    {
        CORE_ASSERT(mAreOpen);
        CORE_ASSERT(eye < Headset::NUM_EYES);
        const Eye& used = getEye(eye);
        const XrRect2Di& part = used.part;
        Rectangle area = { 0.0f, 0.0f, (float)part.extent.width, (float)part.extent.height };
        if (mAreTogether)
        {
            area.x = (float)part.offset.x;
            area.y = (float)(getPictureRules().startsAtTop ? part.offset.y : used.height - part.offset.y - part.extent.height);
        }
        return area;
    }

    Rectangle EyeImages::getPart() const
    {
        const Eye& used = getEye(0);
        const XrRect2Di& part = used.part;
        CORE_ASSERT(mAreTogether);
        CORE_ASSERT(used.width > 0 && used.height > 0);
        const float wide = (float)used.width;
        const float high = (float)used.height;
        return { (float)part.offset.x / wide, (float)part.offset.y / high, (float)part.extent.width / wide, (float)part.extent.height / high };
    }

    EyePictures EyeImages::finish()
    {
        if (!CORE_ASSERT(mAreOpen))
        {
            return {};
        }
        if (mAreTogether)
        {
            return {}; // Already in the headset's own pictures, and only headsets without a window draw this way
        }
        EyePictures pictures;
        for (std::size_t i = 0; i < pictures.size(); i++)
        {
            const Eye& eye = getEye(i);
            const XrRect2Di& part = eye.part;
            CORE_ASSERT(eye.pictures.getTextures().size() > eye.pictures.getCurrent());
            eye.draw.copyTo(eye.framebuffers[eye.pictures.getCurrent()], part.extent.width, part.extent.height, part.offset.x, part.offset.y);
            pictures[i] = { { eye.pictures.getTextures()[eye.pictures.getCurrent()], eye.width, eye.height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 },
                            { (float)part.offset.x, (float)part.offset.y, (float)part.extent.width, (float)part.extent.height },
                            getPictureRules().startsAtTop };
        }
        return pictures;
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
        CORE_ASSERT(eye < Headset::NUM_EYES);
        XrSwapchainSubImage image{};
        const Eye& used = getEye(eye);
        image.swapchain = used.pictures.getHandle();
        image.imageRect = used.part;
        image.imageArrayIndex = mAreTogether ? (uint32_t)eye : 0;
        return image;
    }
}
