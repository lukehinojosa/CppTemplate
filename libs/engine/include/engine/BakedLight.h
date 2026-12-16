#pragma once

#include <array>
#include <string>
#include <vector>

#include "Math.h"
#include "TextureHandle.h"

namespace engine
{
    // How much light arrives from +x, -x, +y, -y, +z and -z
    using LightCube = std::array<Vector3, 6>;

    // Light worked out beforehand by tools/bake_light.py: a picture of it on everything that never moves, and how much
    // there is in the air for what does. A Level loads its own.
    class BakedLight
    {
    public:
        BakedLight() = default;
        ~BakedLight();
        BakedLight(const BakedLight&) = delete;
        BakedLight& operator=(const BakedLight&) = delete;

        // Takes the level's own path, such as "assets/level.glb". False when it has none, or it can't be read. Before the
        // window opens the picture is left out, such as for tests.
        [[nodiscard]] bool load(const std::string& levelPath);
        void unload();

        [[nodiscard]] bool isLoaded() const { return !mCubes.empty(); }
        // In the air at a place. Outside the level it's as at its edge.
        LightCube measure(Vector3 place) const;

        const TextureHandle& getPicture() const { return mPicture; }
        // How bright the brightest in the picture is
        float getRange() const { return mRange; }

    private:
        [[nodiscard]] bool read(const std::string& path);
        const LightCube& getCube(int x, int y, int z) const;

        TextureHandle mPicture{};
        float mRange = 1.0f;
        Vector3 mStart{};
        Vector3 mStep{};
        std::array<int, 3> mCounts{};
        std::vector<LightCube> mCubes;
    };
}
