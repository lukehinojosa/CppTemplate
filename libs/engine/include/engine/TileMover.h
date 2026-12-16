#pragma once

#include "Math.h"

namespace engine
{
    class Tilemap;

    // Moves someone about a tilemap seen from the side or from above: stopped by blocks, landing on platforms, and up and
    // down slopes. It only knows about the tiles, so it needs no physics world. For one seen from above, leave out gravity.
    struct TileMover
    {
        Vector2 position{}; // The middle of their feet
        Vector2 size = { 10.0f, 22.0f };
        Vector2 velocity{}; // In pixels a second, and stopped by what it runs into
        bool isDroppingThrough = false; // Platforms

        // Once a fixed step, after changing the velocity for gravity and what they want to do
        void move(const Tilemap& map, float dt);

        [[nodiscard]] bool isOnGround() const { return mIsOnGround; }
        [[nodiscard]] bool hasLanded() const { return mIsOnGround && !mWasOnGround; } // In the last step
        [[nodiscard]] bool hasHitHead() const { return mHasHitHead; }
        int getWall() const { return mWall; } // -1 for one on the left, 1 on the right
        Rectangle getArea() const { return { position.x - size.x / 2.0f, position.y - size.y, size.x, size.y }; }

    private:
        void moveAcross(const Tilemap& map, float step);
        void moveUpDown(const Tilemap& map, float step);
        // Onto a slope under the middle of their feet
        [[nodiscard]] bool standOnSlope(const Tilemap& map, float reach);

        bool mIsOnGround = false;
        bool mWasOnGround = false;
        bool mHasHitHead = false;
        bool mIsOnSlope = false;
        int mWall = 0;
    };
}
