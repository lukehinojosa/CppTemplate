#include "engine/ComputedPicture.h"

#include <algorithm>
#include <utility>

#include "core/Assert.h"

namespace engine
{
    void ComputedPicture::clear()
    {
        mSteps = 0;
        mTime = 0.0f;
        mOwed = 0.0f;
        CORE_ASSERT(isEmpty());
    }

    bool ComputedPicture::fit(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        const TextureHandle& now = mShown.getHandle();
        if (!mShown.isLoaded() || now.width != width || now.height != height)
        {
            clear();
            mKept = { ComputePicture(width, height, true), ComputePicture(width, height, true) };
            mShown = ComputePicture(width, height);
        }
        return mKept[0].isLoaded() && mKept[1].isLoaded() && mShown.isLoaded();
    }

    void ComputedPicture::work(ComputeShader& shader)
    {
        const TextureHandle& picture = mShown.getHandle();
        std::swap(mKept[0], mKept[1]);
        shader.set("isShowing", 0);
        shader.set("time", mTime);
        shader.set("turn", mSteps);
        shader.set("before", mKept[1].getHandle());
        shader.set("after", mKept[0]);
        shader.run(picture.width, picture.height);
        mTime += STEP;
        mSteps++;
        CORE_ASSERT(mSteps > 0);
    }

    void ComputedPicture::update(ComputeShader& shader, int width, int height, const SceneStep& step)
    {
        constexpr int MOST_STEPS = 4;
        CORE_ASSERT(shader.isLoaded());
        if (!CORE_ASSERT(step.seconds >= 0.0f) || !fit(std::clamp(width, 1, MOST_SIZE), std::clamp(height, 1, MOST_SIZE)))
        {
            return;
        }
        const TextureHandle& picture = mShown.getHandle();
        const Vector2 size = { (float)picture.width, (float)picture.height };
        mOwed += step.seconds;
        const int steps = isEmpty() ? 1 : std::min((int)(mOwed / STEP), MOST_STEPS);
        mOwed = steps == MOST_STEPS || isEmpty() ? 0.0f : mOwed - (float)steps * STEP;
        shader.set("size", size);
        shader.set("seconds", STEP);
        shader.set("hasOther", step.other.has_value() ? 1 : 0);
        shader.set("other", step.other.value_or(Vector3{}));
        shader.set("otherAway", step.otherAway);
        shader.set("otherPixel", Vector2{ step.otherPlace.x * size.x, step.otherPlace.y * size.y });
        shader.set("shown", mShown);
        for (int i = 0; i < steps; i++)
        {
            work(shader);
        }
        if (steps > 0)
        {
            shader.set("isShowing", 1);
            shader.set("before", mKept[0].getHandle());
            shader.set("after", mKept[1]);
            shader.run(picture.width, picture.height);
        }
    }
}
