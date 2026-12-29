#pragma once

#include <string_view>
#include <vector>

#include "Component.h"

namespace objects
{
    // How something is solid in a flat game. Flat things only move across and up, and turn like the hands of a clock. They're in
    // the same physics as 3D ones, so both can bump into each other.
    enum class SeenFrom
    {
        ANYWHERE, // Not flat
        SIDE, // Things fall
        ABOVE // Nothing falls
    };

    inline const std::vector<std::string_view>& getSeenFromNames()
    {
        static const std::vector<std::string_view> names = { "anywhere", "side", "above" };
        return names;
    }

    // A component with something in the physics, such as a Body. Unlike others it's asked every step even while it's off, so
    // that it can take that out.
    class Solid : public Component
    {
    public:
        [[nodiscard]] bool isSolid() const final { return true; }

        // How much of it is under water, from 0 to 1
        float getUnderWater() const { return mUnderWater; }
        // By the water it's in, in each step that it is: so much of it, and how fast it goes
        void noteWater(float share, float speed);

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

        void keepWater(core::Snapshot& snapshot);

    private:
        // At the end of a step: tells of going in and coming out
        void settleWater(float dt);

        float mUnderWater = 0.0f;
        float mNoted = 0.0f; // For the end of this step
        float mSpeedIn = 0.0f; // Metres a second
        float mDryFor = 0.0f; // Seconds, as something that bobs or splashes about hasn't left it yet
        bool mIsInWater = false;
    };
}
