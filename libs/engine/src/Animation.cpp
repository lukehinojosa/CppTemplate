#include "engine/Animation.h"

#include <cmath>

#include "core/Assert.h"

namespace engine
{
    Animation Animation::fromSheet(const GraphicsBuffer* pBuffer, int frameWidth, int frameHeight, int frameCount, Playback playback,
                                   double framesPerSecond)
    {
        CORE_ASSERT(frameCount >= 0);
        CORE_ASSERT(framesPerSecond > 0.0);
        Animation animation(playback, framesPerSecond);
        if (pBuffer == nullptr || frameWidth <= 0 || frameHeight <= 0)
        {
            return animation;
        }

        int columns = pBuffer->getWidth() / frameWidth;
        if (columns <= 0)
        {
            return animation;
        }
        for (int i = 0; i < frameCount; i++)
        {
            const int row = i / columns;
            Rectangle source{ (float)((i % columns) * frameWidth), (float)(row * frameHeight), (float)frameWidth,
                              (float)frameHeight };
            animation.addSprite(Sprite(pBuffer, source));
        }
        return animation;
    }

    void Animation::update(double dt)
    {
        if (!CORE_ASSERT(std::isfinite(dt)) || !CORE_ASSERT(dt >= 0.0))
        {
            return;
        }
        if (mSprites.empty() || mFramesPerSecond <= 0.0)
        {
            return;
        }

        mElapsed += dt;
        const double secondsPerFrame = 1.0 / mFramesPerSecond;
        // Bounded: every pass takes one frame's time off mElapsed
        while (mElapsed >= secondsPerFrame)
        {
            mElapsed -= secondsPerFrame;
            mCurrentFrame++;
            if (mCurrentFrame >= (int)mSprites.size())
            {
                mCurrentFrame = mPlayback == Playback::LOOP ? 0 : (int)mSprites.size() - 1;
            }
        }
    }

    void Animation::reset()
    {
        mCurrentFrame = 0;
        mElapsed = 0.0;
    }

    const Sprite& Animation::getCurrentSprite() const
    {
        CORE_ASSERT(mCurrentFrame >= 0);
        static const Sprite EMPTY;
        if (mSprites.empty())
        {
            return EMPTY;
        }
        return mSprites[mCurrentFrame];
    }
}
