#pragma once

#include "Math.h"

namespace engine
{
    class Shader;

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

        // How much of something can still be seen through it, from 0 to 1
        float getClearness(Vector3 eye, Vector3 place) const;
        // Whether a ball is so deep in it that no screen could show any of it
        [[nodiscard]] bool hides(Vector3 eye, Vector3 center, float radius) const;
        // What the rest looks like. The sun's direction points towards it.
        Vector3 getColor(Vector3 eye, Vector3 place, Vector3 sunDirection) const;

        // How much each metre hides where it's thickest, as shaders are told
        float getThickness() const;
        void upload(Shader& shader) const;
    };
}
