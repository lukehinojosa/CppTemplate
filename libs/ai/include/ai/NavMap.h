#pragma once

#include <cstdint>
#include <functional>
#include <vector>

#include "Vec3.h"

namespace ai
{
    // A way from one place to the next
    struct NavLink
    {
        int to = -1;
        float length = 0.0f;
        int jump = -1; // The number it was given when it isn't simply walked, such as a gap to leap or a ladder
    };

    // Somewhere to stand, and which way is up there
    struct Footing
    {
        Vec3 place;
        Vec3 up = { 0.0f, 1.0f, 0.0f };
        bool isThere = false;
        float slope = 1.0f; // How upright the surface is, down to 0 for a sheer wall
    };

    // Places something can be and the ways between them, for a PathFinder. SurfaceMap is for what walks or crawls, and
    // AirMap for what flies or swims.
    class NavMap
    {
    public:
        static constexpr int MOST_AREAS = 16;

        virtual ~NavMap() = default;

        virtual int getPlaceCount() const = 0;
        virtual Vec3 getPlace(int place) const = 0;
        virtual Vec3 getUp(int place) const = 0;
        // Adds them to the list
        virtual void listLinks(int place, std::vector<NavLink>& links) const = 0;
        // The nearest within reach, or -1
        virtual int findPlace(Vec3 point, float reach) const = 0;
        // The same point on the surface, when it's near one
        virtual Footing findFooting(Vec3 point, Vec3 up) const = 0;
        // Whether whoever the map is for fits there
        [[nodiscard]] virtual bool hasRoom(const Footing& footing) const = 0;

        // The part of a way that it can go in: along the ground, unless it flies
        virtual Vec3 keepToGround(Vec3 way, Vec3 up) const { return flatten(way, up); }

        // What kind of ground is there, from 0 to 15, such as 1 for mud
        int getArea(int place) const { return mAreas[(std::size_t)place]; }
        // Marks part of the map as another kind, which PathWish can then make slower or forbid
        void setArea(Vec3 middle, float radius, int area);

        // Things that get in the way and move, such as a crate or a parked cart. Gives a number to move it by.
        int addObstacle(Vec3 middle, float radius);
        void moveObstacle(int obstacle, Vec3 middle);
        void removeObstacle(int obstacle);
        [[nodiscard]] bool isBlocked(int place) const { return mObstaclesAt[(std::size_t)place] > 0; }

        float getSpacing() const { return mSpacing; }
        // Goes up with every change, such as something moving into the way
        int getVersion() const { return mVersion; }
        // Below 1 when a jump takes less effort than its distance
        float getShortcut() const { return mShortcut; }

    protected:
        NavMap() = default;
        NavMap(const NavMap&) = default;
        NavMap& operator=(const NavMap&) = default;

        // Calls it with every place within the distance, and maybe some further ones
        virtual void visitNear(Vec3 point, float distance, const std::function<void(int)>& visit) const = 0;
        void startAreas();

        float mSpacing = 0.3f; // Between places
        float mShortcut = 1.0f;
        int mVersion = 0;
        float mRadius = 0.35f; // Of whoever it's for
        float mHeight = 1.7f;

    private:
        struct Obstacle
        {
            Vec3 middle;
            float radius = 0.0f;
            bool isThere = false;
        };

        [[nodiscard]] bool isObstacle(int obstacle) const;
        void countObstacle(const Obstacle& obstacle, int change);

        std::vector<std::uint8_t> mAreas;
        std::vector<std::uint16_t> mObstaclesAt;
        std::vector<Obstacle> mObstacles;
    };
}
