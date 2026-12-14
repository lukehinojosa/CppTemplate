#include "engine/Sky.h"
#include "engine/DrawSettings.h"

#include "shaders/sky.frag.h"
#include "shaders/sky.vert.h"

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        Vector3 toVector(Color color)
        {
            return { color.r / 255.0f, color.g / 255.0f, color.b / 255.0f };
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

        const Vector3 colors[6] = { toVector(dayZenith),   toVector(dayHorizon),   toVector(sunsetHorizon),
                                    toVector(nightZenith), toVector(nightHorizon), toVector(ground) };
        mShader.set("sunDirection", normalize(sunDirection));
        mShader.set("skyColors", std::span<const Vector3>(colors));

        // Seen from inside the cube, so its faces are back faces; no depth write so the scene draws over it
        setBothSides(true);
        setDepthWrite(false);
        drawMesh(mCube, makeIdentity(), Material{ &mShader });
        setDepthWrite(true);
        setBothSides(false);
    }
}
