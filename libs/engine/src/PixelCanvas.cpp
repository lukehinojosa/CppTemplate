#include "engine/PixelCanvas.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>

#include "core/Assert.h"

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
        mTarget = LoadRenderTexture(mWidth, mHeight);
        SetTextureFilter(mTarget.texture, TEXTURE_FILTER_POINT);
        mLoaded = true;
    }

    void PixelCanvas::unload()
    {
        if (mLoaded)
        {
            UnloadRenderTexture(mTarget);
            mLoaded = false;
        }
    }

    void PixelCanvas::begin() const
    {
        if (!CORE_ASSERT(mLoaded))
        {
            return;
        }
        BeginTextureMode(mTarget);
        ClearBackground(BLACK);
    }

    void PixelCanvas::end() const
    {
        if (!CORE_ASSERT(mLoaded))
        {
            return;
        }
        EndTextureMode();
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
        const Rectangle source = { 0.0f, 0.0f, (float)mWidth, -(float)mHeight }; // Render textures are stored upside down
        DrawTexturePro(mTarget.texture, source, getScreenRect(), { 0.0f, 0.0f }, 0.0f, WHITE);
    }
}
