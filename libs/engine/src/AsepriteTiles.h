#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <vector>

#include "engine/LayeredPicture.h"

namespace engine::aseprite
{
    // Which tile is where in a layer's part of a frame, row by row
    struct PlacedTiles
    {
        int across = 0;
        int down = 0;
        std::uint32_t tileBits = 0x1fffffff; // Of a place, those that say which tile it is
        std::uint32_t flippedX = 0x80000000;
        std::uint32_t flippedY = 0x40000000;
        std::uint32_t turned = 0x20000000;
        std::vector<std::uint32_t> places{};

        std::uint32_t get(int x, int y) const { return x >= 0 && y >= 0 && x < across && y < down ? places[(std::size_t)y * (std::size_t)across + (std::size_t)x] : 0; }
    };

    // As they are in a file. Nothing when they can't be read.
    std::optional<PlacedTiles> readPlaces(std::span<const unsigned char> bytes);
    std::vector<unsigned char> writePlaces(const PlacedTiles& tiles);

    // How a layer looks with those, without the bytes that the file has
    LayeredPicture::Pixels drawPlaces(const PlacedTiles& tiles, const LayeredPicture::TileSet& set, LayeredPicture::Pixel clear);

    // Which of a tile's pixels is at one of a place's, however it's flipped there
    std::size_t findTilePixel(const PlacedTiles& tiles, const LayeredPicture::TileSet& set, std::uint32_t place, int x, int y);

    // The part of a file with a set's tiles, with those that it has now
    std::vector<unsigned char> writeTileSet(std::span<const unsigned char> old, const LayeredPicture::TileSet& set, LayeredPicture::Kind kind);
}
