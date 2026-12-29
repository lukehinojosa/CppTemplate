#include "engine/WaterInside.h"

#include "shaders/water_below.frag.h"
#include "shaders/water_deep.frag.h"
#include "shaders/water_inside.frag.h"
#include "shaders/water_inside.vert.h"
#include "shaders/water_specks.frag.h"
#include "shaders/water_specks.vert.h"
#include "shaders/water.vert.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

#include <raylib.h>
#include <rlgl.h>

#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/DrawSettings.h"
#include "engine/FrameCosts.h"
#include "engine/View.h"

namespace engine
{
    namespace
    {
        constexpr int SPECKS = 1600;
        constexpr float SPECKS_WIDE = 4.0f; // Metres
        constexpr float LONGEST = 1000.0f; // Seconds until they start over
        constexpr float LEVEL_SKY = 2.2f; // How much brighter water is from the side than from above, as water_inside.hlsli has it
        constexpr float LEVEL_SUN = 1.1f;

        // From 0 to 1, spread out evenly in every way at once
        float pick(int number, double step)
        {
            const double at = 0.5 + (double)number * step;
            CORE_ASSERT(number >= 0);
            return (float)(at - std::floor(at));
        }
    }

    unsigned int WaterInside::connect(unsigned int buffer)
    {
        CORE_ASSERT(buffer != 0);
        const unsigned int array = rlLoadVertexArray();
        rlEnableVertexArray(array);
        rlEnableVertexBuffer(buffer);
        rlSetVertexAttribute(0, 4, RL_FLOAT, false, (int)sizeof(Vector4), 0);
        rlEnableVertexAttribute(0);
        rlDisableVertexBuffer();
        rlDisableVertexArray();
        CORE_ASSERT(array != 0);
        return array;
    }

    bool WaterInside::loadCorners()
    {
        CORE_ASSERT(IsWindowReady());
        if (mOver == 0)
        {
            const std::array<Vector4, 3> corners = { { { -1.0f, -1.0f, 0.0f, 1.0f }, { 3.0f, -1.0f, 0.0f, 1.0f }, { -1.0f, 3.0f, 0.0f, 1.0f } } };
            mCorners = rlLoadVertexBuffer(corners.data(), (int)sizeof(corners), false);
            mOver = connect(mCorners);
        }
        CORE_ASSERT(mOver != 0);
        return mOver != 0;
    }

    void WaterInside::fillBehind(const View& view, Vector3 color)
    {
        CORE_ASSERT(std::isfinite(length(color)));
        if (!loadCorners())
        {
            return;
        }
        if (!mDeep.isLoaded())
        {
            mDeep = Shader(shaders::WATER_INSIDE_VERT, shaders::WATER_DEEP_FRAG);
        }
        mDeep.set("deepColor", color);
        mDeep.set("isUnbounded", view.isUnbounded ? 1 : 0);
        setBlend(Blend::NONE);
        setDepthWrite(false);
        rlEnableShader(toRaylib(&mDeep).id);
        rlEnableVertexArray(mOver);
        rlDrawVertexArray(0, 3);
        rlDisableVertexArray();
        rlDisableShader();
        setDepthWrite(true);
        setBlend(Blend::NORMAL);
        CORE_ASSERT(mDeep.isLoaded());
    }

    bool WaterInside::load()
    {
        CORE_ASSERT(IsWindowReady());
        if (mHasFailed || mSpecks != 0)
        {
            return !mHasFailed;
        }
        mHaze = Shader(shaders::WATER_INSIDE_VERT, shaders::WATER_INSIDE_FRAG);
        mBelow = Shader(shaders::WATER_VERT, shaders::WATER_BELOW_FRAG);
        mSpeck = Shader(shaders::WATER_SPECKS_VERT, shaders::WATER_SPECKS_FRAG);
        std::vector<Vector4> places;
        places.reserve((std::size_t)SPECKS * 6);
        for (int i = 0; i < SPECKS * 6; i++)
        {
            const int speck = i / 6;
            places.push_back({ pick(speck, 0.8191725134), pick(speck, 0.6710436067), pick(speck, 0.5497004779), pick(speck, 0.6180339887) });
        }
        mPlaces = rlLoadVertexBuffer(places.data(), (int)(places.size() * sizeof(Vector4)), false);
        mSpecks = connect(mPlaces);
        mHasFailed = !mHaze.isLoaded() || !mBelow.isLoaded() || !mSpeck.isLoaded() || !loadCorners() || mSpecks == 0;
        CORE_ASSERT(!mHasFailed);
        return !mHasFailed;
    }

    void WaterInside::unload()
    {
        if (IsWindowReady())
        {
            mOver != 0 ? rlUnloadVertexArray(mOver) : void();
            mSpecks != 0 ? rlUnloadVertexArray(mSpecks) : void();
            mCorners != 0 ? rlUnloadVertexBuffer(mCorners) : void();
            mPlaces != 0 ? rlUnloadVertexBuffer(mPlaces) : void();
        }
        mOver = 0;
        mSpecks = 0;
        mCorners = 0;
        mPlaces = 0;
        CORE_ASSERT(mOver == 0);
    }

    void WaterInside::update(Vector2 flow, float seconds)
    {
        CORE_ASSERT(seconds >= 0.0f);
        CORE_ASSERT(std::isfinite(flow.x + flow.y));
        mSeconds = std::fmod(mSeconds + seconds, LONGEST);
        mDrifted.x = std::fmod(mDrifted.x + flow.x * seconds, SPECKS_WIDE);
        mDrifted.y = std::fmod(mDrifted.y - 0.004f * seconds, SPECKS_WIDE);
        mDrifted.z = std::fmod(mDrifted.z + flow.y * seconds, SPECKS_WIDE);
    }

    float WaterInside::findNearest(const View& view)
    {
        const float nearest = view.projection.m14 / (view.projection.m10 - 1.0f);
        CORE_ASSERT(std::isfinite(nearest) && nearest > 0.0f);
        return nearest;
    }

    void WaterInside::aim(const View& view)
    {
        const Matrix& lens = view.projection;
        const Vector3 right = { view.view.m0, view.view.m4, view.view.m8 };
        const Vector3 up = { view.view.m1, view.view.m5, view.view.m9 };
        const Vector3 ahead = { -view.view.m2, -view.view.m6, -view.view.m10 };
        CORE_ASSERT(mHaze.isLoaded());
        CORE_ASSERT(lens.m0 != 0.0f && lens.m5 != 0.0f);
        mHaze.set("insideCorner", ahead + right * ((lens.m8 - 1.0f) / lens.m0) + up * ((lens.m9 - 1.0f) / lens.m5));
        mHaze.set("insideRight", right * (2.0f / lens.m0));
        mHaze.set("insideUp", up * (2.0f / lens.m5));
    }

    void WaterInside::fill() const
    {
        CORE_ASSERT(mOver != 0);
        CORE_ASSERT(mHaze.isLoaded());
        setDepthTest(false);
        rlEnableShader(toRaylib(&mHaze).id); // Last, as the line above turns off whichever is on
        rlEnableVertexArray(mOver);
        rlDrawVertexArray(0, 3);
        rlDisableVertexArray();
        rlDisableShader();
        setDepthTest(true);
    }

    void WaterInside::drawSpecks(const View& view, const WaterEye& eye, const WaterColors& colors, float exposure)
    {
        if (!eye.isClose || mSpecks == 0 || isFlat(view))
        {
            return;
        }
        CORE_ASSERT(view.area.height > 0.0f);
        const float deep = std::max(eye.level - view.position.y, 0.0f);
        const auto sink = [deep](float light, float takes) { return light * std::exp(-1.2f * takes * deep); };
        const Vector3 falls = colors.sky * 0.7f + colors.sun * 0.6f;
        mSpeck.set("eye", view.head);
        mSpeck.set("wide", SPECKS_WIDE);
        mSpeck.set("drifted", mDrifted);
        mSpeck.set("level", eye.level);
        mSpeck.set("takes", colors.takes);
        mSpeck.set("pixel", 2.0f / (std::max(std::abs(view.projection.m5), 0.01f) * view.area.height));
        mSpeck.set("right", Vector3{ view.view.m0, view.view.m4, view.view.m8 });
        mSpeck.set("up", Vector3{ view.view.m1, view.view.m5, view.view.m9 });
        mSpeck.set("seconds", mSeconds);
        mSpeck.set("speckColor", Vector3{ sink(falls.x, colors.takes.x), sink(falls.y, colors.takes.y), sink(falls.z, colors.takes.z) } * exposure);
        mSpeck.set("isUnbounded", view.isUnbounded ? 1 : 0);
        setBlend(Blend::NORMAL);
        setDepthWrite(false);
        const ::Shader raylib = toRaylib(&mSpeck);
        rlEnableShader(raylib.id);
        rlSetUniformMatrix(raylib.locs[SHADER_LOC_MATRIX_MVP], rlGetMatrixTransform() * rlGetMatrixModelview() * rlGetMatrixProjection());
        rlEnableVertexArray(mSpecks);
        rlDrawVertexArray(0, SPECKS * 6);
        rlDisableVertexArray();
        rlDisableShader();
        setDepthWrite(true);
        CORE_ASSERT(raylib.id != 0);
    }

    Fog WaterInside::makeFog(const WaterColors& colors, float deep, float exposure)
    {
        const float least = std::max(std::min({ colors.takes.x, colors.takes.y, colors.takes.z }), 0.001f);
        const auto glow = [deep, exposure](float color, float takes, float sky, float sun)
        { return color * (sky * LEVEL_SKY * std::exp(-1.2f * takes * deep) + sun * LEVEL_SUN * std::exp(-1.3f * takes * deep)) * exposure; };
        CORE_ASSERT(deep >= 0.0f && exposure >= 0.0f);
        Fog fog;
        fog.visibility = 1.0f;
        fog.visibility = fog.getThickness() / least;
        fog.height = 1e6f;
        fog.color = { glow(colors.color.x, colors.takes.x, colors.sky.x, colors.sun.x), glow(colors.color.y, colors.takes.y, colors.sky.y, colors.sun.y),
                      glow(colors.color.z, colors.takes.z, colors.sky.z, colors.sun.z) };
        fog.sunColor = fog.color;
        // The rest of what it takes of each colour, as fog itself takes as much of all of them
        fog.air = { .hides = { colors.takes.x - least + 1e-5f, colors.takes.y - least + 1e-5f, colors.takes.z - least + 1e-5f }, .height = 1e6f, .around = fog.color };
        CORE_ASSERT(fog.visibility > 0.0f);
        return fog;
    }
}
