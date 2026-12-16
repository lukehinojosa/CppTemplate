#include "engine/Lighting.h"
#include "engine/Graphics.h"

#include "shaders/lit.frag.h"
#include "shaders/lit.vert.h"
#include "shaders/lit_animated.vert.h"
#include "shaders/lit_instanced.vert.h"
#include "shaders/shadow.frag.h"
#include "shaders/shadow.vert.h"
#include "shaders/shadow_animated.vert.h"
#include "shaders/shadow_instanced.vert.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // Above raylib's own texture slots, so materials never overwrite it
        constexpr int SHADOW_MAP_SLOT = 10;

        constexpr double SHADOW_NEAR = 0.01;
        constexpr double SHADOW_FAR = 1000.0;

        Vector3 colorToVector(Color color, float intensity)
        {
            return { color.r / 255.0f * intensity, color.g / 255.0f * intensity, color.b / 255.0f * intensity };
        }
    }

    namespace
    {
        // Point lights laid out the way the shader wants them
        struct PointLightValues
        {
            int count = 0;
            Vector3 positions[Lighting::MAX_POINT_LIGHTS]{};
            Vector3 colors[Lighting::MAX_POINT_LIGHTS]{};
            float ranges[Lighting::MAX_POINT_LIGHTS]{};
        };

        PointLightValues collect(const std::vector<PointLight>& lights)
        {
            PointLightValues values;
            values.count = std::min((int)lights.size(), Lighting::MAX_POINT_LIGHTS);
            for (int i = 0; i < values.count; i++)
            {
                const PointLight& light = lights[i];
                CORE_ASSERT(light.range >= 0.0f);
                CORE_ASSERT(light.intensity >= 0.0f);
                values.positions[i] = light.position;
                values.colors[i] = colorToVector(light.color, light.intensity);
                values.ranges[i] = std::max(light.range, 0.01f);
            }
            return values;
        }
    }

    bool Lighting::init(int shadowMapSize)
    {
        if (!CORE_ASSERT(!mLitShaders.areLoaded()) || !CORE_ASSERT(shadowMapSize >= 0))
        {
            return false;
        }

        mLitShaders = { Shader(shaders::LIT_VERT, shaders::LIT_FRAG), Shader(shaders::LIT_INSTANCED_VERT, shaders::LIT_FRAG),
                        Shader(shaders::LIT_ANIMATED_VERT, shaders::LIT_FRAG) };
        mCasterShaders = { Shader(shaders::SHADOW_VERT, shaders::SHADOW_FRAG), Shader(shaders::SHADOW_INSTANCED_VERT, shaders::SHADOW_FRAG),
                           Shader(shaders::SHADOW_ANIMATED_VERT, shaders::SHADOW_FRAG) };
        if (!mLitShaders.areLoaded() || !mCasterShaders.areLoaded())
        {
            return false;
        }
        mLightViewProj = makeIdentity();
        // Even with shadows off, as it can't share a slot with ordinary textures
        for (Shader* pShader : { &mLitShaders.plain, &mLitShaders.instanced, &mLitShaders.animated })
        {
            pShader->set("shadowMap", SHADOW_MAP_SLOT);
        }
        if (shadowMapSize > 0)
        {
            createShadowMap(shadowMapSize);
        }
        return true;
    }

    void Lighting::createShadowMap(int size)
    {
        CORE_ASSERT(size > 0);
        CORE_ASSERT(mShadowMap.id == 0);
        // Depth-only framebuffer: the light's view needs depth and nothing else
        mShadowMapSize = size;
        mShadowMap.id = rlLoadFramebuffer();
        mShadowMap.texture.width = size;
        mShadowMap.texture.height = size;
        mShadowMap.depth.id = rlLoadTextureDepth(size, size, false);
        mShadowMap.depth.width = size;
        mShadowMap.depth.height = size;
        mShadowMap.depth.mipmaps = 1;
        rlFramebufferAttach(mShadowMap.id, mShadowMap.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
        graphics::compareDepthWhenRead(mShadowMap.depth.id);
        mHasShadowMap = rlFramebufferComplete(mShadowMap.id);
        if (!mHasShadowMap)
        {
            TraceLog(LOG_WARNING, "LIGHTING: shadow framebuffer incomplete, shadows disabled");
        }
    }

    void Lighting::setShadowMapSize(int size)
    {
        if (!CORE_ASSERT(mLitShaders.areLoaded() && !mIsCasting) || !CORE_ASSERT(size >= 0) || size == mShadowMapSize)
        {
            return;
        }
        unloadShadowMap();
        if (size > 0)
        {
            createShadowMap(size);
        }
    }

    void Lighting::unloadShadowMap()
    {
        CORE_ASSERT(!mHasShadowMap || mShadowMap.id != 0);
        if (mShadowMap.id != 0)
        {
            rlUnloadFramebuffer(mShadowMap.id);
            rlUnloadTexture(mShadowMap.depth.id);
        }
        mShadowMap = RenderTexture2D{};
        mShadowMapSize = 0;
        mHasShadowMap = false;
    }

    void Lighting::unload()
    {
        unloadShadowMap();
        mLitShaders = {};
        mCasterShaders = {};
    }

    bool Lighting::beginShadowPass(Vector3 focus)
    {
        if (!CORE_ASSERT(mShadowMap.id != 0 || !mHasShadowMap))
        {
            return false;
        }
        if (!CORE_ASSERT(shadowExtent > 0.0f) || !CORE_ASSERT(length(sun.direction) > 0.0f))
        {
            return false;
        }
        if (!mHasShadowMap || !shadowsEnabled)
        {
            return false;
        }

        // Unbind the shadow map first: sampling a texture while rendering into it is a feedback loop (an error on WebGL)
        rlActiveTextureSlot(SHADOW_MAP_SLOT);
        rlDisableTexture();
        rlActiveTextureSlot(0);

        Vector3 toSun = normalize(sun.direction);
        Camera3D lightCamera{};
        lightCamera.target = focus;
        lightCamera.position = focus + toSun * (shadowExtent * 2.0f);
        lightCamera.up = (std::fabs(toSun.y) > 0.99f) ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
        lightCamera.fovy = shadowExtent * 2.0f;
        lightCamera.projection = Projection::ORTHOGRAPHIC;

        BeginTextureMode(mShadowMap);
        ClearBackground(WHITE);
        const double nearPlane = rlGetCullDistanceNear();
        const double farPlane = rlGetCullDistanceFar();
        rlSetClipPlanes(SHADOW_NEAR, SHADOW_FAR);
        BeginMode3D(lightCamera);
        rlSetClipPlanes(nearPlane, farPlane);
        mLightViewProj = rlGetMatrixModelview() * rlGetMatrixProjection();
        mIsCasting = true;
        return true;
    }

    void Lighting::endShadowPass()
    {
        if (!CORE_ASSERT(mHasShadowMap))
        {
            return;
        }
        EndMode3D();
        EndTextureMode();
        mIsCasting = false;
    }

    Vector3 Lighting::getAmbientLight() const
    {
        return ambientColor.a == 0 ? colorToVector(sun.color, sun.intensity * ambient) : colorToVector(ambientColor, ambient);
    }

    void Lighting::uploadTo(Shader& shader, Vector3 eye) const
    {
        if (!CORE_ASSERT(shader.isLoaded()) || !CORE_ASSERT(length(sun.direction) > 0.0f))
        {
            return;
        }
        shader.set("viewPos", eye);
        shader.set("sunDirection", normalize(sun.direction));
        shader.set("sunColor", colorToVector(sun.color, sun.intensity));
        shader.set("ambientLight", getAmbientLight());

        const PointLightValues lights = collect(pointLights);
        shader.set("pointLightCount", lights.count);
        shader.set("pointLightPosition", std::span<const Vector3>(lights.positions));
        shader.set("pointLightColor", std::span<const Vector3>(lights.colors));
        shader.set("pointLightRange", std::span<const float>(lights.ranges));
    }

    void Lighting::uploadSurface(Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(specularStrength >= 0.0f);
        CORE_ASSERT(shadowSharpness >= 0.0f && shadowSharpness <= 1.0f);
        shader.set("specularStrength", specularStrength);
        shader.set("shininess", shininess);
        shader.set("shadowsEnabled", mHasShadowMap && shadowsEnabled ? 1 : 0);
        shader.set("shadowTexel", 1.0f / (float)std::max(mShadowMapSize, 1));
        shader.set("shadowSharpness", shadowSharpness);
        const double texel = 2.0 * (double)shadowExtent / std::max(mShadowMapSize, 1);
        shader.set("shadowTexelDepth", (float)(texel / (SHADOW_FAR - SHADOW_NEAR)));
        shader.set("lightViewProj", mLightViewProj);
    }

    void Lighting::apply(Vector3 eye)
    {
        if (!CORE_ASSERT(mLitShaders.areLoaded()) || !CORE_ASSERT(!mIsCasting))
        {
            return;
        }
        for (Shader* pShader : { &mLitShaders.plain, &mLitShaders.instanced, &mLitShaders.animated })
        {
            uploadTo(*pShader, eye);
            uploadSurface(*pShader);
        }
        if (mHasShadowMap && shadowsEnabled)
        {
            rlActiveTextureSlot(SHADOW_MAP_SLOT);
            rlEnableTexture(mShadowMap.depth.id);
            rlActiveTextureSlot(0);
        }
    }
}
