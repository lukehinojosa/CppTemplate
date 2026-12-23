#include "engine/Nooks.h"

#include "shaders/nooks.frag.h"
#include "shaders/nooks_blur.frag.h"
#include "shaders/picture.vert.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "core/Assert.h"

namespace engine
{
    void Nooks::freeTargets()
    {
        CORE_ASSERT(IsWindowReady());
        if (mDepth.id != 0)
        {
            rlUnloadFramebuffer(mDepth.id);
            rlUnloadTexture(mDepth.depth.id);
        }
        mDepth = {};
        freePictureTarget(mFound);
        freePictureTarget(mSmooth);
        mIsReady = false;
    }

    void Nooks::unload()
    {
        freeTargets();
        mFind = {};
        mBlur = {};
        mHasFailed = false;
    }

    bool Nooks::fit(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        if (mDepth.id != 0 && mDepth.texture.width == width && mDepth.texture.height == height)
        {
            return true;
        }
        freeTargets();
        if (!mFind.isLoaded())
        {
            mFind = Shader(shaders::PICTURE_VERT, shaders::NOOKS_FRAG);
            mBlur = Shader(shaders::PICTURE_VERT, shaders::NOOKS_BLUR_FRAG);
        }
        mDepth.id = rlLoadFramebuffer();
        mDepth.depth = { rlLoadTextureDepth(width, height, false), width, height, 1, 0 };
        mDepth.texture.width = width;
        mDepth.texture.height = height;
        rlTextureParameters(mDepth.depth.id, RL_TEXTURE_MIN_FILTER, RL_TEXTURE_FILTER_NEAREST);
        rlTextureParameters(mDepth.depth.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_NEAREST);
        rlTextureParameters(mDepth.depth.id, RL_TEXTURE_WRAP_S, RL_TEXTURE_WRAP_CLAMP);
        rlTextureParameters(mDepth.depth.id, RL_TEXTURE_WRAP_T, RL_TEXTURE_WRAP_CLAMP);
        rlFramebufferAttach(mDepth.id, mDepth.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
        mFound = makePictureTarget(width, height);
        mSmooth = makePictureTarget(width, height);
        const bool isWhole = rlFramebufferComplete(mDepth.id) && mFound.id != 0 && mSmooth.id != 0 && mFind.isLoaded() && mBlur.isLoaded();
        if (!isWhole)
        {
            freeTargets();
        }
        return isWhole;
    }

    bool Nooks::begin(const View& view)
    {
        mIsReady = false;
        const int width = std::max((int)view.area.width / 2, 1);
        const int height = std::max((int)view.area.height / 2, 1);
        if (mHasFailed || view.area.width < 2.0f || view.area.height < 2.0f)
        {
            return false;
        }
        if (!fit(width, height))
        {
            TraceLog(LOG_WARNING, "LIGHTING: the graphics driver can't find corners to darken, so they stay light");
            mHasFailed = true;
            return false;
        }
        mView = view;
        mView.target = mDepth;
        mView.area = { 0.0f, 0.0f, (float)width, (float)height };
        beginView(mView, BLANK);
        CORE_ASSERT(mDepth.id != 0);
        return true;
    }

    void Nooks::blur(const RenderTexture2D& from, const RenderTexture2D& to, Vector2 step)
    {
        CORE_ASSERT(from.texture.id != to.texture.id);
        const Vector2 size = { (float)to.texture.width, (float)to.texture.height };
        mBlur.set("texel", step);
        BeginTextureMode(to);
        beginShader(mBlur);
        fillWithPicture(from.texture, { 0.0f, 0.0f, size.x, size.y }, size);
        endShader();
        EndTextureMode();
    }

    void Nooks::end()
    {
        CORE_ASSERT(mDepth.id != 0);
        endView(mView);
        const Matrix& lens = mView.projection;
        if (!CORE_ASSERT(lens.m0 != 0.0f && lens.m5 != 0.0f))
        {
            return;
        }
        const Vector2 size = { mView.area.width, mView.area.height };
        const Vector2 texel = { 1.0f / size.x, 1.0f / size.y };
        mFind.set("toDepth", Vector4{ -0.5f * lens.m14, 0.5f - 0.5f * lens.m10, 0.0f, 0.0f });
        mFind.set("toPlace", Vector4{ 2.0f / lens.m0, 2.0f / lens.m5, (lens.m8 - 1.0f) / lens.m0, (lens.m9 - 1.0f) / lens.m5 });
        mFind.set("texel", texel);
        mFind.set("radius", radius);
        mFind.set("pixelsPerUnit", lens.m5 * 0.5f * size.y);
        mFind.set("furthest", furthest);
        rlDisableColorBlend();
        BeginTextureMode(mFound);
        beginShader(mFind);
        fillWithPicture(mDepth.depth, { 0.0f, 0.0f, size.x, size.y }, size);
        endShader();
        EndTextureMode();
        blur(mFound, mSmooth, { texel.x, 0.0f });
        blur(mSmooth, mFound, { 0.0f, texel.y });
        rlEnableColorBlend();
        mIsReady = true;
    }

    bool Nooks::areFor(const View& view) const
    {
        if (!mIsReady || view.isBothEyes)
        {
            return false;
        }
        CORE_ASSERT(mFound.id != 0);
        const bool isSamePlace = distance(view.position, mView.position) < 1e-4f && std::abs(view.view.m2 - mView.view.m2) < 1e-4f &&
                                 std::abs(view.view.m6 - mView.view.m6) < 1e-4f;
        return isSamePlace && std::abs(view.projection.m5 - mView.projection.m5) < 1e-3f && view.area.x == 0.0f && view.area.y == 0.0f;
    }

    void Nooks::upload(Shader& shader, const View& view) const
    {
        CORE_ASSERT(shader.isLoaded());
        if (!areFor(view))
        {
            shader.set("nookPlace", Vector4{});
            return;
        }
        CORE_ASSERT(view.area.width > 0.0f);
        shader.set("nookPlace", Vector4{ view.shift.x, view.shift.y, mView.area.width / view.area.width, mView.area.height / view.area.height });
        shader.set("nookTexel", Vector2{ 1.0f / mView.area.width, 1.0f / mView.area.height });
    }

    void Nooks::bind(int slot) const
    {
        CORE_ASSERT(slot > 0);
        if (mIsReady)
        {
            rlActiveTextureSlot(slot);
            rlEnableTexture(mFound.texture.id);
            rlActiveTextureSlot(0);
        }
    }
}
