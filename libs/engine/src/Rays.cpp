#include "engine/Rays.h"

#include "shaders/picture.vert.h"
#include "shaders/ray_blend.frag.h"
#include "shaders/ray_bounces.frag.h"
#include "shaders/ray_guides.frag.h"
#include "shaders/ray_shadows.frag.h"
#include "shaders/ray_smooth.frag.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "RayGuides.h"
#include "RayScene.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int SHADOW_SMOOTHINGS = 3; // Odd numbers of times, as they go back and forth between two pictures
        constexpr int BOUNCE_SMOOTHINGS = 5;
        constexpr std::size_t SOURCES_AT_ONCE = 4;

        // Where everything is, and which way it faces
        RenderTexture2D makeSolidTarget(int width, int height)
        {
            RenderTexture2D target = makePictureTarget(width, height);
            CORE_ASSERT(width > 0 && height > 0);
            if (target.id == 0)
            {
                return target;
            }
            rlTextureParameters(target.texture.id, RL_TEXTURE_MIN_FILTER, RL_TEXTURE_FILTER_NEAREST);
            rlTextureParameters(target.texture.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_NEAREST);
            target.depth = { rlLoadTextureDepth(width, height, false), width, height, 1, 0 };
            rlTextureParameters(target.depth.id, RL_TEXTURE_MIN_FILTER, RL_TEXTURE_FILTER_NEAREST);
            rlTextureParameters(target.depth.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_NEAREST);
            rlTextureParameters(target.depth.id, RL_TEXTURE_WRAP_S, RL_TEXTURE_WRAP_CLAMP);
            rlTextureParameters(target.depth.id, RL_TEXTURE_WRAP_T, RL_TEXTURE_WRAP_CLAMP);
            rlFramebufferAttach(target.id, target.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
            CORE_ASSERT(rlFramebufferComplete(target.id));
            return target;
        }

        void freeSolidTarget(RenderTexture2D& target)
        {
            if (target.depth.id != 0)
            {
                rlUnloadTexture(target.depth.id);
                target.depth = {};
            }
            freePictureTarget(target);
            CORE_ASSERT(target.id == 0);
        }

        Vector2 getTexel(const RenderTexture2D& target)
        {
            CORE_ASSERT(target.texture.width > 0 && target.texture.height > 0);
            return { 1.0f / (float)target.texture.width, 1.0f / (float)target.texture.height };
        }

        // The same lens, seeing everything moved by part of a pixel
        Matrix shiftLens(Matrix lens, Vector2 by, Vector2 size)
        {
            CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
            CORE_ASSERT(std::abs(by.x) <= 1.0f && std::abs(by.y) <= 1.0f);
            lens.m8 -= 2.0f * by.x / size.x;
            lens.m9 -= 2.0f * by.y / size.y;
            return lens;
        }

        Vector2 getToDepth(const Matrix& lens)
        {
            return { -0.5f * lens.m14, 0.5f - 0.5f * lens.m10 };
        }
    }

    void uploadEye(Shader& shader, const View& view)
    {
        const Matrix& seen = view.view;
        const Matrix& lens = view.projection;
        if (!CORE_ASSERT(shader.isLoaded()) || !CORE_ASSERT(lens.m0 != 0.0f && lens.m5 != 0.0f))
        {
            return;
        }
        const Vector3 right = { seen.m0, seen.m4, seen.m8 };
        const Vector3 up = { seen.m1, seen.m5, seen.m9 };
        const Vector3 ahead = { -seen.m2, -seen.m6, -seen.m10 };
        shader.set("rayCorner", ahead + right * ((lens.m8 - 1.0f) / lens.m0) + up * ((lens.m9 - 1.0f) / lens.m5));
        shader.set("rayAcross", right * (2.0f / lens.m0));
        shader.set("rayAlong", up * (2.0f / lens.m5));
        shader.set("eye", view.position);
        const Vector2 toDepth = getToDepth(lens);
        shader.set("depthScale", toDepth.x);
        shader.set("depthEnd", toDepth.y);
    }

    Rays::Rays() : mpScene(std::make_unique<RayScene>())
    {
    }

    Rays::~Rays() = default;

    void Rays::freeTargets()
    {
        CORE_ASSERT(IsWindowReady());
        std::for_each(mSolids.begin(), mSolids.end(), freeSolidTarget);
        for (Finding& finding : mFindings)
        {
            std::for_each(finding.settled.begin(), finding.settled.end(), freePictureTarget);
            freePictureTarget(finding.smooth);
            finding.lastFrame = 0;
        }
        freePictureTarget(mRaw);
        freePictureTarget(mSpare);
        mpGuides = nullptr;
        mIsReady = false;
        mHasSolidsBefore = false;
        mSolidFrames = 0;
    }

    void Rays::rest()
    {
        if (mRaw.id != 0)
        {
            freeTargets();
        }
        CORE_ASSERT(mRaw.id == 0);
        CORE_ASSERT(!mIsReady);
    }

    void Rays::unload()
    {
        freeTargets();
        mpScene->unload();
        mShadows = {};
        mBounces = {};
        mBlend = {};
        mSmoothen = {};
        mGuide = {};
        mHasFailed = false;
    }

    bool Rays::fit(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        if (mRaw.id != 0 && mRaw.texture.width == width && mRaw.texture.height == height)
        {
            return true;
        }
        freeTargets();
        if (!mShadows.isLoaded())
        {
            mShadows = Shader(shaders::PICTURE_VERT, shaders::RAY_SHADOWS_FRAG);
            mBounces = Shader(shaders::PICTURE_VERT, shaders::RAY_BOUNCES_FRAG);
            mBlend = Shader(shaders::PICTURE_VERT, shaders::RAY_BLEND_FRAG);
            mSmoothen = Shader(shaders::PICTURE_VERT, shaders::RAY_SMOOTH_FRAG);
            mGuide = Shader(shaders::PICTURE_VERT, shaders::RAY_GUIDES_FRAG);
        }
        std::generate(mSolids.begin(), mSolids.end(), [width, height]() { return makeSolidTarget(width, height); });
        const auto make = [width, height]() { return makePictureTarget(width, height); };
        for (Finding& finding : mFindings)
        {
            std::generate(finding.settled.begin(), finding.settled.end(), make);
            finding.smooth = make();
        }
        mRaw = make();
        mSpare = make();
        const bool areLoaded = mShadows.isLoaded() && mBounces.isLoaded() && mBlend.isLoaded() && mSmoothen.isLoaded() && mGuide.isLoaded();
        const bool areMade = std::all_of(mFindings.begin(), mFindings.end(), [](const Finding& finding)
        {
            return finding.settled[0].id != 0 && finding.settled[1].id != 0 && finding.smooth.id != 0;
        });
        return areLoaded && areMade && mRaw.id != 0 && mSpare.id != 0;
    }

    bool Rays::beginSolids(const View& view, std::span<Shader* const> shaders)
    {
        const int width = (int)view.area.width;
        const int height = (int)view.area.height;
        mIsReady = false;
        mpGuides = nullptr;
        if (mHasFailed || width < 2 || height < 2 || view.isBothEyes)
        {
            return false;
        }
        if (!fit(width, height))
        {
            TraceLog(LOG_WARNING, "LIGHTING: there's no room to follow rays, so light stays simpler");
            freeTargets();
            mHasFailed = true;
            return false;
        }
        mNow = 1 - mNow;
        mFrame++;
        mView = view;
        mView.target = mSolids[mNow];
        mView.area = { 0.0f, 0.0f, (float)width, (float)height };
        mView.projection = shiftLens(view.projection, view.shift, { (float)width, (float)height });
        mpGuides = view.pGuides != nullptr && view.pGuides->isReady ? view.pGuides : nullptr;
        for (Shader* pShader : shaders)
        {
            uploadEye(*pShader, mView);
            pShader->set("texel", getTexel(mRaw));
        }
        beginView(mView, BLANK);
        rlDisableColorBlend(); // What it draws aren't colours
        CORE_ASSERT(mSolids[mNow].id != 0);
        return true;
    }

    void Rays::endSolids()
    {
        CORE_ASSERT(mSolids[mNow].id != 0);
        endView(mView);
        rlEnableColorBlend();
        for (Shader* pShader : { &mShadows, &mBounces, &mBlend, &mSmoothen, &mGuide })
        {
            uploadEye(*pShader, mView);
            pShader->set("texel", getTexel(mRaw));
        }
        mBlend.set("toBefore", mBefore);
        mBefore = mView.view * mView.projection;
        mHasSolidsBefore = mSolidFrames > 0;
        mSolidFrames++;
        mIsReady = true;
        CORE_ASSERT(mFrame > 0);
    }

    // Draws over the whole target, from a picture that fits it exactly
    void Rays::run(const Shader& shader, const RenderTexture2D& picture, const RenderTexture2D& to) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(picture.texture.id != to.texture.id);
        const Vector2 size = { (float)to.texture.width, (float)to.texture.height };
        fillWithPicture(picture.texture, { 0.0f, 0.0f, size.x, size.y }, size);
        endShader();
        EndTextureMode();
    }

    void Rays::fillGuides()
    {
        if (mpGuides == nullptr)
        {
            return;
        }
        CORE_ASSERT(mIsReady);
        rlDisableColorBlend();
        mGuide.set("spread", 2.0f / (mView.projection.m5 * mView.area.height));
        // In the order of the numbers in ray_guides.frag.hlsl
        const std::array<const RenderTexture2D*, 4> pictures = { &mpGuides->normals, &mpGuides->diffuse, &mpGuides->mirror, &mpGuides->reflected };
        for (std::size_t i = 0; i < pictures.size(); i++)
        {
            CORE_ASSERT(pictures[i]->texture.width == mRaw.texture.width && pictures[i]->texture.height == mRaw.texture.height);
            mGuide.set("what", (int)i);
            BeginTextureMode(*pictures[i]);
            beginShader(mGuide);
            mGuide.set("depthMap", mSolids[mNow].depth);
            mGuide.set("solidMap", mSolids[mNow].texture);
            run(mGuide, mSolids[mNow], *pictures[i]);
        }
        rlEnableColorBlend();
    }

    void Rays::settle(Finding& finding, bool isBounced)
    {
        const std::size_t before = 1 - mNow;
        const bool hasBefore = finding.lastFrame + 1 == mFrame && mHasSolidsBefore;
        CORE_ASSERT(mIsReady);
        mBlend.set("hasBefore", hasBefore ? 1.0f : 0.0f);
        mBlend.set("isBounced", isBounced ? 1.0f : 0.0f);
        BeginTextureMode(finding.settled[mNow]);
        beginShader(mBlend);
        mBlend.set("beforeMap", finding.settled[before].texture);
        mBlend.set("depthMap", mSolids[mNow].depth);
        mBlend.set("solidMap", mSolids[mNow].texture);
        mBlend.set("solidBeforeMap", mSolids[before].texture);
        run(mBlend, mRaw, finding.settled[mNow]);
        finding.lastFrame = mFrame;
        CORE_ASSERT(before != mNow);
    }

    void Rays::smoothen(Finding& finding, int times, bool isBounced)
    {
        CORE_ASSERT(times % 2 == 1);
        CORE_ASSERT(finding.lastFrame == mFrame);
        mSmoothen.set("isBounced", isBounced ? 1.0f : 0.0f);
        for (int i = 0; i < times; i++)
        {
            const RenderTexture2D& from = i == 0 ? finding.settled[mNow] : i % 2 == 1 ? finding.smooth : mSpare;
            const RenderTexture2D& to = i % 2 == 0 ? finding.smooth : mSpare;
            mSmoothen.set("reach", (float)(1 << i));
            BeginTextureMode(to);
            beginShader(mSmoothen);
            mSmoothen.set("solidMap", mSolids[mNow].texture);
            run(mSmoothen, from, to);
        }
    }

    void Rays::forgetShadows()
    {
        CORE_ASSERT(BOUNCES < mFindings.size());
        std::for_each(mFindings.begin(), mFindings.begin() + BOUNCES, [](Finding& finding) { finding.lastFrame = 0; });
    }

    void Rays::traceShadows(const std::array<int, MOST_SOURCES>& sources)
    {
        CORE_ASSERT(mIsReady);
        rlDisableColorBlend();
        for (std::size_t i = 0; i < MOST_SOURCES / SOURCES_AT_ONCE; i++)
        {
            const std::size_t first = i * SOURCES_AT_ONCE;
            const Vector4 some = { (float)sources[first], (float)sources[first + 1], (float)sources[first + 2], (float)sources[first + 3] };
            CORE_ASSERT(i < BOUNCES);
            Finding& finding = mFindings[i];
            if (std::max({ some.x, some.y, some.z, some.w }) < -1.0f)
            {
                continue; // Nothing here is ever asked for
            }
            mShadows.set("sources", some);
            const RenderTexture2D& raw = mpGuides != nullptr ? finding.smooth : mRaw;
            BeginTextureMode(raw);
            beginShader(mShadows);
            mShadows.set("depthMap", mSolids[mNow].depth);
            mShadows.set("solidMap", mSolids[mNow].texture);
            run(mShadows, mSolids[mNow], raw);
            if (mpGuides != nullptr)
            {
                continue;
            }
            settle(finding, false);
            smoothen(finding, SHADOW_SMOOTHINGS, false);
        }
        rlEnableColorBlend();
    }

    void Rays::traceBounces(const Texture2D& baked)
    {
        CORE_ASSERT(mIsReady);
        CORE_ASSERT(mBounces.isLoaded());
        rlDisableColorBlend();
        const RenderTexture2D& raw = mpGuides != nullptr ? mFindings[BOUNCES].smooth : mRaw;
        BeginTextureMode(raw);
        beginShader(mBounces);
        mBounces.set("depthMap", mSolids[mNow].depth);
        mBounces.set("solidMap", mSolids[mNow].texture);
        if (baked.id != 0)
        {
            mBounces.set("bakedMap", baked);
        }
        run(mBounces, mSolids[mNow], raw);
        if (mpGuides == nullptr)
        {
            settle(mFindings[BOUNCES], true);
            smoothen(mFindings[BOUNCES], BOUNCE_SMOOTHINGS, true);
        }
        rlEnableColorBlend();
    }

    bool Rays::areFor(const View& view) const
    {
        if (!mIsReady || view.isBothEyes)
        {
            return false;
        }
        CORE_ASSERT(mRaw.id != 0);
        const bool isSamePlace = distance(view.position, mView.position) < 1e-4f && std::abs(view.view.m2 - mView.view.m2) < 1e-4f &&
                                 std::abs(view.view.m6 - mView.view.m6) < 1e-4f;
        return isSamePlace && std::abs(view.projection.m5 - mView.projection.m5) < 1e-3f && view.area.x == 0.0f && view.area.y == 0.0f;
    }

    void Rays::upload(Shader& shader, const View& view) const
    {
        CORE_ASSERT(shader.isLoaded());
        if (!areFor(view))
        {
            shader.set("rayPlace", Vector4{});
            return;
        }
        CORE_ASSERT(view.area.width > 0.0f);
        shader.set("rayPlace", Vector4{ view.shift.x - mView.shift.x, view.shift.y - mView.shift.y, mView.area.width / view.area.width, mView.area.height / view.area.height });
        shader.set("raySize", Vector2{ mView.area.width, mView.area.height });
    }

    void Rays::bind(int slot) const
    {
        CORE_ASSERT(slot > 0);
        if (!mIsReady)
        {
            return;
        }
        const std::array<unsigned int, 4> pictures = { mFindings[0].smooth.texture.id, mFindings[1].smooth.texture.id, mFindings[BOUNCES].smooth.texture.id,
                                                       mSolids[mNow].texture.id };
        for (std::size_t i = 0; i < pictures.size(); i++)
        {
            rlActiveTextureSlot(slot + (int)i);
            rlEnableTexture(pictures[i]);
        }
        rlActiveTextureSlot(0);
        CORE_ASSERT(pictures[0] != 0);
    }
}
