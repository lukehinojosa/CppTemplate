#include "engine/PixelCanvas.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"

namespace
{
    constexpr int MOST_ENLARGED = 8;
}

namespace engine
{
    void PixelCanvas::load()
    {
        if (!CORE_ASSERT(mWidth > 0 && mHeight > 0) || !CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        if (mLoaded)
        {
            return;
        }
        mTarget = LoadRenderTexture(mWidth * mDetail, mHeight * mDetail);
        SetTextureFilter(mTarget.texture, TEXTURE_FILTER_POINT);
        mLoaded = true;
    }

    void PixelCanvas::unload()
    {
        if (mLoaded)
        {
            UnloadRenderTexture(mTarget);
            if (mEnlargedScale > 0)
            {
                UnloadRenderTexture(mEnlarged);
                mEnlargedScale = 0;
            }
            mLoaded = false;
        }
    }

    void PixelCanvas::sharpen()
    {
        const float across = getScreenRect().width / (float)mWidth;
        const int detail = std::clamp((int)std::ceil(across), 1, MOST_ENLARGED);
        if (!CORE_ASSERT(mLoaded) || detail == mDetail)
        {
            return;
        }
        UnloadRenderTexture(mTarget);
        mDetail = detail;
        mTarget = LoadRenderTexture(mWidth * mDetail, mHeight * mDetail);
        SetTextureFilter(mTarget.texture, TEXTURE_FILTER_BILINEAR);
        CORE_ASSERT(mTarget.texture.width == mWidth * mDetail);
    }

    void PixelCanvas::begin() const
    {
        if (!CORE_ASSERT(mLoaded))
        {
            return;
        }
        BeginTextureMode(mTarget);
        ClearBackground(mKind == Kind::OVERLAY ? BLANK : BLACK);
        if (mKind == Kind::OVERLAY)
        {
            // Keeps track of how much of what's behind still shows, which plain blending gets wrong
            rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE, RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
            BeginBlendMode(BLEND_CUSTOM_SEPARATE);
        }
        if (mDetail > 1)
        {
            BeginMode2D(Camera2D{ { 0.0f, 0.0f }, { 0.0f, 0.0f }, 0.0f, (float)mDetail });
        }
    }

    void PixelCanvas::end() const
    {
        if (!CORE_ASSERT(mLoaded))
        {
            return;
        }
        if (mDetail > 1)
        {
            EndMode2D();
        }
        if (mKind == Kind::OVERLAY)
        {
            EndBlendMode();
        }
        EndTextureMode();
    }

    void PixelCanvas::beginCamera(Vector2 camera, float zoom) const
    {
        if (!CORE_ASSERT(mLoaded))
        {
            return;
        }
        CORE_ASSERT(camera.x == camera.x && camera.y == camera.y);
        CORE_ASSERT(zoom > 0.0f);
        BeginMode2D(Camera2D{ { 0.0f, 0.0f }, { camera.x, camera.y }, 0.0f, zoom });
    }

    void PixelCanvas::endCamera() const
    {
        if (!CORE_ASSERT(mLoaded))
        {
            return;
        }
        EndMode2D();
    }

    Rectangle PixelCanvas::getScreenRect() const
    {
        return getRectIn(GetScreenWidth(), GetScreenHeight());
    }

    Rectangle PixelCanvas::getRectIn(int windowWidth, int windowHeight) const
    {
        if (!CORE_ASSERT(windowWidth >= 0) || !CORE_ASSERT(windowHeight >= 0))
        {
            return Rectangle();
        }
        if (!CORE_ASSERT(mWidth > 0) || !CORE_ASSERT(mHeight > 0))
        {
            return Rectangle();
        }
        const float fit = std::min((float)windowWidth / (float)mWidth, (float)windowHeight / (float)mHeight);
        // Whole numbers keep every pixel the same size, but would leave a small screen mostly empty at 1x
        const float scale = fit >= 2.0f ? std::floor(fit) : fit;
        const float width = (float)mWidth * scale;
        const float height = (float)mHeight * scale;
        return { std::floor(((float)windowWidth - width) / 2.0f), std::floor(((float)windowHeight - height) / 2.0f), width, height };
    }

    Vector2 PixelCanvas::toCanvas(Vector2 windowPoint) const
    {
        if (!CORE_ASSERT(mWidth > 0 && mHeight > 0))
        {
            return Vector2();
        }
        const Rectangle rect = getScreenRect();
        return { (windowPoint.x - rect.x) * (float)mWidth / rect.width, (windowPoint.y - rect.y) * (float)mHeight / rect.height };
    }

    void PixelCanvas::present() const
    {
        if (!mLoaded)
        {
            return;
        }
        const Rectangle source = { 0.0f, 0.0f, (float)(mWidth * mDetail), -(float)(mHeight * mDetail) }; // Render textures are stored upside down
        drawPicture(mTarget, source, getScreenRect());
    }

    void PixelCanvas::drawPicture(const TargetHandle& picture, Rectangle source, Rectangle area) const
    {
        CORE_ASSERT(picture.texture.width > 0);
        CORE_ASSERT(source.height < 0.0f);
        if (mKind == Kind::OVERLAY)
        {
            BeginBlendMode(BLEND_ALPHA_PREMULTIPLY); // Its colours are already thinned by how see-through they are
        }
        DrawTexturePro(picture.texture, source, area, { 0.0f, 0.0f }, 0.0f, WHITE);
        if (mKind == Kind::OVERLAY)
        {
            EndBlendMode();
        }
    }

    void PixelCanvas::enlarge(Rectangle area)
    {
        if (!CORE_ASSERT(mLoaded) || !CORE_ASSERT(mWidth > 0 && mHeight > 0))
        {
            return;
        }
        const int scale = std::clamp((int)std::ceil(area.width / (float)mWidth), 1, MOST_ENLARGED);
        const int width = mWidth * scale;
        const int height = mHeight * scale;
        if (scale != mEnlargedScale)
        {
            if (mEnlargedScale > 0)
            {
                UnloadRenderTexture(mEnlarged);
            }
            mEnlarged = LoadRenderTexture(width, height);
            SetTextureFilter(mEnlarged.texture, TEXTURE_FILTER_BILINEAR);
            mEnlargedScale = scale;
        }
        const Rectangle source = { 0.0f, 0.0f, (float)(mWidth * mDetail), -(float)(mHeight * mDetail) };
        BeginTextureMode(mEnlarged);
        ClearBackground(mKind == Kind::OVERLAY ? BLANK : BLACK);
        drawPicture(mTarget, source, { 0.0f, 0.0f, (float)width, (float)height });
        EndTextureMode();
    }

    void PixelCanvas::presentIn(Rectangle area) const
    {
        if (!mLoaded || !CORE_ASSERT(mEnlargedScale > 0))
        {
            return;
        }
        CORE_ASSERT(area.width >= 0.0f && area.height >= 0.0f);
        const Rectangle source = { 0.0f, 0.0f, (float)(mWidth * mEnlargedScale), -(float)(mHeight * mEnlargedScale) };
        drawPicture(mEnlarged, source, area);
    }
}
