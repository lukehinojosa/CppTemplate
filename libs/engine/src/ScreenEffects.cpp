#include "engine/ScreenEffects.h"

#include "shaders/bloom_down.frag.h"
#include "shaders/bloom_up.frag.h"
#include "shaders/picture.vert.h"
#include "shaders/screen.frag.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "core/Assert.h"
#include "engine/FrameCosts.h"
#include "engine/Nooks.h"
#include "engine/Rays.h"
#include "engine/Sky.h"
#include "engine/View.h"

namespace engine
{
    namespace
    {
        constexpr int SMALLEST_LEVEL = 8; // Pixels
        constexpr float SPILL = 0.62f; // How much of each level comes from the blurrier one below it
    }

    bool ScreenEffects::load()
    {
        if (mScreen.isLoaded())
        {
            return true;
        }
        CORE_ASSERT(IsWindowReady());
        mDown = Shader(shaders::PICTURE_VERT, shaders::BLOOM_DOWN_FRAG);
        mUp = Shader(shaders::PICTURE_VERT, shaders::BLOOM_UP_FRAG);
        mScreen = Shader(shaders::PICTURE_VERT, shaders::SCREEN_FRAG);
        return mDown.isLoaded() && mUp.isLoaded() && mScreen.isLoaded();
    }

    void ScreenEffects::unloadLevels()
    {
        CORE_ASSERT(mLevelCount <= mLevels.size());
        std::for_each(mLevels.begin(), mLevels.begin() + (std::ptrdiff_t)mLevelCount, freePictureTarget);
        mLevelCount = 0;
    }

    void ScreenEffects::unload()
    {
        unloadLevels();
        mDown = {};
        mUp = {};
        mScreen = {};
        mHasFailed = false;
    }

    bool ScreenEffects::fit(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        const int wide = std::max(width / 2, 1);
        const int high = std::max(height / 2, 1);
        if (mLevelCount > 0 && mLevels[0].texture.width == wide && mLevels[0].texture.height == high)
        {
            return true;
        }
        unloadLevels();
        for (std::size_t i = 0; i < mLevels.size() && (i == 0 || std::min(wide, high) >> i >= SMALLEST_LEVEL); i++)
        {
            mLevels[i] = makePictureTarget(std::max(wide >> i, 1), std::max(high >> i, 1));
            if (mLevels[i].id == 0)
            {
                unloadLevels();
                return false;
            }
            mLevelCount++;
        }
        CORE_ASSERT(mLevelCount > 0);
        return true;
    }

    void ScreenEffects::makeBloom(const Texture2D& scene, Vector2 part)
    {
        CORE_ASSERT(mLevelCount > 0);
        CORE_ASSERT(part.x <= (float)scene.width && part.y <= (float)scene.height);
        rlDisableColorBlend();
        for (std::size_t i = 0; i < mLevelCount; i++)
        {
            const Texture2D& from = i == 0 ? scene : mLevels[i - 1].texture;
            const Vector2 used = i == 0 ? part : Vector2{ (float)from.width, (float)from.height };
            const Vector2 texel = { 1.0f / (float)from.width, 1.0f / (float)from.height };
            mDown.set("texel", texel);
            mDown.set("furthest", Vector2{ (used.x - 0.5f) * texel.x, (used.y - 0.5f) * texel.y });
            mDown.set("isFirst", i == 0 ? 1 : 0);
            BeginTextureMode(mLevels[i]);
            beginShader(mDown);
            fillWithPicture(from, { 0.0f, 0.0f, used.x, used.y }, { (float)mLevels[i].texture.width, (float)mLevels[i].texture.height });
            endShader();
            EndTextureMode();
        }
        rlEnableColorBlend();
        for (std::size_t i = mLevelCount - 1; i > 0; i--)
        {
            const Texture2D& from = mLevels[i].texture;
            mUp.set("texel", Vector2{ 1.0f / (float)from.width, 1.0f / (float)from.height });
            mUp.set("strength", SPILL);
            BeginTextureMode(mLevels[i - 1]);
            beginShader(mUp);
            fillWithPicture(from, { 0.0f, 0.0f, (float)from.width, (float)from.height },
                            { (float)mLevels[i - 1].texture.width, (float)mLevels[i - 1].texture.height });
            endShader();
            EndTextureMode();
        }
    }

    void ScreenEffects::followCamera(const ScreenLook& look, const View* pView)
    {
        constexpr float SHUTTER = 1.0f / 24.0f; // As long as a film camera can
        constexpr float MOST = 12.0f; // Frames, as quick screens show many in that time
        const MotionBlur& blur = look.blur;
        const float dt = GetFrameTime();
        const bool isOn = blur.amount > 0.0f && pView != nullptr && pView->area.width > 0.0f;
        mScreen.set("blur", isOn && mHasBefore && dt > 0.0f ? std::min(std::clamp(blur.amount, 0.0f, 1.0f) * SHUTTER / dt, MOST) : 0.0f);
        mHasBefore = isOn;
        if (!isOn)
        {
            return;
        }
        CORE_ASSERT(dt >= 0.0f);
        uploadEye(mScreen, *pView);
        mScreen.set("toBefore", mBefore);
        mScreen.set("moved", pView->position - mEyeBefore);
        mScreen.set("blurNearest", blur.nearest);
        mScreen.set("solidForward", Vector3{ -pView->view.m2, -pView->view.m6, -pView->view.m10 });
        mBefore = pView->view * pView->projection;
        mEyeBefore = pView->position;
        CORE_ASSERT(std::isfinite(length(mEyeBefore)));
    }

    bool ScreenEffects::show(const Texture2D& scene, Vector2 part, const ScreenLook& look, const View* pView, const RenderTexture2D* pTarget)
    {
        const CostPart cost("Screen effects");
        if (mHasFailed || !CORE_ASSERT(scene.id != 0) || !CORE_ASSERT(part.x > 0.0f && part.y > 0.0f))
        {
            return false;
        }
        if (!load() || !fit(scene.width, scene.height))
        {
            TraceLog(LOG_WARNING, "SCREEN EFFECTS: the graphics driver can't do them, so they're off");
            mHasFailed = true;
            return false;
        }
        if (look.bloom > 0.0f)
        {
            makeBloom(scene, part);
        }
        const Vector2 texel = { 1.0f / (float)scene.width, 1.0f / (float)scene.height };
        mScreen.set("texel", texel);
        mScreen.set("furthest", Vector2{ (part.x - 0.5f) * texel.x, (part.y - 0.5f) * texel.y });
        mScreen.set("whole", Vector2{ part.x * texel.x, part.y * texel.y });
        mScreen.set("bloom", std::clamp(look.bloom, 0.0f, 1.0f));
        mScreen.set("exposure", look.exposure);
        const float warmth = std::clamp(look.warmth, -1.0f, 1.0f);
        mScreen.set("tint", Vector3{ 1.0f + 0.22f * warmth, 1.0f + 0.02f * warmth, 1.0f - 0.25f * warmth });
        mScreen.set("contrast", look.contrast);
        mScreen.set("saturation", look.saturation);
        mScreen.set("vignette", look.vignette);
        mScreen.set("sharpening", look.sharpening);
        mScreen.set("grain", look.grain);
        mScreen.set("isExact", look.isExact ? 1 : 0);
        mSeed = std::fmod(mSeed + 1.0f, 64.0f);
        mScreen.set("seed", mSeed);
        followCamera(look, pView);
        const bool hasSolids = pView != nullptr && look.blur.pSolids != nullptr && look.blur.pSolids->areFor(*pView);
        const TextureHandle clouds = look.blur.pSky != nullptr ? look.blur.pSky->getCloudDistances() : TextureHandle{};
        mScreen.set("hasSolids", hasSolids ? 1 : 0);
        mScreen.set("hasClouds", clouds.id != 0 ? 1 : 0);
        mScreen.set("cloudSize", Vector2{ (float)clouds.width, (float)clouds.height });
        rlDrawRenderBatchActive();
        if (pTarget != nullptr)
        {
            BeginTextureMode(*pTarget);
        }
        rlDisableColorBlend();
        beginShader(mScreen);
        mScreen.set("bloomMap", mLevels[0].texture);
        mScreen.set("solidMap", hasSolids ? look.blur.pSolids->getDistances() : mLevels[0].texture);
        mScreen.set("cloudFarMap", clouds.id != 0 ? clouds : mLevels[0].texture);
        const Rectangle window = getWindowArea();
        fillWithPicture(scene, { 0.0f, 0.0f, part.x, part.y }, { window.width, window.height });
        endShader();
        rlEnableColorBlend();
        if (pTarget != nullptr)
        {
            EndTextureMode();
        }
        return true;
    }
}
