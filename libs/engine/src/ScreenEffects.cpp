#include "engine/ScreenEffects.h"

#include "shaders/bloom_down.frag.h"
#include "shaders/bloom_up.frag.h"
#include "shaders/lens_water.frag.h"
#include "shaders/measure_light.frag.h"
#include "shaders/picture.vert.h"
#include "shaders/screen.frag.h"
#include "shaders/screen_lens.frag.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "core/Assert.h"
#include "engine/FrameCosts.h"
#include "engine/Nooks.h"
#include "engine/Rays.h"
#include "engine/ScreenShader.h"
#include "engine/Sky.h"
#include "engine/View.h"

namespace engine
{
    namespace
    {
        constexpr int SMALLEST_LEVEL = 8; // Pixels
        constexpr float SPILL = 0.62f; // How much of each level comes from the blurrier one below it
        constexpr float LONGEST_TIME = 3600.0f; // Seconds that shaders are told, as larger numbers get coarse

        // Whether it has any of what only the larger shader does
        [[nodiscard]] bool needsLens(const ScreenLook& look)
        {
            CORE_ASSERT(look.colorSteps >= 0);
            return look.colorTable.id != 0 || look.fringes > 0.0f || look.bend != 0.0f || look.pixelSize > 1.0f || look.colorSteps > 1 || look.lines.width > 0.0f;
        }

        Vector3 findLight(Color color)
        {
            const auto lighten = [](unsigned char shown) { return std::pow((float)shown / 255.0f, 2.2f); };
            CORE_ASSERT(lighten(255) == 1.0f);
            return { lighten(color.r), lighten(color.g), lighten(color.b) };
        }

        // What's drawn next goes there, over the whole of it
        void begin(const RenderTexture2D* pTarget)
        {
            rlDrawRenderBatchActive();
            if (pTarget != nullptr)
            {
                CORE_ASSERT(pTarget->id != 0);
                BeginTextureMode(*pTarget);
            }
            rlDisableColorBlend();
        }

        void end(const RenderTexture2D* pTarget)
        {
            endShader();
            rlEnableColorBlend();
            if (pTarget != nullptr)
            {
                CORE_ASSERT(pTarget->id != 0);
                EndTextureMode();
            }
        }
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
        mLensScreen = Shader(shaders::PICTURE_VERT, shaders::SCREEN_LENS_FRAG);
        mMeasure = Shader(shaders::PICTURE_VERT, shaders::MEASURE_LIGHT_FRAG);
        return mDown.isLoaded() && mUp.isLoaded() && mScreen.isLoaded() && mLensScreen.isLoaded() && mMeasure.isLoaded();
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
        std::for_each(mExposures.begin(), mExposures.end(), freePictureTarget);
        std::for_each(mCopies.begin(), mCopies.end(), freePictureTarget);
        mLensBlur.unload();
        mDown = {};
        mUp = {};
        mScreen = {};
        mLensScreen = {};
        mMeasure = {};
        mHasExposure = false;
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

    void ScreenEffects::makeBloom(const Texture2D& scene, Vector2 part, const ScreenLook& look)
    {
        CORE_ASSERT(mLevelCount > 0);
        CORE_ASSERT(part.x <= (float)scene.width && part.y <= (float)scene.height);
        rlDisableColorBlend();
        mDown.set("brightest", std::max(look.bloomFrom, 0.0f));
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

    void ScreenEffects::adapt(const Texture2D& scene, Vector2 part, const ScreenLook& look)
    {
        const Adapting& adapting = look.adapting;
        const bool isNew = !mHasExposure;
        mHasExposure = adapting.seconds > 0.0f && !mHasFailed;
        for (RenderTexture2D& target : mExposures)
        {
            target = mHasExposure && target.id == 0 ? makePictureTarget(1, 1) : target;
            mHasExposure = mHasExposure && target.id != 0;
        }
        if (!mHasExposure)
        {
            return;
        }
        std::swap(mExposures[0], mExposures[1]);
        CORE_ASSERT(mExposures[0].id != mExposures[1].id);
        CORE_ASSERT(scene.width > 0 && scene.height > 0);
        mMeasure.set("whole", Vector2{ part.x / (float)scene.width, part.y / (float)scene.height });
        mMeasure.set("least", std::max(adapting.least, 0.01f));
        mMeasure.set("most", std::max(adapting.most, adapting.least));
        mMeasure.set("share", isNew ? 1.0f : std::min(1.0f - std::exp(-3.0f * GetFrameTime() / adapting.seconds), 0.999f));
        begin(&mExposures[0]);
        beginShader(mMeasure);
        mMeasure.set("beforeMap", mExposures[1].texture);
        fillWithPicture(scene, { 0.0f, 0.0f, part.x, part.y }, { 1.0f, 1.0f });
        end(&mExposures[0]);
    }

    void ScreenEffects::followCamera(Shader& shader, const ScreenLook& look, const View* pView)
    {
        constexpr float SHUTTER = 1.0f / 24.0f; // As long as a film camera can
        constexpr float MOST = 12.0f; // Frames, as quick screens show many in that time
        const MotionBlur& blur = look.blur;
        const float dt = GetFrameTime();
        const bool isSeen = pView != nullptr && pView->area.width > 0.0f;
        const bool isOn = blur.amount > 0.0f && isSeen;
        shader.set("blur", isOn && mHasBefore && dt > 0.0f ? std::min(std::clamp(blur.amount, 0.0f, 1.0f) * SHUTTER / dt, MOST) : 0.0f);
        mHasBefore = isOn;
        if (isSeen)
        {
            uploadEye(shader, *pView);
        }
        if (!isOn)
        {
            return;
        }
        CORE_ASSERT(dt >= 0.0f);
        shader.set("toBefore", mBefore);
        shader.set("moved", pView->position - mEyeBefore);
        shader.set("blurNearest", blur.nearest);
        shader.set("solidForward", Vector3{ -pView->view.m2, -pView->view.m6, -pView->view.m10 });
        mBefore = pView->view * pView->projection;
        mEyeBefore = pView->position;
        CORE_ASSERT(std::isfinite(length(mEyeBefore)));
    }

    void ScreenEffects::setLook(Shader& shader, const ScreenLook& look)
    {
        const float warmth = std::clamp(look.warmth, -1.0f, 1.0f);
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(std::isfinite(look.exposure));
        shader.set("bloom", std::clamp(look.bloom, 0.0f, 1.0f));
        shader.set("exposure", look.exposure);
        shader.set("adapts", mHasExposure ? 1 : 0);
        shader.set("tone", (int)look.tone);
        shader.set("tint", Vector3{ 1.0f + 0.22f * warmth, 1.0f + 0.02f * warmth, 1.0f - 0.25f * warmth });
        shader.set("wash", findLight(look.tint));
        shader.set("contrast", look.contrast);
        shader.set("saturation", look.saturation);
        shader.set("vignette", look.vignette);
        shader.set("sharpening", look.sharpening);
        shader.set("grain", look.grain);
        shader.set("isExact", look.isExact ? 1 : 0);
        mSeed = std::fmod(mSeed + 1.0f, 64.0f);
        shader.set("seed", mSeed);
    }

    void ScreenEffects::setLens(Shader& shader, const ScreenLook& look, Vector2 size)
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        shader.set("screenSize", size);
        shader.set("fringes", std::clamp(look.fringes, 0.0f, 1.0f));
        shader.set("bend", std::clamp(look.bend, -1.0f, 1.0f));
        shader.set("lineColor", findLight(look.lines.color));
        shader.set("pixelSize", std::max(look.pixelSize, 0.0f));
        shader.set("colorSteps", (float)look.colorSteps);
        shader.set("tableSize", look.colorTable.id != 0 ? (float)look.colorTable.height : 0.0f);
        shader.set("tableAmount", std::clamp(look.colorTableAmount, 0.0f, 1.0f));
    }

    void ScreenEffects::setMaps(Shader& shader, const ScreenLook& look, const View* pView)
    {
        const Nooks* pSolids = look.pDistances != nullptr ? look.pDistances : look.blur.pSolids;
        const bool hasSolids = pView != nullptr && pSolids != nullptr && pSolids->haveDistancesFor(*pView);
        const TextureHandle clouds = look.blur.pSky != nullptr ? look.blur.pSky->getCloudDistances() : TextureHandle{};
        const TextureHandle& none = mLevels[0].texture; // Every one needs something, even when it isn't read
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(none.id != 0);
        shader.set("hasSolids", hasSolids ? 1 : 0);
        shader.set("hasClouds", clouds.id != 0 ? 1 : 0);
        shader.set("cloudSize", Vector2{ (float)clouds.width, (float)clouds.height });
        shader.set("lineWidth", hasSolids && look.lines.width > 0.0f ? std::max(look.lines.width, look.pixelSize * 2.0f) : 0.0f);
        shader.set("bloomMap", none);
        shader.set("solidMap", hasSolids ? pSolids->getDistances() : none);
        shader.set("cloudFarMap", clouds.id != 0 ? clouds : none);
        shader.set("exposureMap", mHasExposure ? mExposures[0].texture : none);
        shader.set("tableMap", look.colorTable.id != 0 ? look.colorTable : none);
    }

    void ScreenEffects::drawScreen(const Texture2D& scene, Vector2 part, const ScreenLook& look, const View* pView, Vector2 size)
    {
        const bool hasLens = needsLens(look);
        Shader& shader = hasLens ? mLensScreen : mScreen;
        const Vector2 texel = { 1.0f / (float)scene.width, 1.0f / (float)scene.height };
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        if (look.bend != 0.0f || look.fringes > 0.0f)
        {
            SetTextureFilter(scene, TEXTURE_FILTER_BILINEAR); // As it's read between its pixels
        }
        shader.set("texel", texel);
        shader.set("furthest", Vector2{ (part.x - 0.5f) * texel.x, (part.y - 0.5f) * texel.y });
        shader.set("whole", Vector2{ part.x * texel.x, part.y * texel.y });
        setLook(shader, look);
        if (hasLens)
        {
            setLens(shader, look, size);
        }
        followCamera(shader, look, pView);
        beginShader(shader);
        setMaps(shader, look, pView);
        fillWithPicture(scene, { 0.0f, 0.0f, part.x, part.y }, size);
    }

    bool ScreenEffects::fitCopies(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        for (RenderTexture2D& copy : mCopies)
        {
            if (copy.id != 0 && copy.texture.width == width && copy.texture.height == height)
            {
                continue;
            }
            freePictureTarget(copy);
            copy = makePictureTarget(width, height);
        }
        const bool isWhole = std::all_of(mCopies.begin(), mCopies.end(), [](const RenderTexture2D& copy) { return copy.id != 0; });
        CORE_ASSERT(!isWhole || mCopies[0].id != mCopies[1].id);
        return isWhole;
    }

    void ScreenEffects::runShaders(const std::vector<Shader*>& shaders, const ScreenLook& look, const View* pView, const RenderTexture2D* pTarget)
    {
        const CostPart cost("Camera shaders");
        const bool hasDistances = pView != nullptr && look.pDistances != nullptr && look.pDistances->haveDistancesFor(*pView);
        const Rectangle window = getWindowArea();
        CORE_ASSERT(!shaders.empty());
        for (std::size_t i = 0; i < shaders.size(); i++)
        {
            Shader& shader = *shaders[i];
            const Texture2D& from = mCopies[i % 2].texture;
            const Vector2 size = { (float)from.width, (float)from.height };
            const bool isLast = i + 1 == shaders.size();
            const RenderTexture2D* pTo = isLast ? pTarget : &mCopies[(i + 1) % 2];
            shader.set("pixel", Vector2{ 1.0f / size.x, 1.0f / size.y });
            shader.set("size", size);
            shader.set("time", mSeconds);
            shader.set("hasDistances", hasDistances ? 1 : 0);
            shader.set("cameraBend", std::clamp(look.bend, -1.0f, 1.0f));
            if (pView != nullptr && pView->area.width > 0.0f)
            {
                uploadEye(shader, *pView);
            }
            begin(pTo);
            beginShader(shader);
            shader.set("distanceMap", hasDistances ? look.pDistances->getDistances() : mLevels[0].texture);
            fillWithPicture(from, { 0.0f, 0.0f, size.x, size.y }, pTo == nullptr ? Vector2{ window.width, window.height } : size);
            end(pTo);
        }
        CORE_ASSERT(mCopies[0].id != 0);
    }

    std::vector<Shader*> ScreenEffects::listShaders(const ScreenLook& look)
    {
        std::vector<Shader*> shaders;
        CORE_ASSERT(look.shaders.size() < 1000);
        if (look.sinceWater >= 0.0f && look.sinceWater < WATER_DRIES)
        {
            if (!mLensWater.isLoaded())
            {
                mLensWater = Shader(shaders::PICTURE_VERT, shaders::LENS_WATER_FRAG);
            }
            mLensSeed += look.sinceWater < mSinceWater || mSinceWater < 0.0f ? 7.0f : 0.0f; // Other drops each time
            mLensSeed = std::fmod(mLensSeed, 700.0f);
            mLensWater.set("sinceWater", look.sinceWater);
            mLensWater.set("seed", mLensSeed);
            mLensWater.set("shows", std::clamp(look.waterShows, 0.0f, 1.0f));
            mLensWater.isLoaded() ? shaders.push_back(&mLensWater) : void();
        }
        mSinceWater = look.sinceWater;
        for (ScreenShader* pOwn : look.shaders)
        {
            Shader* pShader = CORE_ASSERT(pOwn != nullptr) ? pOwn->getShader() : nullptr;
            pShader != nullptr ? shaders.push_back(pShader) : void();
        }
        return shaders;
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
        mSeconds = std::fmod(mSeconds + GetFrameTime(), LONGEST_TIME);
        const TextureHandle* pBlurred = pView != nullptr ? mLensBlur.blur(scene, part, look, *pView) : nullptr;
        const TextureHandle& seen = pBlurred != nullptr ? *pBlurred : scene;
        const Vector2 used = pBlurred != nullptr ? Vector2{ (float)seen.width, (float)seen.height } : part;
        if (look.bloom > 0.0f)
        {
            makeBloom(seen, used, look);
        }
        adapt(seen, used, look);

        const Rectangle window = getWindowArea();
        const std::vector<Shader*> shaders = listShaders(look);
        // In real pixels, which a window can have more of than its size says
        const int wide = pTarget != nullptr ? pTarget->texture.width : GetRenderWidth();
        const int high = pTarget != nullptr ? pTarget->texture.height : GetRenderHeight();
        const bool hasShaders = !shaders.empty() && fitCopies(wide, high);
        const RenderTexture2D* pTo = hasShaders ? &mCopies[0] : pTarget;
        begin(pTo);
        drawScreen(seen, used, look, pView, pTo != nullptr ? Vector2{ (float)wide, (float)high } : Vector2{ window.width, window.height });
        end(pTo);
        if (hasShaders)
        {
            runShaders(shaders, look, pView, pTarget);
        }
        return true;
    }
}
