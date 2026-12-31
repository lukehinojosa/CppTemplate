#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include <core/Data.h>

#include "Math.h"

namespace engine
{
    // What ground can be painted with, the same ones as GroundPictures has
    enum class GroundSurface
    {
        GRASS, // What there is where nothing else is painted
        SOIL,
        ROCK,
        SAND,
        SNOW
    };
    constexpr std::size_t GROUND_SURFACES = 5;

    // One of the places ground is shaped and painted at, counted from its middle
    struct GroundPoint
    {
        int x = 0;
        int z = 0;

        friend bool operator==(const GroundPoint&, const GroundPoint&) = default;
    };

    // Between two of them, with both in it
    struct GroundArea
    {
        GroundPoint lowest{};
        GroundPoint highest{};

        [[nodiscard]] bool isEmpty() const { return highest.x < lowest.x || highest.z < lowest.z; }
        [[nodiscard]] bool has(GroundPoint point) const { return point.x >= lowest.x && point.x <= highest.x && point.z >= lowest.z && point.z <= highest.z; }
        [[nodiscard]] bool touches(const GroundArea& other) const { return other.lowest.x <= highest.x && other.highest.x >= lowest.x && other.lowest.z <= highest.z && other.highest.z >= lowest.z; }
        // Around both, where either may be empty
        [[nodiscard]] GroundArea join(const GroundArea& other) const;
        [[nodiscard]] GroundArea grow(int by) const { return { { lowest.x - by, lowest.z - by }, { highest.x + by, highest.z + by } }; }

        static constexpr GroundArea nothing() { return { { 1, 1 }, { 0, 0 } }; }
        friend bool operator==(const GroundArea&, const GroundArea&) = default;
    };

    // A square of ground that was shaped and painted by hand: how high each place is, which surfaces it has, and how long grass
    // grows there. It's written in small squares that each have a name, so that two people can work on different places of it
    // and both be right.
    class PaintedGround
    {
    public:
        static constexpr int LEAST_ACROSS = 8; // Squares between points
        static constexpr int MOST_ACROSS = 512;
        static constexpr int MOST_GRASS = 150; // Centimetres
        static constexpr float FURTHEST = 2000.0f; // Metres up or down
        using Shares = std::array<float, GROUND_SURFACES>; // Of each surface, which add up to 1
        static constexpr float FASTEST_SOAK = 600.0f; // Centimetres a minute

        // How a place takes water in, where that was painted by hand rather than being up to its surface
        struct Soaking
        {
            std::optional<float> speed{}; // Centimetres of water a minute, or 0 for none at all
            std::optional<float> calms{}; // From 0 to 1, how much less of that where water is fast

            friend bool operator==(const Soaking&, const Soaking&) = default;
        };

        // Flat, and all grass-green, but with none growing. It's an even number of squares.
        explicit PaintedGround(int across = 128);

        int getAcross() const { return mAcross; }
        // Keeps what's in the middle, and what's new is flat
        void resize(int across);
        // All its points
        GroundArea getArea() const;

        // Nothing happens for points outside of it, and those read as the nearest one inside
        float getHeight(GroundPoint point) const { return (float)findSpot(point).height * STEP; }
        void setHeight(GroundPoint point, float height);
        Shares getShares(GroundPoint point) const;
        void setShares(GroundPoint point, const Shares& shares);
        // How long, in centimetres, or 0 for none
        int getGrass(GroundPoint point) const { return findSpot(point).grass; }
        void setGrass(GroundPoint point, int length);
        // It's kept in steps, so it may come back a little different
        Soaking getSoaking(GroundPoint point) const;
        void setSoaking(GroundPoint point, const Soaking& soaking);

        // Between points, in squares from the middle, on the very triangles it's drawn with
        float getHeightAt(float x, float z) const;
        Shares getSharesAt(float x, float z) const;
        float getGrassAt(float x, float z) const;
        // Straight out of it at a point, for points this many metres apart
        Vector3 getNormal(GroundPoint point, float apart) const;
        // Where there's any grass, or nothing
        std::optional<GroundArea> findGrass() const;
        // In centimetres, of all of it, or 0 when there's none
        [[nodiscard]] int findLongestGrass() const;

        // Where the two differ, for making only that again. All of it when they're not the same size.
        GroundArea findChanged(const PaintedGround& before) const;

        // As in scene files: small squares by name, such as "0,-1", without those that are flat and bare
        core::Data write() const;
        // Leaves out what makes no sense
        static PaintedGround read(const core::Data& data, int across);
        // What's wrong with some, or nothing
        static std::string findProblem(const core::Data& data);

        friend bool operator==(const PaintedGround&, const PaintedGround&) = default;

    private:
        struct Spot;

    public:
        // Part of one, such as from before something was painted there
        struct Patch
        {
            int across = LEAST_ACROSS; // Of the ground it's from
            GroundArea area = GroundArea::nothing();
            std::vector<Spot> spots{};

            std::size_t getCount() const { return spots.size(); }
        };
        // What's in the area, without what lies past the edge
        Patch copy(const GroundArea& area) const;
        // Back where it was. Ground of another size gets the size it's from, and is flat around it.
        void paste(const Patch& patch);

    private:
        static constexpr int CHUNK = 16; // Points each way in one small square
        static constexpr float STEP = 0.002f; // Metres, for each step of height that's kept

        struct Spot
        {
            std::int32_t height = 0;
            std::array<std::uint8_t, GROUND_SURFACES - 1> shares{}; // Of all but the first, out of 255 together
            std::uint8_t grass = 0;
            std::array<std::uint8_t, 2> soaking{}; // How fast and how much it calms, or 0 where that wasn't painted

            friend bool operator==(const Spot&, const Spot&) = default;
        };
        using Chunk = std::array<Spot, (std::size_t)CHUNK * CHUNK>;

        [[nodiscard]] std::size_t findIndex(GroundPoint point) const;
        const Spot& findSpot(GroundPoint point) const;
        [[nodiscard]] static std::int64_t guessHeight(const Chunk& chunk, std::size_t which);
        [[nodiscard]] static std::string writeChunk(const Chunk& chunk);
        [[nodiscard]] static std::optional<Chunk> readChunk(const std::string& text);

        int mAcross = 0;
        std::vector<Spot> mSpots; // Row by row along z
    };
}
