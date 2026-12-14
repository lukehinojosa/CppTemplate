#include "engine/DrawTarget.h"

#include <algorithm>
#include <cmath>

#include <OpenGl.h>
#include <rlgl.h>

#include "core/Assert.h"
#include "engine/View.h"

namespace engine
{
    bool DrawTarget::fit(int width, int height, int samples, Colors colors)
    {
        if (!CORE_ASSERT(width > 0 && height > 0) || !CORE_ASSERT(samples >= 1))
        {
            return false;
        }
        if (mFramebuffer != 0 && mWidth == width && mHeight == height && mSamples == samples && mColors == colors)
        {
            return true;
        }
        unload();
        GLint most = 0;
        glGetIntegerv(GL_MAX_SAMPLES, &most);
        const GLsizei count = samples == 1 ? 0 : std::min(samples, most);
        const GLenum format = colors == Colors::SRGB ? GL_SRGB8_ALPHA8 : GL_RGBA8;
        glGenRenderbuffers(1, &mColorBuffer);
        glBindRenderbuffer(GL_RENDERBUFFER, mColorBuffer);
        glRenderbufferStorageMultisample(GL_RENDERBUFFER, count, format, width, height);
        glGenRenderbuffers(1, &mDepthBuffer);
        glBindRenderbuffer(GL_RENDERBUFFER, mDepthBuffer);
        glRenderbufferStorageMultisample(GL_RENDERBUFFER, count, GL_DEPTH_COMPONENT24, width, height);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);

        glGenFramebuffers(1, &mFramebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, mFramebuffer);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, mColorBuffer);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, mDepthBuffer);
        const bool isComplete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        if (!isComplete)
        {
            TraceLog(LOG_WARNING, "DRAW TARGET: the graphics driver can't make one of %dx%d", width, height);
            unload();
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
        CORE_ASSERT(mFramebuffer == 0 || mColorBuffer != 0);
        glDeleteFramebuffers(1, &mFramebuffer);
        glDeleteRenderbuffers(1, &mColorBuffer);
        glDeleteRenderbuffers(1, &mDepthBuffer);
        *this = {};
    }

    RenderTexture2D DrawTarget::getPart(int width, int height) const
    {
        CORE_ASSERT(mFramebuffer != 0);
        CORE_ASSERT(width > 0 && width <= mWidth && height > 0 && height <= mHeight);
        RenderTexture2D part{};
        part.id = mFramebuffer;
        part.texture.width = width;
        part.texture.height = height;
        return part;
    }

    void DrawTarget::copyTo(unsigned int framebuffer, int width, int height, int x, int y) const
    {
        CORE_ASSERT(mFramebuffer != 0 && framebuffer != 0);
        CORE_ASSERT(width <= mWidth && height <= mHeight);
        rlDrawRenderBatchActive();
        glBindFramebuffer(GL_READ_FRAMEBUFFER, mFramebuffer);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
        glBlitFramebuffer(0, 0, width, height, x, y, x + width, y + height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    bool SceneTarget::open(int width, int height, float highest, float scale, int samples)
    {
        if (!CORE_ASSERT(width > 0 && height > 0) || !CORE_ASSERT(scale > 0.0f && scale <= highest && highest <= 1.0f))
        {
            return false;
        }
        const int mostWide = std::max(1, (int)std::ceil((float)width * highest));
        const int mostHigh = std::max(1, (int)std::ceil((float)height * highest));
        if (!mDraw.fit(mostWide, mostHigh, samples, DrawTarget::Colors::PLAIN))
        {
            return false;
        }
        if ((mTexture.width != mostWide || mTexture.height != mostHigh) && !createTexture(mostWide, mostHigh))
        {
            return false;
        }
        mWidth = std::clamp((int)std::round((float)width * scale), 1, mostWide);
        mHeight = std::clamp((int)std::round((float)height * scale), 1, mostHigh);
        mIsStretched = mWidth != width || mHeight != height;
        return true;
    }

    bool SceneTarget::createTexture(int width, int height)
    {
        CORE_ASSERT(width > 0);
        CORE_ASSERT(height > 0);
        unloadTexture();
        mTexture = { rlLoadTexture(nullptr, width, height, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1), width, height, 1,
                     PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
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

    void SceneTarget::show() const
    {
        CORE_ASSERT(mFramebuffer != 0);
        CORE_ASSERT(mWidth > 0 && mHeight > 0);
        mDraw.copyTo(mFramebuffer, mWidth, mHeight, 0, 0);
        // Stretching blends neighbouring pixels, and those past the edge are left over from larger frames
        const float edge = mIsStretched && mWidth > 1 && mHeight > 1 ? 0.5f : 0.0f;
        drawOverWindow(mTexture, { edge, edge, (float)mWidth - edge * 2.0f, (float)mHeight - edge * 2.0f });
    }

    void drawOverWindow(const Texture2D& picture, Rectangle part)
    {
        if (!CORE_ASSERT(picture.id != 0) || !CORE_ASSERT(part.width > 0.0f && part.height > 0.0f))
        {
            return;
        }
        part.height = -part.height; // raylib's way of turning it the right way up
        rlDrawRenderBatchActive();
        rlDisableColorBlend();
        DrawTexturePro(picture, part, getWindowArea(), {}, 0.0f, WHITE);
        rlDrawRenderBatchActive();
        rlEnableColorBlend();
    }
}
