#pragma once

#include "Component.h"

namespace objects
{
    // A component with something in the physics, such as a Body. Unlike others it's asked every step even while it's off, so
    // that it can take that out.
    class Solid : public Component
    {
    public:
        [[nodiscard]] bool isSolid() const final { return true; }

    protected:
        friend class World;

        // Before anything else in a step: puts its object exactly where the last one left it, as show() has it in between
        virtual void goBack() {}
        // Once everything else has had its step, right before the physics
        virtual void beforeStep(float dt) = 0;
        // After all of those, for what goes by where they are now
        virtual void stepLast(float /*dt*/) {}
        virtual void afterStep() {}
        // Puts its object between where the last two steps had it, from 0 to 1
        virtual void show(float /*alpha*/) {}
    };
}
