#pragma once

#include "Math.h"

namespace engine
{
    class ComputeShader;
    class Shader;

    // What even clear air does to things a long way off, which is to turn them blue, or gold at dusk. Sky::light() works this
    // out when it has an Atmosphere.
    struct ClearAir
    {
        Vector3 hides{}; // How much of each colour a metre of it hides at its floor, and 0 for none
        float height = 8000.0f; // Metres it thins to about a third over
        float floor = 0.0f;
        float forwards = 0.0f;
        Vector3 even{}; // The light it sends back: the same towards the sun and away from it,
        Vector3 ahead{}; // mostly towards it,
        Vector3 around{}; // and from everywhere
    };

    // Air that can't be seen through for ever: haze, mist in a valley or thick fog. Set Lighting::fog, and Sky::light() picks
    // its colours from the sky, so far hills fade into it. Everything Lighting lights has it, and so do Sky and Effects
    // when they're given the same one.
    struct Fog
    {
        float visibility = 0.0f; // Metres until things are all but gone. 0 is for none: a clear day is 20000, haze 3000 and fog 200.
        float height = 150.0f; // How many metres up it thins to about a third. Low ones lie in valleys.
        float floor = 0.0f; // How high up the ground it lies on is
        Vector3 color = { 0.55f, 0.65f, 0.75f }; // Amounts of light
        Vector3 sunColor = { 0.55f, 0.65f, 0.75f }; // Looking towards the sun
        Vector3 glow{}; // Around the sun itself, on top of that
        ClearAir air; // Further off than any of it

        // How much of something can still be seen through it, from 0 to 1
        float getClearness(Vector3 eye, Vector3 place) const;
        // Whether a ball is so deep in it that no screen could show any of it
        [[nodiscard]] bool hides(Vector3 eye, Vector3 center, float radius) const;
        // What the rest looks like. The sun's direction points towards it.
        Vector3 getColor(Vector3 eye, Vector3 place, Vector3 sunDirection) const;

        // How much each metre hides where it's thickest, as shaders are told
        float getThickness() const;
        void upload(Shader& shader) const;
        void upload(ComputeShader& shader) const;

    private:
        template<typename T> void tell(T& shader) const;
    };
}
