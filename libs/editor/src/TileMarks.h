#pragma once

#include <array>
#include <optional>

#include <imgui.h>

#include <engine/TileSheet.h>
#include <objects/Tiles.h>

#include "Overlay.h"
#include "editor/TilePainter.h"

namespace editor
{
    // A tile's picture between four corners, from the top left and round to the right. Nothing without a window to draw it in.
    void drawTile(ImDrawList& list, const engine::TileSheet& sheet, const engine::TileName& name, unsigned int around, const std::array<ImVec2, 4>& corners, ImU32 tint);
    // What's to stand on of it, over its picture
    void drawTileShape(ImDrawList& list, const engine::TileShape& shape, ImVec2 low, ImVec2 high, float width);

    // The grid round the mouse and what's about to be painted there, over the Scene window's picture
    void drawTileMarks(Overlay& overlay, const objects::Tiles& layer, const engine::TileSheet* pSheet, const TilePainter& painter, engine::TileCell pointed);
}
