#pragma once

#include <engine/Feet.h>
#include <engine/Math.h>

namespace creatures
{
    // Finds the ground on the way from one place to another, in the world
    using FindGround = engine::Feet::FindGround;

    // Something a round part of a body is up against
    struct Touch
    {
        engine::Vector3 normal{}; // Away from it
        float depth = 0.0f; // How far in it is
    };

    // Keeps one ball of a body out of things. It remembers how much room there was, and only looks again once it might have
    // used that up, so that a whole body of them costs little.
    class Feeler
    {
    public:
        // Whether the ball is in anything, and what it's deepest in. The core is somewhere in the same body that's never inside
        // anything, so that a ball that got right through a wall comes back the way it went.
        [[nodiscard]] bool findTouch(const FindGround& findGround, engine::Vector3 core, engine::Vector3 middle, float radius, Touch& touch);

    private:
        engine::Vector3 mPlace{};
        float mRoom = -1.0f; // How far it can go from there before there could be anything
        int mAge = 0;
    };

    // Tells cheaply whether there's anything close enough to bother with. It feels a few ways each time, and different ones
    // the next.
    class Whiskers
    {
    public:
        [[nodiscard]] bool update(const FindGround& findGround, engine::Vector3 core, engine::Vector3 up, float reach);

    private:
        int mCount = 0;
        int mLeft = 0; // How many more times to take it there's something
    };
}
