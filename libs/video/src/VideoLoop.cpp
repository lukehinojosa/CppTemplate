#include "video/VideoLoop.h"

#include "shaders/video.frag.h"
#include "shaders/video.vert.h"

#include <cstddef>
#include <cstdio> // pl_mpeg.h needs FILE declared before it
#include <span>

#include <pl_mpeg.h>

#include <engine/Draw2D.h>
#include <engine/Tools.h>

#include "core/Assert.h"

namespace video
{
    namespace
    {
        constexpr int MAX_FRAMES = 64; // Decoded in one update at most

        engine::Texture makePlane(int width, int height)
        {
            CORE_ASSERT(width > 0);
            CORE_ASSERT(height > 0);
            engine::Texture texture(width, height, engine::PixelKind::GRAY);
            texture.setSmoothing(engine::Smoothing::SMOOTH);
            texture.setRepeating(false);
            return texture;
        }

        void show(engine::Texture& texture, const plm_plane_t& plane)
        {
            CORE_ASSERT((int)plane.width == texture.getWidth());
            CORE_ASSERT((int)plane.height == texture.getHeight());
            texture.update(std::as_bytes(std::span(plane.data, (std::size_t)plane.width * (std::size_t)plane.height)));
        }
    }

    bool VideoLoop::load(const char* path)
    {
        if (!CORE_ASSERT(path != nullptr))
        {
            return false;
        }

        unload();
        mpVideo = plm_create_with_filename(path);
        if (mpVideo == nullptr)
        {
            engine::logWarning("VIDEO: Couldn't open %s", path);
            return false;
        }
        if (!plm_probe(mpVideo, 5000 * 1024) || plm_get_width(mpVideo) <= 0)
        {
            engine::logWarning("VIDEO: %s has no MPEG-1 video", path);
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

        mShader = engine::Shader(shaders::VIDEO_VERT, shaders::VIDEO_FRAG);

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
        plm_destroy(mpVideo);
        mpVideo = nullptr;
        mShader = engine::Shader();
        mLuma = engine::Texture();
        mBlue = engine::Texture();
        mRed = engine::Texture();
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
        if (pFrame == nullptr || (int)pFrame->y.width != mLuma.getWidth() || (int)pFrame->y.height != mLuma.getHeight())
        {
            return;
        }
        show(mLuma, pFrame->y);
        show(mBlue, pFrame->cb);
        show(mRed, pFrame->cr);
    }

    void VideoLoop::draw(engine::Rectangle area)
    {
        const float right = area.x + area.width;
        const float bottom = area.y + area.height;
        draw({ { area.x, area.y }, { area.x, bottom }, { right, bottom }, { right, area.y } }, area);
    }

    void VideoLoop::draw(const engine::Vector2 (&corners)[4], engine::Rectangle area)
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
        const float usedWidth = (float)mWidth / (float)mLuma.getWidth();
        const float usedHeight = (float)mHeight / (float)mLuma.getHeight();

        CORE_ASSERT(usedWidth > 0.0f && usedWidth <= 1.0f);
        CORE_ASSERT(usedHeight > 0.0f && usedHeight <= 1.0f);
        engine::Vector2 places[4] = {};
        for (int i = 0; i < 4; i++)
        {
            places[i] = { (corners[i].x - area.x) / area.width * usedWidth, (corners[i].y - area.y) / area.height * usedHeight };
        }
        engine::beginShader(mShader);
        mShader.set("texture1", mBlue.getHandle());
        mShader.set("texture2", mRed.getHandle());
        engine::drawTexture(mLuma.getHandle(), corners, places);
        engine::endShader();
    }
}
