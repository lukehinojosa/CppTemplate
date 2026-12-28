#pragma once

#include <array>
#include <deque>
#include <memory>
#include <span>
#include <vector>

#include <cyclone/meshCollider.h>
#include <engine/GroundMesh.h>
#include <engine/LooseSand.h>
#include <engine/Mesh.h>
#include <engine/SandBodies.h>
#include <engine/SandMap.h>

#include "SandTreads.h"

namespace objects
{
    class Solid;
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
        void step(float firmness, float dt);
        // Where tiles came or went since the last time, in squares
        engine::GroundArea takeChanged();

        // Before it's drawn, with whoever looks at it from where, in the ground's own space
        void makeMeshes(const engine::PaintedGround& ground, const engine::GroundLook& look, std::span<const engine::Vector3> eyes);
        // What the shader of the ground's surfaces needs, once that's done
        const engine::SandMap& getMap() const { return mMap; }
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
            std::uint32_t seen = 0; // The tile's version that the mesh is of, and what it's stood on is of
            int stood = -1;
            int every = 0; // Points, as from further off it has fewer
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
        };

        void matchShapes();
        void makeSmooth();
        void updateSmooth();
        void updateTiles();
        void shapeTile(std::size_t which);
        void addCollider(cyclone::MeshCollider& collider, engine::Vector3 middle);
        void putAt(cyclone::MeshCollider& collider, engine::Vector3 middle) const;
        void removeCollider(const cyclone::MeshCollider& collider);
        engine::GroundArea findSquares(engine::GroundPoint tile) const;
        // From its middle, along the ground
        engine::Vector3 findMiddle(const engine::GroundArea& area) const;
        static int chooseEvery(float away, int now);

        World& mWorld;
        Solid& mOwner;
        const engine::PaintedGround* mpGround = nullptr;
        engine::SandSettings mSettings;
        engine::LooseSand mSand;
        engine::SandBodies mBodies;
        engine::SandMap mMap;
        SandTreads mTreads;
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
    };
}
