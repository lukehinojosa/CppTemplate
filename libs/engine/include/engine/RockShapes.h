#pragma once

#include <cstdint>
#include <vector>

#include "Math.h"
#include "Mesh.h"
#include "Texture.h"

namespace engine
{
    // The few corners and flat sides that a rock has to bump into, each side's corners in order round it
    struct RockSides
    {
        std::vector<Vector3> corners;
        std::vector<std::vector<int>> sides;
    };

    // A boulder with broken faces and worn edges, a metre across and with its weight around the middle. Another seed is another
    // rock. The two match, so it lies on what it's drawn on.
    MeshData makeRock(std::uint32_t seed);
    RockSides makeRockSides(std::uint32_t seed);

    // Cracks, pits and speckles, worked out rather than read from files, that all rocks share
    class RockPictures
    {
    public:
        static constexpr int SIZE = 512; // Pixels each way

        // With a window
        RockPictures();
        [[nodiscard]] bool isLoaded() const { return mColor.isLoaded() && mBumps.isLoaded(); }
        // On something with makeRock()'s mesh
        void dress(Material& material) const;

    private:
        Texture mColor;
        Texture mBumps;
    };
}
