#pragma once

#include "Component.h"

namespace objects
{
    class Water;

    // A place where water comes out of the ground, or runs away down a drain. That's for whichever Water lies there or around it.
    class Spring : public Component
    {
    public:
        static constexpr const char* TYPE = "Spring";
        static constexpr const char* HELP = "Where water comes out of the ground into the Water around it, or runs away down a drain";

        float flow = 0.05f; // Cubic metres a second
        bool drains = false;
        bool isRunning = true;
        float radius = 0.4f; // Metres

        // Which one it belongs to by now, or null
        const Water* findWater() const;

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
    };
}
