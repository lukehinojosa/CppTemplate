#include "engine/Upscaling.h"

#include "shaders/light_turned.frag.h"
#include "shaders/moved_camera.frag.h"
#include "shaders/moved_mesh.frag.h"
#include "shaders/moved_mesh.vert.h"
#include "shaders/moved_mesh_animated.vert.h"
#include "shaders/picture.vert.h"
#include "shaders/upscaled.frag.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "MovedMeshes.h"
#include "PictureTarget.h"
#include "RayGuides.h"
#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/FrameCosts.h"

namespace engine
{
    namespace
    {
        constexpr int FRAMES_TO_SETTLE = 10; // While a window is being dragged larger, there's no making new ones for each size
        constexpr float SHIFTS = 8.0f; // How many places within a finished pixel are seen before starting over
        constexpr int SHIFTS_FOR_RAYS = 32;
        constexpr float FINER = 0.5f; // Than the finished size calls for, as many frames add up to more than one can show
        constexpr float TURNED = 0.7f; // Less than this in common with the last frame's direction is a cut to somewhere else

        // A sequence that fills the space between 0 and 1 evenly, however many are taken
        float findHalton(int index, int base)
        {
            CORE_ASSERT(index >= 0);
            CORE_ASSERT(base >= 2);
            float share = 1.0f;
            float result = 0.0f;
            // Bounded: divides until nothing is left
            for (int left = index; left > 0; left /= base)
            {
                share /= (float)base;
                result += share * (float)(left % base);
            }
            return result;
        }

        Vector3 getForward(const View& view)
        {
            return { -view.view.m2, -view.view.m6, -view.view.m10 };
        }

        // From in front of one eye to in front of another. Going by how far apart they are keeps it exact far from the origin.
        Matrix findWay(const View& from, const View& to)
        {
            const Matrix& a = from.view;
            const Matrix& b = to.view;
            const std::array<Vector3, 3> rowsFrom = { Vector3{ a.m0, a.m4, a.m8 }, Vector3{ a.m1, a.m5, a.m9 }, Vector3{ a.m2, a.m6, a.m10 } };
            const std::array<Vector3, 3> rowsTo = { Vector3{ b.m0, b.m4, b.m8 }, Vector3{ b.m1, b.m5, b.m9 }, Vector3{ b.m2, b.m6, b.m10 } };
            const Vector3 apart = from.position - to.position;
            CORE_ASSERT(std::isfinite(length(apart)));
            CORE_ASSERT(std::abs(length(rowsFrom[0]) - 1.0f) < 0.01f);
            Matrix way = makeIdentity();
            if (std::equal(rowsFrom.begin(), rowsFrom.end(), rowsTo.begin(), [](Vector3 x, Vector3 y) { return x.x == y.x && x.y == y.y && x.z == y.z; }))
            {
                way.m12 = dot(rowsTo[0], apart);
                way.m13 = dot(rowsTo[1], apart);
                way.m14 = dot(rowsTo[2], apart);
                return way;
            }
            way.m0 = dot(rowsTo[0], rowsFrom[0]);
            way.m4 = dot(rowsTo[0], rowsFrom[1]);
            way.m8 = dot(rowsTo[0], rowsFrom[2]);
            way.m12 = dot(rowsTo[0], apart);
            way.m1 = dot(rowsTo[1], rowsFrom[0]);
            way.m5 = dot(rowsTo[1], rowsFrom[1]);
            way.m9 = dot(rowsTo[1], rowsFrom[2]);
            way.m13 = dot(rowsTo[1], apart);
            way.m2 = dot(rowsTo[2], rowsFrom[0]);
            way.m6 = dot(rowsTo[2], rowsFrom[1]);
            way.m10 = dot(rowsTo[2], rowsFrom[2]);
            way.m14 = dot(rowsTo[2], apart);
            return way;
        }

        void readPlainly(unsigned int texture, int filter)
        {
            CORE_ASSERT(texture != 0);
            rlTextureParameters(texture, RL_TEXTURE_MIN_FILTER, filter);
            rlTextureParameters(texture, RL_TEXTURE_MAG_FILTER, filter);
            rlTextureParameters(texture, RL_TEXTURE_WRAP_S, RL_TEXTURE_WRAP_CLAMP);
            rlTextureParameters(texture, RL_TEXTURE_WRAP_T, RL_TEXTURE_WRAP_CLAMP);
        }

        PixelFormat getFormat(graphics::Colors colors)
        {
            CORE_ASSERT(colors != graphics::Colors::SRGB);
            return colors == graphics::Colors::UNBOUNDED ? PIXELFORMAT_UNCOMPRESSED_R16G16B16A16 : PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        }
    }

    bool pickUpscaler(Upscaler wish, graphics::UpscalerKind own, std::span<const graphics::Readiness> found, graphics::UpscalerKind& picked)
    {
        using graphics::UpscalerKind;
        if (wish == Upscaler::NONE || !CORE_ASSERT(found.size() == graphics::UPSCALER_KINDS))
        {
            return false;
        }
        const UpscalerKind first = wish == Upscaler::AUTOMATIC ? own : (UpscalerKind)((int)wish - (int)Upscaler::DLSS);
        // AMD's runs on the most, and never waits for long
        const std::array<UpscalerKind, 4> order = { first, own, UpscalerKind::FSR, UpscalerKind::XESS };
        for (UpscalerKind kind : order)
        {
            CORE_ASSERT((std::size_t)kind < found.size());
            if (found[(std::size_t)kind] != graphics::Readiness::NEVER)
            {
                picked = kind;
                return found[(std::size_t)kind] == graphics::Readiness::READY;
            }
        }
        return false;
    }

    bool chooseUpscaler(Upscaler wish, graphics::UpscalerKind& found)
    {
        using graphics::UpscalerKind;
        CORE_ASSERT(IsWindowReady());
        if (wish == Upscaler::NONE)
        {
            return false;
        }
        const UpscalerKind own = graphics::findOwnUpscaler();
        const UpscalerKind first = wish == Upscaler::AUTOMATIC ? own : (UpscalerKind)((int)wish - (int)Upscaler::DLSS);
        std::array<graphics::Readiness, graphics::UPSCALER_KINDS> ready{};
        // Only as many are started as it takes
        for (UpscalerKind kind : { first, own, UpscalerKind::FSR, UpscalerKind::XESS })
        {
            ready[(std::size_t)kind] = graphics::startUpscaler(kind);
            if (ready[(std::size_t)kind] != graphics::Readiness::NEVER)
            {
                break;
            }
        }
        return pickUpscaler(wish, own, ready, found);
    }

    Vector2 findShift(int frame, float scale, int least)
    {
        CORE_ASSERT(frame >= 0);
        CORE_ASSERT(scale > 0.0f && scale <= 1.0f);
        const int count = std::max((int)std::ceil(SHIFTS / (scale * scale)), least);
        const int index = frame % count + 1; // The first of the sequence is a corner
        return { findHalton(index, 2) - 0.5f, findHalton(index, 3) - 0.5f };
    }

    Upscaling::Upscaling() : mpGuides(std::make_unique<RayGuides>()), mpMoved(std::make_unique<MovedMeshes>())
    {
    }

    Upscaling::~Upscaling() = default;

    void Upscaling::freePictures()
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(!mIsDrawing);
        if (mUpscaler != 0)
        {
            graphics::freeUpscaler(mUpscaler);
        }
        graphics::freeSmoothTarget(mScene);
        for (RenderTexture2D* pPicture : { &mMotion, &mLight, &mFinished, &mpGuides->diffuse, &mpGuides->mirror, &mpGuides->normals, &mpGuides->reflected })
        {
            freePictureTarget(*pPicture);
        }
        mpGuides->isReady = false;
        if (mOutput.id != 0)
        {
            rlUnloadTexture(mOutput.id);
        }
        mUpscaler = 0;
        mOutput = {};
        mMade = {};
        mHasBefore = false;
    }

    void Upscaling::unload()
    {
        freePictures();
        mCamera = {};
        mMesh = {};
        mAnimated = {};
        mShown = {};
        mTurned = {};
        mpMoved->forget();
        mIsChosen = false;
    }

    bool Upscaling::load()
    {
        CORE_ASSERT(IsWindowReady());
        if (!mCamera.isLoaded())
        {
            mCamera = Shader(shaders::PICTURE_VERT, shaders::MOVED_CAMERA_FRAG);
            mMesh = Shader(shaders::MOVED_MESH_VERT, shaders::MOVED_MESH_FRAG);
            mAnimated = Shader(shaders::MOVED_MESH_ANIMATED_VERT, shaders::MOVED_MESH_FRAG);
            mShown = Shader(shaders::PICTURE_VERT, shaders::UPSCALED_FRAG);
            mTurned = Shader(shaders::PICTURE_VERT, shaders::LIGHT_TURNED_FRAG);
        }
        return mTurned.isLoaded() && mCamera.isLoaded() && mMesh.isLoaded() && mAnimated.isLoaded() && mShown.isLoaded();
    }

    bool Upscaling::choose(Upscaler wish)
    {
        CORE_ASSERT(wish != Upscaler::NONE);
        const graphics::UpscalerKind before = mKind;
        const bool wasChosen = mIsChosen;
        mIsChosen = chooseUpscaler(wish, mKind);
        if (mIsChosen && (!wasChosen || mKind != before))
        {
            TraceLog(LOG_INFO, "UPSCALING: using %s", graphics::getUpscalerName(mKind));
        }
        CORE_ASSERT(!mIsChosen || (std::size_t)mKind < graphics::UPSCALER_KINDS);
        return mIsChosen;
    }

    bool Upscaling::fit(const Wish& wish)
    {
        CORE_ASSERT(wish.width > 0 && wish.height > 0);
        const auto isLike = [](const Wish& a, const Wish& b)
        {
            return a.width == b.width && a.height == b.height && a.cleansRays == b.cleansRays && (!a.cleansRays || a.steadyScale == b.steadyScale);
        };
        const bool isSame = isLike(wish, mAsked);
        mFramesAsked = isSame ? std::min(mFramesAsked + 1, FRAMES_TO_SETTLE) : 0;
        mAsked = wish;
        if (isLike(wish, mMade) && mMade.colors == wish.colors && mMade.upscaler == wish.upscaler)
        {
            const graphics::Readiness readiness = mUpscaler != 0 && mOutput.id != 0 ? graphics::getUpscaler(mUpscaler) : graphics::Readiness::NEVER;
            if (readiness == graphics::Readiness::NEVER)
            {
                giveUpCleaning();
            }
            return readiness == graphics::Readiness::READY;
        }
        if (mMade.width != 0 && mFramesAsked < FRAMES_TO_SETTLE)
        {
            return false;
        }
        freePictures();
        mMade = wish; // Even if it fails, as trying again each frame wouldn't help
        if (!makePictures(wish))
        {
            TraceLog(LOG_WARNING, "UPSCALING: the graphics driver has no room for %dx%d", wish.width, wish.height);
            giveUpCleaning();
        }
        return false; // It's still being made
    }

    void Upscaling::giveUpCleaning()
    {
        CORE_ASSERT(!mIsDrawing);
        CORE_ASSERT(mMade.width > 0);
        if (mMade.cleansRays)
        {
            TraceLog(LOG_WARNING, "UPSCALING: it can't clean up rays here, so they're smoothed the usual way");
            mCantClean = true;
        }
    }

    void Upscaling::sizeDrawn(const Wish& wish)
    {
        const float scale = std::clamp(wish.cleansRays ? wish.steadyScale : wish.scale, LOWEST_RESOLUTION, 1.0f);
        CORE_ASSERT(wish.width > 0 && wish.height > 0);
        // Never less than half, however that rounds
        mWidth = std::clamp((int)std::round((float)wish.width * scale), (wish.width + 1) / 2, wish.width);
        mHeight = std::clamp((int)std::round((float)wish.height * scale), (wish.height + 1) / 2, wish.height);
        CORE_ASSERT(mWidth > 0 && mHeight > 0);
    }

    bool Upscaling::makeGuides(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        CORE_ASSERT(mpGuides->diffuse.id == 0);
        const std::array<RenderTexture2D*, 4> pictures = { &mpGuides->diffuse, &mpGuides->mirror, &mpGuides->normals, &mpGuides->reflected };
        for (RenderTexture2D* pPicture : pictures)
        {
            *pPicture = makePictureTarget(width, height);
        }
        mLight = makePictureTarget(width, height);
        mFinished = makePictureTarget(mMade.width, mMade.height);
        const bool areMade = std::all_of(pictures.begin(), pictures.end(), [](const RenderTexture2D* pPicture) { return pPicture->id != 0; });
        return areMade && mLight.id != 0 && mFinished.id != 0;
    }

    bool Upscaling::makePictures(const Wish& wish)
    {
        const graphics::Part size = { wish.width, wish.height };
        const graphics::Colors colors = wish.cleansRays ? graphics::Colors::UNBOUNDED : wish.colors;
        CORE_ASSERT(mUpscaler == 0 && mOutput.id == 0);
        CORE_ASSERT(size.width > 0 && size.height > 0);
        if (!load() || !graphics::makeSmoothTarget(mScene, size, 1, colors))
        {
            return false;
        }
        mOutput = { graphics::makeUpscaled(size, colors), wish.width, wish.height, 1, getFormat(colors) };
        if (wish.cleansRays)
        {
            sizeDrawn(wish);
            mMotion = makePictureTarget(mWidth, mHeight); // It never changes then, so there's no need for more
            mUpscaler = makeGuides(mWidth, mHeight) ? graphics::makeRayCleaner(mKind, size, { mWidth, mHeight }) : 0;
        }
        else
        {
            mMotion = makePictureTarget(wish.width, wish.height);
            mUpscaler = graphics::makeUpscaler(mKind, size, colors);
        }
        if (mMotion.id == 0 || mOutput.id == 0 || mUpscaler == 0)
        {
            return false;
        }
        readPlainly(mOutput.id, RL_TEXTURE_FILTER_LINEAR);
        readPlainly(mScene.color, RL_TEXTURE_FILTER_LINEAR);
        readPlainly(mScene.depth, RL_TEXTURE_FILTER_NEAREST);
        return true;
    }

    Vector2 Upscaling::findNextShift() const
    {
        CORE_ASSERT(mMade.width > 0);
        CORE_ASSERT(mWidth > 0 && mWidth <= mMade.width);
        return findShift(mFrame, (float)mWidth / (float)mMade.width, mMade.cleansRays ? SHIFTS_FOR_RAYS : 1);
    }

    View Upscaling::getNext(const View& view) const
    {
        View next = view;
        const bool isSame = (int)view.area.width == mMade.width && (int)view.area.height == mMade.height;
        CORE_ASSERT(!mIsDrawing);
        next.pGuides = mpGuides.get();
        mpGuides->isReady = isSame && isCleaningRays() && graphics::getUpscaler(mUpscaler) == graphics::Readiness::READY;
        if (mpGuides->isReady)
        {
            next.area.width = (float)mWidth;
            next.area.height = (float)mHeight;
            next.shift = findNextShift();
        }
        CORE_ASSERT(next.area.width > 0.0f && next.area.height > 0.0f);
        return next;
    }

    bool Upscaling::open(const Wish& wish)
    {
        CORE_ASSERT(!mIsDrawing);
        if (!mWasDrawn)
        {
            mHasBefore = false;
            mpMoved->forget();
        }
        mWasDrawn = false;
        if (wish.upscaler == Upscaler::NONE || wish.width <= 0 || wish.height <= 0)
        {
            if (mMade.width != 0)
            {
                unload();
            }
            mIsChosen = false;
            return false;
        }
        const graphics::UpscalerKind before = mKind;
        if (!choose(wish.upscaler))
        {
            return false;
        }
        if (mKind != before)
        {
            freePictures();
        }
        Wish possible = wish;
        possible.cleansRays = wish.cleansRays && !mCantClean && mpGuides->isAsked && graphics::canCleanRays(mKind);
        mpGuides->isAsked = false;
        if (!fit(possible))
        {
            return false;
        }
        sizeDrawn(possible);
        return !possible.cleansRays || mpGuides->isReady; // Or this frame's rays were followed for another picture
    }

    View Upscaling::begin(const View& view)
    {
        CORE_ASSERT(mUpscaler != 0 && mWidth > 0 && mHeight > 0);
        CORE_ASSERT(!mIsDrawing);
        const float scale = (float)mWidth / (float)mMade.width;
        mView = view;
        mView.target = {};
        mView.target.id = mScene.framebuffer;
        mView.target.texture.width = mWidth;
        mView.target.texture.height = mHeight;
        mView.area = { 0.0f, 0.0f, (float)mWidth, (float)mHeight };
        mView.rowsFromTop = 0;
        mView.finer = 1.0f / scale;
        mShift = findNextShift();
        mView.shift = mShift;
        mView.isUnbounded = view.isUnbounded || mMade.cleansRays;
        mFrame = (mFrame + 1) % 100000;
        mIsDrawing = true;
        mpMoved->begin();
        // In steps, as each needs samplers of its own
        const float finer = std::round((FINER - std::log2(scale)) * 8.0f) / 8.0f;
        rlDrawRenderBatchActive();
        graphics::shiftDrawing(mScene.framebuffer, mShift.x, mShift.y, finer);
        return mView;
    }

    void Upscaling::drawMotion()
    {
        const Matrix& lens = mView.projection;
        const Matrix& lensBefore = mViewBefore.projection;
        const Vector2 made = { (float)mMade.width, (float)mMade.height };
        const Vector2 part = { (float)mWidth, (float)mHeight };
        CORE_ASSERT(lens.m0 != 0.0f && lens.m5 != 0.0f);
        CORE_ASSERT(mMotion.id != 0);
        mCamera.set("toEyeBefore", findWay(mView, mViewBefore));
        mCamera.set("toDepth", Vector4{ -0.5f * lens.m14, 0.5f - 0.5f * lens.m10, 0.0f, 0.0f });
        mCamera.set("toPlace", Vector4{ 2.0f / lens.m0, 2.0f / lens.m5, (lens.m8 - 1.0f) / lens.m0, (lens.m9 - 1.0f) / lens.m5 });
        mCamera.set("lensBefore", Vector4{ lensBefore.m0, lensBefore.m5, lensBefore.m8, lensBefore.m9 });
        mCamera.set("shift", Vector2{ mShift.x / part.x, mShift.y / part.y });
        mCamera.set("whole", Vector2{ part.x / made.x, part.y / made.y });
        TargetHandle target = mMotion;
        target.texture.width = mWidth;
        target.texture.height = mHeight;
        rlDisableColorBlend(); // What it draws aren't colours
        BeginTextureMode(target);
        beginShader(mCamera);
        fillWithPicture({ mScene.depth, mMade.width, mMade.height, 1, 0 }, { 0.0f, 0.0f, part.x, part.y }, part);
        endShader();
        rlDrawRenderBatchActive();
        drawMoved();
        EndTextureMode();
        rlEnableColorBlend();
    }

    void Upscaling::drawMoved()
    {
        const Matrix toScreenBefore = mViewBefore.view * mViewBefore.projection;
        const Matrix projection = rlGetMatrixProjection();
        const Matrix modelview = rlGetMatrixModelview();
        MaterialMaps maps{};
        ::Material material{};
        material.maps = maps.data();
        maps[MATERIAL_MAP_DIFFUSE] = { { mScene.depth, mMade.width, mMade.height, 1, 0 }, WHITE, 0.0f };
        const Vector2 texel = { 1.0f / (float)mMade.width, 1.0f / (float)mMade.height };
        CORE_ASSERT(mMesh.isLoaded() && mAnimated.isLoaded());
        CORE_ASSERT(mScene.depth != 0);
        mMesh.set("texel", texel);
        mAnimated.set("texel", texel);
        rlSetMatrixProjection(mView.projection);
        rlSetMatrixModelview(mView.view);
        rlDisableBackfaceCulling();
        rlDisableDepthTest();
        graphics::shiftDrawing(mMotion.id, mShift.x, mShift.y, 0.0f);
        for (const MovedMeshes::Moved& moved : mpMoved->getMoved())
        {
            Shader& shader = moved.bonesNow.empty() ? mMesh : mAnimated;
            shader.set("mvpBefore", moved.before * toScreenBefore);
            if (!moved.bonesNow.empty())
            {
                sendBones(shader, moved.bonesNow);
                sendBones(shader, moved.bonesBefore, "boneRowsBefore");
            }
            material.shader = toRaylib(&shader);
            DrawMesh(*moved.pMesh, material, moved.now);
        }
        graphics::shiftDrawing(0, 0.0f, 0.0f, 0.0f);
        rlEnableBackfaceCulling();
        rlSetMatrixProjection(projection);
        rlSetMatrixModelview(modelview);
    }

    void Upscaling::turnLight(const Texture2D& from, Vector2 part, const RenderTexture2D& to, bool isShown)
    {
        CORE_ASSERT(mTurned.isLoaded());
        CORE_ASSERT(from.id != 0 && to.id != 0);
        RenderTexture2D target = to;
        target.texture.width = (int)part.x;
        target.texture.height = (int)part.y;
        mTurned.set("isShown", isShown ? 1 : 0);
        mTurned.set("isUnbounded", mMade.colors == graphics::Colors::UNBOUNDED ? 1 : 0);
        rlDisableColorBlend();
        BeginTextureMode(target);
        beginShader(mTurned);
        fillWithPicture(from, { 0.0f, 0.0f, part.x, part.y }, part);
        endShader();
        EndTextureMode();
        rlEnableColorBlend();
    }

    void Upscaling::addSurfaces(graphics::Upscale& what)
    {
        CORE_ASSERT(mMade.cleansRays);
        CORE_ASSERT(mpGuides->normals.texture.width == mWidth && mpGuides->normals.texture.height == mHeight);
        const Vector2 part = { (float)mWidth, (float)mHeight };
        turnLight({ mScene.color, mMade.width, mMade.height, 1, mOutput.format }, part, mLight, false);
        what.color = mLight.texture.id;
        what.surfaces = { mpGuides->diffuse.texture.id, mpGuides->mirror.texture.id, mpGuides->normals.texture.id, mpGuides->reflected.texture.id, mView.view,
                          mView.projection };
    }

    Upscaling::Picture Upscaling::finish(float seconds)
    {
        const CostPart part("Upscaling");
        CORE_ASSERT(mIsDrawing);
        CORE_ASSERT(seconds >= 0.0f);
        rlDrawRenderBatchActive();
        graphics::shiftDrawing(0, 0.0f, 0.0f, 0.0f);
        mpMoved->end();
        mIsDrawing = false;
        const bool isNew = !mHasBefore || dot(getForward(mView), getForward(mViewBefore)) < TURNED;
        if (isNew)
        {
            mViewBefore = mView;
        }
        drawMotion();
        const Matrix& lens = mView.projection;
        graphics::Upscale what;
        what.color = mScene.color;
        what.depth = mScene.depth;
        what.motion = mMotion.texture.id;
        what.output = mOutput.id;
        what.size = { mWidth, mHeight };
        what.shift = { mShift.x, mShift.y };
        what.seconds = seconds;
        what.nearest = lens.m14 / (lens.m10 - 1.0f);
        what.farthest = lens.m14 / (lens.m10 + 1.0f);
        what.angle = std::atan((1.0f + lens.m9) / lens.m5) + std::atan((1.0f - lens.m9) / lens.m5);
        what.isNew = isNew;
        if (mMade.cleansRays)
        {
            addSurfaces(what);
        }
        const bool isDone = graphics::upscale(mUpscaler, what);
        mViewBefore = mView;
        mHasBefore = true;
        mWasDrawn = true;
        if (!isDone)
        {
            return { { mScene.color, mMade.width, mMade.height, 1, mOutput.format }, { (float)mWidth, (float)mHeight } };
        }
        const Vector2 made = { (float)mMade.width, (float)mMade.height };
        if (mMade.cleansRays)
        {
            turnLight(mOutput, made, mFinished, true);
            return { mFinished.texture, made };
        }
        return { mOutput, made };
    }

    void Upscaling::show(const Picture& picture)
    {
        CORE_ASSERT(picture.texture.id != 0);
        CORE_ASSERT(mShown.isLoaded());
        const Matrix projection = rlGetMatrixProjection();
        const Matrix modelview = rlGetMatrixModelview();
        rlDrawRenderBatchActive();
        rlSetMatrixProjection(MatrixOrtho(0.0, (double)mMade.width, (double)mMade.height, 0.0, 0.0, 1.0));
        rlSetMatrixModelview(MatrixIdentity());
        rlDisableColorBlend();
        mShown.set("toDepths", Vector2{ (float)mWidth / picture.part.x, (float)mHeight / picture.part.y });
        beginShader(mShown);
        mShown.set("depths", TextureHandle{ mScene.depth, mMade.width, mMade.height, 1, 0 });
        fillWithPicture(picture.texture, { 0.0f, 0.0f, picture.part.x, picture.part.y }, { (float)mMade.width, (float)mMade.height });
        endShader();
        rlDrawRenderBatchActive();
        rlEnableColorBlend();
        rlSetMatrixProjection(projection);
        rlSetMatrixModelview(modelview);
    }

    void Upscaling::moveOrigin(Vector3 by)
    {
        Matrix& view = mViewBefore.view;
        CORE_ASSERT(!mIsDrawing);
        CORE_ASSERT(std::isfinite(length(by)));
        view.m12 += dot(Vector3{ view.m0, view.m4, view.m8 }, by);
        view.m13 += dot(Vector3{ view.m1, view.m5, view.m9 }, by);
        view.m14 += dot(Vector3{ view.m2, view.m6, view.m10 }, by);
        mViewBefore.position -= by;
        mpMoved->moveOrigin(by);
    }

    const char* Upscaling::getName() const
    {
        if (!mIsChosen || mUpscaler == 0)
        {
            return "";
        }
        return mMade.cleansRays ? "DLSS Ray Reconstruction" : graphics::getUpscalerName(mKind); // The only one that can so far
    }
}
