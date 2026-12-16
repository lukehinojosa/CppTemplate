#include "engine/Sky.h"
#include "engine/DrawSettings.h"

#include "shaders/sky.frag.h"
#include "shaders/sky.vert.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        Vector3 toVector(Color color)
        {
            return { color.r / 255.0f, color.g / 255.0f, color.b / 255.0f };
        }

        // From 0 at the first to 1 at the last, easing in and out
        float ease(float first, float last, float value)
        {
            CORE_ASSERT(last > first);
            const float part = std::clamp((value - first) / (last - first), 0.0f, 1.0f);
            return part * part * (3.0f - 2.0f * part);
        }
    }

    bool Sky::init()
    {
        if (!CORE_ASSERT(!mShader.isLoaded()) || !CORE_ASSERT(!mCube.isLoaded()))
        {
            return false;
        }
        mShader = Shader(shaders::SKY_VERT, shaders::SKY_FRAG);
        mCube = Mesh::makeCube({ 2.0f, 2.0f, 2.0f });
        return mShader.isLoaded() && mCube.isLoaded();
    }

    void Sky::unload()
    {
        mCube = Mesh();
        mShader = Shader();
    }

    Sky::Colors Sky::mix(Vector3 sun) const
    {
        CORE_ASSERT(std::abs(length(sun) - 1.0f) < 0.01f);
        const float day = ease(-0.15f, 0.35f, sun.y); // 1 at noon, 0 once the sun is a little below the horizon
        Colors colors;
        colors.zenith = lerp(toVector(nightZenith), toVector(dayZenith), day);
        colors.horizon = lerp(toVector(nightHorizon), toVector(dayHorizon), day);
        colors.below = toVector(ground) * lerp(0.3f, 1.0f, day);
        colors.sunset = toVector(sunsetHorizon);
        colors.sunsetAmount = std::clamp(1.0f - std::abs(sun.y) * 3.0f, 0.0f, 1.0f) * ease(-0.2f, 0.05f, sun.y);
        return colors;
    }

    Surroundings Sky::getSurroundings(Vector3 sunDirection) const
    {
        if (!CORE_ASSERT(length(sunDirection) > 0.0f))
        {
            return {};
        }
        const Colors colors = mix(normalize(sunDirection));
        const auto toAmount = [](Vector3 shown) { return Vector3{ std::pow(shown.x, 2.2f), std::pow(shown.y, 2.2f), std::pow(shown.z, 2.2f) }; };
        const Vector3 level = lerp(colors.horizon, colors.sunset, colors.sunsetAmount * 0.6f); // All the way around, on average
        CORE_ASSERT(level.y >= 0.0f);
        return { toAmount(colors.zenith), toAmount(level), toAmount(colors.below) };
    }

    void Sky::draw(Vector3 sunDirection)
    {
        if (!CORE_ASSERT(mShader.isLoaded() && mCube.isLoaded()) || !CORE_ASSERT(length(sunDirection) > 0.0f))
        {
            return;
        }

        const Vector3 sun = normalize(sunDirection);
        const Vector2 heading = { sun.x, sun.z };
        mShader.set("sunDirection", sun);
        mShader.set("sunHeading", length(heading) > 0.0001f ? normalize(heading) : Vector2{});
        const Colors colors = mix(sun);
        mShader.set("zenith", colors.zenith);
        mShader.set("horizon", colors.horizon);
        mShader.set("below", colors.below);
        mShader.set("sunsetColor", colors.sunset);
        mShader.set("sunsetAmount", colors.sunsetAmount);
        mShader.set("sunGlow", Vector3{ 1.0f, 0.92f, 0.75f } * ease(-0.05f, 0.02f, sun.y));

        // Seen from inside the cube, so its faces are back faces; no depth write so the scene draws over it
        setBothSides(true);
        setDepthWrite(false);
        drawMesh(mCube, makeIdentity(), Material{ &mShader });
        setDepthWrite(true);
        setBothSides(false);
    }
}
