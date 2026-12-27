#pragma once

#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>

#include "TileShape.h"

namespace engine
{
    // Which tile of a sheet, counted from its top left. As text it's a letter and a number, such as "C2" for the third one of
    // the second row, so it stays the same tile when the sheet grows to the right or down.
    struct TilePlace
    {
        int column = 0;
        int row = 0;

        std::string write() const;
        static std::optional<TilePlace> read(std::string_view text);

        friend bool operator==(const TilePlace&, const TilePlace&) = default;
    };

    // What was painted somewhere: a tile, which can be flipped or turned, or something that joins itself to its neighbours. As
    // text it's "C2", "C2x" for one that's flipped, or a name such as "ground".
    struct TileName
    {
        std::string join{}; // Empty for a tile
        TilePlace place{};
        bool isFlippedX = false;
        bool isFlippedY = false;
        bool isTurned = false; // Swaps its x and y, before any flip

        [[nodiscard]] bool isJoin() const { return !join.empty(); }
        std::string write() const;
        // Nothing when it's neither
        static std::optional<TileName> read(std::string_view text);
        // What a name has to be like for it to be told from a tile: small letters, digits and dashes
        static std::string tidy(std::string_view name);

        friend bool operator==(const TileName&, const TileName&) = default;
    };

    // Something in a sheet whose pieces are found by what's beside them. It's drawn as a block of 3 by 3 tiles, with its corners
    // and edges round its middle.
    struct TileJoin
    {
        std::string name{};
        TilePlace first{}; // The top left one of those
        int wide = 3; // Or 1 for something that's the same all along, such as a pole
        int high = 3; // Or 1, such as for a row of planks
        std::optional<TilePlace> corners{}; // Of 2 by 2 tiles drawn round a hole, for corners that go inwards

        friend bool operator==(const TileJoin&, const TileJoin&) = default;
    };

    // How a picture is cut into tiles to paint with
    struct TileChoices
    {
        int width = 0; // Of each, in pixels
        int height = 0;
        int margin = 0; // Round the whole picture
        int spacing = 0; // Between tiles
        std::map<std::string, TileShape> shapes{}; // Of tiles and joins, by name, where they aren't as they seem
        std::vector<TileJoin> joins{};

        [[nodiscard]] bool isAny() const { return width > 0 && height > 0; }
        const TileJoin* findJoin(std::string_view name) const;
        static TileChoices read(const core::Data& data);
        core::Data write() const;

        friend bool operator==(const TileChoices&, const TileChoices&) = default;
    };
}
