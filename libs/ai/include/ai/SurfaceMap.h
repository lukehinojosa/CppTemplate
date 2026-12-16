#pragma once

#include <functional>
#include <vector>

#include "NavMap.h"
#include "PlaceGrid.h"
#include "TriangleTree.h"

namespace ai
{
    // Who a map is for, in metres
    struct Walker
    {
        float radius = 0.35f;
        float height = 1.7f;
        float step = 0.4f; // The highest it climbs at once, such as a stair
        float steepest = 46.0f; // Slope, in degrees
        float ledgeRoom = 0.1f; // How far it keeps from edges it could fall off
    };

    // Which way is up, which needn't be the same everywhere
    class UpRule
    {
    public:
        static UpRule oneWay(Vec3 up = { 0.0f, 1.0f, 0.0f });
        static UpRule awayFrom(Vec3 point); // All round a planet
        static UpRule towards(Vec3 point); // All round the inside of a ball
        static UpRule towardsLine(Vec3 point, Vec3 direction); // Inside a spinning space station or a pipe
        static UpRule awayFromLine(Vec3 point, Vec3 direction); // Round a tree trunk
        // Any surface is ground, so it goes up walls, along ceilings and round corners, as a spider does
        static UpRule anySurface();
        // Anything else, giving the way that's up at a place
        static UpRule custom(std::function<Vec3(Vec3)> findUp);

        [[nodiscard]] bool isAnySurface() const { return mFindUp == nullptr; }
        // The normal is the surface's own
        Vec3 findUp(Vec3 place, Vec3 normal) const { return mFindUp != nullptr ? mFindUp(place).normalized() : normal; }

    private:
        std::function<Vec3(Vec3)> mFindUp;
    };

    // Everywhere a walker can stand on some triangles, and where it can go from there. Making one takes a moment for a large
    // level, so do it while loading; it can be done on another thread. After that, things can be put in the way and moved.
    class SurfaceMap : public NavMap
    {
    public:
        SurfaceMap() = default;
        // The triangles' corners go round anticlockwise seen from the side that's walked on. Places closer together follow
        // narrow ways better, but take longer; about the walker's radius suits most.
        SurfaceMap(std::vector<Triangle> triangles, const Walker& walker, const UpRule& upRule = UpRule::oneWay(), float spacing = 0.3f);

        int getPlaceCount() const override { return (int)mPlaces.size(); }
        Vec3 getPlace(int place) const override { return mPlaces[(std::size_t)place]; }
        Vec3 getUp(int place) const override { return mUps[(std::size_t)place]; }
        void listLinks(int place, std::vector<NavLink>& links) const override;
        int findPlace(Vec3 point, float reach) const override;
        Footing findFooting(Vec3 point, Vec3 up) const override;
        bool hasRoom(const Footing& footing) const override;

        // Whether there's any way at all between two places, leaving out what's in the way just now
        [[nodiscard]] bool areConnected(int a, int b) const { return mRegions[(std::size_t)a] == mRegions[(std::size_t)b]; }

        // Two places joined some other way, such as a leap or a ladder. The length is how far it's worth walking to avoid it,
        // and the number comes back in the path. False when either isn't near the map.
        [[nodiscard]] bool addJump(Vec3 from, Vec3 to, int number, float length);

        const TriangleTree& getTree() const { return mTree; }
        const Walker& getWalker() const { return mWalker; }

    private:
        struct LinkPair
        {
            int from = 0;
            NavLink link;
        };

        // Where two surfaces meet
        struct Corner
        {
            Vec3 place;
            bool isInner = false; // As where a floor meets a wall, rather than at a table's edge
        };

        void samplePlaces();
        void addPlace(Vec3 place, Vec3 normal);
        [[nodiscard]] bool hasGroundAround(const Footing& footing) const;
        void linkPlaces();
        void storeLinks(std::vector<LinkPair>& pairs);
        [[nodiscard]] bool canWalk(int a, int b) const;
        // The length round a corner between two surfaces, or 0 when there's no way round it
        float measureCorner(int a, int b) const;
        [[nodiscard]] bool isCornerOpen(int a, int b, const Corner& corner) const;
        void findRegions();
        void visitNear(Vec3 point, float distance, const std::function<void(int)>& visit) const override;

        TriangleTree mTree;
        Walker mWalker;
        UpRule mUpRule = UpRule::oneWay();
        float mSteepestRise = 1.0f; // Up for each metre along
        std::vector<Vec3> mPlaces;
        std::vector<Vec3> mUps;
        std::vector<int> mRegions;
        std::vector<int> mFirstLinks; // Of each place, and one more for the end
        std::vector<NavLink> mLinks;
        PlaceGrid mGrid;
    };
}
