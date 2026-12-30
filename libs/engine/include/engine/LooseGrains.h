#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <span>
#include <vector>

#include <cyclone/cyclone.h>

#include "LooseSand.h"
#include "Math.h"

namespace engine
{
    // Sand that's out of the ground, as single grains: held as a ball, flying, running down a rock or lying on one. It comes out of
    // LooseSand and goes back into it where it lands, and none is lost on the way. Places are in metres from the ground's middle.
    class LooseGrains
    {
    public:
        static constexpr float APART = 0.0063f; // Metres between those that lie on each other
        static constexpr std::size_t MOST = 24000; // Any more and the oldest that lie still go first
        static constexpr float MOST_AT_ONCE = 0.004f; // Cubic metres

        enum class State : std::uint8_t
        {
            HELD,
            FREE,
            LYING, // On something that isn't sand
            GONE, // Into the ground
        };

        struct Grain
        {
            Vector3 place{};
            Vector3 speed{}; // Metres a second, or where it belongs in the ball while it's held
            float waited = 0.0f; // Seconds that it has been still, or held
            std::uint16_t amount = 0; // Of LooseSand's smallest
            State state = State::FREE;
            std::uint8_t damp = 0;
            std::uint8_t look = 0; // A number of its own
            std::uint8_t handful = 0; // Which one, while it's held
        };

        struct Handful
        {
            Vector3 place{};
            float radius = 0.0f; // Metres
            float damp = 0.0f; // From 0 to 1
            float cubicMetres = 0.0f;
            int number = 0; // Never the same twice, and 0 for none
            float held = 0.0f; // Seconds
        };

        // What else is there. Colliders are in the world, as they always are.
        struct Around
        {
            std::span<const cyclone::Collider* const> colliders;
            Vector3 middle{}; // The ground's, in the world
            std::function<float(float x, float z)> findWater = nullptr; // How high it is there from the ground's middle, or far below it all
        };

        // Out of the ground around a place, as deep as it takes. Gives the handful's number, or 0 when there's no sand to take.
        int scoop(LooseSand& sand, Vector3 place, float cubicMetres);
        // Null once it was let go
        const Handful* findHandful(int number) const;
        void carry(int number, Vector3 place);
        void letGo(int number, Vector3 speed);
        // A handful's worth right there, out of nothing
        void drop(const LooseSand& sand, Vector3 place, float cubicMetres, Vector3 speed, float damp = 0.0f);
        void clear();

        void step(LooseSand& sand, const Around& around, float dt);

        std::span<const Grain> getGrains() const { return mGrains; }
        std::span<const Handful> getHandfuls() const { return mHandfuls; }
        std::size_t count(State state) const;
        double getCubicMetres(const LooseSand& sand) const; // In all of them
        // Goes up with each change of any
        int getVersion() const { return mVersion; }

        // What went into water in the last step
        struct Splash
        {
            Vector3 place{};
            Vector3 speed{};
            float cubicMetres = 0.0f;
        };
        const Splash& getSplash() const { return mSplash; }

        static constexpr float GATHERS = 0.22f; // Seconds until what's taken is a ball
        // How far out a ball reaches that way, next to a perfect one
        static float findLumps(Vector3 way);

        // For rewinding
        struct Kept
        {
            std::vector<Grain> grains;
            std::vector<Handful> handfuls;
        };
        Kept keep() const { return { mGrains, mHandfuls }; }
        void putBack(const Kept& kept);

    private:
        static constexpr std::size_t BLOCKS = (std::size_t)1 << 13u; // Two grains across each, in which those that touch are looked for
        static constexpr std::size_t PLACES = (std::size_t)1 << 16u; // For those that lie, far more than there can be
        static constexpr int WATER = 8; // Places each way that water is looked for at

        // Something solid close by
        struct Near
        {
            const cyclone::Collider* pCollider = nullptr;
            Vector3 middle{}; // In the world
            float reach = 0.0f;
            Vector3 speed{};
            Vector3 spin{};
        };
        struct Touch
        {
            Vector3 normal{};
            float depth = 0.0f; // How far it has to go out again
        };
        // One that's free, in the order of the blocks they're in, so that those beside each other are read together
        struct Beside
        {
            Vector3 place{};
            Vector3 moved{}; // In this part of the step
            std::int32_t which = 0;
        };
        // From the grains around one
        struct Shove
        {
            Vector3 aside{}; // Metres
            Vector3 rub{}; // Metres, back along with those it slides over
        };
        // By something that isn't the ground's sand
        enum class Held : std::uint8_t
        {
            NO,
            BARELY,
            WELL, // So it stays there on its own
        };
        struct Hit
        {
            int near = -1;
            Vector3 push{}; // Of its speed, that the thing got
        };

        struct Spot
        {
            GroundPoint point{};
            float deep = 0.0f; // Metres
        };
        // Deepest in the middle
        static std::vector<Spot> findBowl(const LooseSand& sand, Vector3 place, float cubicMetres);
        void gather(LooseSand& sand, std::span<const Spot> spots, const Handful& handful);
        void makeRoom(LooseSand& sand, std::size_t count);
        // In a ball a metre across each way from its middle, evenly spread and a bit lumpy
        static Vector3 findInBall(std::size_t which, std::size_t count);
        void hold(float dt);
        void lookAround(const Around& around, float dt);
        [[nodiscard]] bool isCalm(const LooseSand& sand) const;
        void lookForWater(const Around& around);
        float readWater(Vector3 place) const;

        void fall(float dt);
        // Both do some of mFree, on several threads at once
        void pushApart(int first, int end);
        void meet(int first, int end, const LooseSand& sand, float dt);

        void sort();
        Shove findShove(std::size_t which) const;
        void takeShove(std::size_t which, float dt);
        // One that lies there, now and then
        void check(std::size_t which, const LooseSand& sand);
        void wake(const LooseSand& sand);
        void noteSplash(const LooseSand& sand);

        // Each that lies has a cell to itself, so heaps are as large as what's in them
        struct Cell
        {
            int x = 0;
            int y = 0;
            int z = 0;
        };
        static Cell findCellOf(Vector3 place);
        [[nodiscard]] bool isTaken(Cell cell) const;
        // Whether something lies in one of the nine cells below
        [[nodiscard]] bool isOnOthers(Cell cell) const;
        void takeCell(Cell cell);
        void takeCells();
        // Has those that came to rest on others lie down or roll off them
        void stack(float dt);
        [[nodiscard]] bool roll(Grain& grain, Cell cell, std::uint32_t mixed) const;
        void meetSand(std::size_t which, const LooseSand& sand, float dt);
        void meetThings(std::size_t which, float dt);
        [[nodiscard]] static bool touches(const Near& near, Vector3 from, Vector3 to, Touch& touch);
        [[nodiscard]] static bool touchesConvex(const cyclone::ConvexCollider& convex, Vector3 from, Vector3 to, Touch& touch);
        // Out of what it's in, and held back by rubbing against that, which moves this fast itself. Gives how its speed changed.
        static Vector3 slide(Grain& grain, const Touch& touch, Vector3 moving);
        void rest(std::size_t which, float dt);
        // By how far it got, as what's wedged between others keeps falling and being pushed back
        [[nodiscard]] bool isStill(std::size_t which, float dt) const;
        // Lets one that's wedged above a gap down into it
        void sinkIn(std::size_t which, float dt);
        void settle(LooseSand& sand);
        void pushThings(const LooseSand& sand, float dt) const;

        std::vector<Grain> mGrains;
        std::vector<Handful> mHandfuls;
        int mLast = 0;
        int mVersion = 0;
        int mSteps = 0;
        int mSandVersion = -1; // After the last step

        // Only for a step
        std::vector<Vector3> mBefore;
        std::vector<std::int32_t> mFree; // Those that move
        std::vector<Shove> mShoves;
        std::vector<Hit> mHits;
        std::vector<Held> mTouching;
        std::vector<std::uint8_t> mWakes;
        std::vector<std::uint32_t> mTaken; // Cells by number, each at the first free place from where that says
        std::size_t mTakenCount = 0;
        std::vector<Near> mNear;
        std::vector<std::int32_t> mStarts; // Of each block in mSorted
        std::vector<Beside> mSorted;
        std::vector<float> mWater;
        Vector3 mMiddle{};
        Vector3 mLowest{};
        Vector3 mHighest{};
        Splash mSplash;
        bool mHasWater = false;
        bool mHasWoken = false; // Any that lay, in the last step
    };
}
