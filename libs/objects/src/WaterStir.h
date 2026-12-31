#pragma once

#include <vector>

#include <engine/WaterSurface.h>

#include "WaterBed.h"

namespace objects
{
    class Water;
    class WaterRiver;

    // What moves through water pushes it aside, and it closes again behind: so things that go in make rings, those that go along
    // leave a wake, and as much water is there afterwards
    class WaterStir
    {
    public:
        // Once a frame before the water moves on
        void step(const Water& water, const WaterBed& bed, engine::WaterSurface& surface, float seconds);
        void clear();

    private:
        // How much of each cell something takes up, in metres of depth
        struct Taken
        {
            engine::GroundArea cells = engine::GroundArea::nothing();
            std::vector<float> depths; // Row by row

            float read(int x, int z) const;
        };
        struct Mover
        {
            const cyclone::Collider* pCollider = nullptr;
            Taken taken{};
            bool isSeen = false;
        };

        // False when it's too large, or nowhere near the water
        [[nodiscard]] static bool measure(const Water& water, const WaterBed& bed, const WaterBed::Standing& standing, const engine::WaterSurface& surface, Taken& taken);
        // So that nothing has a sharp edge, which would only make ripples
        static void soften(Taken& taken);
        void note(const Taken& before, const Taken& after, const cyclone::RigidBody* pBody, const WaterBed& bed, float share);
        engine::WaterSurface::Stir* find(int cell);

        std::vector<Mover> mMovers;
        Taken mNow; // Kept so that nothing is allocated each time
        std::vector<engine::WaterSurface::Stir> mStirs;
        std::vector<int> mPlaces; // Which of those each cell has, or -1
        int mAcross = 0;
    };
}
