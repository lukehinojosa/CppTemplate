#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace music
{
    // A room that all instruments are in: many short echoes that feed back on themselves, duller each time round
    class Room
    {
    public:
        Room();

        // Adds its echoes of what's sent there
        void make(std::span<const float> sent, std::span<float> left, std::span<float> right);

    private:
        struct Echo
        {
            std::vector<float> line;
            std::size_t at = 0;
            float dull = 0.0f;
        };

        static constexpr std::size_t COMBS = 8;
        static constexpr std::size_t SPREADERS = 3;

        struct Side
        {
            std::array<Echo, COMBS> combs;
            std::array<Echo, SPREADERS> spreaders;
        };

        static float step(Side& side, float in);

        std::array<Side, 2> mSides;
        float mLow = 0.0f;
    };
}
