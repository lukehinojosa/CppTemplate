#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "Math.h"
#include "Mesh.h"

namespace engine
{
    // Keeps track of a shadow map far too large to keep whole. It's cut into pages, and only those that show are drawn, into a
    // pool with room for so many. They stay there until something in them moves. VirtualShadows does the drawing.
    //
    // There's a level for each distance, each half as fine as the last and centred on the eye.
    class ShadowPages
    {
    public:
        static constexpr int LEVELS = 16;
        static constexpr int CELLS = 64; // Of the table each way, for each level. Pages further off share them.
        static constexpr int REACH = CELLS / 2 - 1; // Pages each way from the eye
        static constexpr int TEXELS = 128; // Each way, for each page
        static constexpr int BORDER = 2; // Of those that repeat the page beside it, for reading right up to the edge
        static constexpr int INSIDE = TEXELS - 2 * BORDER;
        static constexpr std::size_t ALL_CELLS = (std::size_t)LEVELS * CELLS * CELLS; // Of the table
        static constexpr float FINEST = 1.0f / 2048.0f; // Metres across a texel of level 0

        // How a level looks at the world, along the sunlight
        struct Level
        {
            Vector3 right{};
            Vector3 up{};
            Vector3 toSun{};
            Vector3 anchor{}; // Where its pages are counted from
            int eyeX = 0; // The page the eye is over
            int eyeY = 0;
            bool isAimed = false;
        };
        using Levels = std::array<Level, LEVELS>;

        // A page's number is its place in the pool, too
        struct Page
        {
            int level = 0;
            int x = 0;
            int y = 0;
            std::uint32_t lastWanted = 0;
            std::uint32_t lastDrawn = 0;
            bool isUsed = false;
            bool isDrawn = false; // Has something to show, if perhaps out of date
            bool isStale = false;
            bool isWrong = false; // Stale by more than a little wind
            int inLevel = 0; // Its place among the others in its level
        };

        enum class Change : std::uint8_t
        {
            MOVED,
            SWAYED // By so little that what's there still does for a while
        };

        // One texel of the table that shaders look pages up in
        struct Cell
        {
            std::uint8_t column = 0; // In the pool
            std::uint8_t row = 0;
            std::uint8_t levelsUp = NONE; // How many levels coarser the finest page there is
            std::uint8_t unused = 0;
        };
        static constexpr std::uint8_t NONE = 255;

        // Forgets everything, and makes room for so many
        void reset(int room);
        int getRoom() const { return (int)mPages.size(); }

        // The first thing each frame. The sun's shadows go on as far as the reach.
        void look(Vector3 toSun, Vector3 eye, float reach);
        // Asks for a page that a spot on the screen needs. From is what the levels were when that was found out.
        void want(int level, int cellX, int cellY, const Levels& from);
        // Something in this box moved, came or went. Only counts for levels from one to another.
        void invalidate(const Box& box, Change change, int first = 0, int last = LEVELS - 1);
        // Finds room for what's wanted, and gives the pages to draw, up to so many, and of those that only
        // swayed up to a few. The coarsest come first, as finer ones that are still missing show those.
        std::span<const int> choose(int most, int mostSwayed);
        // Once those are drawn
        void finish();
        // For the graphics card, LEVELS times CELLS wide and CELLS tall. False while it's the same as last time.
        [[nodiscard]] bool fillTable(std::vector<Cell>& cells);

        void moveOrigin(Vector3 by);

        const Page& getPage(int which) const;
        const Levels& getLevels() const { return mLevels; }
        int getLast() const { return mLast; } // The coarsest level in use
        float getDepth() const { return mDepth; } // How far casters can be from the anchor, towards the sun or away
        static float getTexel(int level);
        // How wide a texel should be for something a metre away, on a screen where that's so many pixels wide
        static float getFineness(float pixels);
        static float getPageSize(int level) { return getTexel(level) * (float)INSIDE; }
        // The middle of a page, on the plane through its level's anchor
        Vector3 getMiddle(const Page& page) const;

        int countUsed() const { return (int)mPages.size() - (int)mFree.size(); }
        int countWanted() const { return mWantedNow; }
        int countMissing() const { return mMissing; } // Wanted, but there was no room or time

    private:
        struct Wish
        {
            int level = 0;
            int x = 0;
            int y = 0;
        };

        [[nodiscard]] bool needsAim(const Level& level, int number, Vector3 toSun, Vector3 eye) const;
        void aim(int number, Vector3 toSun, Vector3 eye);
        void wantAround();
        void wantPage(int level, int x, int y);
        void drop(int page);
        void dropUnseen();
        [[nodiscard]] bool makeRoom();
        void place(const Wish& wish);
        void placeWishes();
        void fillLevel(std::vector<Cell>& cells, int number) const;
        int& at(int level, int x, int y);

        std::vector<Page> mPages;
        std::vector<int> mFree;
        std::array<std::vector<int>, LEVELS> mInLevel;
        std::vector<int> mTable; // The page in each cell, or -1
        std::vector<Wish> mWishes;
        std::vector<int> mOldest; // Pages to make room with, the oldest last
        std::vector<int> mToDraw;
        std::vector<int> mSwayed;
        Levels mLevels{};
        std::uint32_t mFrame = 0;
        int mLast = LEVELS - 1;
        int mWantedNow = 0;
        int mMissing = 0;
        float mDepth = 0.0f;
        bool mHasOldest = false;
        bool mHasChanged = true;
    };
}
