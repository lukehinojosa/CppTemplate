#include "engine/DrawTarget.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"
#include "engine/View.h"

namespace engine
{
    bool DrawTarget::fit(int width, int height, int samples, graphics::Colors colors)
    {
        if (!CORE_ASSERT(width > 0 && height > 0) || !CORE_ASSERT(samples >= 1))
        {
            return false;
        }
        if (mTarget.framebuffer != 0 && mWidth == width && mHeight == height && mSamples == samples && mColors == colors)
        {
            return true;
        }
        unload();
        if (!graphics::makeSmoothTarget(mTarget, { width, height }, samples, colors))
        {
            TraceLog(LOG_WARNING, "DRAW TARGET: the graphics driver can't make one of %dx%d", width, height);
            return false;
        }
        mWidth = width;
        mHeight = height;
        mSamples = samples;
        mColors = colors;
        return true;
    }

    void DrawTarget::unload()
    {
        CORE_ASSERT(IsWindowReady());
        graphics::freeSmoothTarget(mTarget);
        CORE_ASSERT(mTarget.framebuffer == 0);
        *this = {};
    }

    RenderTexture2D DrawTarget::getPart(int width, int height) const
    {
        CORE_ASSERT(mTarget.framebuffer != 0);
        CORE_ASSERT(width > 0 && width <= mWidth && height > 0 && height <= mHeight);
        RenderTexture2D part{};
        part.id = mTarget.framebuffer;
        part.texture.width = width;
        part.texture.height = height;
        return part;
    }

    void DrawTarget::copyTo(unsigned int framebuffer, int width, int height, int x, int y) const
    {
        CORE_ASSERT(mTarget.framebuffer != 0 && framebuffer != 0);
        CORE_ASSERT(width <= mWidth && height <= mHeight);
        rlDrawRenderBatchActive();
        graphics::copySmoothTarget(mTarget, framebuffer, { width, height }, x, y);
    }

    bool SceneTarget::open(int width, int height, float highest, float scale, int samples, graphics::Colors colors)
    {
        if (!CORE_ASSERT(width > 0 && height > 0) || !CORE_ASSERT(scale > 0.0f && scale <= highest && highest <= 1.0f))
        {
            return false;
        }
        const int mostWide = std::max(1, (int)std::ceil((float)width * highest));
        const int mostHigh = std::max(1, (int)std::ceil((float)height * highest));
        if (!mDraw.fit(mostWide, mostHigh, samples, colors))
        {
            return false;
        }
        const bool isSame = mTexture.width == mostWide && mTexture.height == mostHigh && mColors == colors;
        if (!isSame && !createTexture(mostWide, mostHigh, colors))
        {
            return false;
        }
        mWidth = std::clamp((int)std::round((float)width * scale), 1, mostWide);
        mHeight = std::clamp((int)std::round((float)height * scale), 1, mostHigh);
        mIsStretched = mWidth != width || mHeight != height;
        return true;
    }

    bool SceneTarget::createTexture(int width, int height, graphics::Colors colors)
    {
        CORE_ASSERT(width > 0);
        CORE_ASSERT(height > 0);
        unloadTexture();
        const PixelFormat format =
            colors == graphics::Colors::UNBOUNDED ? PIXELFORMAT_UNCOMPRESSED_R16G16B16A16 : PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        mTexture = { rlLoadTexture(nullptr, width, height, format, 1), width, height, 1, format };
        mColors = colors;
        SetTextureFilter(mTexture, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(mTexture, TEXTURE_WRAP_CLAMP);
        mFramebuffer = rlLoadFramebuffer();
        rlFramebufferAttach(mFramebuffer, mTexture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);
        if (!rlFramebufferComplete(mFramebuffer))
        {
            unloadTexture();
            return false;
        }
        return true;
    }

    void SceneTarget::unloadTexture()
    {
        if (mFramebuffer != 0)
        {
            rlUnloadFramebuffer(mFramebuffer);
            rlUnloadTexture(mTexture.id);
        }
        mFramebuffer = 0;
        mTexture = {};
    }

    void SceneTarget::unload()
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(mFramebuffer == 0 || mTexture.id != 0);
        mDraw.unload();
        unloadTexture();
    }

    RenderTexture2D SceneTarget::getTarget() const
    {
        return mDraw.getPart(mWidth, mHeight);
    }

    const Texture2D& SceneTarget::finish() const
    {
        CORE_ASSERT(mFramebuffer != 0);
        CORE_ASSERT(mWidth > 0 && mHeight > 0);
        mDraw.copyTo(mFramebuffer, mWidth, mHeight, 0, 0);
        return mTexture;
    }

    void SceneTarget::show() const
    {
        CORE_ASSERT(mColors != graphics::Colors::UNBOUNDED);
        (void)finish(); // It's the same picture that's drawn below
        // Stretching blends neighbouring pixels, and those past the edge are left over from larger frames
        const float edge = mIsStretched && mWidth > 1 && mHeight > 1 ? 0.5f : 0.0f;
        drawOverWindow(mTexture, { edge, edge, (float)mWidth - edge * 2.0f, (float)mHeight - edge * 2.0f });
    }

    void drawOverWindow(const Texture2D& picture, Rectangle part, bool startsAtTop, bool isSeeThrough, Rectangle area)
    {
        if (!CORE_ASSERT(picture.id != 0) || !CORE_ASSERT(part.width > 0.0f && part.height > 0.0f))
        {
            return;
        }
        part.height *= startsAtTop ? 1.0f : -1.0f; // raylib's way of turning it the right way up
        rlDrawRenderBatchActive();
        if (isSeeThrough)
        {
            BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
        }
        else
        {
            rlDisableColorBlend();
        }
        DrawTexturePro(picture, part, area.width > 0.0f ? area : getWindowArea(), {}, 0.0f, WHITE);
        rlDrawRenderBatchActive();
        rlEnableColorBlend();
        EndBlendMode();
    }
}
