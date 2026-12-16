#pragma once

#include <vector>

#include "Color.h"
#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"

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
        float shadowSharpness = 1.0f; // How crisp their edges are up close, from 0 for soft to 1
        float shadowExtent = 40.0f; // Half-width of the square area the shadow map covers, centered on the focus point

        // shadowMapSize is in texels; 0 disables shadows entirely (no depth framebuffer is made)
        [[nodiscard]] bool init(int shadowMapSize = 2048);
        void unload();

        // Changes how sharp shadows are, such as to Quality::shadowMapSize. Does nothing when it's that already, so it
        // can be called every frame, outside renderShadows().
        void setShadowMapSize(int size);

        // For a Material, or beginShader for the shapes in Draw3D.h. Ask for these each time, as inside renderShadows()
        // they give simpler shaders that only draw what a shadow needs.
        const Shader& getShader() const { return getShaders().plain; }

        // For InstancedMesh, with the same lights and shadows
        const Shader& getInstancedShader() const { return getShaders().instanced; }

        // For an animated Model, with the same lights and shadows
        const Shader& getAnimatedShader() const { return getShaders().animated; }

        // Inside renderShadows(), where only what can cast a shadow needs drawing
        [[nodiscard]] bool isCasting() const { return mIsCasting; }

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
        void uploadTo(Shader& shader, Vector3 eye) const;

    private:
        // For what's drawn as it is, as many copies, and with bones
        struct Shaders
        {
            Shader plain;
            Shader instanced;
            Shader animated;

            [[nodiscard]] bool areLoaded() const { return plain.isLoaded() && instanced.isLoaded() && animated.isLoaded(); }
        };

        const Shaders& getShaders() const { return mIsCasting ? mCasterShaders : mLitShaders; }
        [[nodiscard]] bool beginShadowPass(Vector3 focus);
        void endShadowPass();
        void createShadowMap(int size);
        void unloadShadowMap();
        Vector3 getAmbientLight() const;
        // The shine and the shadows, which only our own shaders have
        void uploadSurface(Shader& shader) const;

        Shaders mLitShaders;
        Shaders mCasterShaders; // For the shadow map, which only needs to know where things are
        TargetHandle mShadowMap{};
        int mShadowMapSize = 0;
        Matrix mLightViewProj{};
        bool mHasShadowMap = false;
        bool mIsCasting = false;
    };
}
