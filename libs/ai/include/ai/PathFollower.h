#pragma once

#include <cstddef>

#include "PathFinder.h"

namespace ai
{
    // Takes someone along a path. Either it's moved exactly along it with advance(), as suits crawlers and anything on an odd
    // surface, or something else moves it, such as physics, and steer() says which way to go.
    class PathFollower
    {
    public:
        void follow(Path path);
        void stop() { follow({}); }

        // Still has some way to go
        [[nodiscard]] bool isFollowing() const { return mNext < mPath.points.size(); }
        const Path& getPath() const { return mPath; }
        float getDistanceLeft() const;

        // Further along by this much, stopping at a jump and at the end
        void advance(float distance);
        // Where that is, with up turning smoothly over corners
        Footing getFooting() const;
        Vec3 getForward() const;

        // Which way to go from where it really is, of length 1 or nothing at the end. Looking further ahead goes more
        // smoothly and cuts corners more.
        Vec3 steer(Vec3 position, float lookAhead = 0.5f);
        // How far it has strayed, such as after being pushed. Find a new path when it's a lot.
        float getDistanceOff(Vec3 position) const;

        // The number of the jump it has come to, or -1. Make the jump however suits the game, then say it's done.
        int getJump() const;
        Footing getJumpEnd() const; // Where that jump lands
        void finishJump();

    private:
        [[nodiscard]] bool isAtJump() const { return isFollowing() && mPath.points[mNext].jump >= 0; }
        Vec3 findAhead(float distance) const;
        // From the line that ends at that point
        float getDistanceTo(Vec3 position, std::size_t next) const;

        Path mPath;
        std::size_t mNext = 0; // The point it's on its way to. Past the end when it has arrived.
        float mAlong = 0.0f; // From the one before
    };
}
