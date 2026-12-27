#include "engine/LensBlur.h"

#include "shaders/lens_blur.frag.h"
#include "shaders/lens_finish.frag.h"
#include "shaders/lens_prepare.frag.h"
#include "shaders/picture.vert.h"

#include <algorithm>

#include <raylib.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "core/Assert.h"
#include "engine/FrameCosts.h"
#include "engine/Nooks.h"
#include "engine/Rays.h"

namespace engine
{
    namespace
    {
        constexpr float FURTHEST = 0.035f; // That light can spread, as a part of the picture's height

        void fill(Shader& shader, const Texture2D& from, Vector2 part, const RenderTexture2D& to)
        {
            CORE_ASSERT(shader.isLoaded());
            CORE_ASSERT(to.id != 0 && from.id != to.texture.id);
            fillWithPicture(from, { 0.0f, 0.0f, part.x, part.y }, { (float)to.texture.width, (float)to.texture.height });
            endShader();
            EndTextureMode();
        }
    }

    void LensBlur::freeTargets()
    {
        CORE_ASSERT(IsWindowReady());
        freePictureTarget(mPrepared);
        freePictureTarget(mBlurred);
        freePictureTarget(mFinished);
        CORE_ASSERT(mFinished.id == 0);
    }

    void LensBlur::unload()
    {
        freeTargets();
        mPrepare = {};
        mBlur = {};
        mFinish = {};
        mHasFailed = false;
    }

    bool LensBlur::fit(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        if (mFinished.id != 0 && mFinished.texture.width == width && mFinished.texture.height == height)
        {
            return true;
        }
        freeTargets();
        if (!mPrepare.isLoaded())
        {
            mPrepare = Shader(shaders::PICTURE_VERT, shaders::LENS_PREPARE_FRAG);
            mBlur = Shader(shaders::PICTURE_VERT, shaders::LENS_BLUR_FRAG);
            mFinish = Shader(shaders::PICTURE_VERT, shaders::LENS_FINISH_FRAG);
        }
        const int wide = std::max(width / 2, 1);
        const int high = std::max(height / 2, 1);
        mPrepared = makePictureTarget(wide, high);
        mBlurred = makePictureTarget(wide, high);
        mFinished = makePictureTarget(width, height);
        const bool isWhole = mPrepared.id != 0 && mBlurred.id != 0 && mFinished.id != 0 && mPrepare.isLoaded() && mBlur.isLoaded() && mFinish.isLoaded();
        if (!isWhole)
        {
            freeTargets();
        }
        return isWhole;
    }

    const TextureHandle* LensBlur::blur(const Texture2D& scene, Vector2 part, const ScreenLook& look, const View& view)
    {
        const Focus& focus = look.focus;
        if (mHasFailed || focus.blur <= 0.0f || look.pDistances == nullptr || !look.pDistances->haveDistancesFor(view))
        {
            return nullptr;
        }
        const CostPart cost("Lens blur");
        if (!fit(scene.width, scene.height))
        {
            TraceLog(LOG_WARNING, "SCREEN EFFECTS: the graphics driver can't blur what's out of focus, so it stays sharp");
            mHasFailed = true;
            return nullptr;
        }
        CORE_ASSERT(part.x > 0.0f && part.y > 0.0f);
        const Vector2 texel = { 1.0f / (float)scene.width, 1.0f / (float)scene.height };
        const Vector2 whole = { part.x * texel.x, part.y * texel.y };
        const Texture2D& half = mPrepared.texture;
        const float spread = FURTHEST * std::clamp(focus.blur, 0.0f, 1.0f);
        for (Shader* pShader : { &mPrepare, &mFinish })
        {
            uploadEye(*pShader, view);
            pShader->set("whole", whole);
            pShader->set("focusDistance", std::max(focus.distance, 0.01f));
            pShader->set("focusRange", std::max(focus.range, 0.0f));
        }
        mPrepare.set("texel", texel);
        mPrepare.set("furthest", Vector2{ (part.x - 0.5f) * texel.x, (part.y - 0.5f) * texel.y });
        mBlur.set("reach", Vector2{ spread * view.area.height / view.area.width, spread });
        mBlur.set("reachPixels", spread * (float)half.height);
        mFinish.set("blurredTexel", Vector2{ 1.0f / (float)half.width, 1.0f / (float)half.height });
        mFinish.set("reachPixels", spread * part.y);

        rlDrawRenderBatchActive();
        rlDisableColorBlend();
        BeginTextureMode(mPrepared);
        beginShader(mPrepare);
        mPrepare.set("solidMap", look.pDistances->getDistances());
        fill(mPrepare, scene, part, mPrepared);
        BeginTextureMode(mBlurred);
        beginShader(mBlur);
        fill(mBlur, half, { (float)half.width, (float)half.height }, mBlurred);
        BeginTextureMode(mFinished);
        beginShader(mFinish);
        mFinish.set("blurredMap", mBlurred.texture);
        mFinish.set("solidMap", look.pDistances->getDistances());
        fill(mFinish, scene, part, mFinished);
        rlEnableColorBlend();
        return &mFinished.texture;
    }
}
