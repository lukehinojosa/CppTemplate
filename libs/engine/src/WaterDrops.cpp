#include "engine/WaterDrops.h"

#include "shaders/water_drops.frag.h"
#include "shaders/water_drops.vert.h"
#include "shaders/water_drops_lit.frag.h"
#include "shaders/water_fly.comp.h"
#include "shaders/water_splash.comp.h"
#include "shaders/water_throw.comp.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <span>

#include <raylib.h>
#include <rlgl.h>

#include "RaylibResources.h"
#include "core/Assert.h"
#include "core/Platform.h"
#include "engine/DrawSettings.h"
#include "engine/FoamPicture.h"
#include "engine/FrameCosts.h"
#include "engine/Graphics.h"
#include "engine/Lighting.h"
#include "engine/WaterSurface.h"

namespace engine
{
    namespace
    {
        // As water_drops.hlsli has it
        struct Drop
        {
            Vector4 place{};
            Vector4 speed{};
            Vector4 look{};
        };
        static_assert(sizeof(Drop) == 48);

        using Counts = std::array<std::uint32_t, 4>;
        constexpr Counts NONE = { 6, 0, 0, 0 }; // Corners of each, then how many
        constexpr std::size_t MOST_SPLASHES = 16; // In a frame
        constexpr float MOST_IN_SPLASH = 6000.0f;
    }

    std::size_t WaterDrops::getMost()
    {
        return core::IS_ANDROID ? 8192 : 65536;
    }

    void WaterDrops::unload()
    {
        for (unsigned int& array : mArrays)
        {
            array != 0 && IsWindowReady() ? rlUnloadVertexArray(array) : void();
            array = 0;
        }
        CORE_ASSERT(mArrays[0] == 0);
    }

    unsigned int WaterDrops::connect(const ComputeBuffer& drops) const
    {
        constexpr int SIZE = (int)sizeof(Drop);
        CORE_ASSERT(drops.isLoaded());
        const unsigned int array = rlLoadVertexArray();
        rlEnableVertexArray(array);
        rlEnableVertexBuffer(drops.getId());
        rlSetVertexAttribute(0, 4, RL_FLOAT, false, SIZE, 0);
        rlSetVertexAttribute(1, 4, RL_FLOAT, false, SIZE, (int)offsetof(Drop, speed));
        rlSetVertexAttribute(2, 3, RL_FLOAT, false, SIZE, (int)offsetof(Drop, look));
        for (unsigned int input = 0; input < 3; input++)
        {
            rlEnableVertexAttribute(input);
            rlSetVertexAttributeDivisor(input, 1);
        }
        rlDisableVertexBuffer();
        rlDisableVertexArray();
        CORE_ASSERT(array != 0);
        return array;
    }

    bool WaterDrops::load()
    {
        CORE_ASSERT(IsWindowReady());
        if (mHasFailed || mArrays[0] != 0)
        {
            return !mHasFailed;
        }
        mFly = ComputeShader(shaders::WATER_FLY_COMP);
        mThrow = ComputeShader(shaders::WATER_THROW_COMP);
        mSplash = ComputeShader(shaders::WATER_SPLASH_COMP);
        mDraw = Shader(shaders::WATER_DROPS_VERT, shaders::WATER_DROPS_FRAG);
        mDrops = { ComputeBuffer(getMost(), sizeof(Drop)), ComputeBuffer(getMost(), sizeof(Drop)) };
        mCounts = { ComputeBuffer(std::span<const std::uint32_t>(NONE)), ComputeBuffer(std::span<const std::uint32_t>(NONE)) };
        const bool hasRoom = mDrops[0].isLoaded() && mDrops[1].isLoaded() && mCounts[0].isLoaded() && mCounts[1].isLoaded();
        mHasFailed = !hasRoom || !mFly.isLoaded() || !mThrow.isLoaded() || !mSplash.isLoaded() || !mDraw.isLoaded();
        if (CORE_ASSERT(!mHasFailed))
        {
            mArrays = { connect(mDrops[0]), connect(mDrops[1]) };
        }
        return !mHasFailed;
    }

    void WaterDrops::splash(const Splash& splash)
    {
        CORE_ASSERT(splash.radius >= 0.0f && splash.drops >= 0.0f);
        CORE_ASSERT(std::isfinite(length(splash.place) + length(splash.speed)));
        if (mSplashes.size() < MOST_SPLASHES)
        {
            mSplashes.push_back(splash);
        }
    }

    void WaterDrops::clear()
    {
        mSplashes.clear();
        mIsEmpty = true;
        for (ComputeBuffer& counts : mCounts)
        {
            counts.isLoaded() ? counts.set(std::span<const std::uint32_t>(NONE)) : void();
        }
        CORE_ASSERT(mIsEmpty);
    }

    std::size_t WaterDrops::countAll()
    {
        if (mArrays[0] == 0 || mIsEmpty)
        {
            return 0;
        }
        Counts counts{};
        const bool isRead = mCounts[mNow].read(std::span<std::uint32_t>(counts));
        CORE_ASSERT(isRead);
        CORE_ASSERT(counts[1] <= getMost());
        return counts[1];
    }

    void WaterDrops::begin()
    {
        mNow = 1 - mNow;
        mCounts[mNow].set(std::span<const std::uint32_t>(NONE));
        for (ComputeShader* pShader : { &mFly, &mThrow, &mSplash })
        {
            pShader->set("most", (int)getMost());
            pShader->set("turn", mTurn);
            pShader->set("drops", mDrops[mNow]);
            pShader->set("dropCounts", mCounts[mNow]);
        }
        mTurn = (mTurn + 1) % 1000003;
        CORE_ASSERT(mNow < mDrops.size());
    }

    void WaterDrops::update(const WaterSurface& water, float throws, float seconds)
    {
        CORE_ASSERT(water.isStarted() && seconds >= 0.0f);
        if (seconds <= 0.0f || (throws <= 0.0f && mSplashes.empty() && mIsEmpty) || !load())
        {
            return;
        }
        const CostPart part("Drops");
        begin();
        water.tell(mFly);
        mFly.set("seconds", std::min(seconds, 0.05f));
        mFly.set("before", mDrops[1 - mNow]);
        mFly.set("countsBefore", mCounts[1 - mNow]);
        mFly.run((int)getMost());
        if (throws > 0.0f)
        {
            water.tell(mThrow);
            mThrow.set("seconds", std::min(seconds, 0.05f));
            mThrow.set("throws", throws);
            mThrow.run(water.getAcross() * water.getAcross());
        }
        for (const Splash& splash : mSplashes)
        {
            const int count = (int)std::min(splash.drops, MOST_IN_SPLASH);
            mSplash.set("middle", splash.place);
            mSplash.set("radius", splash.radius);
            mSplash.set("speed", splash.speed);
            mSplash.set("count", count);
            mSplash.set("turn", mTurn);
            mTurn++;
            count > 0 ? mSplash.run(count) : void();
        }
        mSplashes.clear();
        mIsEmpty = false;
        CORE_ASSERT(mTurn > 0);
    }

    void WaterDrops::tell(Shader& shader, const View& view, Vector3 middle, const Lighting& lighting) const
    {
        const Vector3 back = { view.view.m2, view.view.m6, view.view.m10 };
        const Vector3 eye = view.head - middle;
        const bool isAllOneWay = isFlat(view);
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(view.area.height > 0.0f);
        shader.set("eye", isAllOneWay ? Vector4{ back.x, back.y, back.z, 0.0f } : Vector4{ eye.x, eye.y, eye.z, 1.0f });
        shader.set("middle", middle);
        shader.set("pixel", 2.0f / (std::max(std::abs(view.projection.m5), 0.01f) * view.area.height));
        shader.set("texture0", 0);
        if (&shader == &mDrawFull)
        {
            lighting.tellAll(shader, view);
            return;
        }
        shader.set("viewPos", view.position);
        shader.set("exposure", lighting.exposure);
        shader.set("isUnbounded", view.isUnbounded ? 1 : 0);
        shader.set("sunColor", toLight(lighting.sun.color, lighting.sun.intensity));
        shader.set("sunDirection", length(lighting.sun.direction) > 0.0f ? normalize(lighting.sun.direction) : Vector3{ 0.0f, 1.0f, 0.0f });
        shader.set("skyAbove", lighting.surroundings.above * lighting.ambient);
        shader.set("skyLevel", lighting.surroundings.level * lighting.ambient);
        lighting.fog.upload(shader);
    }

    void WaterDrops::draw(const View& view, Vector3 middle, const FoamPicture& foam, const Lighting& lighting)
    {
        if (mIsEmpty || mArrays[mNow] == 0 || !foam.isReady())
        {
            return;
        }
        const CostPart part("Drops");
        const bool isFull = !lighting.isPlain() && !view.isBothEyes;
        if (isFull && !mDrawFull.isLoaded())
        {
            mDrawFull = Shader(shaders::WATER_DROPS_VERT, shaders::WATER_DROPS_LIT_FRAG);
        }
        Shader& shader = isFull && mDrawFull.isLoaded() ? mDrawFull : mDraw;
        rlDrawRenderBatchActive();
        tell(shader, view, middle, lighting);
        setBlend(Blend::NORMAL);
        setDepthWrite(false);
        setBothSides(true);
        rlActiveTextureSlot(0);
        rlEnableTexture(foam.getHandle().id);
        const ::Shader raylib = toRaylib(&shader);
        rlEnableShader(raylib.id); // Last, as the lines above turn off whichever is on
        rlSetUniformMatrix(raylib.locs[SHADER_LOC_MATRIX_MVP], makeTranslation(middle) * rlGetMatrixTransform() * rlGetMatrixModelview() * rlGetMatrixProjection());
        graphics::drawCounted(mArrays[mNow], mCounts[mNow].getId(), 0);
        rlDisableTexture();
        rlDisableVertexArray();
        rlDisableShader();
        setBothSides(false);
        setDepthWrite(true);
        CORE_ASSERT(raylib.id != 0);
        CORE_ASSERT(mNow < mArrays.size());
    }
}
