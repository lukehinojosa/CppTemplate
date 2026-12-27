#pragma once

#include <engine/Math.h>

namespace engine
{
    class SpritePainter;
}

namespace objects
{
    struct Drawing;

    // In the order they're drawn, so what's in front comes last
    struct FlatOrder
    {
        int layer = 0;
        float away = 0.0f; // The other way round, as is the next
        float foot = 0.0f; // The highest there is for what doesn't go by it

        [[nodiscard]] bool isBefore(const FlatOrder& other) const;
    };

    // What flat things that stand in the world have in common, such as a Sprite, for drawing them over and behind each other.
    // World draws them after everything solid.
    class Flat
    {
    public:
        virtual ~Flat() = default;
        // For someone who looks that way
        virtual FlatOrder findOrder(engine::Vector3 forward) const = 0;
        virtual void paint(const Drawing& drawing, engine::SpritePainter& painter) = 0;
    };
}
