#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "Math.h"
#include "Mesh.h"
#include "ShadowLamp.h"

namespace engine
{
    // Keeps track of a shadow map far too large to keep whole. It's cut into pages, and only those that show are drawn, into a
    // pool with room for so many. They stay there until something in them moves. VirtualShadows does the drawing.
    //
    // The sun has a level for each distance, each half as fine as the last and centred on the eye. After those come the lamps',
    // one for each way a lamp looks and each of its sizes.
    //
    // What never moves can have its own copy of a page, so only the rest is drawn when something passes by.
    class ShadowPages
    {
    public:
        static constexpr int LEVELS = 16;
        static constexpr int CELLS = 64; // Of the table each way, for each level. Pages further off share them.
        static constexpr int REACH = CELLS / 2 - 1; // Pages each way from the eye
        static constexpr int TEXELS = 128; // Each way, for each page
        static constexpr int BORDER = 2; // Of those that repeat the page beside it, for reading right up to the edge
        static constexpr int INSIDE = TEXELS - 2 * BORDER;
        static constexpr int LAMP_LEVELS = ShadowLamp::MOST * ShadowLamp::FACES * ShadowLamp::MIPS;
        static constexpr int TABLE_WIDTH = LEVELS * CELLS; // The lamps' ways to look follow in rows of 32, each 32 by 64
        static constexpr int TABLE_HEIGHT = CELLS + (ShadowLamp::MOST * ShadowLamp::FACES + 31) / 32 * CELLS;
        static constexpr std::size_t ALL_CELLS = (std::size_t)TABLE_WIDTH * TABLE_HEIGHT;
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
            int resting = -1; // Where the copy of what never moves is, if it has one
            bool isResting = false; // There's something in that
        };

        // Which way a lamp looks, in what size
        struct LampLevel
        {
            int lamp = 0;
            int face = 0;
            int mip = 0;
        };

        // Where in the table something has changed
        struct Changes
        {
            bool isSun = false;
            std::span<const int> faces; // Six for each lamp
        };

        enum class Change : std::uint8_t
        {
            MOVED,
            SWAYED, // By so little that what's there still does for a while
            SETTLED // It started or stopped moving, so copies of what never does are wrong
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
        void reset(int room, int resting = 0);
        int getRoom() const { return (int)mPages.size(); }

        // The first thing each frame. The sun's shadows go on as far as the reach.
        void look(Vector3 toSun, Vector3 eye, float reach);
        // In place of that without any sunlight
        void lookWithoutSun();
        // Then each lamp, which keeps its number while it's the same one. One with no faces is out.
        // While it's in sight there's always something coarse of it.
        void setLamp(int number, const ShadowLamp& lamp, bool isInSight);
        // Asks for a page that a spot on the screen needs. From is what the levels were when that was found out.
        void want(int level, int cellX, int cellY, const Levels& from);
        void wantOfLamp(const LampLevel& level, int x, int y);
        // Something in this box moved, came or went, for the sun and the lamps
        void invalidateAll(const Box& box, Change change);
        // The same, but only the sun's from one level to another
        void invalidate(const Box& box, Change change, int first = 0, int last = LEVELS - 1);
        // And only the lamps' from one mip to another
        void invalidateLamps(const Box& box, Change change, int first = 0, int last = ShadowLamp::MIPS - 1);
        // Finds room for what's wanted, and gives the pages to draw, up to so many, and of those that only
        // swayed up to a few. The coarsest come first, as finer ones that are still missing show those.
        std::span<const int> choose(int most, int mostSwayed);
        // Once those are drawn
        void finish();
        // For the graphics card, TABLE_WIDTH by TABLE_HEIGHT. Gives what's different from last time.
        Changes fillTable(std::vector<Cell>& cells);

        void moveOrigin(Vector3 by);

        const Page& getPage(int which) const;
        const Levels& getLevels() const { return mLevels; }
        const ShadowLamp& getLamp(int number) const { return mLamps[(std::size_t)number]; }
        [[nodiscard]] static constexpr bool isLamp(int level) { return level >= LEVELS; }
        static LampLevel getLampLevel(int level);
        static int getLevel(const LampLevel& level);
        int getLast() const { return mLast; } // The coarsest of the sun's levels in use, or -1 without any sun
        float getDepth() const { return mDepth; } // How far casters can be from the anchor, towards the sun or away
        static float getTexel(int level);
        // How wide a texel should be for something a metre away, on a screen where that's so many pixels wide
        static float getFineness(float pixels);
        static float getPageSize(int level) { return getTexel(level) * (float)INSIDE; }
        // The middle of a page, on the plane through its level's anchor
        Vector3 getMiddle(const Page& page) const;

        int countUsed() const { return (int)mPages.size() - (int)mFree.size(); }
        int countResting() const; // Copies of what never moves
        // How many times wider texels should be next, so that what's wanted fits
        static float easeCoarser(float coarser, int wanted, int room);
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
        void start();
        void wantAround();
        void wantPage(int level, int x, int y);
        void drop(int page);
        void dropUnseen();
        [[nodiscard]] bool makeRoom();
        void place(const Wish& wish);
        void placeWishes();
        // Of the pages from the first two numbers across and up to the last two
        void change(int level, Change how, const std::array<int, 4>& part);
        void giveResting(int which);
        void findSpareResting();
        void noteChange(int level);
        void fillLevel(std::vector<Cell>& cells, int number) const;
        void fillFace(std::vector<Cell>& cells, int face) const;
        int& at(int level, int x, int y);

        std::vector<Page> mPages;
        std::vector<int> mFree;
        std::vector<std::vector<int>> mInLevel;
        std::vector<int> mResting; // The page each copy is for, or -1
        std::vector<int> mSpareResting; // The ones to use next, the best last
        std::array<ShadowLamp, ShadowLamp::MOST> mLamps{};
        std::array<bool, (std::size_t)ShadowLamp::MOST * ShadowLamp::FACES> mHasFaceChanged{};
        std::vector<int> mChangedFaces;
        std::vector<int> mTable; // The page in each cell, or -1
        std::vector<Wish> mWishes;
        std::vector<int> mOldest; // Pages to make room with, the oldest last
        std::vector<int> mToDraw;
        std::vector<int> mSwayed;
        Levels mLevels{};
        std::uint32_t mFrame = 0;
        int mLast = -1;
        int mWantedNow = 0;
        int mMissing = 0;
        float mDepth = 0.0f;
        bool mHasOldest = false;
        bool mHasSpareResting = false;
        bool mHasChanged = true;
    };
}
