#include "engine/SceneCopy.h"

#include <algorithm>

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"
#include "engine/View.h"

namespace engine
{
    void SceneCopy::unload()
    {
        if (mFramebuffer != 0 && IsWindowReady())
        {
            rlUnloadFramebuffer(mFramebuffer);
            rlUnloadTexture(mTexture.id);
        }
        mFramebuffer = 0;
        mTexture = {};
        CORE_ASSERT(mFramebuffer == 0);
    }

    bool SceneCopy::fit(int width, int height, bool isUnbounded)
    {
        CORE_ASSERT(width > 0 && height > 0);
        if (mFramebuffer != 0 && mTexture.width >= width && mTexture.height >= height && mIsUnbounded == isUnbounded)
        {
            return true;
        }
        const int wide = std::max(width, mTexture.width); // Views that take turns would otherwise have it made anew each time
        const int high = std::max(height, mTexture.height);
        unload();
        const PixelFormat format = isUnbounded ? PIXELFORMAT_UNCOMPRESSED_R16G16B16A16 : PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        mTexture = { rlLoadTexture(nullptr, wide, high, format, 1), wide, high, 1, format };
        mIsUnbounded = isUnbounded;
        SetTextureFilter(mTexture, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(mTexture, TEXTURE_WRAP_CLAMP);
        mFramebuffer = rlLoadFramebuffer();
        rlFramebufferAttach(mFramebuffer, mTexture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);
        if (!rlFramebufferComplete(mFramebuffer))
        {
            unload();
            return false;
        }
        CORE_ASSERT(mTexture.id != 0);
        return true;
    }

    bool SceneCopy::take(const View& view)
    {
        CORE_ASSERT(IsWindowReady());
        const int width = view.target.texture.width;
        const int height = view.target.texture.height;
        if (view.target.id == 0 || view.isBothEyes || width <= 0 || height <= 0)
        {
            return false;
        }
        rlDrawRenderBatchActive();
        if (!fit(width, height, view.isUnbounded))
        {
            return false;
        }
        graphics::SmoothTarget from;
        from.framebuffer = view.target.id;
        graphics::copySmoothTarget(from, mFramebuffer, { width, height }, 0, 0);
        rlEnableFramebuffer(view.target.id);
        rlViewport((int)view.area.x, height - (int)view.area.y - (int)view.area.height, (int)view.area.width, (int)view.area.height);
        CORE_ASSERT(mFramebuffer != view.target.id);
        return true;
    }
}
