#pragma once

#include "Color.h"
#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"

namespace engine
{
    class Lighting;
    class Mesh;
    class SpriteSheet;

    // Draws frames of sheets that stand in a 3D world, seen from both sides. Those that can be seen through go after
    // everything solid, from the furthest.
    class SpritePainter
    {
    public:
        // Where it is, from a metre for each of its pixels, with the bottom left of the whole frame at the origin
        struct Job
        {
            const SpriteSheet* pSheet = nullptr;
            int frame = 0;
            Matrix place{};
            Color tint = WHITE;
        };

        // Any flat mesh with parts of a picture on it
        struct Piece
        {
            const Mesh* pMesh = nullptr;
            TextureHandle picture{};
            Rectangle part{}; // Of the picture, in pixels, that nothing past is ever shown
            bool isCrisp = true;
            Matrix place{};
            Color tint = WHITE;
        };

        // In its own colours, whatever the light
        void draw(const Job& job);
        void draw(const Piece& piece);
        // With light on it, or only its shape while shadows are drawn
        static void draw(const Job& job, const Lighting& lighting);
        static void draw(const Piece& piece, const Lighting& lighting);
        void unload() { mShader = {}; }

    private:
        static Piece makePiece(const Job& job);

        Shader mShader;
    };
}
