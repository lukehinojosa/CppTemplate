#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <vector>

#include "Color.h"
#include "InstancedMesh.h"
#include "LooseGrains.h"
#include "Math.h"

namespace engine
{
    class Lighting;

    // Draws LooseGrains as many small stones, with the light and shadows that everything else has
    class GrainShapes
    {
    public:
        GrainShapes() = default;
        ~GrainShapes();
        GrainShapes(const GrainShapes&) = delete;
        GrainShapes& operator=(const GrainShapes&) = delete;

        // Before they're drawn, for whoever looks at them from where, from the ground's middle. The color is dry sand's.
        void follow(const LooseGrains& grains, const Lighting& lighting, Color color, std::span<const Vector3> eyes);
        // Around that middle, wherever rlgl's matrices put it
        void draw(const Lighting& lighting, Vector3 middle);

    private:
        static constexpr std::size_t TURNS = 256;

        void load(const Lighting& lighting);
        [[nodiscard]] static Mesh makeGrain();
        [[nodiscard]] static Mesh makeBall();
        static Vector3 findDrawn(const LooseGrains& grains, const LooseGrains::Grain& grain);
        void addGrains(const LooseGrains& grains, Color color, std::span<const Vector3> eyes);
        void addBalls(const LooseGrains& grains, Color color);

        InstancedMesh mGrains;
        InstancedMesh mBalls; // What's inside of those that are held, so they're not seen through
        std::vector<InstancedMesh::Copy> mCopies;
        std::array<Matrix, TURNS> mTurns{}; // Every which way, and each a little out of shape
        int mVersion = -1;
        Color mColor{};
        std::vector<Vector3> mEyes; // As they were then
    };
}
