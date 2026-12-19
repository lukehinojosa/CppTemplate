#pragma once

#include <array>
#include <cstddef>

#include "Color.h"
#include "Fog.h"
#include "Lighting.h"
#include "Math.h"
#include "Mesh.h"
#include "Shader.h"

namespace engine
{
    class SkyPicture;
    struct View;

    // Procedural sky dome: zenith-to-horizon gradient that shifts with the sun's height, plus a sun disc and glow.
    // Or a picture of a real one, with setPicture(). Draw it in onDraw3D() after everything solid, so it fills only what's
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

        [[nodiscard]] bool init();
        void unload();

        // Shows this in place of the made-up one, or null to go back. It has to outlive this. Use its getSun() for Lighting::sun.
        void setPicture(const SkyPicture* pPicture) { mpPicture = pPicture; }
        float pictureBrightness = 1.0f;
        float pictureTurn = 0.0f; // Degrees, and the sun in it turns along

        // Once a frame in onRenderOffscreen(), and before renderReflections(): lights a scene as this sky would with the sun
        // where the lighting has it. That's the light from each side, what shiny things reflect, and the colours of its fog.
        void light(Lighting& lighting);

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

    private:
        struct Colors
        {
            Vector3 zenith{};
            Vector3 horizon{};
            Vector3 below{};
            Vector3 sunset{};
            float sunsetAmount = 0.0f;
        };
        [[nodiscard]] Colors mix(Vector3 sun) const;
        static constexpr std::size_t LOOK_VALUES = 25;
        using Look = std::array<float, LOOK_VALUES>;

        enum class Part
        {
            ALL,
            LIGHT // Without the sun, which has a light of its own
        };
        void drawPart(Part part, Vector3 sunDirection, Vector3 eye, const Fog& fog);
        [[nodiscard]] Look describe(Vector3 sun) const;
        [[nodiscard]] bool hasChanged(Vector3 sun);
        void measure(Vector3 sun);

        Shader mShader;
        Mesh mCube;
        const SkyPicture* mpPicture = nullptr;
        Look mLook{}; // What it was like when these were worked out
        bool mHasLook = false;
        Surroundings mMeasured;
        Vector3 mFogColor{};
        Vector3 mFogSunColor{};
    };
}
