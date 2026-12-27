#pragma once

#include <functional>
#include <vector>

namespace editor
{
    // A pixel of a drawing, counted from its top left
    struct Dot
    {
        int x = 0;
        int y = 0;

        bool operator==(const Dot&) const = default;
    };

    // Which pixels of a drawing are meant
    struct Mask
    {
        int width = 0;
        int height = 0;
        std::vector<bool> isIn{}; // Row by row, or empty for none

        [[nodiscard]] bool has(int x, int y) const { return x >= 0 && y >= 0 && x < width && y < height && !isIn.empty() && isIn[(std::size_t)y * (std::size_t)width + (std::size_t)x]; }
        [[nodiscard]] bool isEmpty() const;
        void add(int x, int y);
        // The first and last corner of all that's in it
        struct Edges
        {
            Dot low;
            Dot high;
        };
        Edges findEdges() const;
        // With all of it that far along. What goes over an edge is gone.
        Mask move(int x, int y) const;
    };

    // Each pixel once, in order, with both ends
    std::vector<Dot> drawLine(Dot from, Dot to);
    // With those as opposite corners
    std::vector<Dot> drawBox(Dot from, Dot to, bool isFilled);
    std::vector<Dot> drawOval(Dot from, Dot to, bool isFilled);
    // The other corner of one that's as wide as it's high, for a square or a circle
    Dot makeEven(Dot from, Dot to);
    // Or the end of a line that's level, upright or halfway between
    Dot makeStraight(Dot from, Dot to);

    // Through every one that the mouse went by. Clean corners leave out the pixel in the bend of each step, as a line that's
    // drawn by hand has one too many there.
    std::vector<Dot> followPath(const std::vector<Dot>& path, bool hasCleanCorners);

    enum class Turn
    {
        FLIP_ACROSS, // Left becomes right
        FLIP_DOWN,
        RIGHT, // A quarter
        LEFT
    };
    // Whether what's across is down afterwards
    [[nodiscard]] bool isQuarter(Turn how);
    // Which pixel comes to a place when something so large is turned
    Dot findTurned(Dot to, int width, int height, Turn how);

    // All that are like the one at the start, and joined to it unless they can be anywhere
    Mask findAlike(int width, int height, Dot start, bool isJoined, const std::function<bool(Dot)>& isAlike);
}
