#include "engine/Lighting.h"
#include "engine/ShaderUtils.h"

#include "shaders/lit.frag.h"
#include "shaders/lit.vert.h"
#include "shaders/lit_instanced.vert.h"

#include <algorithm>
#include <cmath>

#include <OpenGl.h>
#include <raymath.h>
#include <rlgl.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // Above raylib's own texture slots, so materials never overwrite it
        constexpr int SHADOW_MAP_SLOT = 10;

        // Reading a shadow map gives how much of a spot is lit instead of a depth, smoothed between texels
        void compareWhenRead(unsigned int depthTexture)
        {
            CORE_ASSERT(depthTexture != 0);
            glBindTexture(GL_TEXTURE_2D, depthTexture);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glBindTexture(GL_TEXTURE_2D, 0);
        }

        // The depth range the shadow bias in lit.frag is tuned for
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
        if (!CORE_ASSERT(mShader.id == 0) || !CORE_ASSERT(shadowMapSize >= 0))
        {
            return false;
        }

        mShader = loadPortableShader(shaders::LIT_VERT, shaders::LIT_FRAG);
        if (mShader.id == 0 || mShader.id == rlGetShaderIdDefault())
        {
            return false;
        }

        mShader.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocation(mShader, "matModel");
        mShader.locs[SHADER_LOC_MATRIX_NORMAL] = GetShaderLocation(mShader, "matNormal");
        mLocViewPos = GetShaderLocation(mShader, "viewPos");
        mLocSunDirection = GetShaderLocation(mShader, "sunDirection");
        mLocSunColor = GetShaderLocation(mShader, "sunColor");
        mLocAmbientLight = GetShaderLocation(mShader, "ambientLight");
        mLocSpecular = GetShaderLocation(mShader, "specularStrength");
        mLocShininess = GetShaderLocation(mShader, "shininess");
        mLocPointCount = GetShaderLocation(mShader, "pointLightCount");
        mLocPointPosition = GetShaderLocation(mShader, "pointLightPosition");
        mLocPointColor = GetShaderLocation(mShader, "pointLightColor");
        mLocPointRange = GetShaderLocation(mShader, "pointLightRange");
        mLocLightViewProj = GetShaderLocation(mShader, "lightViewProj");
        mLocShadowMap = GetShaderLocation(mShader, "shadowMap");
        mLocShadowsEnabled = GetShaderLocation(mShader, "shadowsEnabled");
        mLocShadowTexel = GetShaderLocation(mShader, "shadowTexel");

        mLightViewProj = MatrixIdentity();
        // Even with shadows off, as it can't share a slot with ordinary textures
        SetShaderValue(mShader, mLocShadowMap, &SHADOW_MAP_SLOT, SHADER_UNIFORM_INT);

        // A batch's vertices and normals are already in world space, so raylib mustn't move them again
        mBatchShader = mShader;
        mBatchShader.locs = mBatchLocs;
        std::copy(mShader.locs, mShader.locs + RL_MAX_SHADER_LOCATIONS, mBatchLocs);
        mBatchLocs[SHADER_LOC_MATRIX_MODEL] = -1;
        mBatchLocs[SHADER_LOC_MATRIX_NORMAL] = -1;
        mInstancedShader = loadPortableShader(shaders::LIT_INSTANCED_VERT, shaders::LIT_FRAG);
        SetShaderValue(mInstancedShader, GetShaderLocation(mInstancedShader, "shadowMap"), &SHADOW_MAP_SLOT, SHADER_UNIFORM_INT);
        if (shadowMapSize <= 0)
        {
            return true;
        }

        createShadowMap(shadowMapSize);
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
        compareWhenRead(mShadowMap.depth.id);
        mHasShadowMap = rlFramebufferComplete(mShadowMap.id);
        if (!mHasShadowMap)
        {
            TraceLog(LOG_WARNING, "LIGHTING: shadow framebuffer incomplete, shadows disabled");
        }
    }

    void Lighting::setShadowMapSize(int size)
    {
        if (!CORE_ASSERT(mShader.id != 0) || !CORE_ASSERT(size >= 0) || size == mShadowMapSize)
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
        if (mShader.id != 0)
        {
            UnloadShader(mShader);
            mShader = Shader{};
            mBatchShader = Shader{};
        }
        if (mInstancedShader.id != 0)
        {
            UnloadShader(mInstancedShader);
            mInstancedShader = Shader{};
        }
    }

    bool Lighting::beginShadowPass(Vector3 focus)
    {
        if (!CORE_ASSERT(mShadowMap.id != 0 || !mHasShadowMap))
        {
            return false;
        }
        if (!CORE_ASSERT(shadowExtent > 0.0f) || !CORE_ASSERT(Vector3Length(sun.direction) > 0.0f))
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

        Vector3 toSun = Vector3Normalize(sun.direction);
        Camera3D lightCamera{};
        lightCamera.target = focus;
        lightCamera.position = Vector3Add(focus, Vector3Scale(toSun, shadowExtent * 2.0f));
        lightCamera.up = (std::fabs(toSun.y) > 0.99f) ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
        lightCamera.fovy = shadowExtent * 2.0f;
        lightCamera.projection = CAMERA_ORTHOGRAPHIC;

        BeginTextureMode(mShadowMap);
        ClearBackground(WHITE);
        const double nearPlane = rlGetCullDistanceNear();
        const double farPlane = rlGetCullDistanceFar();
        rlSetClipPlanes(SHADOW_NEAR, SHADOW_FAR);
        BeginMode3D(lightCamera);
        rlSetClipPlanes(nearPlane, farPlane);
        mLightViewProj = MatrixMultiply(rlGetMatrixModelview(), rlGetMatrixProjection());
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
    }

    Vector3 Lighting::getAmbientLight() const
    {
        return ambientColor.a == 0 ? colorToVector(sun.color, sun.intensity * ambient) : colorToVector(ambientColor, ambient);
    }

    void Lighting::uploadTo(const Shader& shader, Vector3 eye) const
    {
        if (!CORE_ASSERT(shader.id != 0) || !CORE_ASSERT(Vector3Length(sun.direction) > 0.0f))
        {
            return;
        }

        SetShaderValue(shader, GetShaderLocation(shader, "viewPos"), &eye, SHADER_UNIFORM_VEC3);
        const Vector3 sunDirection = Vector3Normalize(sun.direction);
        const Vector3 sunColor = colorToVector(sun.color, sun.intensity);
        const Vector3 ambientLight = getAmbientLight();
        SetShaderValue(shader, GetShaderLocation(shader, "sunDirection"), &sunDirection, SHADER_UNIFORM_VEC3);
        SetShaderValue(shader, GetShaderLocation(shader, "sunColor"), &sunColor, SHADER_UNIFORM_VEC3);
        SetShaderValue(shader, GetShaderLocation(shader, "ambientLight"), &ambientLight, SHADER_UNIFORM_VEC3);

        const PointLightValues lights = collect(pointLights);
        SetShaderValue(shader, GetShaderLocation(shader, "pointLightCount"), &lights.count, SHADER_UNIFORM_INT);
        SetShaderValueV(shader, GetShaderLocation(shader, "pointLightPosition"), lights.positions, SHADER_UNIFORM_VEC3, MAX_POINT_LIGHTS);
        SetShaderValueV(shader, GetShaderLocation(shader, "pointLightColor"), lights.colors, SHADER_UNIFORM_VEC3, MAX_POINT_LIGHTS);
        SetShaderValueV(shader, GetShaderLocation(shader, "pointLightRange"), lights.ranges, SHADER_UNIFORM_FLOAT, MAX_POINT_LIGHTS);
    }

    void Lighting::applyToInstanced(Vector3 eye) const
    {
        if (!CORE_ASSERT(mInstancedShader.id != 0) || !CORE_ASSERT(specularStrength >= 0.0f))
        {
            return;
        }
        const Shader& shader = mInstancedShader;
        uploadTo(shader, eye);
        const int useShadows = mHasShadowMap && shadowsEnabled ? 1 : 0;
        const float texel = 1.0f / (float)std::max(mShadowMapSize, 1);
        SetShaderValue(shader, GetShaderLocation(shader, "specularStrength"), &specularStrength, SHADER_UNIFORM_FLOAT);
        SetShaderValue(shader, GetShaderLocation(shader, "shininess"), &shininess, SHADER_UNIFORM_FLOAT);
        SetShaderValue(shader, GetShaderLocation(shader, "shadowsEnabled"), &useShadows, SHADER_UNIFORM_INT);
        SetShaderValue(shader, GetShaderLocation(shader, "shadowTexel"), &texel, SHADER_UNIFORM_FLOAT);
        SetShaderValueMatrix(shader, GetShaderLocation(shader, "lightViewProj"), mLightViewProj);
    }

    void Lighting::apply(Vector3 eye)
    {
        if (!CORE_ASSERT(mShader.id != 0) || !CORE_ASSERT(Vector3Length(sun.direction) > 0.0f))
        {
            return;
        }

        applyToInstanced(eye);
        SetShaderValue(mShader, mLocViewPos, &eye, SHADER_UNIFORM_VEC3);

        Vector3 sunDirection = Vector3Normalize(sun.direction);
        Vector3 sunColor = colorToVector(sun.color, sun.intensity);
        SetShaderValue(mShader, mLocSunDirection, &sunDirection, SHADER_UNIFORM_VEC3);
        SetShaderValue(mShader, mLocSunColor, &sunColor, SHADER_UNIFORM_VEC3);
        const Vector3 ambientLight = getAmbientLight();
        SetShaderValue(mShader, mLocAmbientLight, &ambientLight, SHADER_UNIFORM_VEC3);
        SetShaderValue(mShader, mLocSpecular, &specularStrength, SHADER_UNIFORM_FLOAT);
        SetShaderValue(mShader, mLocShininess, &shininess, SHADER_UNIFORM_FLOAT);

        const PointLightValues lights = collect(pointLights);
        SetShaderValue(mShader, mLocPointCount, &lights.count, SHADER_UNIFORM_INT);
        SetShaderValueV(mShader, mLocPointPosition, lights.positions, SHADER_UNIFORM_VEC3, MAX_POINT_LIGHTS);
        SetShaderValueV(mShader, mLocPointColor, lights.colors, SHADER_UNIFORM_VEC3, MAX_POINT_LIGHTS);
        SetShaderValueV(mShader, mLocPointRange, lights.ranges, SHADER_UNIFORM_FLOAT, MAX_POINT_LIGHTS);

        // Batches bring world-space vertices, so they draw with no model matrix of their own
        SetShaderValueMatrix(mShader, mShader.locs[SHADER_LOC_MATRIX_MODEL], MatrixIdentity());
        SetShaderValueMatrix(mShader, mShader.locs[SHADER_LOC_MATRIX_NORMAL], MatrixIdentity());

        int useShadows = (mHasShadowMap && shadowsEnabled) ? 1 : 0;
        SetShaderValue(mShader, mLocShadowsEnabled, &useShadows, SHADER_UNIFORM_INT);
        SetShaderValueMatrix(mShader, mLocLightViewProj, mLightViewProj);
        if (useShadows)
        {
            float texel = 1.0f / (float)mShadowMapSize;
            SetShaderValue(mShader, mLocShadowTexel, &texel, SHADER_UNIFORM_FLOAT);
            rlActiveTextureSlot(SHADOW_MAP_SLOT);
            rlEnableTexture(mShadowMap.depth.id);
            rlActiveTextureSlot(0);
        }
    }
}
