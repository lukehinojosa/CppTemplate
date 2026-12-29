#pragma once

#include <engine/Mesh.h>

namespace core
{
    class Snapshot;
}

namespace objects
{
    // How far up something is wet, which it stays once it's out of the water or turned over, until it has dried
    class Soak
    {
    public:
        static constexpr float DRIES_IN = 60.0f; // Seconds

        // Water came up to this height in the world, for something at that place. What was wet higher up dries from there down.
        void reach(const engine::Matrix& place, float height);
        void dry(float dt);
        [[nodiscard]] bool isDry() const { return mLeft <= 0.0f; }
        // For drawing it with
        engine::Surface::Wet find(const engine::Matrix& place) const;

        void keep(core::Snapshot& snapshot);

    private:
        engine::Vector3 mWay = { 0.0f, 1.0f, 0.0f }; // Up, as its own axes had it
        float mLevel = 0.0f; // Metres that way from its middle
        float mLeft = 0.0f; // Seconds
        float mSince = 0.0f; // Seconds from when the water last came to it
    };
}
