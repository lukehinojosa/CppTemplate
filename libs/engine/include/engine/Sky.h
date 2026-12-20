#pragma once

#include <array>
#include <cstddef>
#include <memory>

#include "Color.h"
#include "Fog.h"
#include "Lighting.h"
#include "Math.h"
#include "Mesh.h"
#include "Shader.h"

namespace engine
{
    class AirSky;
    class Clouds;
    class Mist;
    class Nooks;
    class SkyPicture;
    struct Atmosphere;
    struct View;

    // What's in front of a sky, where that's known. Lighting has both.
    struct SkyFront
    {
        const Nooks* pSolids = nullptr; // How far off solid things are
        const Mist* pMist = nullptr;
    };

    // Procedural sky dome: zenith-to-horizon gradient that shifts with the sun's height, plus a sun disc and glow.
    // Or a picture of a real one, with setPicture(), or one worked out from air, with setAtmosphere(). Draw it in onDraw3D() after everything solid, so it fills only what's
    // left, and before anything see-through.
    class Sky
    {
    public:
        Color dayZenith = { 70, 130, 215, 255 };
        Color dayHorizon = { 190, 215, 240, 255 };
        Color sunsetHorizon = { 245, 150, 90, 255 };
        Color nightZenith = { 5, 8, 20, 255 };
        Color nightHorizon = { 20, 28, 50, 255 };
        Color ground = { 45, 45, 50, 255 };

        Sky();
        ~Sky();
        Sky(Sky&& other) noexcept;
        Sky& operator=(Sky&& other) noexcept;

        [[nodiscard]] bool init();
        void unload();

        // Shows this in place of the made-up one, or null to go back. It has to outlive this. Use its getSun() for Lighting::sun.
        void setPicture(const SkyPicture* pPicture) { mpPicture = pPicture; }
        float pictureBrightness = 1.0f;
        float pictureTurn = 0.0f; // Degrees, and the sun in it turns along

        // Shows the sky that real air has, from the ground to space, or null to go back. It has to outlive this, and can be
        // changed at any time, though each change takes about 10 ms. Use its getSun() for Lighting::sun. The night colours
        // above still count, as it's nearly black at night without them, but none of the others do.
        void setAtmosphere(const Atmosphere* pAtmosphere);
        float stars = 1.0f; // How bright they are, when it's dark enough to see them in an atmosphere

        // Puts clouds in it, or none with null. They have to outlive this. light() has them shade the ground and grey the sky,
        // and draw() with a view shows them, also over what's under them when seen from above.
        void setClouds(Clouds* pClouds) { mpClouds = pClouds; }
        // Once a frame in onRenderOffscreen() after light(), for clouds with more detail than flat ones, with
        // Game::getMainView(). Any other view gets flat ones.
        void renderClouds(const View& view);
        // How far off those are in kilometres, or 0 for none, in red. Its id is 0 when there's no such picture this frame.
        TextureHandle getCloudDistances() const;

        // Once a frame in onRenderOffscreen(), and before renderReflections(): lights a scene as this sky would with the sun
        // where the lighting has it. That's the light from each side, what shiny things reflect, and the colours of its fog.
        // With an atmosphere, say where the eye is too, as the sky changes with height.
        void light(Lighting& lighting, Vector3 eye = {});

        // Only the light from all around, the same from every side, for Lighting::surroundings
        Surroundings getSurroundings(Vector3 sunDirection) const;
        // How much light comes from a direction, leaving out the sun itself
        Vector3 look(Vector3 direction, Vector3 sunDirection) const;
        // Where the picture's sun is once it's turned
        Vector3 getPictureSun() const;

        // sunDirection points toward the sun
        void draw(Vector3 sunDirection);
        // The same behind the fog that Lighting has
        void draw(const View& view, Vector3 sunDirection, const Fog& fog);
        // And where Lighting::renderNooks() has drawn this view, solid things fade as they go into clouds
        void draw(const View& view, const Lighting& lighting);

    private:
        void draw(const View& view, Vector3 sunDirection, const Fog& fog, const SkyFront& front);
        struct Colors
        {
            Vector3 zenith{};
            Vector3 horizon{};
            Vector3 below{};
            Vector3 sunset{};
            float sunsetAmount = 0.0f;
        };
        [[nodiscard]] Colors mix(Vector3 sun) const;
        static constexpr std::size_t LOOK_VALUES = 30;
        using Look = std::array<float, LOOK_VALUES>;

        enum class Part
        {
            ALL,
            LIGHT // Without the sun, which has a light of its own
        };
        void drawPart(Part part, Vector3 sunDirection, Vector3 eye, const Fog& fog, bool isUnbounded);
        void drawAir(Part part, Vector3 sun, Vector3 eye, const Fog& fog, bool isUnbounded);
        [[nodiscard]] bool hasAir() const { return mpAtmosphere != nullptr && mpPicture == nullptr; }
        Vector3 lookThroughAir(Vector3 way, Vector3 sun, float height) const;
        [[nodiscard]] Look describe(Vector3 sun) const;
        [[nodiscard]] bool hasChanged(Vector3 sun);
        void measure(Vector3 sun);
        void lightFog(Vector3 sun);
        void lightClouds(Lighting& lighting, Vector3 sun, Vector3 eye);
        void dim(Lighting& lighting, Vector3 sun, float cover) const;

        Shader mShader;
        Mesh mCube;
        const SkyPicture* mpPicture = nullptr;
        const Atmosphere* mpAtmosphere = nullptr;
        std::unique_ptr<AirSky> mpAir;
        Clouds* mpClouds = nullptr;
        float mHeight = 0.0f; // Of the eye, over the atmosphere's floor
        Look mLook{}; // What it was like when these were worked out
        bool mHasLook = false;
        Surroundings mMeasured;
        Vector3 mFogColor{};
        Vector3 mFogSunColor{};
    };
}
