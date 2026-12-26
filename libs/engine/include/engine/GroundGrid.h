#pragma once

#include "Color.h"
#include "Shader.h"
#include "View.h"

namespace engine
{
    // Lines a metre apart over the ground, for judging where things are and how large. From higher up they're ten metres apart,
    // then a hundred, with each fading into the next.
    class GroundGrid
    {
    public:
        float height = 0.0f; // Of the ground, in metres
        float spacing = 1.0f; // Of the finest lines
        float strength = 0.35f; // From 0 to 1
        Color color = { 190, 190, 195, 255 };
        bool isUpright = false; // Rather than on the ground, for flat games: across and up, with its height as how near it is

        // After everything solid
        void draw(const View& view);
        void unload() { mShader = {}; }

    private:
        Shader mShader;
    };
}
