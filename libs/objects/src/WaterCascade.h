#pragma once

#include <cstdint>

#include <engine/WaterFall.h>
#include <engine/WaterNoise.h>

namespace engine
{
    class Lighting;
    struct View;
}

namespace objects
{
    class Water;

    // What a river does past the edge of a cliff: it falls, and stirs, splashes and foams in the water that it lands in
    class WaterCascade
    {
    public:
        // Once a frame, for a river that falls
        void step(const Water& river, Water* pOnto, float passed);
        void draw(const engine::View& view, const Water& river, const engine::Lighting& lighting);
        // Whether what falls is nearer to whoever looks than the river is
        [[nodiscard]] bool isInFront(const engine::View& view) const;
        void clear();
        // What's heard where it comes down
        engine::FallingNoise findNoise() const;

    private:
        // How the river leaves the edge by now, which changes with how much comes down it
        void follow(const Water& river, const Water* pOnto, float passed);
        void land(const Water& river, Water& onto, float passed);
        float pick();

        engine::WaterFall mFall;
        engine::WaterFall::Shape mShape;
        std::uint32_t mTurn = 1u;
        float mSinceStirred = 0.0f; // Seconds
        float mDrops = 0.0f; // That are still to be thrown up
        bool mIsNew = true;
    };
}
