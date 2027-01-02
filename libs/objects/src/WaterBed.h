#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include <cyclone/shapeColumns.h>
#include <engine/WaterSurface.h>

namespace objects
{
    class Ground;
    class Water;
    class WaterRiver;
    class World;

    // What a Water lies on: the ground, with its loose sand, and whatever solid stands in it. Only what changed is sent.
    class WaterBed
    {
    public:
        // All of it, for starting. The water's middle is in the world, and without any ground it's so deep everywhere.
        std::vector<float> make(const Water& water, const engine::WaterSettings& settings, engine::Vector3 middle);
        // Once a frame before the water moves on
        void follow(const Water& water, engine::WaterSurface& surface, float seconds);
        // Has everything looked at again
        void forget();
        void clear();
        // Whether the ground or a river that runs into it is another than when it was made
        [[nodiscard]] bool isOther(const Water& water) const;
        // The one that's under its middle, or null
        const Ground* getGround() const { return mpGround; }

        static constexpr float RESTS = 0.3f; // Seconds until something counts as standing still
        static constexpr float RISES = 0.8f; // And from then on until it's out of the water, where it's shallow
        // Something solid that's near it
        struct Standing
        {
            const cyclone::Collider* pCollider = nullptr;
            cyclone::Matrix4 place{}; // Where it was measured, and where it was when it last moved at all
            cyclone::Matrix4 last{};
            cyclone::ShapeColumns columns{};
            engine::Vector3 middle{};
            float reach = 0.0f; // From there
            engine::GroundArea blocks = engine::GroundArea::nothing();
            float still = 0.0f; // Seconds since it moved
            float highest = 0.0f; // That it holds the water back up to while it moves
            float wide = 1.0f;
            float rises = RISES; // Seconds that it takes to be as high as it is, once it rests
            float share = 1.0f; // Of the water that it holds back, as deep water goes around what moves
            bool isLow = true; // Close enough to the ground to hold up what flows there
            bool isSeen = true;
            bool isRaised = false; // Since the water was last told how high it is

            [[nodiscard]] bool isMoving() const { return still < RESTS; }
            // Not yet as high as it is, so that water runs off it rather than being thrown up
            [[nodiscard]] bool isRising() const { return still < RESTS + rises; }
        };
        std::span<const Standing> getStanding() const { return mStanding; }
        // How much of the way through is blocked at a place, from 0 to 1, by something that's so high above it there
        static float findBlocked(float gap);
        // How high the ground is at a place in the world, from the water's level and without what stands on it
        float measureGround(engine::Vector2 place) const;
        // How high a cell is by now, from there too, with what stands on it
        float getHeight(int x, int z) const { return mLow[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x]; }
        // The middle of a cell, in the world
        engine::Vector2 findPlace(int x, int z) const;

    private:
        struct Tile
        {
            engine::GroundPoint place{};
            int version = 0;
        };
        void lookAtGround(const Water& water);
        // The river it is, and those that run into it
        void lookAtRivers(const Water& water);
        static std::vector<int> listVersions(const Water& water);
        void keepRiversApart(engine::GroundPoint block, engine::WaterSurface::Block& heights) const;
        void noteSand();
        void noteStanding(const World& world, const engine::WaterSurface* pWater, float seconds);
        void place(Standing& standing) const;
        // How much of the water something that moves, or just did, holds back now
        void rise(Standing& standing, const engine::WaterSurface& water) const;
        void note(const engine::GroundArea& blocks);
        // In blocks, with whatever a ball touches
        engine::GroundArea findBlocks(engine::Vector3 middle, float reach) const;
        // The water around it, or very low when there's none
        float findLevel(const Standing& standing, const engine::WaterSurface& water) const;
        void measure(engine::GroundPoint block, engine::WaterSurface::Block& heights) const;
        // Whether nobody would notice these heights instead of those that are there
        [[nodiscard]] bool isAsItWas(engine::GroundPoint block, const engine::WaterSurface::Block& heights) const;
        void addStanding(const Standing& standing, engine::GroundPoint block, engine::WaterSurface::Block& heights) const;

        engine::Vector3 mMiddle{};
        float mDepth = 2.0f;
        int mAcross = 0;
        float mCell = 0.0f;
        const Ground* mpGround = nullptr; // Looked for again each time
        engine::Vector3 mGroundPlace{};
        int mGroundVersion = -1;
        int mSandVersion = -1;
        const WaterRiver* mpRiver = nullptr; // Looked for again each time, as those are
        std::vector<const WaterRiver*> mInflows;
        std::vector<int> mRiverVersions;
        std::vector<Tile> mTiles;
        std::vector<Standing> mStanding;
        std::vector<std::uint8_t> mOld; // A flag for each block
        int mLooks = 0; // At what stands in it
        std::size_t mNext = 0; // Where to go on, so that none waits for ever
        std::vector<engine::GroundPoint> mTurn; // Those that are sent now
        std::vector<engine::WaterSurface::Block> mHeights;
        std::vector<float> mLow; // Of each cell
    };
}
