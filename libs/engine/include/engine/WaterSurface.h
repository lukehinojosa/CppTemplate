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
    class WaterTurns;

    // How water lies and moves
    struct WaterSettings
    {
        float size = 48.0f; // Metres each way
        float detail = 0.0625f; // Metres between the places it's worked out at, or more where that would be too many
        bool isSea = true; // Its sides are open: waves come in by one and leave by the others. Otherwise they're walls.
        Vector2 way{ 0.0f, -1.0f }; // That waves go, one long
        float waveHeight = 0.25f; // Metres
        float wavePeriod = 7.0f; // Seconds between them
        bool soaksIn = true; // Ground drinks it, as fast as start() was told, and holes lower than a sea fill from beneath
        bool keepsLevel = false; // Ground a little above the level is always damp, as beside a sea
        float foam = 1.0f; // How readily it foams where it runs into itself, or 0 for never
        float roughness = 0.02f; // Of the ground, after Manning. Stones hold water back more than sand does.
        float highest = 3.0f; // Metres above the level that it gets, for skipping what's out of sight
        WaterDetail fineness = WaterDetail::FULL; // Whatever it is, detail is only as fine as that can be
    };

    // Water that flows over ground of any shape, which can change under it. The graphics card works it out, one height for each
    // spot, so nothing hangs over, or the processor does so coarsely. Places are in metres from its middle, and heights from the still water's level. WaterSheet
    // draws it. The processor hears of it a few frames late. Where nothing has moved for a while it falls asleep, and costs nothing
    // until something stirs it.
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

        // What the ground does with the water on it
        struct Soil
        {
            float drinks = 0.0f; // Metres a second, or less than 0 where it's another water's and goes there: that share of it a second
            float calms = 0.0f; // From 0 to 1, how much less of that where the water is fast

            friend bool operator==(const Soil&, const Soil&) = default;
        };
        using SoilBlock = std::array<Soil, (std::size_t)BLOCK * BLOCK>;

        WaterSurface();
        ~WaterSurface();
        WaterSurface(const WaterSurface&) = delete;
        WaterSurface& operator=(const WaterSurface&) = delete;

        // Anything but WaterDetail::PLAIN needs compute shaders
        [[nodiscard]] static bool isPossible() { return ComputeShader::isPossible(); }
        // Cells each way for some settings, in whole blocks
        static int countAcross(const WaterSettings& settings);
        static float findCell(const WaterSettings& settings);

        // What's in a cell: how deep it is, and its speeds through the sides towards +x and +z
        struct Cell
        {
            float depth = 0.0f;
            float u = 0.0f;
            float w = 0.0f;
            float foam = 0.0f;
        };
        // With how high the ground is at each cell, row by row. It begins as those cells say, or with none it's still, and
        // fills whatever lies below the level. Without any soil the ground drinks nothing. False when there's no room for it.
        [[nodiscard]] bool start(const WaterSettings& settings, std::span<const float> ground, std::span<const Cell> cells = {}, std::span<const Soil> soil = {});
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
        void setSoil(GroundPoint block, const SoilBlock& soil);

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
        // Where water keeps coming out of the ground, or goes into it when its flow is less than none
        struct Spring
        {
            Vector2 place{};
            float radius = 1.0f;
            float flow = 0.0f; // Cubic metres a second, or 0 for none
        };
        static constexpr std::size_t MOST_SPRINGS = 8;
        void setSprings(std::vector<Spring> springs);
        // All of it below the level gets so much deeper in a second, or less so
        void even(float metresASecond) { mEvens = metresASecond; }
        // Where it's always so high, whatever flows in, as it runs into other water or off the ground there
        struct Mouth
        {
            Vector2 place{};
            float radius = 0.0f; // Or 0 for none
            float level = 0.0f;
            Vector2 way{ 1.0f, 0.0f }; // That it comes from behind
            float half = 0.0f; // Of how wide it is there, where it fades into other water, or 0 for none
            float speed = 0.0f; // Metres a second that it leaves with
            // Where it goes over the edge of a cliff, how many metres past that it's seen for or 0 for no cliff, and how
            // many it goes on for. Its places further beside that, or past it, are other parts of it.
            Vector2 lip{};
            float seen = 0.0f;
            float reach = 0.0f;
        };
        void setMouth(const Mouth& mouth) { mMouth = mouth; }
        const Mouth& getMouth() const { return mMouth; }
        // How much of a place that is, from 0 to 1
        float findMouth(Vector2 place) const;
        // How far into the other water it is ahead of that, from 0 to 1
        float findAhead(Vector2 place) const;
        // And how much it has faded into the other water, which is also beside it
        float findFaded(Vector2 place) const;
        // Other water that runs in somewhere and has this go along with it
        struct Current
        {
            Vector2 place{};
            float radius = 1.0f;
            Vector2 speed{}; // Metres a second
            Vector2 way{ 1.0f, 0.0f };
            float half = 0.0f; // As for the mouth that it comes from
        };
        static constexpr std::size_t MOST_CURRENTS = 4;
        void setCurrents(std::vector<Current> currents);
        // How much of a place is seen of those instead, from 0 to 1
        float findCovered(Vector2 place) const;
        // Where and how wide, with how much of their speed a step takes on, and then those speeds
        void listCurrents(float seconds, std::span<Vector4> places, std::span<Vector4> speeds) const;
        // Straight pieces of riverbeds past the edges of a sea, which goes under those rather than through them
        struct Bed
        {
            Vector2 from{};
            Vector2 to{};
            float half = 1.0f; // Metres from its middle that it goes
        };
        static constexpr std::size_t MOST_BEDS = 8;
        void setBeds(std::vector<Bed> beds);
        const std::vector<Bed>& getBeds() const { return mBeds; }
        // How far under it goes there, in metres, where places it's known at are so far apart
        float findUnder(Vector2 place, float apart) const;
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
        // The same from waves as in getWaves()
        static float findSwell(std::span<const Vector4, WAVES> waves, const Vector4& bigWave, Vector2 way, Vector2 place);
        // How far aside one of its waves goes for every metre ahead, so that no crest is straight or endless
        static float getSlant(std::size_t wave);
        // How far back a big wave is so many metres aside, and how high next to its highest
        static Vector2 bendBigWave(float aside);
        // Whether there's any water in or close to a square of so many cells, by its lowest corner
        [[nodiscard]] bool isWet(GroundPoint corner, int side) const;
        // Whether nothing goes on in any of it, and how much of it something does in, from 0 to 1
        [[nodiscard]] bool isAsleep() const;
        float findAwake() const;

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
        // Runs one of those for each cell that something goes on in, or for every one
        void run(ComputeShader& shader, bool isForAll = false) const;
        // Which blocks those are in. Another number each time they're others.
        const WaterTurns& getTurns() const { return *mpTurns; }
        int getTurnsVersion() const;
        const ComputeBuffer& getCells() const { return mCells[mNow]; }
        const ComputeBuffer& getBed() const { return mBed; }
        const ComputeBuffer& getWet() const { return mWet; }
        // How far the water at each cell has come since two moments. They take turns to start over, and this is how often they
        // have, the second one half a turn after the first.
        const ComputeBuffer& getDrift() const { return mDrift[mDriftNow]; }
        float getTurn() const { return mTurn; }
        static constexpr float TURN = 2.0f; // Seconds
        // At once, which holds up the game. For tests.
        [[nodiscard]] bool readAll(std::span<Cell> cells);

        // How high each of the sea's waves is, how many turns a metre has, where it is now, and how fast that goes on
        std::span<const Vector4, WAVES> getWaves() const { return mWaves; }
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
        // Waves can't get higher than so much of how deep the sea is
        float limitHeight(float height, float most) const;
        // How deep the sea is where its waves come in
        float findSeaDepth(std::span<const float> ground) const;
        void sendGround();
        // Squares of so many numbers for each cell to where they belong
        // A film of water, off ground that's about to jump up to these heights
        void moveAside(std::span<const float> heights);
        void place(const ComputeBuffer& onto, std::span<const float> squares, std::span<const int> corners, int numbers);
        // The same as with the shaders, but by the processor
        void startGrid(std::span<const float> ground, std::span<const Cell> cells, std::span<const Soil> soil);
        // What the processor knows, right from the start
        void tellStart(std::span<const float> ground, std::span<const Cell> cells);
        // Every place where water comes in or goes in this step, with the springs as the last
        std::vector<Vector4> listPours(float seconds) const;
        // How long it goes on for in a frame, in how many steps. Frames take now shorter and now longer, but steps that did would set
        // small ripples swinging ever higher, so they only follow slowly and make up for it later.
        struct Pace
        {
            int steps = 0;
            float step = 0.0f; // Seconds
        };
        Pace findPace(float seconds);
        void updateGrid(float seconds);
        void stepGrid(float seconds);
        void changeGrid();
        void sendStirs();
        void step(float seconds);
        void moveWaves(float seconds);
        void drift(float seconds);
        // Runs one that makes the cells anew from what they are
        void turnCells(ComputeShader& shader);
        // Finds out what goes on in some blocks, from what the processor knows
        void hear(std::span<const int> blocks, std::span<const std::uint32_t> fresh);
        void hearAll();
        void takeNews();
        // Wakes every place that something is done to, and lets others fall asleep
        void chooseTurns(float seconds);
        void wakeSources();
        void sendTurns();
        void rest();
        std::size_t countCells() const { return (std::size_t)mAcross * (std::size_t)mAcross; }

        WaterSettings mSettings;
        std::unique_ptr<WaterGrid> mpGrid;
        float mStep = STEP; // Seconds at most
        float mFrame = 0.0f; // Seconds that frames take by now, or 0 before the first
        float mOwed = 0.0f; // Seconds that it still has to go on by
        int mSteps = 0; // In the last frame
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
        ComputeShader mRest;
        ComputeShader mAside;
        std::array<ComputeBuffer, 2> mCells;
        std::size_t mNow = 0;
        ComputeBuffer mBed;
        ComputeBuffer mSoil; // Two numbers for each cell
        ComputeBuffer mWet;
        std::array<ComputeBuffer, 2> mDrift;
        std::size_t mDriftNow = 0;
        float mTurn = 0.0f;
        bool mIsDriftNew = true;
        ComputeBuffer mTold;
        ComputeBuffer mSquares;
        ComputeBuffer mCorners;
        ComputeBuffer mTallies; // Of water that moves aside
        ComputeBuffer mStirring;
        std::unique_ptr<WaterTurns> mpTurns;
        ComputeBuffer mTurns;
        ComputeBuffer mAllTurns;
        ComputeBuffer mResting;
        int mSentTurns = 0; // Their version
        std::vector<int> mAsked; // Blocks whose news is on its way
        std::vector<std::uint32_t> mHeard;
        std::vector<std::uint8_t> mIsRestless; // For each of the blocks heard of
        std::vector<Block> mNewBlocks;
        std::vector<int> mNewCorners;
        std::vector<SoilBlock> mNewSoil;
        std::vector<int> mNewSoilCorners;
        std::vector<Pour> mPours;
        std::vector<Stir> mStirs;
        std::vector<Foamed> mFoamed;
        std::vector<Spring> mSprings;
        float mEvens = 0.0f;
        Mouth mMouth;
        std::vector<Current> mCurrents;
        std::vector<Bed> mBeds;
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
