#include "engine/VirtualShadows.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "CasterScene.h"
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
        constexpr int CHANNELS = 4;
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
        for (Reading& reading : mReadings)
        {
            graphics::freeReader(reading.reader);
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
            freeMarks();
        }
        mpScene->unload();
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
        const int width = ACROSS * ShadowPages::TEXELS;
        const int height = mRoom / ACROSS * ShadowPages::TEXELS;
        CORE_ASSERT(mPool.id == 0);
        CORE_ASSERT(height > 0);
        mPool.id = rlLoadFramebuffer();
        mPool.texture.width = width;
        mPool.texture.height = height;
        mPool.depth = { rlLoadTextureDepth(width, height, false), width, height, 1, 0 };
        rlFramebufferAttach(mPool.id, mPool.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
        graphics::compareDepthWhenRead(mPool.depth.id);
        constexpr int TABLE_WIDTH = ShadowPages::LEVELS * ShadowPages::CELLS;
        mCells.assign(ShadowPages::ALL_CELLS, {});
        mTable = { rlLoadTexture(mCells.data(), TABLE_WIDTH, ShadowPages::CELLS, RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1), TABLE_WIDTH, ShadowPages::CELLS, 1,
                   RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        if (mTable.id == 0 || !rlFramebufferComplete(mPool.id))
        {
            return false;
        }
        hold(mTable.id);
        mPages.reset(mRoom);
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
        return rlFramebufferComplete(mMarks.id) && std::all_of(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return reading.reader != 0; });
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

    void VirtualShadows::read()
    {
        CORE_ASSERT(mPixelsRead.size() % CHANNELS == 0);
        CORE_ASSERT(mMarks.id != 0);
        for (Reading& reading : mReadings)
        {
            if (!reading.isBusy || !graphics::finishReading(reading.reader, mPixelsRead.data(), mPixelsRead.size()))
            {
                continue;
            }
            reading.isBusy = false;
            mSeen.assign(mCells.size(), false);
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
                    mPages.want(level, x, y, reading.levels);
                }
            }
        }
    }

    void VirtualShadows::drawPage(const Lighting& lighting, const ShadowPages::Page& page, int which) const
    {
        const int x = which % ACROSS * ShadowPages::TEXELS;
        const int y = which / ACROSS * ShadowPages::TEXELS;
        const ShadowPages::Level& level = mPages.getLevels()[(std::size_t)page.level];
        const Vector3 middle = mPages.getMiddle(page);
        const float half = ShadowPages::getTexel(page.level) * (float)ShadowPages::TEXELS * 0.5f;
        CORE_ASSERT(x + ShadowPages::TEXELS <= mPool.texture.width && y + ShadowPages::TEXELS <= mPool.texture.height);
        CORE_ASSERT(half > 0.0f);
        rlScissor(x, y, ShadowPages::TEXELS, ShadowPages::TEXELS);
        rlClearScreenBuffers();
        rlViewport(x, y, ShadowPages::TEXELS, ShadowPages::TEXELS);
        rlSetMatrixProjection(MatrixOrtho(-half, half, -half, half, -mPages.getDepth(), mPages.getDepth()));
        rlSetMatrixModelview(lookDown(level, middle));
        mpScene->draw(lighting, { dot(middle - level.anchor, level.right), dot(middle - level.anchor, level.up) }, half);
        rlDrawRenderBatchActive();
    }

    void VirtualShadows::sendTable()
    {
        CORE_ASSERT(mTable.id != 0);
        if (mPages.fillTable(mCells))
        {
            CORE_ASSERT(mCells.size() == (std::size_t)(mTable.width * mTable.height));
            rlUpdateTexture(mTable.id, 0, 0, mTable.width, mTable.height, mTable.format, mCells.data());
        }
    }

    void VirtualShadows::draw(const Lighting& lighting, Vector3 toSun, Vector3 eye, float reach)
    {
        CORE_ASSERT(mPool.id != 0);
        CORE_ASSERT(reach > 0.0f);
        mEye = eye;
        mReach = reach;
        mPages.look(toSun, eye, reach);
        mpScene->invalidate(mPages, eye);
        read();
        const std::span<const int> wanted = mPages.choose(MOST_AT_ONCE, MOST_SWAYED);
        mDrawn = (int)wanted.size();
        if (!wanted.empty())
        {
            BeginTextureMode(mPool);
            rlEnableScissorTest();
            rlEnableDepthTest();
            int level = -1;
            for (const int which : wanted)
            {
                const ShadowPages::Page& page = mPages.getPage(which);
                if (page.level != level)
                {
                    level = page.level;
                    mpScene->lookAlong(mPages.getLevels()[(std::size_t)level], ShadowPages::getTexel(level));
                }
                drawPage(lighting, page, which);
            }
            rlDisableDepthTest();
            rlDisableScissorTest();
            EndTextureMode();
        }
        mPages.finish();
        sendTable();
    }

    void VirtualShadows::mark(const Lighting& lighting, const View& view, std::array<Shader*, 4> shaders)
    {
        mFrame++;
        const auto free = std::find_if(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return !reading.isBusy; });
        const float shape = view.projection.m0 / view.projection.m5; // Height over width
        const int height = std::clamp((int)std::lround((float)MARKS_WIDE * shape), 16, MARKS_WIDE * 4);
        if (free == mReadings.end() || !makeMarks(MARKS_WIDE, height))
        {
            return;
        }
        View marked = view;
        marked.target = mMarks;
        marked.area = { 0.0f, 0.0f, (float)MARKS_WIDE, (float)height };
        marked.rowsFromTop = 0;
        const float seen = view.isBothEyes ? 1.0f : WIDER;
        marked.isBothEyes = false; // One picture from between them will do
        marked.projection.m0 *= seen;
        marked.projection.m5 *= seen;
        // Moved by part of a pixel each time, so nothing thin is missed for long
        marked.projection.m8 += spread(mFrame, 0.7548777f) * 2.0f / (float)MARKS_WIDE;
        marked.projection.m9 += spread(mFrame, 0.5698403f) * 2.0f / (float)height;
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
        rlEnableColorBlend();
        free->isBusy = graphics::startReading(free->reader, mMarks.texture.id);
        free->levels = mPages.getLevels();
        CORE_ASSERT(mPixels > 0.0f);
    }

    void VirtualShadows::upload(Shader& shader, bool isInUse) const
    {
        CORE_ASSERT(shader.isLoaded());
        if (!isInUse || mPool.id == 0)
        {
            shader.set("pageLast", -1);
            return;
        }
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
        shader.set("pageEye", mEye);
        shader.set("pageFineness", ShadowPages::getFineness(mPixels) / ShadowPages::FINEST);
        shader.set("pageShare", Vector2{ 1.0f / (float)ACROSS, (float)ACROSS / (float)mRoom });
        shader.set("pageDepth", depth);
        shader.set("pageReach", mReach);
        shader.set("pageLast", mPages.getLast());
        CORE_ASSERT(mRoom > 0);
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
        CORE_ASSERT(mReadings.size() > 0);
    }
}
