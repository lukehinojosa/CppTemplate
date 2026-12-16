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

    void Sky::draw(Vector3 sunDirection)
    {
        if (!CORE_ASSERT(mShader.isLoaded() && mCube.isLoaded()) || !CORE_ASSERT(length(sunDirection) > 0.0f))
        {
            return;
        }

        const Vector3 sun = normalize(sunDirection);
        const Vector2 heading = { sun.x, sun.z };
        const float day = ease(-0.15f, 0.35f, sun.y); // 1 at noon, 0 once the sun is a little below the horizon
        mShader.set("sunDirection", sun);
        mShader.set("sunHeading", length(heading) > 0.0001f ? normalize(heading) : Vector2{});
        mShader.set("zenith", lerp(toVector(nightZenith), toVector(dayZenith), day));
        mShader.set("horizon", lerp(toVector(nightHorizon), toVector(dayHorizon), day));
        mShader.set("below", toVector(ground) * lerp(0.3f, 1.0f, day));
        mShader.set("sunsetColor", toVector(sunsetHorizon));
        mShader.set("sunsetAmount", std::clamp(1.0f - std::abs(sun.y) * 3.0f, 0.0f, 1.0f) * ease(-0.2f, 0.05f, sun.y));
        mShader.set("sunGlow", Vector3{ 1.0f, 0.92f, 0.75f } * ease(-0.05f, 0.02f, sun.y));

        // Seen from inside the cube, so its faces are back faces; no depth write so the scene draws over it
        setBothSides(true);
        setDepthWrite(false);
        drawMesh(mCube, makeIdentity(), Material{ &mShader });
        setDepthWrite(true);
        setBothSides(false);
    }
}
