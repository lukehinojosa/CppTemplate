#pragma once

#include <cyclone/cyclone.h>
#include <cyclone/shapeColumns.h>

#include "Math.h"

namespace engine
{
    // Water around something, as flat as it is over that distance
    struct WaterAround
    {
        float level = 0.0f; // How high its surface is right above or below the middle of the thing
        Vector2 slope{}; // How much higher that is a metre further along x and z
        Vector2 flow{}; // Metres a second
    };

    // Has water push one body up, along and about, by exactly how much of its shape is under the surface: so it floats when it
    // weighs less than the water it takes the place of, rights itself, bobs and goes along with the flow
    class Floating
    {
    public:
        static constexpr float DENSITY = 1000.0f; // Kilograms in a cubic metre

        // What was under in the last step
        struct Sunk
        {
            float cubicMetres = 0.0f;
            float share = 0.0f; // Of all of it, from 0 to 1
            float across = 0.0f; // Square metres of it that touch the water from above
        };

        // Once in each step before World::runPhysics(), for a body with a mass and a shape that has an inside
        const Sunk& step(const cyclone::Collider& collider, cyclone::RigidBody& body, const WaterAround& water, float dt);
        // Only finds out how much of it is under
        const Sunk& look(const cyclone::Collider& collider, const WaterAround& water);
        const Sunk& getSunk() const { return mSunk; }
        void clear();

    private:
        // What the water does to it, all told
        struct Push
        {
            Vector3 middle{}; // Of what's under
            Vector3 facing{}; // Square metres as seen along each axis
        };

        Push measure(const cyclone::Collider& collider, const WaterAround& water);
        void lift(cyclone::RigidBody& body, const WaterAround& water, const Push& push, float dt) const;
        void slow(cyclone::RigidBody& body, const WaterAround& water, const Push& push, float before, float dt) const;

        cyclone::ShapeColumns mColumns;
        Sunk mSunk;
        float mTaken = 0.0f; // Kilograms of water that move along with it
    };
}
