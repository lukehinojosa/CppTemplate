#pragma once

#include <string>
#include <vector>

#include <core/Data.h>

#include "Math.h"

namespace engine
{
    // Where many of the same thing were put by hand, such as the trees of a wood. They're written in small squares that each
    // have a name, as PaintedGround is, so that two people can work on different places.
    class PaintedSpots
    {
    public:
        static constexpr float FURTHEST = 4000.0f; // Metres from the middle
        static constexpr std::size_t MOST = 20000;

        struct Spot
        {
            Vector2 at{}; // Metres from the middle, along x and z
            float size = 1.0f; // From 0.1 to 5
            float turn = 0.0f; // From 0 to 1 all the way round

            friend bool operator==(const Spot& one, const Spot& other) { return one.at.x == other.at.x && one.at.y == other.at.y && one.size == other.size && one.turn == other.turn; }
        };

        const std::vector<Spot>& getAll() const { return mSpots; }
        std::size_t getCount() const { return mSpots.size(); }
        // As near to it as is kept in files. False when there's no room for more, or it's too far off.
        [[nodiscard]] bool add(const Spot& spot);
        // Whether there's one nearer than that
        [[nodiscard]] bool hasNear(Vector2 at, float distance) const;
        // All that are nearer than that, and how many there were
        std::size_t remove(Vector2 at, float distance);

        // As in scene files
        core::Data write() const;
        static PaintedSpots read(const core::Data& data);
        // What's wrong with some, or nothing
        static std::string findProblem(const core::Data& data);

        friend bool operator==(const PaintedSpots&, const PaintedSpots&) = default;

    private:
        std::vector<Spot> mSpots;
    };
}
