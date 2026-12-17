#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <vector>

#include <engine/Math.h>
#include <engine/Mesh.h>

#include "Creature.h"
#include "Design.h"

namespace engine
{
    class Animator;
    class Lighting;
}

namespace creatures
{
    // A simple body made from a design, to see a creature with before it has a model of its own, or instead of one. Make it
    // after the window opens. One does for every creature of the same design.
    class Skin
    {
    public:
        // The triangles of one mesh, and which of the creature's bones each of its own is
        struct Part
        {
            engine::MeshData shape;
            std::vector<std::size_t> bones;
        };

        Skin() = default;
        explicit Skin(const Design& design);

        // Only the shapes, which need no window. Rounder is from 0 to 1.
        static std::vector<Part> build(const Design& design, float rounder);

        [[nodiscard]] bool isLoaded() const { return !mFine.empty(); }
        // With Lighting's shader in use, for the scene and for shadows. Far creatures get a simpler shape.
        void draw(const Creature& creature, const engine::Lighting& lighting) const;
        // In a pose that something else has had a hand in
        void draw(const engine::Animator& animator, const engine::Matrix& transform, const engine::Lighting& lighting, Care care = Care::FULL) const;

        engine::Surface surface;

    private:
        struct Piece
        {
            engine::Mesh mesh;
            std::vector<std::size_t> bones;
        };

        template<typename FindMove>
        void drawPieces(const std::vector<Piece>& pieces, const engine::Matrix& transform, const engine::Lighting& lighting, FindMove findMove) const;

        std::vector<Piece> mFine;
        std::vector<Piece> mCoarse;
    };
}
