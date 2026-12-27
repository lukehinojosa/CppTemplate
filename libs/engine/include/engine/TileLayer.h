#pragma once

#include <vector>

#include "Math.h"
#include "Mesh.h"
#include "PaintedTiles.h"
#include "Texture.h"
#include "TileSheet.h"

namespace engine
{
    // What a layer of painted tiles looks like and what of it can be stood on. Places are in tiles, with y going up.

    // Which neighbours are joined to a cell, as TileSheet::Around, or none when what's there doesn't join. A wall joins to
    // slopes as well, where they touch all along.
    unsigned int findAround(const PaintedTiles& tiles, const TileSheet& sheet, TileCell cell);

    // For a mesh of what's in an area, in metres from the bottom left of cell 0,0. It has nothing when the area is empty.
    MeshData makeTileMesh(const PaintedTiles& tiles, const TileSheet& sheet, TileArea area);

    // The same as a picture, before TileSheet::finish()
    Image makeTilePicture(const PaintedTiles& tiles, const TileSheet& sheet, TileArea area);

    // Something to stand on, as few of them as will do
    struct TileGround
    {
        Vector2 lowest{};
        Vector2 highest{}; // As high as its higher side
        float left = 0.0f; // How high each side is, over the lowest
        float right = 0.0f;
        bool isPlatform = false;

        [[nodiscard]] bool isSlope() const { return left != right; }
    };
    // From above everything that's solid is a whole tile, as there's no up and down to it
    std::vector<TileGround> findTileGround(const PaintedTiles& tiles, const TileSheet& sheet, bool isFromAbove);
}
