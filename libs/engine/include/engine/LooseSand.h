#pragma once

#include <array>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "Math.h"
#include "PaintedGround.h"

namespace engine
{
    // How sand lies on some ground
    struct SandSettings
    {
        float apart = 1.0f; // Metres between the ground's points
        float depth = 0.8f; // How far down it goes, in metres. Below that it's firm.
        float dampFrom = 0.05f; // How thick the dry layer on top is, in metres. What's under it holds steep walls.

        friend bool operator==(const SandSettings&, const SandSettings&) = default;
    };

    // Sand that can be dug, pushed and heaped up on PaintedGround, and slides until it's no steeper than sand can be. Only the
    // places where something touched it are kept, in tiles; everywhere else it's as high as the ground. Places are in metres
    // from the ground's middle, or in points, which are getCell() metres apart. None is ever lost: what's dug here is over there.
    class LooseSand
    {
    public:
        static constexpr int TILE = 32; // Points each way
        static constexpr int AROUND = TILE + 3; // The same with one more before it and two after it

        struct Grain
        {
            std::int32_t height = 0; // In units, from the ground's middle
            std::uint16_t loose = 0; // How thick the layer on top is, in LAYER units
            std::uint8_t damp = 0; // That layer's. Everything below it is as damp as can be.
            std::uint8_t moved = 0; // How much it has been disturbed, from 0 for smooth
        };
        using Grains = std::array<Grain, (std::size_t)TILE * TILE>;
        // Row by row, from one point before the tile
        // A place in rows of so many
        static constexpr std::size_t findPlace(int x, int z, int across) { return (std::size_t)z * (std::size_t)across + (std::size_t)x; }
        using Heights = std::array<float, (std::size_t)AROUND * AROUND>;

        // The ground has to outlive this, and stay where it is. Other settings start it over.
        void lieOn(const PaintedGround& ground, const SandSettings& settings);
        // After the ground was changed there, whose sand is smooth again then
        void smoothen(const GroundArea& area);
        void clear();

        float getCell() const { return mCell; }
        // Cubic metres in the least there can be of it at a point
        double getSmallest() const { return UNIT * (double)mCell * (double)mCell; }
        int getPerSquare() const { return mPerSquare; } // Points in a square of the ground
        // Whether what's there can move at all, which takes ground that's painted with sand all around it
        [[nodiscard]] bool isLoose(GroundPoint point) const;
        GroundPoint findPoint(float x, float z) const;
        // In metres
        float getHeight(GroundPoint point) const { return (float)(readHeight(point) * UNIT); }
        float getHeightAt(float x, float z) const;
        // From 0 to 1, of what's on top
        float getDamp(GroundPoint point) const;

        // Something solid stands over a point, with its underside that high. Nothing slides in higher than that. It counts until
        // startCovers().
        void cover(GroundPoint point, float underside);
        void startCovers();
        // Everything over it is where it was, so those still count
        void keepCovers();
        // Moves what's higher than such an underside out from under it, that way, and up to so many metres further. It gives how
        // many cubic metres went.
        float pushOut(GroundPoint point, Vector2 way, float thrown = 0.0f);
        // Takes some out, and gives how many cubic metres that was
        float dig(GroundPoint point, float depth);
        void pour(GroundPoint point, float cubicMetres, float damp = 0.0f);

        // Which of a tile's points are under water now, in rows. Those are damp, and slide until they're far less steep.
        using Spots = std::bitset<(std::size_t)TILE * TILE>;
        void soak(std::size_t which, const Spots& under);
        // What flows over a point carries some of it to the ones beside it: so many metres of its height along x and z, less where
        // it was hardly disturbed. That goes along too, but not far. It never makes tiles. Gives how many cubic metres went.
        float wash(GroundPoint point, Vector2 heights);
        static constexpr std::uint8_t LEAST_MOVED = 24; // Which Grain::moved has to be over for any to go

        // A sixtieth of a second
        void step();

        // One that has something in it, for drawing and standing on
        struct TileView
        {
            GroundPoint place{}; // Counted in tiles
            int version = 0; // Another for each change
            int looks = 0; // Another once it has changed by as much as shows from close by,
            int looksFar = 0; // or from further off
            bool isMoving = false;
            const Grains* pGrains = nullptr;
        };
        int getSteps() const { return mSteps; }
        // Which one is there, or -1
        int findSlot(GroundPoint tile) const;
        std::size_t getTileCount() const { return mTiles.size(); }
        // From 0 to 1, on its surface
        static float findDamp(const Grain& grain);
        TileView getTile(std::size_t which) const;
        // In metres, with its neighbours' or the ground's own around it
        void readAround(std::size_t which, Heights& heights) const;
        // The same as it's drawn: up against whatever is pressed into it, where it would dip under that
        void readSurface(std::size_t which, Heights& heights) const;
        // Another number once a tile should be drawn again, which takes more of a change further off
        std::uint32_t getDrawn(std::size_t which, bool isFar = false) const;
        // The same of the ground alone
        void readGround(std::size_t which, Heights& heights) const;
        // Whether one of the ground's own squares is all tiles now, by its lowest corner
        [[nodiscard]] bool isTiled(GroundPoint square) const;
        // Whether that square is sand that can move
        [[nodiscard]] bool isLooseSquare(GroundPoint square) const;
        int countMoving() const;
        double getCubicMetres() const; // More than the ground alone has, which stays at none unless some is poured or dug
        double getMoved() const { return mMoved; } // Cubic metres so far
        // Goes up with each change of any
        int getVersion() const { return mVersion; }

    private:
        struct Tile
        {
            Grains grains{};
            std::bitset<(std::size_t)TILE * TILE> slips; // Those that slid just now, and go on until they're less steep
        };
        // The ground under a tile, in units
        struct Bed
        {
            std::array<std::int32_t, (std::size_t)AROUND * AROUND> heights{};
            std::bitset<(std::size_t)AROUND * AROUND> firm;
        };
        // The versions when it last looked different, and units at most that any of it went up or down since
        struct Noticed
        {
            int looks = 0; // From close by
            int looksFar = 0;
            std::int32_t since = 0;
            std::int32_t sinceFar = 0;
        };
        struct Slot
        {
            GroundPoint place{};
            std::shared_ptr<const Bed> pBed;
            std::shared_ptr<Tile> pTile; // Shared with Kept, so it's copied before it's changed
            int quiet = 0; // Rounds since anything moved
            int version = 0;
            int work = -1; // Which of mWork it has in this round
            int covers = -1; // Which of mCovers
            bool isDrying = false;
            std::uint32_t coverMark = 0; // Another for other covers
            std::uint32_t lastMark = 0;
            std::uint32_t coversSeen = 0; // How often what covers it changed
            std::int64_t moved = 0; // In this round
            Noticed noticed;
            std::int32_t washed = 0; // Units at most that water took from any of it or brought, since the last step
        };
        using Covers = std::array<std::int32_t, (std::size_t)TILE * TILE>;
        // What goes where in a round
        struct Work;

    public:
        // How all of it was, for putting back. It shares what hasn't changed since.
        class Kept
        {
        public:
            std::size_t getCount() const { return mSlots.size(); }
            // Bytes that another doesn't have already
            std::size_t countOthers(const Kept& other) const;

        private:
            friend class LooseSand;

            std::vector<Slot> mSlots;
            int mVersion = 0;
            int mSteps = 0;
        };
        Kept keep() const;
        void putBack(const Kept& kept);

        LooseSand();
        ~LooseSand();
        LooseSand(const LooseSand&) = delete;
        LooseSand& operator=(const LooseSand&) = delete;

    private:
        static constexpr double UNIT = 0.00001; // Metres
        static constexpr int LAYER = 10; // Units
        static constexpr int REACH = TILE + 2; // A tile with one point more on every side
        static constexpr std::int32_t OPEN = INT32_MAX; // Nothing's over it
        static constexpr int QUIET = 10; // Rounds until a tile rests
        static constexpr std::int32_t SHOWS = 50; // Units
        static constexpr std::int32_t SHOWS_FAR = 150;
        static constexpr int BROKEN_UP = 55; // Percent as firm as it was, for damp sand that's pushed about
        static constexpr int THIN_LAYER = 100; // LAYER units. What's no thicker sticks to what's under it.

        static GroundPoint findTile(GroundPoint point);
        static std::size_t findIn(GroundPoint point); // Its place in a tile
        std::size_t findInPlaces(GroundPoint tile) const;
        // Whether there may be a tile there, as those at the ground's edge can be too small
        [[nodiscard]] bool isInside(GroundPoint tile) const;
        [[nodiscard]] bool isFirm(GroundPoint point) const;
        [[nodiscard]] bool isAmongTiles(GroundPoint point) const;
        // In a tile that nothing else shares
        Grain& readGrain(GroundPoint point);
        std::int32_t readGroundHeight(GroundPoint point) const;
        std::int32_t readHeight(GroundPoint point) const;
        std::int32_t readCover(GroundPoint point) const;
        // Makes it, and those that share a square of the ground with it
        int openTile(GroundPoint tile);
        void addTile(GroundPoint tile);
        // Only touches that one, so many can go on at once. Whoever calls it raises mVersion after.
        Tile& change(Slot& slot) const;
        // It went up or down by so many units somewhere. True once that shows.
        [[nodiscard]] bool noteMoved(Slot& slot, std::int32_t units) const;
        // Some of it looks different all at once
        void noteChanged(Slot& slot) const;
        void indexAll();

        struct Load
        {
            std::int32_t amount = 0; // Units
            std::int32_t damp = 0;
        };
        static Load take(Grain& grain, std::int32_t amount);
        static void put(Grain& grain, Load load);
        Load takeFrom(GroundPoint point, std::int32_t amount);
        void putOn(GroundPoint point, Load load);
        Load washOver(GroundPoint from, GroundPoint to, std::int32_t amount);
        [[nodiscard]] bool hasRoom(GroundPoint point) const; // Under whatever is over it
        // How high what's open around a covered place would slide in to
        float findSlideIn(GroundPoint point) const;
        // Those beside it that are higher break up, so they slide in after what was there
        void loosenAround(GroundPoint point);
        // On that and those beside it
        void spread(GroundPoint point, Load load);
        static GroundPoint goTo(GroundPoint from, Vector2 way, float far);
        GroundPoint findLowest(GroundPoint from, Vector2 way) const;
        // Those beside its first row and column are drawn with it
        void openBeside(GroundPoint point);

        // In LooseSandSlides.cpp
        void slide();
        void gatherAround(const Slot& slot, Work& work) const;
        void giveAway(const Slot& slot, Work& work) const;
        // With how far it goes down to the lowest beside it
        void giveAwayAt(int point, std::int32_t most, const Slot& slot, Work& work) const;
        // How much of it goes each way, by how much it's over there
        using Ways = std::array<std::int32_t, 8>;
        static void share(int point, std::int32_t gives, const Ways& over, std::int64_t sum, Work& work, Grain left);
        void lookBeside(Work& work) const;
        void receive(Slot& slot) const;
        void receiveFrom(const Work& work, GroundPoint from, std::array<Load, (std::size_t)TILE * TILE>& arrived) const;
        // Finds or makes the tiles that something goes to, or that show a corner of what changed
        void findReached();
        void openEdges();
        void dry();

        const PaintedGround* mpGround = nullptr;
        SandSettings mSettings;
        float mCell = 1.0f / TILE;
        int mPerSquare = TILE; // Points in a square of the ground
        int mTogether = 1; // Tiles each way that come at a time, so that whole squares are covered
        std::vector<Slot> mTiles;
        std::vector<int> mPlaces; // Which tile is where, all over the ground, or -1
        int mFurthest = 0; // Tiles from the middle, for the above
        std::vector<std::unique_ptr<Work>> mWork;
        std::vector<std::unique_ptr<Covers>> mCovers;
        std::size_t mCoversUsed = 0;
        std::vector<int> mBusy;
        std::vector<int> mReached;
        std::array<std::int32_t, 256> mStill{}; // How much higher than the next point one can be before it slips, by how damp it is
        std::array<std::int32_t, 256> mSliding{}; // The same for one that's sliding
        std::int32_t mSoakedStill = 0; // And for both under water
        std::int32_t mSoakedSliding = 0;
        std::vector<Spots> mSoaked; // For each tile, or none
        int mVersion = 0;
        int mSteps = 0;
        double mMoved = 0.0;
        double mAdded = 0.0;
    };
}
