#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <vector>

#include <engine/PaintedGround.h>
#include <engine/WaterSurface.h>

#include "objects/Id.h"

namespace objects
{
    class Water;
    class WaterBed;

    // What the ground does with a Water that comes over it. Where it began under that, it has drunk all it can. Where it began
    // dry it goes on drinking, as fast as it's painted to. And where other water lies, what gets there goes over into that.
    class WaterSoil
    {
    public:
        // The hollow around the middle of a pond, up to its level or to where it would run over. Heights are from that level.
        struct Pond
        {
            std::vector<std::uint8_t> isIn{}; // 1 for each cell of it
            float bottom = 0.0f;
            float level = 0.0f;
        };
        static Pond findPond(std::span<const float> ground, int across);
        // Full to so much of its depth
        static std::vector<engine::WaterSurface::Cell> fillPond(const Pond& pond, std::span<const float> ground, float full);
        // For starting, after its bed was made. Without cells it begins wherever the ground is below its level. The last are those
        // of a pond's hollow, which are its own even while there's nothing in them.
        std::vector<engine::WaterSurface::Soil> make(const Water& water, const WaterBed& bed, std::span<const float> ground, std::span<const engine::WaterSurface::Cell> cells, std::span<const std::uint8_t> isIn = {});
        // Once a frame: sends what changed, as when other water began to flow
        void follow(const Water& water, const WaterBed& bed, engine::WaterSurface& surface);
        // And what got to where other water lies goes into that
        void pass(const Water& water, const WaterBed& bed, float passed);
        // Forgets what was on its way
        void clear();

        // Whether a place in the world is its own, where it began or could have
        [[nodiscard]] bool isOwn(const WaterBed& bed, engine::Vector2 place) const;
        // How much higher it stands than its level by now, on average
        float findSurplus(const WaterBed& bed, const engine::WaterSurface& surface) const;
        // Another number for each one that was made
        int getVersion() const { return mVersion; }

        static constexpr float PASSES = 4.0f; // How much of what's in another's place goes there, a second

    private:
        enum class Kind : std::uint8_t
        {
            FULL,
            EMPTY, // Its own hollow, which began dry
            DRINKS,
            PASSES
        };
        // Other water that some may go into
        struct Other
        {
            Id id{};
            int version = 0;

            friend bool operator==(const Other&, const Other&) = default;
        };
        // What all of it depends on
        struct Asked
        {
            const void* pGround = nullptr;
            int groundVersion = -1;
            std::array<float, engine::GROUND_SURFACES> soaks{};
            float calms = 0.0f;
            std::vector<Other> others{};

            friend bool operator==(const Asked&, const Asked&) = default;
        };
        // What has got to another's place in one block, and is on its way
        struct Passing
        {
            engine::GroundPoint block{};
            Id into{};
            float amount = 0.0f; // Cubic metres
            engine::Vector2 place{}; // Where most of it is, in the world
        };

        // How high water can stand around a cell before it's over the lowest edge, up to its level
        static float findBrim(std::span<const float> ground, int across, int from);
        static Asked ask(const Water& water, const WaterBed& bed);
        void measure(const Water& water, const WaterBed& bed, engine::GroundPoint block, engine::WaterSurface::SoilBlock& soil);
        // Which other water a place belongs to, among those that are near, or none
        static Id findOwner(std::span<const Water* const> near, engine::Vector3 ground);
        void listPassing();
        // Adds what's there now to what's on its way
        void gather(const engine::WaterSurface& surface, const WaterBed& bed, Passing& passing, float passed) const;

        Asked mAsked;
        int mAcross = 0;
        std::vector<Kind> mKinds; // Of each cell
        std::vector<Id> mInto; // Of each block
        std::vector<std::uint8_t> mOld; // A flag for each block
        std::vector<Passing> mPassing;
        std::vector<engine::WaterSurface::SoilBlock> mSoil; // Those that are sent now
        int mVersion = 0;
    };
}
