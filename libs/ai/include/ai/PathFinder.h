#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "NavMap.h"

namespace ai
{
    struct PathPoint
    {
        Vec3 place;
        Vec3 up = { 0.0f, 1.0f, 0.0f };
        int jump = -1; // The number of the jump that gets there from the point before, or -1 to walk
    };

    struct Path
    {
        std::vector<PathPoint> points; // The first is where it starts
        bool isWhole = false; // Or it only goes as near as it can
        float getLength() const;
    };

    struct PathWish
    {
        PathWish() { areaCosts.fill(1.0f); }

        // For each kind of ground: 2 when it takes twice as long, so it's worth going round, or 0 to never go there
        std::array<float, NavMap::MOST_AREAS> areaCosts{};
        float reach = 1.5f; // How far off the map it can start and end
        int mostPlaces = 200000; // To look at before going as near as it has found
    };

    // Finds the shortest way over a NavMap. It keeps its workings between searches, so once it has done a few it no longer
    // allocates. Several threads can share a map that isn't changing, each with a finder of its own.
    class PathFinder
    {
    public:
        // True when it gets all the way. Otherwise the path goes as near as it can, or is empty when the start isn't on
        // the map.
        [[nodiscard]] bool find(const NavMap& map, Vec3 from, Vec3 to, Path& path, const PathWish& wish = {});

        int getPlacesLooked() const { return mLooked; } // In the last search

    private:
        struct Visit
        {
            float cost = 0.0f;
            int from = -1;
            int jump = -1;
            std::uint32_t search = 0; // That this is from
            bool isDone = false;
        };

        struct Open
        {
            float total = 0.0f; // So far, and at least this much to go
            int place = -1;
        };

        struct Stop
        {
            Footing footing;
            int place = -1;
            int jump = -1;
        };

        // The place it got to: the goal, or the nearest to it
        int search(const NavMap& map, int start, int goal, const PathWish& wish);
        void openLinks(const NavMap& map, int place, int goal, const PathWish& wish);
        void open(int place, const Visit& visit, float left);
        void listStops(const NavMap& map, int end, Vec3 to, bool isWhole);
        void makePath(const NavMap& map, Vec3 from, Path& path);
        // The furthest stop that can be walked to in a straight line, leaving the way there in mWalk
        std::size_t findFurthest(const NavMap& map, const Stop& start, std::size_t first);
        [[nodiscard]] bool walk(const NavMap& map, const Stop& from, const Stop& to);
        [[nodiscard]] bool canStep(const NavMap& map, int from, int to);
        static void addCorner(const PathPoint& last, const Footing& next, Path& path);
        static void dropNeedless(Path& path);

        std::vector<Visit> mVisits; // For each place on the map
        std::vector<Open> mOpen; // As a heap, with the most hopeful first
        std::vector<NavLink> mLinks;
        std::vector<Stop> mStops;
        std::vector<PathPoint> mWalk;
        std::vector<PathPoint> mBestWalk;
        std::uint32_t mSearch = 0;
        float mLeastCost = 1.0f; // Of any ground, for each metre
        int mLooked = 0;
    };
}
