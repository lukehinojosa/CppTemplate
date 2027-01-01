#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include "engine/Math.h"

namespace engine
{
    // Which blocks of a WaterSurface something goes on in. All others are asleep: they stay as they are, and nobody works them out.
    class WaterTurns
    {
    public:
        // How long a block stays awake after the last time something stirred in it. What drifts along has started over by then.
        static constexpr float HOLDS = 2.2f; // Seconds

        // With so many blocks each way, all of them awake
        void start(int blocks);
        void wakeAll();
        void wake(int block);
        // Those around a place, in cells from the corner
        void wakeAround(Vector2 cell, float reach);
        void wakeEdges();
        // So much later. The blocks beside those that something stirs in are awake as well, for it to spread to.
        void pass(float seconds);

        std::span<const int> getAwake() const { return mAwake; }
        // Those that the last pass() put to sleep
        std::span<const int> getResting() const { return mResting; }
        [[nodiscard]] bool isAwake(int block) const { return mIsAwake[(std::size_t)block] != 0; }
        // For each block 1 when it's awake or 0, and then the numbers of those that are, as water_turns.hlsli reads them
        std::vector<int> list() const;
        // Another one when any others are awake
        int getVersion() const { return mVersion; }

    private:
        void gather();

        int mBlocks = 0; // Each way
        int mVersion = 0;
        std::vector<float> mLeft; // Seconds until each one may sleep
        std::vector<std::uint8_t> mIsAwake;
        std::vector<std::uint8_t> mWasAwake;
        std::vector<int> mAwake;
        std::vector<int> mResting;
    };
}
