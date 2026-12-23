#include "PanelImage.h"

#include <rlgl.h>

#include <core/Assert.h>

#include "OpenXrTools.h"
#include "engine/Graphics.h"

namespace engine::openxr
{
    namespace
    {
        // For the hole in the world, which is drawn with fewer pixels than the panel has
        constexpr uint32_t SMALLER_COPIES = 3;
    }

    PanelImage::~PanelImage()
    {
        CORE_ASSERT(IsWindowReady());
        unload();
    }

    void PanelImage::unload()
    {
        if (!mFramebuffers.empty())
        {
            graphics::freeFramebuffers(mFramebuffers.data(), mFramebuffers.size());
        }
        mFramebuffers.clear();
        mSwapchain.destroy();
        mIsOpen = false;
        CORE_ASSERT(mFramebuffers.empty());
    }

    bool PanelImage::create(const OpenXrSession& session, int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        unload();
        mWidth = width;
        mHeight = height;
        mStartsAtTop = getPictureRules().startsAtTop && !session.flipsPanel();
        const int64_t format = chooseFormat(session.getSession());
        if (format == 0)
        {
            return false;
        }
        XrSwapchainCreateInfo info = describePictures(format, (uint32_t)width, (uint32_t)height);
        info.mipCount = SMALLER_COPIES + 1;
        if (!mSwapchain.create(session.getSession(), info))
        {
            return false;
        }
        for (const unsigned int texture : mSwapchain.getTextures())
        {
            const unsigned int framebuffer = graphics::wrapHeadsetTexture(texture);
            if (framebuffer == 0)
            {
                return false;
            }
            if (mStartsAtTop)
            {
                matchRows(framebuffer);
            }
            (void)mFramebuffers.push(framebuffer); // Has as much room as the list of textures
        }
        CORE_ASSERT(!mFramebuffers.empty());
        TraceLog(LOG_INFO, "HEADSET: drawing the panel at %dx%d by itself", width, height);
        return true;
    }

    bool PanelImage::open(const OpenXrSession& session, int width, int height, PanelTarget& panel)
    {
        if (!CORE_ASSERT(width > 0 && height > 0) || mHasFailed)
        {
            return false;
        }
        mIsPlaced = false;
        if ((width != mWidth || height != mHeight) && !create(session, width, height))
        {
            TraceLog(LOG_WARNING, "HEADSET: the panel is drawn along with the world instead");
            unload();
            mHasFailed = true;
            return false;
        }
        mIsOpen = mSwapchain.take();
        if (mIsOpen)
        {
            const std::size_t current = mSwapchain.getCurrent();
            CORE_ASSERT(current < mFramebuffers.size());
            panel = {};
            panel.startsAtTop = mStartsAtTop;
            panel.target.id = mFramebuffers[current];
            panel.target.texture = { mSwapchain.getTextures()[current], mWidth, mHeight, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        }
        return mIsOpen;
    }

    void PanelImage::place(const Pose& pose, Vector2 size)
    {
        CORE_ASSERT(mIsOpen);
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        mPose = pose;
        mSize = size;
        mIsPlaced = true;
    }

    bool PanelImage::release(XrCompositionLayerQuad& layer)
    {
        if (!mIsOpen)
        {
            return false;
        }
        rlDrawRenderBatchActive();
        mSwapchain.release();
        mIsOpen = false;
        layer = {};
        layer.type = XR_TYPE_COMPOSITION_LAYER_QUAD;
        layer.eyeVisibility = XR_EYE_VISIBILITY_BOTH;
        layer.subImage.swapchain = mSwapchain.getHandle();
        layer.subImage.imageRect = { { 0, 0 }, { mWidth, mHeight } };
        layer.pose = toXrPose(mPose);
        layer.size = { mSize.x, mSize.y };
        CORE_ASSERT(layer.subImage.swapchain != XR_NULL_HANDLE);
        return mIsPlaced;
    }
}
