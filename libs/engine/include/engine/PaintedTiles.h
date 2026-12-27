#pragma once

#include <array>
#include <compare>
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <core/Data.h>

namespace core
{
    class Snapshot;
}

namespace engine
{
    // One place of a grid, with y going up. There's no edge to it either way.
    struct TileCell
    {
        int x = 0;
        int y = 0;

        friend std::strong_ordering operator<=>(const TileCell&, const TileCell&) = default;
    };

    // Between two corners, with both of them in it
    struct TileArea
    {
        TileCell lowest{};
        TileCell highest{};

        // Whichever way round they are
        static TileArea between(TileCell one, TileCell other);
        int getWidth() const { return highest.x - lowest.x + 1; }
        int getHeight() const { return highest.y - lowest.y + 1; }
        [[nodiscard]] bool has(TileCell cell) const { return cell.x >= lowest.x && cell.x <= highest.x && cell.y >= lowest.y && cell.y <= highest.y; }
    };

    // What a level was painted with, cell by cell, each as a TileName's text. It's kept in short rows that each have a name, so
    // that two people can paint different places of one level and both be right.
    class PaintedTiles
    {
    public:
        static constexpr int LONGEST = 16; // Of a row
        static constexpr int FURTHEST = 100000; // From the middle

        // Empty where there's nothing
        const std::string& get(TileCell cell) const;
        void set(TileCell cell, const std::string& tile);
        [[nodiscard]] bool isEmpty() const { return mRows.empty(); }
        std::size_t getCount() const;
        // Around all of it
        std::optional<TileArea> findArea() const;
        void forAll(const std::function<void(TileCell, const std::string&)>& act) const;

        // As in scene files, such as { "0,3": "ground*12 . C2" }: where each row starts, and what's in it from there
        core::Data write() const;
        // Leaves out what makes no sense
        static PaintedTiles read(const core::Data& data);
        // What's wrong with some, or nothing
        static std::string findProblem(const core::Data& data);
        void keep(core::Snapshot& snapshot);

        friend bool operator==(const PaintedTiles&, const PaintedTiles&) = default;

    private:
        using Row = std::array<std::string, LONGEST>;
        struct Start
        {
            int y = 0;
            int x = 0;

            friend std::strong_ordering operator<=>(const Start&, const Start&) = default;
        };

        static Start findStart(TileCell cell);
        static std::optional<Start> readStart(const std::string& text);
        static std::optional<Row> readRow(const std::string& text);
        static std::string writeRow(const Row& row);

        std::map<Start, Row> mRows; // Those with something in them
    };
}
