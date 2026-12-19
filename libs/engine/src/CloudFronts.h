#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "engine/Math.h"

namespace engine
{
    // Larger weather for Clouds: where there's more cloud than usual and where less, over tens to hundreds of kilometres.
    // It belongs to the place, and is made of waves that never line up the same way twice.
    class CloudFronts
    {
    public:
        static constexpr std::size_t WAVES = 8;
        static constexpr float MOST = 2.4f; // It stays between this and minus this, and is mostly within 1

        // For shaders, from a place in the weather. Each is four waves' ways along x, their ways along z, then where they are.
        using Values = std::array<Vector4, WAVES / 4 * 3>;

        // A seed starts from somewhere that's neither clearer nor cloudier than usual for as far as can be seen
        void start(std::uint32_t seed);
        float getAt(double x, double z) const; // In metres
        Values describe(double x, double z) const;

    private:
        float findOff(double x, double z) const;

        double mX = 0.0;
        double mZ = 0.0;
    };
}
