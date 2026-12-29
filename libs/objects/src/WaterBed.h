#pragma once

#include <cstdint>
#include <vector>

#include <cyclone/shapeColumns.h>
#include <engine/WaterSurface.h>

namespace objects
{
    class Ground;
    class World;

    // What a Water lies on: the ground, with its loose sand, and whatever solid stands in it. Only what changed is sent.
    class WaterBed
    {
    public:
        // All of it, for starting. The water's middle is in the world, and without any ground it's so deep everywhere.
        std::vector<float> make(const World& world, const engine::WaterSettings& settings, engine::Vector3 middle, float depth);
        // Once a frame before the water moves on
        void follow(const World& world, engine::WaterSurface& water, float seconds);
        // Has everything looked at again
        void forget();
        void clear();
        // The one that's under its middle, or null
        const Ground* getGround() const { return mpGround; }

    private:
        struct Tile
        {
            engine::GroundPoint place{};
            int version = 0;
        };
        // Something solid that's near it
        struct Standing
        {
            const cyclone::Collider* pCollider = nullptr;
            cyclone::Matrix4 place{};
            cyclone::ShapeColumns columns{};
            engine::Vector3 middle{};
            float reach = 0.0f; // From there
            engine::GroundArea blocks = engine::GroundArea::nothing();
            float still = 0.0f; // Seconds since it moved
            float highest = 0.0f; // That it dams the water up to while it moves
            bool isSeen = true;
        };
        static constexpr float RESTS = 0.3f; // Seconds until something counts as standing still

        void lookAtGround(const World& world);
        void noteSand();
        void noteStanding(const World& world, const engine::WaterSurface* pWater, float seconds);
        void place(Standing& standing) const;
        void note(const engine::GroundArea& blocks);
        // In blocks, with whatever a ball touches
        engine::GroundArea findBlocks(engine::Vector3 middle, float reach) const;
        // The water around it, or very low when there's none
        float findLevel(const Standing& standing, const engine::WaterSurface& water) const;
        engine::Vector2 findPlace(int x, int z) const;
        void measure(engine::GroundPoint block, engine::WaterSurface::Block& heights) const;
        float measureGround(engine::Vector2 place) const;
        void addStanding(const Standing& standing, engine::GroundPoint block, engine::WaterSurface::Block& heights) const;

        engine::Vector3 mMiddle{};
        float mDepth = 2.0f;
        int mAcross = 0;
        float mCell = 0.0f;
        const Ground* mpGround = nullptr; // Looked for again each time
        engine::Vector3 mGroundPlace{};
        int mGroundVersion = -1;
        int mSandVersion = -1;
        std::vector<Tile> mTiles;
        std::vector<Standing> mStanding;
        std::vector<std::uint8_t> mOld; // A flag for each block
        std::size_t mNext = 0; // Where to go on, so that none waits for ever
        std::vector<engine::GroundPoint> mTurn; // Those that are sent now
        std::vector<engine::WaterSurface::Block> mHeights;
    };
}
