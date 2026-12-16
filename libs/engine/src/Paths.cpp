#include "engine/Paths.h"

#include "shaders/paths.frag.h"
#include "shaders/paths_shown.frag.h"
#include "shaders/picture.vert.h"

#include <algorithm>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "core/Assert.h"
#include "engine/Rays.h"

namespace engine
{
    namespace
    {
        bool areSame(const Matrix& a, const Matrix& b)
        {
            const float16 left = MatrixToFloatV(a);
            const float16 right = MatrixToFloatV(b);
            return std::equal(std::begin(left.v), std::end(left.v), std::begin(right.v));
        }
    }

    void Paths::unload()
    {
        CORE_ASSERT(IsWindowReady());
        freePictureTarget(mSum);
        mFollow = {};
        mShow = {};
        mFrames = 0;
        mHasFailed = false;
    }

    bool Paths::fit(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        if (mSum.id != 0 && mSum.texture.width == width && mSum.texture.height == height)
        {
            return true;
        }
        freePictureTarget(mSum);
        if (!mFollow.isLoaded())
        {
            mFollow = Shader(shaders::PICTURE_VERT, shaders::PATHS_FRAG);
            mShow = Shader(shaders::PICTURE_VERT, shaders::PATHS_SHOWN_FRAG);
        }
        mFrames = 0;
        mSum = makePictureTarget(width, height, true);
        return mSum.id != 0 && mFollow.isLoaded() && mShow.isLoaded();
    }

    bool Paths::areFor(const View& view) const
    {
        CORE_ASSERT(mFrames >= 0);
        return mFrames > 0 && areSame(view.view, mView.view) && areSame(view.projection, mView.projection);
    }

    bool Paths::begin(const View& view, std::uint64_t scene)
    {
        const int width = (int)view.area.width;
        const int height = (int)view.area.height;
        if (mHasFailed || width < 2 || height < 2 || view.isBothEyes)
        {
            return false;
        }
        if (!fit(width, height))
        {
            TraceLog(LOG_WARNING, "LIGHTING: there's no room to follow paths");
            mHasFailed = true;
            return false;
        }
        if (!areFor(view) || scene != mScene)
        {
            mFrames = 0;
            mView = view;
            mScene = scene;
            BeginTextureMode(mSum);
            ClearBackground(BLANK);
            EndTextureMode();
        }
        CORE_ASSERT(mSum.id != 0);
        return mFrames < MOST_FRAMES;
    }

    void Paths::add()
    {
        const Vector2 size = { (float)mSum.texture.width, (float)mSum.texture.height };
        CORE_ASSERT(mSum.id != 0);
        CORE_ASSERT(mFrames < MOST_FRAMES);
        uploadEye(mFollow, mView);
        mFollow.set("texel", Vector2{ 1.0f / size.x, 1.0f / size.y });
        mFollow.set("raySeed", (float)mFrames);
        BeginTextureMode(mSum);
        BeginBlendMode(BLEND_ADD_COLORS);
        beginShader(mFollow);
        const Texture2D white = { rlGetTextureIdDefault(), 1, 1, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        fillWithPicture(white, { 0.0f, 0.0f, 1.0f, 1.0f }, size);
        endShader();
        EndBlendMode();
        EndTextureMode();
        mFrames++;
    }

    void Paths::draw(const View& view, float exposure)
    {
        if (!areFor(view))
        {
            return;
        }
        CORE_ASSERT(mShow.isLoaded());
        CORE_ASSERT(exposure >= 0.0f);
        mShow.set("exposure", exposure);
        mShow.set("isUnbounded", view.isUnbounded ? 1 : 0);
        mShow.set("frames", (float)mFrames);
        const Vector2 size = { (float)mSum.texture.width, (float)mSum.texture.height };
        rlDrawRenderBatchActive();
        rlDisableDepthTest();
        rlDisableDepthMask();
        const Matrix keptProjection = rlGetMatrixProjection();
        const Matrix keptView = rlGetMatrixModelview();
        rlSetMatrixProjection(MatrixOrtho(0.0, size.x, size.y, 0.0, 0.0, 1.0));
        rlSetMatrixModelview(makeIdentity());
        beginShader(mShow);
        fillWithPicture(mSum.texture, { 0.0f, 0.0f, size.x, size.y }, size);
        endShader();
        rlDrawRenderBatchActive();
        rlSetMatrixProjection(keptProjection);
        rlSetMatrixModelview(keptView);
        rlEnableDepthMask();
        rlEnableDepthTest();
    }
}
