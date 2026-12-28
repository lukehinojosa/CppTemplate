#include "engine/Rays.h"

#include "shaders/picture.vert.h"
#include "shaders/ray_blend.frag.h"
#include "shaders/ray_bounces.frag.h"
#include "shaders/ray_guides.frag.h"
#include "shaders/ray_shadows.frag.h"
#include "shaders/ray_shared.frag.h"
#include "shaders/ray_smooth.frag.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "RayGuides.h"
#include "RayScene.h"
#include "core/Assert.h"
#include "engine/ComputeShader.h"

namespace engine
{
    namespace
    {
        constexpr int SHADOW_SMOOTHINGS = 3; // Odd numbers of times, as they go back and forth between two pictures
        constexpr int BOUNCE_SMOOTHINGS = 5;
        constexpr std::size_t SOURCES_AT_ONCE = 4;
        constexpr std::array<std::string_view, 4> BOUNCES_NAMES = { "none", "automatic", "quick", "fine" };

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

        template<typename AnyShader> void tellEye(AnyShader& shader, const View& view)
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
    }

    const char* getName(Bounces bounces)
    {
        const std::size_t which = (std::size_t)bounces;
        CORE_ASSERT(which < BOUNCES_NAMES.size());
        return BOUNCES_NAMES[std::min(which, BOUNCES_NAMES.size() - 1)].data();
    }

    Bounces findBounces(std::string_view name, Bounces other)
    {
        const auto it = std::find(BOUNCES_NAMES.begin(), BOUNCES_NAMES.end(), name);
        CORE_ASSERT(!BOUNCES_NAMES.empty());
        return it != BOUNCES_NAMES.end() ? (Bounces)(it - BOUNCES_NAMES.begin()) : other;
    }

    Bounces RayParts::pickBounces(bool hasBakedLight) const
    {
        if (bounces != Bounces::AUTOMATIC)
        {
            return bounces;
        }
        return hasBakedLight ? Bounces::NONE : Bounces::QUICK;
    }

    void uploadEye(Shader& shader, const View& view)
    {
        tellEye(shader, view);
    }

    void uploadEye(ComputeShader& shader, const View& view)
    {
        tellEye(shader, view);
    }

    Rays::Rays() : mpScene(std::make_unique<RayScene>())
    {
    }

    Rays::~Rays() = default;

    void Rays::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        std::for_each(mEyes.begin(), mEyes.end(), [by](Eye& eye) { eye.before = makeTranslation(by) * eye.before; });
    }

    void Rays::forget()
    {
        CORE_ASSERT(mEye < mEyes.size());
        std::for_each(mEyes.begin(), mEyes.end(), [](Eye& eye) { eye.isReady = false; });
    }

    void Rays::freeEye(Eye& eye)
    {
        CORE_ASSERT(IsWindowReady());
        std::for_each(eye.solids.begin(), eye.solids.end(), freeSolidTarget);
        for (Finding& finding : eye.findings)
        {
            std::for_each(finding.settled.begin(), finding.settled.end(), freePictureTarget);
            freePictureTarget(finding.smooth);
        }
        eye = {};
        CORE_ASSERT(eye.solids[0].id == 0);
    }

    void Rays::freeTargets()
    {
        CORE_ASSERT(IsWindowReady());
        std::for_each(mEyes.begin(), mEyes.end(), freeEye);
        freePictureTarget(mRaw);
        freePictureTarget(mSpare);
        freePictureTarget(mShared);
        mpGuides = nullptr;
        mIsSharing = false;
        CORE_ASSERT(mRaw.id == 0);
    }

    void Rays::rest()
    {
        if (mRaw.id != 0)
        {
            freeTargets();
        }
        CORE_ASSERT(mRaw.id == 0);
        CORE_ASSERT(!mEyes[0].isReady);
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
        mShare = {};
        mHasFailed = false;
    }

    bool Rays::loadShaders()
    {
        if (!mShadows.isLoaded())
        {
            mShadows = Shader(shaders::PICTURE_VERT, shaders::RAY_SHADOWS_FRAG);
            mBounces = Shader(shaders::PICTURE_VERT, shaders::RAY_BOUNCES_FRAG);
            mBlend = Shader(shaders::PICTURE_VERT, shaders::RAY_BLEND_FRAG);
            mSmoothen = Shader(shaders::PICTURE_VERT, shaders::RAY_SMOOTH_FRAG);
            mGuide = Shader(shaders::PICTURE_VERT, shaders::RAY_GUIDES_FRAG);
            mShare = Shader(shaders::PICTURE_VERT, shaders::RAY_SHARED_FRAG);
        }
        CORE_ASSERT(IsWindowReady());
        return mShadows.isLoaded() && mBounces.isLoaded() && mBlend.isLoaded() && mSmoothen.isLoaded() && mGuide.isLoaded() && mShare.isLoaded();
    }

    bool Rays::fitEye(Eye& eye) const
    {
        const int width = mRaw.texture.width;
        const int height = mRaw.texture.height;
        CORE_ASSERT(width > 0 && height > 0);
        if (eye.solids[0].id != 0)
        {
            return true;
        }
        std::generate(eye.solids.begin(), eye.solids.end(), [width, height]() { return makeSolidTarget(width, height); });
        const auto make = [width, height]() { return makePictureTarget(width, height); };
        for (Finding& finding : eye.findings)
        {
            std::generate(finding.settled.begin(), finding.settled.end(), make);
            finding.smooth = make();
        }
        CORE_ASSERT(!eye.isReady);
        return eye.solids[0].id != 0 && eye.solids[1].id != 0 && std::all_of(eye.findings.begin(), eye.findings.end(), [](const Finding& finding)
        {
            return finding.settled[0].id != 0 && finding.settled[1].id != 0 && finding.smooth.id != 0;
        });
    }

    bool Rays::fit(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        CORE_ASSERT(mEye < mEyes.size());
        const bool isSame = mRaw.id != 0 && mRaw.texture.width == width && mRaw.texture.height == height;
        if (mEye > 0 && !isSame)
        {
            return false; // Both eyes need pictures of one size
        }
        if (!isSame)
        {
            freeTargets();
            mRaw = makePictureTarget(width, height);
            mSpare = makePictureTarget(width, height);
        }
        if (mEye > 0 && mShared.id == 0)
        {
            mShared = makePictureTarget(width, height);
        }
        return mRaw.id != 0 && mSpare.id != 0 && (mEye == 0 || mShared.id != 0) && loadShaders() && fitEye(mEyes[mEye]);
    }

    bool Rays::beginSolids(const View& view, std::span<Shader* const> shaders, std::size_t eye)
    {
        const int width = (int)view.area.width;
        const int height = (int)view.area.height;
        if (eye == 0)
        {
            forget();
            mFrame++;
            mpGuides = nullptr;
        }
        mEye = std::min(eye, MOST_EYES - 1);
        mIsSharing = false;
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
        Eye& own = mEyes[mEye];
        own.now = 1 - own.now;
        own.bounces = {};
        own.view = view;
        own.view.target = own.solids[own.now];
        own.view.area = { 0.0f, 0.0f, (float)width, (float)height };
        own.view.projection = shiftLens(view.projection, view.shift, { (float)width, (float)height });
        mpGuides = view.pGuides != nullptr && view.pGuides->isReady ? view.pGuides : nullptr;
        for (Shader* pShader : shaders)
        {
            uploadEye(*pShader, own.view);
            pShader->set("texel", getTexel(mRaw));
        }
        beginView(own.view, BLANK);
        rlDisableColorBlend(); // What it draws aren't colours
        CORE_ASSERT(own.solids[own.now].id != 0);
        return true;
    }

    void Rays::endSolids()
    {
        Eye& own = mEyes[mEye];
        CORE_ASSERT(own.solids[own.now].id != 0);
        endView(own.view);
        rlEnableColorBlend();
        for (Shader* pShader : { &mShadows, &mBounces, &mBlend, &mSmoothen, &mGuide, &mShare })
        {
            uploadEye(*pShader, own.view);
            pShader->set("texel", getTexel(mRaw));
        }
        mBlend.set("toBefore", own.before);
        own.before = own.view.view * own.view.projection;
        own.hasSolidsBefore = own.solidFrames > 0;
        own.solidFrames++;
        own.isReady = true;
        mIsSharing = mEye > 0 && mEyes[0].isReady;
        for (Shader* pShader : { &mShadows, &mBounces, &mBlend, &mSmoothen })
        {
            pShader->set("isSharing", mIsSharing ? 1.0f : 0.0f);
        }
        mShadows.set("isRaw", mpGuides != nullptr ? 1.0f : 0.0f);
        mBounces.set("isRaw", mpGuides != nullptr ? 1.0f : 0.0f);
        CORE_ASSERT(mFrame > 0);
    }

    void Rays::findShared()
    {
        if (!mIsSharing)
        {
            return;
        }
        const Eye& own = mEyes[mEye];
        const Eye& other = mEyes[0];
        CORE_ASSERT(mEye > 0 && other.isReady);
        CORE_ASSERT(mShared.id != 0);
        const Matrix toOther = other.view.view * other.view.projection;
        for (Shader* pShader : { &mShare, &mShadows, &mBounces })
        {
            pShader->set("toOther", toOther);
        }
        rlDisableColorBlend();
        BeginTextureMode(mShared);
        beginShader(mShare);
        mShare.set("depthMap", own.solids[own.now].depth);
        mShare.set("solidMap", own.solids[own.now].texture);
        mShare.set("solidOtherMap", other.solids[other.now].texture);
        run(mShare, own.solids[own.now], mShared);
        rlEnableColorBlend();
    }

    void Rays::bindShared(Shader& shader, const Finding& other) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(other.smooth.id != 0);
        if (mIsSharing)
        {
            shader.set("sharedMap", mShared.texture);
            shader.set("otherMap", other.smooth.texture);
            shader.set("solidOtherMap", mEyes[0].solids[mEyes[0].now].texture);
        }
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
        const Eye& own = mEyes[mEye];
        CORE_ASSERT(own.isReady);
        rlDisableColorBlend();
        mGuide.set("spread", 2.0f / (own.view.projection.m5 * own.view.area.height));
        // In the order of the numbers in ray_guides.frag.hlsl
        const std::array<const RenderTexture2D*, 4> pictures = { &mpGuides->normals, &mpGuides->diffuse, &mpGuides->mirror, &mpGuides->reflected };
        for (std::size_t i = 0; i < pictures.size(); i++)
        {
            CORE_ASSERT(pictures[i]->texture.width == mRaw.texture.width && pictures[i]->texture.height == mRaw.texture.height);
            mGuide.set("what", (int)i);
            BeginTextureMode(*pictures[i]);
            beginShader(mGuide);
            mGuide.set("depthMap", own.solids[own.now].depth);
            mGuide.set("solidMap", own.solids[own.now].texture);
            run(mGuide, own.solids[own.now], *pictures[i]);
        }
        rlEnableColorBlend();
    }

    void Rays::settle(Finding& finding, bool isBounced, std::span<const Vector4> lit)
    {
        const Eye& own = mEyes[mEye];
        const std::size_t before = 1 - own.now;
        const bool hasBefore = finding.lastFrame + 1 == mFrame && own.hasSolidsBefore;
        CORE_ASSERT(own.isReady);
        mBlend.set("hasBefore", hasBefore ? 1.0f : 0.0f);
        mBlend.set("isBounced", isBounced ? 1.0f : 0.0f);
        mBlend.set("litCount", (int)lit.size());
        mBlend.set("lit", lit);
        BeginTextureMode(finding.settled[own.now]);
        beginShader(mBlend);
        mBlend.set("beforeMap", finding.settled[before].texture);
        mBlend.set("depthMap", own.solids[own.now].depth);
        mBlend.set("solidMap", own.solids[own.now].texture);
        mBlend.set("solidBeforeMap", own.solids[before].texture);
        if (mIsSharing)
        {
            mBlend.set("sharedMap", mShared.texture);
        }
        run(mBlend, mRaw, finding.settled[own.now]);
        finding.lastFrame = mFrame;
        CORE_ASSERT(before != own.now);
    }

    void Rays::smoothen(Finding& finding, int times, bool isBounced)
    {
        const Eye& own = mEyes[mEye];
        CORE_ASSERT(times % 2 == 1);
        CORE_ASSERT(finding.lastFrame == mFrame);
        mSmoothen.set("isBounced", isBounced ? 1.0f : 0.0f);
        for (int i = 0; i < times; i++)
        {
            const RenderTexture2D& from = i == 0 ? finding.settled[own.now] : i % 2 == 1 ? finding.smooth : mSpare;
            const RenderTexture2D& to = i % 2 == 0 ? finding.smooth : mSpare;
            mSmoothen.set("reach", (float)(1 << i));
            BeginTextureMode(to);
            beginShader(mSmoothen);
            mSmoothen.set("solidMap", own.solids[own.now].texture);
            if (mIsSharing)
            {
                mSmoothen.set("sharedMap", mShared.texture);
            }
            run(mSmoothen, from, to);
        }
    }

    void Rays::forgetShadows()
    {
        CORE_ASSERT(mEye < mEyes.size());
        for (Eye& eye : mEyes)
        {
            CORE_ASSERT(BOUNCES < eye.findings.size());
            std::for_each(eye.findings.begin(), eye.findings.begin() + BOUNCES, [](Finding& finding) { finding.lastFrame = 0; });
        }
    }

    void Rays::traceShadows(const std::array<int, MOST_SOURCES>& sources)
    {
        Eye& own = mEyes[mEye];
        CORE_ASSERT(own.isReady);
        rlDisableColorBlend();
        for (std::size_t i = 0; i < MOST_SOURCES / SOURCES_AT_ONCE; i++)
        {
            const std::size_t first = i * SOURCES_AT_ONCE;
            const Vector4 some = { (float)sources[first], (float)sources[first + 1], (float)sources[first + 2], (float)sources[first + 3] };
            CORE_ASSERT(i < BOUNCES);
            Finding& finding = own.findings[i];
            if (std::max({ some.x, some.y, some.z, some.w }) < -1.0f)
            {
                continue; // Nothing here is ever asked for
            }
            mShadows.set("sources", some);
            const RenderTexture2D& raw = mpGuides != nullptr ? finding.smooth : mRaw;
            BeginTextureMode(raw);
            beginShader(mShadows);
            mShadows.set("depthMap", own.solids[own.now].depth);
            mShadows.set("solidMap", own.solids[own.now].texture);
            bindShared(mShadows, mEyes[0].findings[i]);
            run(mShadows, own.solids[own.now], raw);
            if (mpGuides != nullptr)
            {
                continue;
            }
            settle(finding, false);
            smoothen(finding, SHADOW_SMOOTHINGS, false);
        }
        rlEnableColorBlend();
    }

    void Rays::traceBounces(const Texture2D& baked, std::span<const Vector4> lit)
    {
        Eye& own = mEyes[mEye];
        CORE_ASSERT(own.isReady);
        CORE_ASSERT(mBounces.isLoaded());
        rlDisableColorBlend();
        const RenderTexture2D& raw = mpGuides != nullptr ? own.findings[BOUNCES].smooth : mRaw;
        BeginTextureMode(raw);
        beginShader(mBounces);
        mBounces.set("depthMap", own.solids[own.now].depth);
        mBounces.set("solidMap", own.solids[own.now].texture);
        bindShared(mBounces, mEyes[0].findings[BOUNCES]);
        if (baked.id != 0)
        {
            mBounces.set("bakedMap", baked);
        }
        run(mBounces, own.solids[own.now], raw);
        if (mpGuides == nullptr)
        {
            settle(own.findings[BOUNCES], true, lit);
            smoothen(own.findings[BOUNCES], BOUNCE_SMOOTHINGS, true);
        }
        rlEnableColorBlend();
    }

    const Rays::Eye* Rays::findEye(const View& view) const
    {
        CORE_ASSERT(mEye < mEyes.size());
        const auto it = std::find_if(mEyes.begin(), mEyes.end(), [&view](const Eye& eye)
        {
            const bool isSamePlace = eye.isReady && distance(view.position, eye.view.position) < 1e-4f && std::abs(view.view.m2 - eye.view.view.m2) < 1e-4f &&
                                     std::abs(view.view.m6 - eye.view.view.m6) < 1e-4f;
            return isSamePlace && std::abs(view.projection.m5 - eye.view.projection.m5) < 1e-3f;
        });
        const bool isWhole = !view.isBothEyes && view.area.x == 0.0f && view.area.y == 0.0f;
        CORE_ASSERT(it == mEyes.end() || mRaw.id != 0);
        return isWhole && it != mEyes.end() ? &*it : nullptr;
    }

    void Rays::upload(Shader& shader, const View& view) const
    {
        CORE_ASSERT(shader.isLoaded());
        const Eye* pEye = findEye(view);
        if (pEye == nullptr)
        {
            shader.set("rayPlace", Vector4{});
            return;
        }
        CORE_ASSERT(view.area.width > 0.0f);
        const Rectangle& area = pEye->view.area;
        const Vector2 shift = view.shift - pEye->view.shift;
        const float upwards = area.height / view.area.height;
        // Rays' own pictures always start at the bottom
        shader.set("rayPlace", view.rowsFromTop > 0 ? Vector4{ shift.x, (float)view.rowsFromTop - shift.y, area.width / view.area.width, -upwards }
                                                    : Vector4{ shift.x, shift.y, area.width / view.area.width, upwards });
        shader.set("raySize", Vector2{ area.width, area.height });
    }

    void Rays::bind(int slot, const View& view) const
    {
        const Eye* pEye = findEye(view);
        CORE_ASSERT(slot > 0);
        if (pEye == nullptr)
        {
            return;
        }
        const unsigned int bounces = pEye->bounces.id != 0 ? pEye->bounces.id : pEye->findings[BOUNCES].smooth.texture.id;
        const std::array<unsigned int, 4> pictures = { pEye->findings[0].smooth.texture.id, pEye->findings[1].smooth.texture.id, bounces,
                                                       pEye->solids[pEye->now].texture.id };
        for (std::size_t i = 0; i < pictures.size(); i++)
        {
            rlActiveTextureSlot(slot + (int)i);
            rlEnableTexture(pictures[i]);
        }
        rlActiveTextureSlot(0);
        CORE_ASSERT(pictures[0] != 0);
    }
}
