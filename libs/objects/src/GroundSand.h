#pragma once

#include <array>
#include <deque>
#include <memory>
#include <span>
#include <vector>

#include <cyclone/meshCollider.h>
#include <engine/GrainShapes.h>
#include <engine/GroundMesh.h>
#include <engine/LooseGrains.h>
#include <engine/LooseSand.h>
#include <engine/Mesh.h>
#include <engine/SandBodies.h>
#include <engine/SandMap.h>

#include "SandTreads.h"

namespace objects
{
    class Solid;
    class Water;
    class World;
    struct Drawing;

    // The loose sand of a Ground while it's played: what's stood on, what's seen of it, and how it was before
    class GroundSand
    {
    public:
        GroundSand(World& world, Solid& owner) : mWorld(world), mOwner(owner) {}
        ~GroundSand();
        GroundSand(const GroundSand&) = delete;
        GroundSand& operator=(const GroundSand&) = delete;

        // The ground has to stay where it is, and outlive this
        void lieOn(const engine::PaintedGround& ground, const engine::SandSettings& settings);
        void smoothen(const engine::GroundArea& area);
        engine::LooseSand& getSand() { return mSand; }
        const engine::LooseSand& getSand() const { return mSand; }

        // In the physics
        void putIn(engine::Vector3 place);
        void takeOut();
        // What moves pushes it, it slides, and what's stood on follows. Right before the physics.
        void step(float firmness, std::span<Water* const> waters, float dt);
        // What's in the air, in somebody's hands or on top of something
        engine::LooseGrains& getGrains() { return mGrains; }
        // Where tiles came or went since the last time, in squares
        engine::GroundArea takeChanged();

        // Before it's drawn, with whoever looks at it from where, in the ground's own space
        void makeMeshes(const engine::PaintedGround& ground, const engine::GroundLook& look, std::span<const engine::Vector3> eyes);
        void followGrains(const engine::Lighting& lighting, engine::Color color, std::span<const engine::Vector3> eyes);
        void drawGrains(const engine::Lighting& lighting, engine::Vector3 middle) { mGrainShapes.draw(lighting, middle); }
        // What the shader of the ground's surfaces needs, once that's done
        const engine::SandMap& getMap() const { return mMap; }
        engine::SandMap& getMap() { return mMap; }
        void draw(const Drawing& drawing, const engine::Matrix& place, const engine::Material& material) const;

        // For rewinding: a number for how it is now, and back to how it was at one, if that's still kept
        int keep();
        void goTo(int moment);

        SandTreads& getTreads() { return mTreads; }

    private:
        // One tile, in the same order as the sand has them
        struct Shape
        {
            engine::GroundPoint place{};
            engine::Mesh mesh{};
            engine::Box box{};
            std::unique_ptr<cyclone::MeshCollider> pCollider{};
            std::array<std::uint32_t, 2> seen{}; // How the tile looked from close by and further off when the mesh was made,
            std::array<int, 2> stood{ -1, -1 }; // and when what it's stood on was
            int every = 0; // Points, as from further off it has fewer
            int unneeded = 0; // Looks at it since it had to have this many
        };
        // Loose squares that nothing has touched yet, some of them at a time
        struct Smooth
        {
            engine::GroundArea area{};
            std::unique_ptr<cyclone::MeshCollider> pCollider{};
            bool isOld = true;
            bool isIn = false; // The physics, as there may be none left
        };
        struct Kept
        {
            int moment = 0;
            std::size_t bytes = 0; // That the one before doesn't have
            engine::LooseSand::Kept sand;
            engine::LooseGrains::Kept grains;
        };

        void stepGrains(std::span<Water* const> waters, float dt);
        void matchShapes();
        void makeSmooth();
        void updateSmooth();
        void updateTiles();
        // Where anything is that could touch the sand soon
        void findBusy();
        [[nodiscard]] bool isBusy(engine::GroundPoint tile) const;
        void shapeTile(std::size_t which);
        void addCollider(cyclone::MeshCollider& collider, engine::Vector3 middle);
        void putAt(cyclone::MeshCollider& collider, engine::Vector3 middle) const;
        void removeCollider(const cyclone::MeshCollider& collider);
        engine::GroundArea findSquares(engine::GroundPoint tile) const;
        // From its middle, along the ground
        engine::Vector3 findMiddle(const engine::GroundArea& area) const;
        static int chooseEvery(float away, Shape& shape);

        World& mWorld;
        Solid& mOwner;
        const engine::PaintedGround* mpGround = nullptr;
        engine::SandSettings mSettings;
        engine::LooseSand mSand;
        engine::SandBodies mBodies;
        engine::SandMap mMap;
        SandTreads mTreads;
        engine::LooseGrains mGrains;
        engine::GrainShapes mGrainShapes;
        std::vector<const cyclone::Collider*> mThings; // That grains fall on
        float mSplashed = 0.0f; // Cubic metres that the water hasn't been told of
        std::vector<Shape> mShapes;
        std::vector<Smooth> mSmooth;
        std::vector<std::size_t> mOld; // Tiles to be made again
        engine::GroundArea mChanged = engine::GroundArea::nothing();
        engine::Vector3 mPlace{};
        std::array<engine::Color, engine::GROUND_SURFACES> mColors{};
        bool mIsIn = false;
        float mWaited = 0.0f; // Seconds
        int mSteps = 0;

        std::deque<Kept> mMoments;
        std::size_t mMomentBytes = 0;
        int mMoment = 0;
        int mMomentVersion = -1; // The sand's then
        int mMomentGrains = -1;
        std::vector<engine::Vector3> mBusy; // From the ground's middle, with how far each reaches in place of its height
        int mFrames = 0;
    };
}
