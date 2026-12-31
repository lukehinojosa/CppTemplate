#include "engine/WaterFall.h"

#include "shaders/water_fall.frag.h"
#include "shaders/water_fall.vert.h"
#include "shaders/water_fall_lit.frag.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/DrawSettings.h"
#include "engine/FrameCosts.h"
#include "engine/Lighting.h"

namespace engine
{
    namespace
    {
        constexpr float GRAVITY = 9.81f;
        constexpr int SHEETS = 3;
        constexpr int ACROSS = 16; // Squares of each one
        constexpr int DOWN = 40;
        constexpr int SHEET = ACROSS * DOWN * 6; // Corners
        constexpr int PUFFS = 72;
        constexpr float WHOLE = 600.0f; // Seconds until it starts over, as numbers in shaders don't go on for ever
        constexpr std::array<std::array<int, 2>, 6> CORNERS = { { { 0, 0 }, { 0, 1 }, { 1, 0 }, { 1, 0 }, { 0, 1 }, { 1, 1 } } };

        std::vector<Vector4> makeCorners()
        {
            std::vector<Vector4> corners;
            corners.reserve((std::size_t)SHEETS * SHEET + (std::size_t)PUFFS * 6);
            for (int i = 0; i < SHEETS * ACROSS * DOWN; i++)
            {
                const int square = i % (ACROSS * DOWN);
                const int row = square / ACROSS;
                const int sheet = i / (ACROSS * DOWN);
                for (const std::array<int, 2>& corner : CORNERS)
                {
                    corners.push_back({ (float)(square % ACROSS + corner[0]) / (float)ACROSS, (float)(row + corner[1]) / (float)DOWN, (float)sheet, 0.0f });
                }
            }
            for (int i = 0; i < PUFFS; i++)
            {
                for (const float corner : { 0.0f, 1.0f, 3.0f, 3.0f, 1.0f, 2.0f })
                {
                    corners.push_back({ 0.0f, 0.0f, corner, -((float)i + 0.5f) / (float)PUFFS });
                }
            }
            CORE_ASSERT(corners.size() == corners.capacity());
            return corners;
        }
    }

    float WaterFall::findSeconds(const Shape& shape)
    {
        CORE_ASSERT(shape.down >= 0.0f);
        return std::sqrt(2.0f * std::max(shape.down, 0.0f) / GRAVITY);
    }

    float WaterFall::findLandingSpeed(const Shape& shape)
    {
        const float fast = std::hypot(shape.speed, GRAVITY * findSeconds(shape));
        CORE_ASSERT(std::isfinite(fast));
        return fast;
    }

    float WaterFall::findAmount(const Shape& shape)
    {
        CORE_ASSERT(shape.half >= 0.0f && shape.speed >= 0.0f && shape.deep >= 0.0f);
        return 2.0f * shape.half * shape.speed * shape.deep;
    }

    Vector3 WaterFall::findLanding(const Shape& shape, float aside)
    {
        const float seconds = findSeconds(shape);
        const float apart = std::clamp((seconds - 0.1f) / 0.6f, 0.0f, 1.0f);
        const float slower = 0.28f * aside * aside * apart * apart * (3.0f - 2.0f * apart); // As its shader has it
        const float ahead = shape.speed * (1.0f - slower) * seconds;
        CORE_ASSERT(std::abs(aside) <= 1.0f);
        return shape.lip + Vector3{ shape.way.x * ahead - shape.way.y * aside * shape.half, -shape.down, shape.way.y * ahead + shape.way.x * aside * shape.half };
    }

    void WaterFall::unload()
    {
        if (mArray != 0 && IsWindowReady())
        {
            rlUnloadVertexArray(mArray);
            rlUnloadVertexBuffer(mBuffer);
        }
        mArray = 0;
        mBuffer = 0;
        CORE_ASSERT(mArray == 0);
    }

    bool WaterFall::load()
    {
        CORE_ASSERT(IsWindowReady());
        if (mHasFailed || mArray != 0)
        {
            return !mHasFailed;
        }
        mDraw = Shader(shaders::WATER_FALL_VERT, shaders::WATER_FALL_FRAG);
        mHasFailed = !mDraw.isLoaded();
        if (!CORE_ASSERT(!mHasFailed))
        {
            return false;
        }
        const std::vector<Vector4> corners = makeCorners();
        mArray = rlLoadVertexArray();
        rlEnableVertexArray(mArray);
        mBuffer = rlLoadVertexBuffer(corners.data(), (int)(corners.size() * sizeof(Vector4)), false);
        rlSetVertexAttribute(0, 4, RL_FLOAT, false, (int)sizeof(Vector4), 0);
        rlEnableVertexAttribute(0);
        rlDisableVertexArray();
        rlDisableVertexBuffer();
        return true;
    }

    void WaterFall::pass(float seconds)
    {
        CORE_ASSERT(seconds >= 0.0f);
        mSeconds = std::fmod(mSeconds + seconds, WHOLE);
    }

    void WaterFall::tell(Shader& shader, const View& view, const Shape& shape, Color color, const Lighting& lighting) const
    {
        const Vector3 back = { view.view.m2, view.view.m6, view.view.m10 };
        const Vector3 eye = view.head - shape.lip;
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(shape.half > 0.0f && shape.speed > 0.0f);
        shader.set("eye", isFlat(view) ? Vector4{ back.x, back.y, back.z, 0.0f } : Vector4{ eye.x, eye.y, eye.z, 1.0f });
        shader.set("lip", shape.lip);
        shader.set("seconds", mSeconds + 20.0f); // What lands now left the edge before that
        shader.set("way", shape.way);
        shader.set("halfWide", shape.half);
        shader.set("speed", shape.speed);
        shader.set("deep", shape.deep);
        shader.set("down", std::max(shape.down, 0.01f));
        shader.set("seen", shape.seen);
        shader.set("sprays", shape.sprays);
        shader.set("waterColor", toLight(color));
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

    void WaterFall::draw(const View& view, const Shape& shape, Color color, const Lighting& lighting)
    {
        if (shape.down <= 0.0f || !load())
        {
            return;
        }
        const CostPart part("Waterfall");
        const bool isFull = !lighting.isPlain() && !view.isBothEyes;
        if (isFull && !mDrawFull.isLoaded())
        {
            mDrawFull = Shader(shaders::WATER_FALL_VERT, shaders::WATER_FALL_LIT_FRAG);
        }
        Shader& shader = isFull && mDrawFull.isLoaded() ? mDrawFull : mDraw;
        rlDrawRenderBatchActive();
        tell(shader, view, shape, color, lighting);
        setBlend(Blend::NORMAL);
        setDepthWrite(false);
        setBothSides(true);
        const ::Shader raylib = toRaylib(&shader);
        rlEnableShader(raylib.id); // Last, as the lines above turn off whichever is on
        rlSetUniformMatrix(raylib.locs[SHADER_LOC_MATRIX_MVP], makeTranslation(shape.lip) * rlGetMatrixTransform() * rlGetMatrixModelview() * rlGetMatrixProjection());
        rlEnableVertexArray(mArray);
        // Those further away come first, which are the slow ones when it's looked at from ahead
        const Vector3 from = view.head - shape.lip;
        const bool isAhead = from.x * shape.way.x + from.z * shape.way.y > shape.speed * findSeconds(shape) * 0.6f;
        for (int i = 0; i < SHEETS; i++)
        {
            rlDrawVertexArray((isAhead ? SHEETS - 1 - i : i) * SHEET, SHEET);
        }
        rlDrawVertexArray(SHEETS * SHEET, PUFFS * 6);
        rlDisableVertexArray();
        rlDisableShader();
        setBothSides(false);
        setDepthWrite(true);
        CORE_ASSERT(raylib.id != 0);
    }
}
