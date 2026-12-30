#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

#include "ComputeBuffer.h"
#include "ComputeShader.h"
#include "Math.h"
#include "PaintedGround.h"
#include "Quality.h"

namespace engine
{
    class WaterGrid;

    // How water lies and moves
    struct WaterSettings
    {
        float size = 48.0f; // Metres each way
        float detail = 0.0625f; // Metres between the places it's worked out at, or more where that would be too many
        bool isSea = true; // Its sides are open: waves come in by one and leave by the others. Otherwise they're walls.
        Vector2 way{ 0.0f, -1.0f }; // That waves go, one long
        float waveHeight = 0.25f; // Metres
        float wavePeriod = 7.0f; // Seconds between them
        bool soaksIn = true; // Dry ground drinks it, and holes below the level fill from beneath
        float foam = 1.0f; // How readily it foams where it runs into itself, or 0 for never
        WaterDetail fineness = WaterDetail::FULL; // Whatever it is, detail is only as fine as that can be
    };

    // Water that flows over ground of any shape, which can change under it. The graphics card works it out, one height for each
    // spot, so nothing hangs over, or the processor does so coarsely. Places are in metres from its middle, and heights from the still water's level. WaterSheet
    // draws it. The processor hears of it a few frames late.
    class WaterSurface
    {
    public:
        static constexpr int BLOCK = 16; // Cells each way that the ground is changed by
        static constexpr int LEAST_ACROSS = 128;
        static constexpr int MOST_ACROSS = 1024;
        static constexpr int LEAST_PLAIN = 64; // On the processor
        static constexpr int MOST_PLAIN = 160;
        static constexpr std::size_t MOST_BLOCKS = 64; // In a frame
        static constexpr float STEP = 1.0f / 120.0f; // Seconds at most
        static constexpr int MOST_STEPS = 4; // In a frame, as it may slow down rather than the game
        static constexpr std::size_t WAVES = 6;
        static constexpr std::size_t MOST_STIRS = 16384; // Cells in a frame

        using Block = std::array<float, (std::size_t)BLOCK * BLOCK>;

        WaterSurface();
        ~WaterSurface();
        WaterSurface(const WaterSurface&) = delete;
        WaterSurface& operator=(const WaterSurface&) = delete;

        // Anything but WaterDetail::PLAIN needs compute shaders
        [[nodiscard]] static bool isPossible() { return ComputeShader::isPossible(); }
        // Cells each way for some settings, in whole blocks
        static int countAcross(const WaterSettings& settings);
        static float findCell(const WaterSettings& settings);

        // With how high the ground is at each cell, row by row. It's still, and fills whatever lies below the level. False
        // when there's no room for it.
        [[nodiscard]] bool start(const WaterSettings& settings, std::span<const float> ground);
        void clear();
        [[nodiscard]] bool isStarted() const { return mAcross > 0; }
        // Others while it flows. Another size or detail takes a new start().
        void suit(const WaterSettings& settings);
        const WaterSettings& getSettings() const { return mSettings; }

        int getAcross() const { return mAcross; }
        float getCell() const { return mCell; }
        // The middle of a cell
        Vector2 findPlace(int x, int z) const;
        // Changes the ground from the next update on. At most MOST_BLOCKS of them until then.
        void setGround(GroundPoint block, const Block& heights);

        // Water onto a place, or away from it when it's less than none
        void pour(Vector2 place, float cubicMetres, float radius = 0.4f);
        // Has a spot foam that much, which is 1 for all of it
        void foam(Vector2 place, float amount, float radius);
        // A cell that something moves through: how much higher the water gets there, and how much of that thing's speed it takes on
        struct Stir
        {
            int at = 0; // Counted row by row
            float rises = 0.0f; // Metres
            Vector2 speed{}; // Metres a second
            float share = 0.0f; // From 0 to 1
        };
        // Each cell once at most until the next update, and what adds up to nothing leaves as much water as there was
        void stir(std::span<const Stir> stirs);
        // One large wave, which comes in from past the edge. Only in a sea.
        void sendWave(float height);
        // Once a frame while it flows, before it's drawn
        void update(float seconds);

        // What the processor knows of a spot
        struct Spot
        {
            float depth = 0.0f; // Metres
            float damp = 0.0f; // From 0 to 1, of the ground
            Vector2 flow{}; // Metres a second
            float foam = 0.0f; // How much of it is covered, from 0 to 1
        };
        // Another number each time there's news
        int getNews() const { return mNews; }
        Spot read(int x, int z) const;
        // Between the cells around it, or nothing outside
        Spot readAt(Vector2 place) const;
        // How high the sea's waves are above its level anywhere, also past where it flows
        float findSwell(Vector2 place) const;
        // The same from waves as in getWaves(), so far along their way
        static float findSwell(std::span<const Vector4> waves, const Vector4& bigWave, float along);
        // Whether there's any water in or close to a square of so many cells, by its lowest corner
        [[nodiscard]] bool isWet(GroundPoint corner, int side) const;

        // As it was, for putting back. Shared, as it's never changed.
        struct Kept
        {
            std::shared_ptr<const std::vector<std::uint32_t>> pTold;
            std::array<Vector4, WAVES> waves{};
            Vector4 bigWave{};

            std::size_t countBytes() const { return pTold != nullptr ? pTold->size() * sizeof(std::uint32_t) : 0; }
        };
        Kept keep() const { return { mpTold, mWaves, mBigWave }; }
        void putBack(const Kept& kept);

        // The processor's own, or null while the graphics card works it out. Then none of what follows is there.
        const WaterGrid* getGrid() const { return mpGrid.get(); }
        // For shaders that go by it, with water_values.hlsli
        void tell(ComputeShader& shader) const;
        const ComputeBuffer& getCells() const { return mCells[mNow]; }
        const ComputeBuffer& getBed() const { return mBed; }
        const ComputeBuffer& getWet() const { return mWet; }
        // How far the water at each cell has come since two moments. They take turns to start over, and this is how often they
        // have, the second one half a turn after the first.
        const ComputeBuffer& getDrift() const { return mDrift[mDriftNow]; }
        float getTurn() const { return mTurn; }
        static constexpr float TURN = 2.0f; // Seconds
        // At once, which holds up the game. For tests: how deep it is, and its speeds through the sides towards +x and +z.
        struct Cell
        {
            float depth = 0.0f;
            float u = 0.0f;
            float w = 0.0f;
            float foam = 0.0f;
        };
        [[nodiscard]] bool readAll(std::span<Cell> cells);

        // How high each of the sea's waves is, how many turns a metre has, where it is now, and how fast that goes on
        std::span<const Vector4> getWaves() const { return mWaves; }
        const Vector4& getBigWave() const { return mBigWave; }
        // What its limits are, for waves and speeds
        float getMostSpeed() const { return 0.5f * mCell / mStep; }
        float getMostDepth() const;

    private:
        struct Pour
        {
            Vector2 place{};
            float radius = 0.4f;
            float depth = 0.0f; // In its middle
        };

        struct Foamed
        {
            Vector2 place{};
            float radius = 0.4f;
            float amount = 1.0f;
        };

        [[nodiscard]] bool load();
        [[nodiscard]] bool makeRoom(std::size_t cells);
        void arrangeWaves();
        // How deep the sea is where its waves come in
        float findSeaDepth(std::span<const float> ground) const;
        void sendGround();
        // The same as with the shaders, but by the processor
        void startGrid(std::span<const float> ground);
        void updateGrid(float seconds);
        void stepGrid(float seconds);
        void changeGrid();
        void sendStirs();
        void step(float seconds);
        void moveWaves(float seconds);
        void drift(float seconds);
        // Runs one that makes the cells anew from what they are
        void turnCells(ComputeShader& shader);
        void hear();
        std::size_t countCells() const { return (std::size_t)mAcross * (std::size_t)mAcross; }

        WaterSettings mSettings;
        std::unique_ptr<WaterGrid> mpGrid;
        float mStep = STEP; // Seconds at most
        int mAcross = 0;
        float mCell = 0.0625f;
        ComputeShader mCarry;
        ComputeShader mFill;
        ComputeShader mPush;
        ComputeShader mPlace;
        ComputeShader mStart;
        ComputeShader mSoak;
        ComputeShader mFollow;
        ComputeShader mStir;
        std::array<ComputeBuffer, 2> mCells;
        std::size_t mNow = 0;
        ComputeBuffer mBed;
        ComputeBuffer mWet;
        std::array<ComputeBuffer, 2> mDrift;
        std::size_t mDriftNow = 0;
        float mTurn = 0.0f;
        bool mIsDriftNew = true;
        ComputeBuffer mTold;
        ComputeBuffer mSquares;
        ComputeBuffer mCorners;
        ComputeBuffer mStirring;
        std::vector<Block> mNewBlocks;
        std::vector<int> mNewCorners;
        std::vector<Pour> mPours;
        std::vector<Stir> mStirs;
        std::vector<Foamed> mFoamed;
        std::array<Vector4, WAVES> mWaves{};
        Vector4 mBigWave{};
        float mSeaDepth = 2.0f;
        float mSeconds = STEP;
        float mSinceAsked = 0.0f;
        std::shared_ptr<std::vector<std::uint32_t>> mpTold;
        std::vector<std::uint8_t> mWetBlocks;
        int mNews = 0;
        float mSinceTold = 0.0f; // Seconds since the grid's last news
        bool mIsLate = false; // It was put back, so what's on its way is of another time
    };
}
