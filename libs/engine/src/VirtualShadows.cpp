#include "engine/VirtualShadows.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iterator>
#include <span>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "CasterScene.h"
#include "PictureTarget.h"
#include "core/Assert.h"
#include "engine/Graphics.h"
#include "engine/Lighting.h"
#include "engine/Rays.h"

namespace engine
{
    namespace
    {
        constexpr int ACROSS = ShadowPages::CELLS; // Pages side by side in the pool
        constexpr int MOST_AT_ONCE = 512; // Pages drawn in one frame
        constexpr int MOST_SWAYED = 48; // Of those, the ones that only the wind moved
        constexpr int MARKS_WIDE = 320;
        constexpr int PER_LAMP_MARK = 2; // Of those marks, each way
        constexpr int CHANNELS = 4;
        constexpr int STILL_SHARE = 4; // One copy of what's still for so many pages
        constexpr int FRAMES_BACK = 2; // That marks take
        constexpr std::size_t VIEWS_KEPT = 8;
        constexpr float MOST_TURN = 0.17f; // Radians past what was marked, about as much as pages there still cover
        constexpr float MOST_STEP = 1.0f; // Metres
        constexpr std::uint32_t WAITS_APART = 8; // Frames, as each one holds up the game
        constexpr float WIDER = 0.85f; // Marks see this much of the lens, so what turns into view is there already

        void hold(unsigned int texture)
        {
            CORE_ASSERT(texture != 0);
            rlTextureParameters(texture, RL_TEXTURE_MIN_FILTER, RL_TEXTURE_FILTER_NEAREST);
            rlTextureParameters(texture, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_NEAREST);
            rlTextureParameters(texture, RL_TEXTURE_WRAP_S, RL_TEXTURE_WRAP_CLAMP);
            rlTextureParameters(texture, RL_TEXTURE_WRAP_T, RL_TEXTURE_WRAP_CLAMP);
        }

        void freeTarget(TargetHandle& target)
        {
            CORE_ASSERT(IsWindowReady());
            if (target.id != 0)
            {
                rlUnloadFramebuffer(target.id);
                rlUnloadTexture(target.depth.id);
                if (target.texture.id != 0)
                {
                    rlUnloadTexture(target.texture.id);
                }
            }
            target = {};
        }

        // From the world to a page, looking along the sunlight
        Matrix lookDown(const ShadowPages::Level& level, Vector3 middle)
        {
            Matrix view = makeIdentity();
            view.m0 = level.right.x;
            view.m4 = level.right.y;
            view.m8 = level.right.z;
            view.m12 = -dot(level.right, middle);
            view.m1 = level.up.x;
            view.m5 = level.up.y;
            view.m9 = level.up.z;
            view.m13 = -dot(level.up, middle);
            view.m2 = level.toSun.x;
            view.m6 = level.toSun.y;
            view.m10 = level.toSun.z;
            view.m14 = -dot(level.toSun, middle);
            CORE_ASSERT(level.isAimed);
            CORE_ASSERT(std::isfinite(view.m12 + view.m13 + view.m14));
            return view;
        }

        // The same for a lamp and one way it looks
        Matrix lookOut(const ShadowLamp& lamp, int face)
        {
            const ShadowLamp::Face way = lamp.getFace(face);
            CORE_ASSERT(std::abs(length(way.right) - 1.0f) < 0.01f);
            CORE_ASSERT(std::abs(length(way.up) - 1.0f) < 0.01f);
            return lookDown({ way.right, way.up, way.ahead * -1.0f, {}, 0, 0, true }, lamp.place);
        }

        bool makeDepth(TargetHandle& target, int pages)
        {
            const int width = ACROSS * ShadowPages::TEXELS;
            const int height = pages / ACROSS * ShadowPages::TEXELS;
            CORE_ASSERT(target.id == 0);
            CORE_ASSERT(height > 0);
            target.id = rlLoadFramebuffer();
            target.texture.width = width;
            target.texture.height = height;
            target.depth = { rlLoadTextureDepth(width, height, false), width, height, 1, 0 };
            rlFramebufferAttach(target.id, target.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
            return rlFramebufferComplete(target.id);
        }

        Vector3 getAhead(const View& view)
        {
            return { -view.view.m2, -view.view.m6, -view.view.m10 };
        }

        // Finding where a page is wanted needs lines of sight that spread from an eye. From far back they hardly do, so this sees
        // about what a flat view does.
        View spreadOut(const View& flat)
        {
            constexpr float BACK = 2000.0f; // Metres
            constexpr float BEHIND = 500.0f; // What it sees behind the flat one's eye
            CORE_ASSERT(isFlat(flat));
            CORE_ASSERT(flat.projection.m0 > 0.0f && flat.projection.m5 > 0.0f);
            const double nearest = (double)(BACK - BEHIND);
            const double across = nearest / (double)(BACK * flat.projection.m0);
            const double up = nearest / (double)(BACK * flat.projection.m5);
            View view = flat;
            view.position = flat.position - getAhead(flat) * BACK;
            view.view = flat.view * MatrixTranslate(0.0f, 0.0f, -BACK);
            view.projection = MatrixFrustum(-across, across, -up, up, nearest, (double)(BACK * 3.0f));
            return view;
        }

        Vector2 toPlace(int which)
        {
            CORE_ASSERT(which >= 0);
            const int row = which / ACROSS;
            return { (float)(which % ACROSS * ShadowPages::TEXELS), (float)(row * ShadowPages::TEXELS) };
        }

        // The same steps every few frames, spread evenly over a pixel
        float spread(std::uint32_t frame, float step)
        {
            const float place = (float)(frame % 64u) * step;
            CORE_ASSERT(step > 0.0f);
            return place - std::floor(place) - 0.5f;
        }
    }

    VirtualShadows::VirtualShadows() : mpScene(std::make_unique<CasterScene>())
    {
    }

    VirtualShadows::~VirtualShadows() = default;
    VirtualShadows::VirtualShadows(VirtualShadows&&) noexcept = default;
    VirtualShadows& VirtualShadows::operator=(VirtualShadows&&) noexcept = default;

    void VirtualShadows::freeMarks()
    {
        CORE_ASSERT(mReadings.size() > 2); // As many as the frames they take to come back
        freeTarget(mMarks);
        freePictureTarget(mLampMarks);
        for (Reading& reading : mReadings)
        {
            graphics::freeReader(reading.reader);
            graphics::freeReader(reading.lampReader);
            reading = {};
        }
        CORE_ASSERT(mMarks.id == 0);
    }

    void VirtualShadows::unload()
    {
        if (mPool.id != 0)
        {
            rlUnloadTexture(mTable.id);
            freeTarget(mPool);
            freeTarget(mStill);
            freeMarks();
        }
        mpScene->unload();
        mSeenViews.clear();
        mLampLights.fill(-1);
        mBefore = {};
        mCoarser = 1.0f;
        mHasRead = false;
        mPages.reset(0);
        mTable = {};
        mDrawn = 0;
        mHasFailed = false;
        CORE_ASSERT(mPool.id == 0);
        CORE_ASSERT(mTable.id == 0);
    }

    void VirtualShadows::setRoom(int pages)
    {
        CORE_ASSERT(pages >= 0);
        const int room = std::min(pages / ACROSS, ACROSS * 2) * ACROSS;
        if (room != mRoom)
        {
            unload();
            mRoom = room;
        }
        CORE_ASSERT(mRoom % ACROSS == 0);
    }

    bool VirtualShadows::makePool()
    {
        CORE_ASSERT(mRoom > 0);
        const int still = mRoom / ACROSS / STILL_SHARE * ACROSS;
        if (!makeDepth(mPool, mRoom) || (still > 0 && !makeDepth(mStill, still)))
        {
            return false;
        }
        graphics::compareDepthWhenRead(mPool.depth.id);
        mCells.assign(ShadowPages::ALL_CELLS, {});
        mTable = { rlLoadTexture(mCells.data(), ShadowPages::TABLE_WIDTH, ShadowPages::TABLE_HEIGHT, RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1),
                   ShadowPages::TABLE_WIDTH, ShadowPages::TABLE_HEIGHT, 1, RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        if (mTable.id == 0)
        {
            return false;
        }
        hold(mTable.id);
        mPages.reset(mRoom, still);
        mLampLights.fill(-1);
        CORE_ASSERT(mPages.getRoom() == mRoom);
        return true;
    }

    bool VirtualShadows::makeMarks(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        if (mMarks.id != 0 && mMarks.texture.width == width && mMarks.texture.height == height)
        {
            return true;
        }
        freeMarks();
        mMarks.id = rlLoadFramebuffer();
        mMarks.texture = { rlLoadTexture(nullptr, width, height, RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1), width, height, 1, RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        mMarks.depth = { rlLoadTextureDepth(width, height, false), width, height, 1, 0 };
        rlFramebufferAttach(mMarks.id, mMarks.texture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);
        rlFramebufferAttach(mMarks.id, mMarks.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
        hold(mMarks.texture.id);
        const std::size_t size = (std::size_t)width * (std::size_t)height * CHANNELS;
        mPixelsRead.resize(size);
        std::for_each(mReadings.begin(), mReadings.end(), [size](Reading& reading) { reading.reader = graphics::makeReader(size); });
        CORE_ASSERT(mMarks.texture.id != 0);
        return rlFramebufferComplete(mMarks.id) && std::all_of(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return reading.reader != 0; }) &&
               makeLampMarks(width / PER_LAMP_MARK, height / PER_LAMP_MARK);
    }

    bool VirtualShadows::makeLampMarks(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        CORE_ASSERT(mLampMarks.id == 0);
        mLampMarks = makePictureTarget(width, height, true);
        if (mLampMarks.id == 0)
        {
            return false;
        }
        hold(mLampMarks.texture.id);
        mLampsRead.resize((std::size_t)width * (std::size_t)height);
        const std::size_t size = mLampsRead.size() * sizeof(Vector4);
        std::for_each(mReadings.begin(), mReadings.end(), [size](Reading& reading) { reading.lampReader = graphics::makeReader(size); });
        return std::all_of(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return reading.lampReader != 0; });
    }

    bool VirtualShadows::begin()
    {
        if (mRoom == 0 || mHasFailed)
        {
            return false;
        }
        if (mPool.id == 0 && (!makeMarks(MARKS_WIDE, MARKS_WIDE) || !makePool()))
        {
            TraceLog(LOG_INFO, "LIGHTING: shadow maps in pages aren't possible here, so the usual ones are used");
            freeTarget(mPool);
            freeTarget(mStill);
            freeMarks();
            mHasFailed = true;
            return false;
        }
        CORE_ASSERT(mPages.getRoom() == mRoom);
        mpScene->begin();
        return true;
    }

    void VirtualShadows::end()
    {
        CORE_ASSERT(mPool.id != 0);
        CORE_ASSERT(!mHasFailed);
        mpScene->end();
    }

    void VirtualShadows::readSun(const ShadowPages::Levels& levels)
    {
        CORE_ASSERT(mPixelsRead.size() % CHANNELS == 0);
        CORE_ASSERT(!mCells.empty());
        mSeen.assign((std::size_t)ShadowPages::LEVELS * ACROSS * ACROSS, false);
        for (std::size_t i = 0; i < mPixelsRead.size(); i += CHANNELS)
        {
            const int x = mPixelsRead[i];
            const int y = mPixelsRead[i + 1];
            const int level = mPixelsRead[i + 2];
            if (mPixelsRead[i + 3] == 0 || level >= ShadowPages::LEVELS || x >= ACROSS || y >= ACROSS)
            {
                continue;
            }
            const std::size_t cell = ((std::size_t)level * ACROSS + (std::size_t)y) * ACROSS + (std::size_t)x;
            if (!mSeen[cell])
            {
                mSeen[cell] = true;
                mPages.want(level, x, y, levels);
            }
        }
    }

    // Four pages for each mark, packed as in lamp_marks.frag.hlsl
    void VirtualShadows::readLamps()
    {
        constexpr unsigned int MOST = 1u << 20u;
        CORE_ASSERT(!mLampsRead.empty());
        mSeen.assign(MOST, false);
        for (const Vector4& each : mLampsRead)
        {
            for (const float value : { each.x, each.y, each.z, each.w })
            {
                const unsigned int packed = value >= 1.0f && value <= (float)MOST ? (unsigned int)value - 1u : MOST;
                if (packed >= MOST || mSeen[packed])
                {
                    continue;
                }
                mSeen[packed] = true;
                const ShadowPages::LampLevel level = { (int)(packed & 15u), (int)((packed >> 4u) & 7u), (int)((packed >> 7u) & 7u) };
                mPages.wantOfLamp(level, (int)((packed >> 10u) & 31u), (int)(packed >> 15u));
            }
        }
        CORE_ASSERT(mSeen.size() == MOST);
    }

    void VirtualShadows::read()
    {
        CORE_ASSERT(mMarks.id != 0);
        CORE_ASSERT(mLampMarks.id != 0);
        for (Reading& reading : mReadings)
        {
            if (reading.isBusy && graphics::finishReading(reading.reader, mPixelsRead.data(), mPixelsRead.size()))
            {
                reading.isBusy = false;
                mHasRead = true;
                readSun(reading.levels);
                if (mSeenViews.size() >= VIEWS_KEPT)
                {
                    mSeenViews.erase(mSeenViews.begin());
                }
                mSeenViews.push_back(reading.view);
            }
            if (reading.isLampBusy && graphics::finishReading(reading.lampReader, mLampsRead.data(), mLampsRead.size() * sizeof(Vector4)))
            {
                reading.isLampBusy = false;
                readLamps();
            }
        }
    }

    // A lamp that's still the same keeps its number, and with it its pages
    void VirtualShadows::setLamps(const Scene& scene, const Frustum& seen)
    {
        std::vector<int> nearest;
        for (std::size_t i = 0; i < scene.lights.size(); i++)
        {
            if (scene.lights[i].castsShadows && scene.lights[i].intensity > 0.0f && scene.lights[i].range > 0.0f)
            {
                nearest.push_back((int)i);
            }
        }
        const auto getAway = [&scene](int light) { return distance(scene.lights[(std::size_t)light].position, scene.focus) - scene.lights[(std::size_t)light].range; };
        const std::size_t count = std::min(nearest.size(), mLampLights.size());
        std::partial_sort(nearest.begin(), nearest.begin() + (std::ptrdiff_t)count, nearest.end(), [getAway](int a, int b) { return getAway(a) < getAway(b); });
        nearest.resize(count);
        const std::array<int, ShadowLamp::MOST> before = mLampLights;
        mLampLights.fill(-1);
        const auto give = [this, &nearest](const std::function<bool(int, int)>& isRight)
        {
            for (int& light : nearest)
            {
                for (int i = 0; i < ShadowLamp::MOST && light >= 0; i++)
                {
                    if (mLampLights[(std::size_t)i] < 0 && isRight(light, i))
                    {
                        mLampLights[(std::size_t)i] = light;
                        light = -1;
                    }
                }
            }
        };
        give([this, &scene](int light, int lamp) { return ShadowLamp::make(scene.lights[(std::size_t)light]).isSame(mPages.getLamp(lamp)); });
        give([&before](int light, int lamp) { return before[(std::size_t)lamp] == light; });
        give([](int, int) { return true; });
        CORE_ASSERT(std::all_of(nearest.begin(), nearest.end(), [](int light) { return light < 0; }));
        mLamps = (int)count;
        for (int i = 0; i < ShadowLamp::MOST; i++)
        {
            const int light = mLampLights[(std::size_t)i];
            const ShadowLamp lamp = light >= 0 ? ShadowLamp::make(scene.lights[(std::size_t)light]) : ShadowLamp{};
            mPages.setLamp(i, lamp, light >= 0 && seen.canSee(lamp.place, lamp.range));
        }
        CORE_ASSERT(mLamps <= ShadowLamp::MOST);
    }

    int VirtualShadows::findLamp(std::size_t light) const
    {
        const auto found = std::find(mLampLights.begin(), mLampLights.end(), (int)light);
        CORE_ASSERT(mLamps >= 0);
        return found == mLampLights.end() ? -1 : (int)(found - mLampLights.begin());
    }

    void VirtualShadows::look(const Scene& scene, const View& view)
    {
        CORE_ASSERT(mPool.id != 0);
        CORE_ASSERT(!scene.hasSun || scene.reach > 0.0f);
        mFrame++;
        mEye = view.position;
        mReach = scene.reach;
        if (scene.hasSun)
        {
            mPages.look(scene.toSun, mEye, scene.reach);
        }
        else
        {
            mPages.lookWithoutSun();
        }
        setLamps(scene, Frustum(view.view * view.projection));
        mpScene->invalidate(mPages, mEye);
        read();
    }

    bool VirtualShadows::hasJumped(const View& view) const
    {
        CORE_ASSERT(mSeenViews.size() <= VIEWS_KEPT);
        const Vector3 ahead = getAhead(view);
        CORE_ASSERT(length(ahead) > 0.0f);
        const bool isMarked = std::any_of(mSeenViews.begin(), mSeenViews.end(), [&view, ahead](const View& seen)
        {
            return distance(ahead, getAhead(seen)) < MOST_TURN && distance(view.position, seen.position) < MOST_STEP;
        });
        return !isMarked && (mWaits == 0 || mFrame - mLastWait >= WAITS_APART);
    }

    void VirtualShadows::wait()
    {
        CORE_ASSERT(mMarks.id != 0);
        graphics::waitForReaders();
        read();
        mWaits++;
        mLastWait = mFrame;
        CORE_ASSERT(std::none_of(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return reading.isBusy; }));
    }

    View VirtualShadows::foresee(const View& view) const
    {
        if (mBefore.projection.m0 == 0.0f || mLastWait == mFrame)
        {
            return view;
        }
        const Matrix moved = MatrixInvert(mBefore.view) * view.view;
        View ahead = view;
        for (int i = 0; i < FRAMES_BACK; i++)
        {
            ahead.view = ahead.view * moved;
        }
        ahead.position = transform({}, MatrixInvert(ahead.view));
        CORE_ASSERT(std::isfinite(length(ahead.position)));
        CORE_ASSERT(std::abs(length(getAhead(ahead)) - 1.0f) < 0.01f);
        return ahead;
    }

    void VirtualShadows::choose()
    {
        const std::span<const int> wanted = mPages.choose(MOST_AT_ONCE, MOST_SWAYED);
        if (mHasRead)
        {
            mCoarser = ShadowPages::easeCoarser(mCoarser, mPages.countWanted(), mRoom);
            mHasRead = false;
        }
        mWanted.assign(wanted.begin(), wanted.end());
        mDrawn = (int)mWanted.size();
        CORE_ASSERT(mDrawn <= MOST_AT_ONCE);
        CORE_ASSERT(mDrawn <= mRoom);
    }

    void VirtualShadows::lookAlong(int level) const
    {
        CORE_ASSERT(level >= 0);
        if (!ShadowPages::isLamp(level))
        {
            mpScene->lookAlong(mPages.getLevels()[(std::size_t)level], ShadowPages::getTexel(level));
            return;
        }
        const ShadowPages::LampLevel lamp = ShadowPages::getLampLevel(level);
        CORE_ASSERT(mPages.getLamp(lamp.lamp).faces > lamp.face);
        mpScene->lookFrom(mPages.getLamp(lamp.lamp), lamp.face, 0.25f / (float)(ShadowLamp::getCells(lamp.mip) * ShadowPages::INSIDE));
    }

    void VirtualShadows::drawPage(const Lighting& lighting, const ShadowPages::Page& page, int place, bool isCleared, int part) const
    {
        const Vector2 corner = toPlace(place);
        rlScissor((int)corner.x, (int)corner.y, ShadowPages::TEXELS, ShadowPages::TEXELS);
        if (isCleared)
        {
            rlClearScreenBuffers();
        }
        rlViewport((int)corner.x, (int)corner.y, ShadowPages::TEXELS, ShadowPages::TEXELS);
        if (!ShadowPages::isLamp(page.level))
        {
            const ShadowPages::Level& level = mPages.getLevels()[(std::size_t)page.level];
            const Vector3 middle = mPages.getMiddle(page);
            const float half = ShadowPages::getTexel(page.level) * (float)ShadowPages::TEXELS * 0.5f;
            CORE_ASSERT(half > 0.0f);
            rlSetMatrixProjection(MatrixOrtho(-half, half, -half, half, -mPages.getDepth(), mPages.getDepth()));
            rlSetMatrixModelview(lookDown(level, middle));
            mpScene->draw(lighting, { dot(middle - level.anchor, level.right), dot(middle - level.anchor, level.up) }, half, (CasterScene::Part)part);
        }
        else
        {
            const ShadowPages::LampLevel from = ShadowPages::getLampLevel(page.level);
            const ShadowLamp& lamp = mPages.getLamp(from.lamp);
            const float across = 1.0f / (float)ShadowLamp::getCells(from.mip);
            const float half = across * 0.5f * (float)ShadowPages::TEXELS / (float)ShadowPages::INSIDE;
            const Vector2 middle = { ((float)page.x + 0.5f) * across, ((float)page.y + 0.5f) * across };
            const float wide = 2.0f * lamp.reach * lamp.nearest;
            const Vector2 lowest = { (middle.x - half - 0.5f) * wide, (middle.y - half - 0.5f) * wide };
            CORE_ASSERT(lamp.range > lamp.nearest);
            rlSetMatrixProjection(MatrixFrustum(lowest.x, lowest.x + 2.0f * half * wide, lowest.y, lowest.y + 2.0f * half * wide, lamp.nearest, lamp.range));
            rlSetMatrixModelview(lookOut(lamp, from.face));
            mpScene->draw(lighting, middle, half, (CasterScene::Part)part);
        }
        rlDrawRenderBatchActive();
    }

    void VirtualShadows::drawStill(const Lighting& lighting, std::span<const int> wanted)
    {
        std::vector<graphics::DepthPart> copies;
        std::vector<int> missing;
        for (const int which : wanted)
        {
            const ShadowPages::Page& page = mPages.getPage(which);
            if (page.resting < 0)
            {
                continue;
            }
            const Vector2 from = toPlace(page.resting);
            const Vector2 to = toPlace(which);
            copies.push_back({ (int)from.x, (int)from.y, (int)to.x, (int)to.y, ShadowPages::TEXELS });
            if (!page.isResting)
            {
                missing.push_back(which);
            }
        }
        if (copies.empty())
        {
            return;
        }
        CORE_ASSERT(mStill.id != 0);
        if (!missing.empty())
        {
            drawAll(lighting, mStill, missing);
        }
        CORE_ASSERT(graphics::copyDepth(mStill.depth.id, mPool.depth.id, copies));
    }

    void VirtualShadows::drawAll(const Lighting& lighting, const TargetHandle& target, std::span<const int> wanted) const
    {
        const bool isStill = target.id == mStill.id;
        CORE_ASSERT(target.id != 0);
        CORE_ASSERT(!wanted.empty());
        BeginTextureMode(target);
        rlEnableScissorTest();
        rlEnableDepthTest();
        int level = -1;
        for (const int which : wanted)
        {
            const ShadowPages::Page& page = mPages.getPage(which);
            if (page.level != level)
            {
                level = page.level;
                lookAlong(level);
            }
            if (isStill)
            {
                drawPage(lighting, page, page.resting, true, (int)CasterScene::Part::STILL);
                continue;
            }
            const bool isCopied = page.resting >= 0;
            drawPage(lighting, page, which, !isCopied, (int)(isCopied ? CasterScene::Part::MOVING : CasterScene::Part::ALL));
        }
        rlDisableDepthTest();
        rlDisableScissorTest();
        EndTextureMode();
    }

    void VirtualShadows::draw(const Lighting& lighting, Of of)
    {
        CORE_ASSERT(mPool.id != 0);
        std::vector<int> wanted;
        std::copy_if(mWanted.begin(), mWanted.end(), std::back_inserter(wanted), [this, of](int which)
        {
            return ShadowPages::isLamp(mPages.getPage(which).level) == (of == Of::LAMPS);
        });
        if (!wanted.empty())
        {
            drawStill(lighting, wanted);
            drawAll(lighting, mPool, wanted);
        }
        CORE_ASSERT(wanted.size() <= mWanted.size());
    }

    void VirtualShadows::finish(const View& view)
    {
        CORE_ASSERT(view.projection.m0 != 0.0f);
        mPages.finish();
        sendTable();
        mBefore = view;
        CORE_ASSERT(mTable.id != 0);
    }

    void VirtualShadows::sendTable()
    {
        CORE_ASSERT(mTable.id != 0);
        const ShadowPages::Changes changes = mPages.fillTable(mCells);
        if (changes.isSun)
        {
            rlUpdateTexture(mTable.id, 0, 0, mTable.width, ShadowPages::CELLS, mTable.format, mCells.data());
        }
        constexpr int WIDE = ShadowLamp::CELLS;
        constexpr int TALL = WIDE * 2;
        std::array<ShadowPages::Cell, (std::size_t)WIDE * TALL> part{};
        for (const int face : changes.faces)
        {
            const int x = face % (mTable.width / WIDE) * WIDE;
            const int y = ShadowPages::CELLS + face / (mTable.width / WIDE) * TALL;
            CORE_ASSERT(y + TALL <= mTable.height);
            for (int row = 0; row < TALL; row++)
            {
                const auto from = mCells.begin() + (std::ptrdiff_t)(y + row) * mTable.width + x;
                std::copy(from, from + WIDE, part.begin() + (std::ptrdiff_t)row * WIDE);
            }
            rlUpdateTexture(mTable.id, x, y, WIDE, TALL, mTable.format, part.data());
        }
    }

    void VirtualShadows::mark(const Lighting& lighting, const View& view, std::array<Shader*, 4> shaders, Shader& lampShader)
    {
        mMarkNumber++;
        const auto free = std::find_if(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return !reading.isBusy && !reading.isLampBusy; });
        const float shape = view.projection.m0 / view.projection.m5; // Height over width
        const int height = std::clamp((int)std::lround((float)MARKS_WIDE * shape), 16, MARKS_WIDE * 4) / PER_LAMP_MARK * PER_LAMP_MARK;
        if (free == mReadings.end() || !makeMarks(MARKS_WIDE, height))
        {
            return;
        }
        View marked = isFlat(view) ? spreadOut(view) : view;
        marked.target = mMarks;
        marked.area = { 0.0f, 0.0f, (float)MARKS_WIDE, (float)height };
        marked.rowsFromTop = 0;
        const float seen = view.isBothEyes ? 1.0f : WIDER;
        marked.isBothEyes = false; // One picture from between them will do
        marked.projection.m0 *= seen;
        marked.projection.m5 *= seen;
        // Moved by part of a pixel each time, so nothing thin is missed for long
        marked.projection.m8 += spread(mMarkNumber, 0.7548777f) * 2.0f / (float)MARKS_WIDE;
        marked.projection.m9 += spread(mMarkNumber, 0.5698403f) * 2.0f / (float)height;
        for (Shader* pShader : shaders)
        {
            uploadEye(*pShader, marked);
            upload(*pShader, true);
            pShader->set("texel", Vector2{ 1.0f / (float)MARKS_WIDE, 1.0f / (float)height });
        }
        CORE_ASSERT(mMarks.id != 0);
        beginView(marked, BLANK);
        rlDisableColorBlend(); // What it draws aren't colours
        mpScene->draw(lighting, Frustum(marked.view * marked.projection));
        endView(marked);
        free->isBusy = graphics::startReading(free->reader, mMarks.texture.id);
        free->levels = mPages.getLevels();
        free->view = view;
        if (mLamps > 0)
        {
            markLamps(*free, marked, lampShader);
        }
        rlEnableColorBlend();
        CORE_ASSERT(mPixels > 0.0f);
    }

    void VirtualShadows::markLamps(Reading& reading, const View& marked, Shader& shader)
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(mLampMarks.id != 0);
        std::array<Vector4, ShadowLamp::MOST> places{};
        std::array<Vector4, ShadowLamp::MOST> aims{};
        for (int i = 0; i < ShadowLamp::MOST; i++)
        {
            const ShadowLamp& lamp = mPages.getLamp(i);
            const Vector3 ahead = lamp.faces == 1 ? lamp.ahead : Vector3{};
            places[(std::size_t)i] = { lamp.place.x, lamp.place.y, lamp.place.z, lamp.faces > 0 ? lamp.range : 0.0f };
            aims[(std::size_t)i] = { ahead.x, ahead.y, ahead.z, lamp.reach };
        }
        uploadEye(shader, marked);
        upload(shader, true);
        shader.set("lampPlaces", std::span<const Vector4>(places));
        shader.set("lampAims", std::span<const Vector4>(aims));
        shader.set("texel", Vector2{ 1.0f / marked.area.width, 1.0f / marked.area.height });
        shader.set("aside", Vector2{ (float)(mMarkNumber % 2u), (float)(mMarkNumber / 2u % 2u) });
        shader.set("turn", (int)(mMarkNumber % 1024u));
        const Vector2 size = { (float)mLampMarks.texture.width, (float)mLampMarks.texture.height };
        BeginTextureMode(mLampMarks);
        beginShader(shader);
        fillWithPicture(mMarks.depth, { 0.0f, 0.0f, size.x, size.y }, size);
        endShader();
        EndTextureMode();
        reading.isLampBusy = graphics::startReading(reading.lampReader, mLampMarks.texture.id);
    }

    void VirtualShadows::upload(Shader& shader, bool isInUse) const
    {
        CORE_ASSERT(shader.isLoaded());
        const bool isReady = isInUse && mPool.id != 0;
        const int last = isReady ? mPages.getLast() : -1;
        shader.set("pageLast", last);
        shader.set("hasLampPages", isReady && mLamps > 0 ? 1 : 0);
        if (!isReady)
        {
            return;
        }
        shader.set("pageEye", mEye);
        shader.set("pageFineness", ShadowPages::getFineness(mPixels) / ShadowPages::FINEST * mCoarser);
        shader.set("pageShare", Vector2{ 1.0f / (float)ACROSS, (float)ACROSS / (float)mRoom });
        shader.set("pageReach", mReach);
        std::array<Vector4, 4> reaches{};
        for (int i = 0; i < ShadowLamp::MOST; i++)
        {
            Vector4& four = reaches[(std::size_t)i / 4];
            const std::array<float*, 4> parts = { &four.x, &four.y, &four.z, &four.w };
            *parts[(std::size_t)i % 4] = mPages.getLamp(i).reach;
        }
        shader.set("lampPageReach", std::span<const Vector4>(reaches));
        if (last >= 0)
        {
            uploadSun(shader);
        }
        CORE_ASSERT(mRoom > 0);
    }

    void VirtualShadows::uploadSun(Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(mPages.getDepth() > 0.0f);
        std::array<Vector4, (std::size_t)ShadowPages::LEVELS * 3> rows{};
        const float depth = 0.5f / mPages.getDepth();
        for (int i = 0; i < ShadowPages::LEVELS; i++)
        {
            const ShadowPages::Level& level = mPages.getLevels()[(std::size_t)i];
            const Vector3 from = mEye - level.anchor;
            const double size = ShadowPages::getPageSize(i);
            const float share = (float)(1.0 / size);
            // Any number of whole tables less is the same page, and leaves more digits for the rest
            const double x = (double)dot(from, level.right) / size - (double)(level.eyeX & ~(ShadowPages::CELLS - 1));
            const double y = (double)dot(from, level.up) / size - (double)(level.eyeY & ~(ShadowPages::CELLS - 1));
            const std::size_t row = (std::size_t)i * 3;
            rows[row] = { level.right.x * share, level.right.y * share, level.right.z * share, (float)x };
            rows[row + 1] = { level.up.x * share, level.up.y * share, level.up.z * share, (float)y };
            rows[row + 2] = { -level.toSun.x * depth, -level.toSun.y * depth, -level.toSun.z * depth, 0.5f - dot(from, level.toSun) * depth };
        }
        shader.set("pageRows", std::span<const Vector4>(rows));
        shader.set("pageDepth", depth);
    }

    void VirtualShadows::bind(int mapSlot, int tableSlot) const
    {
        CORE_ASSERT(mapSlot != tableSlot);
        CORE_ASSERT(mPool.id != 0);
        rlActiveTextureSlot(mapSlot);
        rlEnableTexture(mPool.depth.id);
        rlActiveTextureSlot(tableSlot);
        rlEnableTexture(mTable.id);
        rlActiveTextureSlot(0);
    }

    void VirtualShadows::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        mPages.moveOrigin(by);
        std::for_each(mReadings.begin(), mReadings.end(), [by](Reading& reading)
        {
            std::for_each(reading.levels.begin(), reading.levels.end(), [by](ShadowPages::Level& level) { level.anchor -= by; });
        });
        const auto move = [by](View& view)
        {
            view.view = makeTranslation(by) * view.view;
            view.position -= by;
        };
        std::for_each(mSeenViews.begin(), mSeenViews.end(), move);
        std::for_each(mReadings.begin(), mReadings.end(), [move](Reading& reading) { move(reading.view); });
        move(mBefore);
        CORE_ASSERT(mReadings.size() > 0);
    }
}
