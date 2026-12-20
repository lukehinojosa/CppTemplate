#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "CloudFronts.h"
#include "engine/Math.h"

namespace engine
{
    // Where clouds grow, for one layer of Clouds: a square of sky that repeats, where damp air rises, turns to cloud, dries
    // out and fades. Each place looks at the eight around it, as in the game of Life, so clouds gather and spread.
    class CloudMap
    {
    public:
        static constexpr int SIZE = 128; // The same number as in clouds.hlsli
        static constexpr std::size_t PLACES = (std::size_t)SIZE * SIZE;

        // How much of it is cloud on average, and how far larger weather takes it from that, from 0 for not at all
        struct Cover
        {
            float amount = 0.0f;
            float patches = 0.0f;
            [[nodiscard]] bool operator==(const Cover& other) const = default;
        };

        // Starts again, as if it had been going for a while
        void make(std::uint32_t seed, const Cover& cover);
        // Moves on by a step, which is about half a minute of weather
        void step(const Cover& cover);
        // Changes how much of it is cloud at once
        void setCover(const Cover& cover);

        // How much cloud each place has, part of the way from the last step to this one. Between 0 and 1 it's somewhere
        // in between, and beyond those it's how far it is from changing, for larger weather to add getPush() times itself to.
        void write(std::span<std::uint16_t> halves, std::size_t stride, float part) const;
        float getAt(float x, float y, float part) const; // In whole squares, which repeat
        // What places have on average, and how far from it nearly all of them are
        Vector2 measure(float part) const;
        float getPush() const { return mPush; }
        static constexpr float LEAST = -4.0f; // What's written starts from here, and is never less
        [[nodiscard]] bool isMade() const { return !mDamp.empty(); }

    private:
        using Grid = std::vector<float>;
        float getChance();
        void addAround(const Grid& from); // Into mAround, from the eight places next to each
        void blow();
        void grow(float cover);
        // Above it is cloud, once each place has been pushed by some weather or other
        float findLine(const Grid& wish, float cover, float push);
        float getAmount(std::size_t place, float part) const;

        Grid mDamp;
        Grid mLift; // Air on its way up
        Grid mCloud;
        Grid mWish; // How much each place leans towards cloud
        std::array<Grid, 2> mShown; // That, smoothed, for the last step and this one
        std::array<float, 2> mLines{};
        Grid mWeathers; // Larger weather, from all over
        float mPush = 0.0f;
        Grid mAround;
        Grid mSpare;
        std::uint32_t mSeed = 1;
    };
}
