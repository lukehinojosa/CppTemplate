#include "video/VideoLoop.h"

#include "shaders/video.frag.h"
#include "shaders/video.vert.h"

#include <cstdio> // pl_mpeg.h needs FILE declared before it

#include <pl_mpeg.h>
#include <raylib.h>
#include <rlgl.h>

#include <engine/ShaderUtils.h>

#include "core/Assert.h"

namespace video
{
    namespace
    {
        constexpr int MAX_FRAMES = 64; // Decoded in one update at most

        Texture2D makePlane(int width, int height)
        {
            if (!CORE_ASSERT(width > 0) || !CORE_ASSERT(height > 0))
            {
                return Texture2D();
            }
            Image blank = GenImageColor(width, height, BLACK);
            ImageFormat(&blank, PIXELFORMAT_UNCOMPRESSED_GRAYSCALE);
            Texture2D texture = LoadTextureFromImage(blank);
            UnloadImage(blank);
            SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);
            SetTextureWrap(texture, TEXTURE_WRAP_CLAMP);
            return texture;
        }
    }

    bool VideoLoop::load(const char* path)
    {
        if (!CORE_ASSERT(path != nullptr) || !CORE_ASSERT(IsWindowReady()))
        {
            return false;
        }

        unload();
        mpVideo = plm_create_with_filename(path);
        if (mpVideo == nullptr)
        {
            TraceLog(LOG_WARNING, "VIDEO: Couldn't open %s", path);
            return false;
        }
        if (!plm_probe(mpVideo, 5000 * 1024) || plm_get_width(mpVideo) <= 0)
        {
            TraceLog(LOG_WARNING, "VIDEO: %s has no MPEG-1 video", path);
            unload();
            return false;
        }
        plm_set_audio_enabled(mpVideo, 0);
        plm_set_loop(mpVideo, 1);
        mWidth = plm_get_width(mpVideo);
        mHeight = plm_get_height(mpVideo);
        if (plm_get_framerate(mpVideo) > 0.0)
        {
            mFrameTime = 1.0 / plm_get_framerate(mpVideo);
        }

        mShader = engine::loadPortableShader(shaders::VIDEO_VERT, shaders::VIDEO_FRAG);
        mShader.locs[SHADER_LOC_MATRIX_MVP] = GetShaderLocation(mShader, "mvp");

        // The planes are rounded up to whole 16 pixel blocks, and the colour ones are half size
        const int lumaWidth = (mWidth + 15) / 16 * 16;
        const int lumaHeight = (mHeight + 15) / 16 * 16;
        mLuma = makePlane(lumaWidth, lumaHeight);
        mBlue = makePlane(lumaWidth / 2, lumaHeight / 2);
        mRed = makePlane(lumaWidth / 2, lumaHeight / 2);
        mClock = 0.0;
        CORE_ASSERT(mWidth > 0 && mHeight > 0);
        CORE_ASSERT(mFrameTime > 0.0);
        showNextFrame();
        return true;
    }

    void VideoLoop::unload()
    {
        if (mpVideo == nullptr)
        {
            return;
        }
        CORE_ASSERT((mLuma.id != 0) == (mShader.id != 0));
        plm_destroy(mpVideo);
        mpVideo = nullptr;
        if (mLuma.id != 0)
        {
            UnloadTexture(mLuma);
            UnloadTexture(mBlue);
            UnloadTexture(mRed);
            UnloadShader(mShader);
        }
        mShader = {};
        mLuma = {};
        mBlue = {};
        mRed = {};
    }

    void VideoLoop::update(double dt)
    {
        if (!CORE_ASSERT(dt >= 0.0))
        {
            return;
        }
        if (mpVideo == nullptr)
        {
            return;
        }
        // A long stall skips ahead rather than decoding every missed frame
        mClock += dt < 0.25 ? dt : 0.25;
        for (int i = 0; i < MAX_FRAMES && mClock >= mFrameTime; i++)
        {
            mClock -= mFrameTime;
            showNextFrame();
        }
    }

    void VideoLoop::showNextFrame()
    {
        if (!CORE_ASSERT(mpVideo != nullptr))
        {
            return;
        }

        plm_frame_t* pFrame = plm_decode_video(mpVideo);
        if (pFrame == nullptr)
        {
            // The first miss at the end is where it rewinds
            pFrame = plm_decode_video(mpVideo);
        }
        if (pFrame == nullptr || (int)pFrame->y.width != mLuma.width || (int)pFrame->y.height != mLuma.height)
        {
            return;
        }
        CORE_ASSERT((int)pFrame->cb.width == mBlue.width && (int)pFrame->cr.width == mRed.width);
        UpdateTexture(mLuma, pFrame->y.data);
        UpdateTexture(mBlue, pFrame->cb.data);
        UpdateTexture(mRed, pFrame->cr.data);
    }

    void VideoLoop::draw(Rectangle area) const
    {
        const float right = area.x + area.width;
        const float bottom = area.y + area.height;
        draw({ { area.x, area.y }, { area.x, bottom }, { right, bottom }, { right, area.y } }, area);
    }

    void VideoLoop::draw(const Vector2 (&corners)[4], Rectangle area) const
    {
        if (!CORE_ASSERT(area.width >= 0.0f) || !CORE_ASSERT(area.height >= 0.0f))
        {
            return;
        }
        if (mpVideo == nullptr || area.width <= 0.0f || area.height <= 0.0f)
        {
            return;
        }
        // The part of the planes the frame fills, leaving out the rounding at the edges
        const float usedWidth = (float)mWidth / (float)mLuma.width;
        const float usedHeight = (float)mHeight / (float)mLuma.height;

        CORE_ASSERT(usedWidth > 0.0f && usedWidth <= 1.0f);
        CORE_ASSERT(usedHeight > 0.0f && usedHeight <= 1.0f);
        BeginShaderMode(mShader);
        SetShaderValueTexture(mShader, GetShaderLocation(mShader, "texture1"), mBlue);
        SetShaderValueTexture(mShader, GetShaderLocation(mShader, "texture2"), mRed);
        rlSetTexture(mLuma.id);
        rlBegin(RL_QUADS);
        rlColor4ub(255, 255, 255, 255);
        for (const Vector2& corner : corners)
        {
            const float u = (corner.x - area.x) / area.width;
            const float v = (corner.y - area.y) / area.height;
            rlTexCoord2f(u * usedWidth, v * usedHeight);
            rlVertex2f(corner.x, corner.y);
        }
        rlEnd();
        rlSetTexture(0);
        EndShaderMode();
    }
}
