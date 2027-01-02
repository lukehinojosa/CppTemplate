#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <vector>

#include "engine/WaterSurface.h"

namespace engine
{
    // The water of a WaterSurface on the processor, for wherever there are no compute shaders. It does the same as those, but one
    // row after the other, so it has to be coarser.
    class WaterGrid
    {
    public:
        // As in water_values.hlsli
        struct Rules
        {
            int across = 0;
            float cell = 0.25f;
            float mostSpeed = 1.0f;
            float mostDepth = 1.0f;
            Vector2 way{};
            bool isSea = false;
            bool seeps = false; // Ground a little above the level is always damp
            bool keepsLevel = false; // What the ground drinks is made up for
            float seconds = 0.0f;
            std::array<Vector4, WaterSurface::WAVES> waves{};
            Vector4 bigWave{};
            Vector4 mouth{};
            Vector2 mouthSpeed{}; // That it leaves with
            Vector2 mouthWay{}; // That it goes there, or none where it doesn't run into other water
        };
        // What's done to it in a step, as in water_fill.comp.hlsl and water_push.comp.hlsl
        struct Changes
        {
            std::span<const Vector4> pours{};
            std::span<const Vector4> foams{};
            std::span<const Vector4> currents{}; // As WaterSurface::listCurrents() has them
            std::span<const Vector4> currentSpeeds{};
            float soaks = 0.0f; // How much of what the ground would drink it does
            float evens = 0.0f;
            float rises = 0.0f;
            float roughness = 0.0f;
            float foaming = 0.0f;
        };

        void start(const Rules& rules, std::span<const float> ground, std::span<const WaterSurface::Soil> soil);
        void setGround(GroundPoint block, const WaterSurface::Block& heights);
        // A film of water, off ground that's about to jump up to these heights
        void moveAside(GroundPoint block, const WaterSurface::Block& heights);
        void setSoil(GroundPoint block, const WaterSurface::SoilBlock& soil);
        void stir(std::span<const WaterSurface::Stir> stirs, const Rules& rules);
        // Which blocks something goes on in. No other changes from here on.
        void setTurns(std::span<const int> awake);
        // Puts some to sleep, still
        void rest(std::span<const int> resting);
        void step(const Rules& rules, const Changes& changes);
        // How damp the ground gets
        void soak(const Rules& rules);
        // Has what's on it go along
        void drift(const Rules& rules, bool startsFirst, bool startsSecond);
        // As water_wet.comp.hlsl tells the processor
        void tell(const Rules& rules, const Changes& changes, std::span<std::uint32_t> told) const;
        void putBack(std::span<const WaterSurface::Cell> cells, std::span<const Vector2> wet);
        void readAll(std::span<WaterSurface::Cell> cells) const;

        // For drawing it. Those outside are as at the edge.
        float getGround(int x, int z) const { return mGround[find(x, z)]; }
        float getDepth(int x, int z) const { return mDepth[find(x, z)]; }
        float getFoam(int x, int z) const { return mFoam[find(x, z)]; }
        Vector2 getSpeed(int x, int z) const { return { mAcrossSpeed[find(x, z)], mDownSpeed[find(x, z)] }; }
        // How damp the ground is there, and how much of a film lies on it
        Vector2 getWet(int x, int z) const { return mWet[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x]; }
        Vector4 getDrift(int x, int z) const { return mDrift[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x]; }

    private:
        static constexpr int EDGE = 2; // Cells around it, so that nobody has to ask whether there are any
        using Cells = std::vector<float>;

        std::size_t find(int x, int z) const { return (std::size_t)(z + EDGE) * (std::size_t)mWide + (std::size_t)(x + EDGE); }
        // Past the edges it's as at them, but for speeds through the outermost sides
        void widen(Cells& cells) const;
        void closeAcross(Cells& cells) const;
        void closeDown(Cells& cells) const;
        void closeAll();
        // Cells in a row that are awake, or in every row of a block
        struct Stretch
        {
            int first = 0;
            int end = 0;
            int z = 0;
        };
        template<typename Work> void eachRow(const Work& work) const;
        template<typename Work> void eachStretch(const Work& work) const;
        [[nodiscard]] bool isAwake(int x, int z) const;
        // Nothing goes through to water that's asleep, or it would be lost there
        [[nodiscard]] bool isShut(int x, int z, int right, int down) const;
        [[nodiscard]] bool isGoing(const Rules& rules, const Changes& changes, std::size_t cell, std::size_t at) const;
        // Whether it's higher or lower than water beside it that's asleep
        [[nodiscard]] bool isLeaning(int x, int z) const;

        float leaveBy(const Rules& rules, int x, int z, Vector2 outwards) const;
        // What goes through each side
        void findFlows(const Rules& rules);
        void carry(const Rules& rules);
        void carryRow(const Rules& rules, Stretch on);
        void fill(const Rules& rules, const Changes& changes);
        void fillRow(const Rules& rules, const Changes& changes, Stretch on);
        // Where it's always as high
        void holdRow(const Rules& rules, Stretch on);
        void soakRow(const Rules& rules, const Changes& changes, Stretch on);
        void pourRow(const Rules& rules, const Changes& changes, Stretch on);
        void push(const Rules& rules, const Changes& changes);
        // How much water that turns on the spot at a corner is held back by what's around it
        float eddy(const Rules& rules, int x, int z) const;
        // How much water that runs into itself pushes back, or breaking waves went jagged
        float squeeze(const Rules& rules, int x, int z) const;
        void pushRow(const Rules& rules, const Changes& changes, Stretch on);
        float foam(const Rules& rules, float foaming, std::size_t at) const;

        int mAcross = 0;
        int mWide = 0; // With what's around it
        Cells mGround;
        Cells mDepth;
        Cells mAcrossSpeed; // Through the side of a cell towards +x
        Cells mDownSpeed; // And towards +z
        Cells mFoam;
        Cells mAcrossFlow;
        Cells mDownFlow;
        Cells mShare; // Of what would leave a cell that can
        Cells mNextAcross;
        Cells mNextDown;
        Cells mNextFoam;
        std::vector<WaterSurface::Soil> mSoil;
        std::vector<Vector2> mWet; // How damp, and how much of a film there is
        std::vector<Vector4> mDrift;
        std::vector<Vector4> mNextDrift;
        std::vector<std::uint8_t> mIsChanging; // Whether how damp it is does
        std::vector<std::uint8_t> mIsAwake; // For each block
        std::vector<Stretch> mStretches;
    };
}
