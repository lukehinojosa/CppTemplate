#pragma once

#include <cstddef>

#include <engine/LooseSand.h>
#include <engine/WaterSurface.h>

namespace objects
{
    // What water does to the loose sand under it, wherever something has touched that: it's soaked, so steep sides fall in, and
    // fast water carries it along.
    class WaterSand
    {
    public:
        // Once in a while, with where the water's middle is from the ground's
        void step(const engine::WaterSurface& water, engine::LooseSand& sand, engine::Vector2 middle, float dt);
        void clear();

    private:
        static constexpr int MOST_TILES = 48; // At a time, and the rest by turns
        static constexpr int LEAST_TILES = 8;
        static constexpr int LEAST_TURNS = 4; // That all of them take, as nobody sees sand go in more or fewer bites
        static constexpr int MOST_CARRIED = 8; // Of those where any sand went, as each has more of it slide

        // Which of a tile's points are under water, and how fast that goes in metres a second
        struct Under
        {
            engine::LooseSand::Spots spots;
            float fastest = 0.0f;
        };
        // Whether any is
        [[nodiscard]] bool findUnder(const engine::WaterSurface& water, const engine::LooseSand& sand, engine::GroundPoint tile, engine::Vector2 middle, Under& under) const;
        // Whether any went
        [[nodiscard]] static bool carry(const engine::WaterSurface& water, engine::LooseSand& sand, std::size_t which, engine::Vector2 middle, const engine::LooseSand::Spots& under, float seconds);

        int mNews = -1;
        std::size_t mNext = 0;
        float mRound = 0.0f; // Seconds since it last came past the first tile
        float mLastRound = 0.0f; // How long that took the time before
    };
}
