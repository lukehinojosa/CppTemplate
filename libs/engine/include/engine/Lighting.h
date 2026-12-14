#pragma once

#include <vector>

#include <raylib.h>

namespace engine
{
    struct PointLight
    {
        Vector3 position = { 0.0f, 3.0f, 0.0f };
        Color color = WHITE;
        float intensity = 1.0f;
        float range = 15.0f; // Distance where the light has faded to about 1%
    };

    struct SunLight
    {
        Vector3 direction = { 0.4f, 1.0f, 0.3f }; // Points toward the sun
        Color color = { 255, 244, 214, 255 };
        float intensity = 1.0f;
    };

    // Blinn-Phong lighting with one sun, up to MAX_POINT_LIGHTS point lights, and a PCF shadow map from the sun.
    // Each frame: renderShadows(...) in onRenderOffscreen() with a function that draws the shadow casters. Then in
    // onDraw3D(), apply(getView().position) before anything lit, as highlights depend on where they're seen from.
    class Lighting
    {
    public:
        static constexpr int MAX_POINT_LIGHTS = 8;

        SunLight sun;
        std::vector<PointLight> pointLights;
        float ambient = 0.25f;
        Color ambientColor = BLANK; // the sky's colour for the ambient light; BLANK tints it like the sun
        float specularStrength = 0.35f;
        float shininess = 32.0f;
        bool shadowsEnabled = true;
        float shadowExtent = 40.0f; // Half-width of the square area the shadow map covers, centered on the focus point

        // shadowMapSize is in texels; 0 disables shadows entirely (no depth framebuffer is made)
        [[nodiscard]] bool init(int shadowMapSize = 2048);
        void unload();

        // Changes how sharp shadows are, such as to Quality::shadowMapSize. Does nothing when it's that already, so it
        // can be called every frame, outside renderShadows().
        void setShadowMapSize(int size);

        // Assign this to a model's material: model.materials[0].shader = lighting.getShader()
        const Shader& getShader() const { return mShader; }

        // For raylib's immediate drawing, whose batches are already moved into place: use it with BeginShaderMode
        const Shader& getBatchShader() const { return mBatchShader; }

        // For InstancedMesh, with the same lights and shadows
        const Shader& getInstancedShader() const { return mInstancedShader; }

        // drawCasters is called inside the light's view; it should draw everything that casts shadows
        template<class DrawFn>
        void renderShadows(Vector3 focus, DrawFn drawCasters)
        {
            if (!beginShadowPass(focus))
            {
                return;
            }
            drawCasters();
            endShadowPass();
        }

        // Uploads lights, where the eye is, and the shadow map; call before drawing lit models
        void apply(Vector3 eye);

        // Uploads the same lights and eye position to another shader that names its uniforms as lit.frag does,
        // for materials of its own; shadows stay with the built-in shader
        void uploadTo(const Shader& shader, Vector3 eye) const;

    private:
        [[nodiscard]] bool beginShadowPass(Vector3 focus);
        void endShadowPass();
        void createShadowMap(int size);
        void unloadShadowMap();
        Vector3 getAmbientLight() const;
        void applyToInstanced(Vector3 eye) const;

        Shader mShader{};
        Shader mBatchShader{};
        Shader mInstancedShader{};
        int mBatchLocs[32]{}; // RL_MAX_SHADER_LOCATIONS, its own copy so raylib leaves the model matrix alone
        RenderTexture2D mShadowMap{};
        int mShadowMapSize = 0;
        Matrix mLightViewProj{};
        bool mHasShadowMap = false;

        int mLocViewPos = -1;
        int mLocSunDirection = -1;
        int mLocSunColor = -1;
        int mLocAmbientLight = -1;
        int mLocSpecular = -1;
        int mLocShininess = -1;
        int mLocPointCount = -1;
        int mLocPointPosition = -1;
        int mLocPointColor = -1;
        int mLocPointRange = -1;
        int mLocLightViewProj = -1;
        int mLocShadowMap = -1;
        int mLocShadowsEnabled = -1;
        int mLocShadowTexel = -1;
    };
}
