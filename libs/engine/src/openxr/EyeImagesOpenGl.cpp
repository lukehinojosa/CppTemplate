#include "EyeImages.h"

#include <algorithm>
#include <cmath>

#define XR_USE_GRAPHICS_API_OPENGL
#include <openxr/openxr_platform.h>

#include <OpenGl.h>
#include <rlgl.h>

#include <core/Assert.h>

#include "OpenXrTools.h"

namespace engine::openxr
{
    namespace
    {
        constexpr uint32_t MAX_FORMATS = 128;
        constexpr XrDuration MAX_WAIT = 1000000000; // A second, in OpenXR's units
        // From EXT_texture_sRGB_decode, which raylib's header leaves out
        constexpr GLenum TEXTURE_SRGB_DECODE = 0x8A48;
        constexpr GLint SKIP_DECODE = 0x8A4A;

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
            const bool isThere = std::find(formats.begin(), formats.end(), (int64_t)GL_SRGB8_ALPHA8) != formats.end();
            if (!isThere)
            {
                TraceLog(LOG_WARNING, "HEADSET: it takes none of the kinds of picture we can draw");
            }
            return isThere ? (int64_t)GL_SRGB8_ALPHA8 : 0;
        }
    }

    EyeImages::~EyeImages()
    {
        CORE_ASSERT(IsWindowReady());
        for (Eye& eye : mEyes)
        {
            glDeleteFramebuffers((GLsizei)eye.framebuffers.size(), eye.framebuffers.data());
            eye.draw.unload();
            CORE_ASSERT(eye.swapchain != XR_NULL_HANDLE || eye.textures.empty());
            if (eye.swapchain != XR_NULL_HANDLE)
            {
                (void)worked(xrDestroySwapchain(eye.swapchain), "Letting go of the pictures"); // They go with the session anyway
            }
        }
    }

    bool EyeImages::start(const OpenXrSession& session)
    {
        if (!CORE_ASSERT(session.getSession() != XR_NULL_HANDLE))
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
        for (std::size_t i = 0; i < mEyes.size(); i++)
        {
            if (!createEye(session.getSession(), format, sizes[i], mEyes[i]))
            {
                return false;
            }
        }
        TraceLog(LOG_INFO, "HEADSET: drawing %dx%d for each eye", mEyes[0].width, mEyes[0].height);
        return true;
    }

    bool EyeImages::createEye(XrSession session, int64_t format, const XrViewConfigurationView& size, Eye& eye)
    {
        CORE_ASSERT(eye.swapchain == XR_NULL_HANDLE);
        CORE_ASSERT(size.recommendedImageRectWidth > 0 && size.recommendedImageRectHeight > 0);
        XrSwapchainCreateInfo info{};
        info.type = XR_TYPE_SWAPCHAIN_CREATE_INFO;
        info.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT;
        info.format = format;
        info.sampleCount = 1;
        info.width = size.recommendedImageRectWidth;
        info.height = size.recommendedImageRectHeight;
        info.faceCount = 1;
        info.arraySize = 1;
        info.mipCount = 1;
        eye.width = (int)info.width;
        eye.height = (int)info.height;
        if (!worked(xrCreateSwapchain(session, &info, &eye.swapchain), "Making the pictures for the headset"))
        {
            eye.swapchain = XR_NULL_HANDLE;
            return false;
        }
        return wrapTextures(eye);
    }

    bool EyeImages::wrapTextures(Eye& eye)
    {
        CORE_ASSERT(eye.textures.empty());
        std::array<XrSwapchainImageOpenGLKHR, MAX_IMAGES> images{};
        for (XrSwapchainImageOpenGLKHR& image : images)
        {
            image.type = XR_TYPE_SWAPCHAIN_IMAGE_OPENGL_KHR;
        }
        uint32_t count = 0;
        if (!worked(xrEnumerateSwapchainImages(eye.swapchain, (uint32_t)images.size(), &count,
                                               reinterpret_cast<XrSwapchainImageBaseHeader*>(images.data())),
                    "Getting the pictures for the headset"))
        {
            return false;
        }
        bool isComplete = count > 0;
        for (uint32_t i = 0; i < count && i < images.size(); i++)
        {
            unsigned int framebuffer = 0;
            glGenFramebuffers(1, &framebuffer);
            glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, images[i].image, 0);
            isComplete = isComplete && glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
            // Drawn in the window as it is, rather than converted to the kind of colours lighting is worked out in
            glBindTexture(GL_TEXTURE_2D, images[i].image);
            glTexParameteri(GL_TEXTURE_2D, TEXTURE_SRGB_DECODE, SKIP_DECODE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            (void)eye.textures.push(images[i].image); // Both hold as many as were asked for
            (void)eye.framebuffers.push(framebuffer);
        }
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        CORE_ASSERT(eye.textures.size() == eye.framebuffers.size());
        return isComplete;
    }

    bool EyeImages::openEye(Eye& eye, const EyeDetail& detail)
    {
        CORE_ASSERT(eye.width > 0 && eye.height > 0);
        CORE_ASSERT(detail.scale > 0.0f && detail.scale <= detail.highest && detail.highest <= 1.0f);
        const int mostWide = std::max(1, (int)std::ceil((float)eye.width * detail.highest));
        const int mostHigh = std::max(1, (int)std::ceil((float)eye.height * detail.highest));
        if (!eye.draw.fit(mostWide, mostHigh, detail.samples, DrawTarget::Colors::SRGB))
        {
            return false;
        }
        eye.part.extent.width = std::clamp((int)std::round((float)eye.width * detail.scale), 1, mostWide);
        eye.part.extent.height = std::clamp((int)std::round((float)eye.height * detail.scale), 1, mostHigh);
        eye.part.offset.x = (eye.width - eye.part.extent.width) / 2;
        eye.part.offset.y = (eye.height - eye.part.extent.height) / 2;

        XrSwapchainImageAcquireInfo acquireInfo{};
        acquireInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO;
        XrSwapchainImageWaitInfo waitInfo{};
        waitInfo.type = XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO;
        waitInfo.timeout = MAX_WAIT;
        return worked(xrAcquireSwapchainImage(eye.swapchain, &acquireInfo, &eye.current), "Taking a picture to draw on") &&
               worked(xrWaitSwapchainImage(eye.swapchain, &waitInfo), "Waiting for a picture to draw on");
    }

    bool EyeImages::open(Targets& targets, const EyeDetail& detail)
    {
        if (!CORE_ASSERT(!mAreOpen))
        {
            return false;
        }
        for (std::size_t i = 0; i < mEyes.size(); i++)
        {
            Eye& eye = mEyes[i];
            if (!openEye(eye, detail))
            {
                return false;
            }
            targets[i] = eye.draw.getPart(eye.part.extent.width, eye.part.extent.height);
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
        for (const Eye& eye : mEyes)
        {
            CORE_ASSERT(eye.swapchain != XR_NULL_HANDLE);
            XrSwapchainImageReleaseInfo info{};
            info.type = XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO;
            (void)worked(xrReleaseSwapchainImage(eye.swapchain, &info), "Handing over a picture"); // Ending the frame says if it's lost
        }
    }

    XrSwapchainSubImage EyeImages::describe(std::size_t eye) const
    {
        CORE_ASSERT(eye < mEyes.size());
        XrSwapchainSubImage image{};
        image.swapchain = mEyes[eye].swapchain;
        image.imageRect = mEyes[eye].part;
        return image;
    }
}
