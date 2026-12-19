#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace engine
{
    // Where clouds grow, for one layer of Clouds: a square of sky that repeats, where damp air rises, turns to cloud, dries
    // out and fades. Each place looks at the eight around it, as in the game of Life, so clouds gather and spread.
    class CloudMap
    {
    public:
        static constexpr int SIZE = 128; // The same number as in clouds.hlsli
        static constexpr std::size_t PLACES = (std::size_t)SIZE * SIZE;

        // Starts again, as if it had been going for a while
        void make(std::uint32_t seed, float cover);
        // Moves on by a step, which is about half a minute of weather
        void step(float cover);
        // Changes how much of it is cloud at once
        void setCover(float cover);

        // How much cloud each place has, part of the way from the last step to this one
        void write(std::span<std::uint8_t> bytes, std::size_t stride, float part) const;
        float getAt(float x, float y, float part) const; // In whole squares, which repeat
        [[nodiscard]] bool isMade() const { return !mDamp.empty(); }

    private:
        using Grid = std::vector<float>;
        float getChance();
        void addAround(const Grid& from); // Into mAround, from the eight places next to each
        void blow();
        void grow(float cover);
        float findLine(const Grid& wish, float cover); // Above it is cloud
        float getAmount(std::size_t place, float part) const;

        Grid mDamp;
        Grid mLift; // Air on its way up
        Grid mCloud;
        Grid mWish; // How much each place leans towards cloud
        std::array<Grid, 2> mShown; // That, smoothed, for the last step and this one
        std::array<float, 2> mLines{};
        Grid mAround;
        Grid mSpare;
        std::uint32_t mSeed = 1;
    };
}
