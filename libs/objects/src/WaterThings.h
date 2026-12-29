#pragma once

#include <vector>

#include <engine/Floating.h>

#include "objects/Id.h"

namespace objects
{
    class Body;
    class Character;
    class Water;

    // What's in a Water: it carries Bodies and has them drift, tells people how deep it is around them, and splashes where they
    // go in
    class WaterThings
    {
    public:
        // Once in a step, before the physics and what loose sand does
        void step(Water& water, float dt);
        void clear() { mThings.clear(); }

    private:
        struct Thing
        {
            Id id;
            engine::Floating floating;
            float calm = 0.0f; // Seconds that neither it nor the water has moved
            float calmLevel = 0.0f;
            float held = 0.0f; // How much of its weight the water took when it came to rest
            bool isAsleep = false;
            bool isSeen = false;
        };

        Thing& find(const Body& body);
        void meet(Water& water, Body& body, float dt);
        static void meet(Water& water, Character& character, float dt);
        // Whether it's left to rest where it is
        [[nodiscard]] static bool isResting(Thing& thing, const Body& body, const engine::WaterAround& around);
        // Has it rest only once the water has, too
        static void keepAwake(Thing& thing, const Body& body, const engine::WaterAround& around, float speed, float dt);

        std::vector<Thing> mThings;
    };
}
