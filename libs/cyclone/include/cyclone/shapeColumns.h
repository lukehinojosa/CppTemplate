#pragma once

#include <vector>

#include "collision.h"

namespace cyclone
{
    // How high up a shape begins and ends above one spot after another, such as to find what's under it. Set it again after
    // the shape has moved. A mesh and a plane have no such thing, as they have no inside.
    class ShapeColumns
    {
    public:
        struct Column
        {
            bool isHit = false; // Whether the shape is over that spot at all
            real lowest = 0;
            real highest = 0;
        };

        // Its transform has to be up to date. The collider isn't needed afterwards.
        void set(const Collider& collider);
        Column find(real x, real z) const;

    private:
        struct Side
        {
            Vector3 normal;
            real offset = 0;
        };

        void addSide(const Vector3& normal, const Vector3& on);
        Column findBetweenSides(real x, real z) const;
        Column findInCapsule(real x, real z) const;

        std::vector<Side> sides; // Of a box or a convex shape, in the world
        // A ball is a capsule with both ends in one place
        Vector3 bottom;
        Vector3 top;
        real radius = 0;
    };
}
