#include "engine/ScenePicture.h"

#include <raylib.h>
#include <rlgl.h>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr int SMOOTH = 4; // Samples for each pixel
    }

    bool ScenePicture::drawScene(const Job& job, const Steps& steps)
    {
        const bool isPlain = mIsPlain || job.isExact;
        const graphics::Colors colors = isPlain ? graphics::Colors::PLAIN : graphics::Colors::UNBOUNDED;
        if (!mScene.open(job.width, job.height, 1.0f, 1.0f, SMOOTH, colors))
        {
            return false;
        }
        CORE_ASSERT(mScene.getTarget().id != 0);
        View view = makeTextureView(job.camera, mScene.getTarget());
        view.isUnbounded = !isPlain;
        steps.prepare(view);
        beginView(view, job.background);
        steps.draw(view);
        endView(view);
        return true;
    }

    bool ScenePicture::draw(const Job& job, const Steps& steps)
    {
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(job.width > 0 && job.height > 0) || !CORE_ASSERT(steps.prepare != nullptr && steps.draw != nullptr))
        {
            return false;
        }
        const double nearest = rlGetCullDistanceNear();
        const double furthest = rlGetCullDistanceFar();
        CORE_ASSERT(job.furthest > 0.0);
        rlSetClipPlanes(job.camera.projection == Projection::ORTHOGRAPHIC ? -job.furthest : job.nearest, job.furthest);
        const bool isReady = mShown.open(job.width, job.height, 1.0f, 1.0f, 1, graphics::Colors::PLAIN);
        bool isDrawn = isReady && drawScene(job, steps);
        if (isReady && !isDrawn && !mIsPlain && !job.isExact)
        {
            mIsPlain = true;
            isDrawn = drawScene(job, steps);
        }
        rlSetClipPlanes(nearest, furthest);
        if (!isDrawn)
        {
            return false;
        }
        const RenderTexture2D target = mShown.getTarget();
        const Texture2D& scene = mScene.finish();
        if (mIsPlain || job.isExact || !mEffects.show(scene, mScene.getPart(), job.look, nullptr, &target))
        {
            BeginTextureMode(target);
            drawOverWindow(scene, { 0.0f, 0.0f, mScene.getPart().x, mScene.getPart().y });
            EndTextureMode();
        }
        if (steps.finish != nullptr)
        {
            View whole = makeTextureView(job.camera, target);
            steps.finish(whole);
        }
        mPicture = mShown.finish();
        return true;
    }

    Image ScenePicture::read() const
    {
        CORE_ASSERT(mPicture.id != 0);
        return readPicture(mPicture, true);
    }

    void ScenePicture::unload()
    {
        CORE_ASSERT(IsWindowReady());
        mScene.unload();
        mShown.unload();
        mEffects.unload();
        mPicture = {};
        CORE_ASSERT(mPicture.id == 0);
    }
}
