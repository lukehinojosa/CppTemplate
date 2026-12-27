#include "TileMarks.h"

#include <algorithm>
#include <cstdlib>
#include <utility>

#include <core/Assert.h>
#include <engine/TileLayer.h>

namespace editor
{
    using engine::TileCell;
    using engine::TileName;
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr int REACH = 9; // How many cells from the mouse the grid goes
        constexpr ImU32 PAINTED = IM_COL32(120, 190, 255, 230);
        constexpr ImU32 ERASED = IM_COL32(255, 110, 100, 240);
        constexpr ImU32 TAKEN = IM_COL32(255, 255, 255, 235);

        // Where a corner of the grid is in the world
        Vector3 findCorner(const objects::Tiles& layer, int x, int y)
        {
            const Vector2 size = layer.getTileSize();
            CORE_ASSERT(size.x > 0.0f);
            CORE_ASSERT(size.y > 0.0f);
            return engine::transform({ (float)x * size.x, (float)y * size.y, 0.0f }, layer.getObject().getPlace());
        }

        void drawGrid(Overlay& overlay, const objects::Tiles& layer, TileCell middle)
        {
            for (int i = -REACH; i <= REACH + 1; i++)
            {
                const int away = i > 0 ? i - 1 : -i;
                const ImU32 color = IM_COL32(255, 255, 255, 70 * (REACH + 1 - away) / (REACH + 1));
                const int reach = REACH - away / 2;
                overlay.line(findCorner(layer, middle.x + i, middle.y - reach), findCorner(layer, middle.x + i, middle.y + reach + 1), color, 1.0f);
                overlay.line(findCorner(layer, middle.x - reach, middle.y + i), findCorner(layer, middle.x + reach + 1, middle.y + i), color, 1.0f);
            }
            CORE_ASSERT(std::abs(middle.x) < engine::PaintedTiles::FURTHEST * 2);
            CORE_ASSERT(std::abs(middle.y) < engine::PaintedTiles::FURTHEST * 2);
        }

        void drawEdge(Overlay& overlay, const objects::Tiles& layer, engine::TileArea area, ImU32 color)
        {
            const std::array<Vector3, 4> corners = { findCorner(layer, area.lowest.x, area.lowest.y), findCorner(layer, area.highest.x + 1, area.lowest.y), findCorner(layer, area.highest.x + 1, area.highest.y + 1), findCorner(layer, area.lowest.x, area.highest.y + 1) };
            CORE_ASSERT(area.getWidth() > 0);
            CORE_ASSERT(area.getHeight() > 0);
            overlay.patch(corners, (color & ~IM_COL32_A_MASK) | IM_COL32(0, 0, 0, 34), color);
        }

        // As it would fit in with what's round it already
        void drawGhost(Overlay& overlay, const objects::Tiles& layer, const engine::TileSheet& sheet, const TileChanges& changes)
        {
            engine::PaintedTiles near;
            for (const std::pair<const TileCell, std::string>& change : changes)
            {
                for (int i = 0; i < 9; i++)
                {
                    const TileCell beside = { change.first.x + i % 3 - 1, change.first.y + i / 3 - 1 };
                    changes.contains(beside) ? void() : near.set(beside, layer.getTile(beside));
                }
                near.set(change.first, change.second);
            }
            for (const std::pair<const TileCell, std::string>& change : changes)
            {
                const std::optional<TileName> name = TileName::read(change.second);
                const TileCell cell = change.first;
                std::array<std::optional<Vector2>, 4> spots = { overlay.getSight().find(findCorner(layer, cell.x, cell.y + 1)), overlay.getSight().find(findCorner(layer, cell.x + 1, cell.y + 1)), overlay.getSight().find(findCorner(layer, cell.x + 1, cell.y)), overlay.getSight().find(findCorner(layer, cell.x, cell.y)) };
                const bool isSeen = std::all_of(spots.begin(), spots.end(), [](const std::optional<Vector2>& spot) { return spot.has_value(); });
                if (isSeen && name.has_value() && sheet.has(*name))
                {
                    drawTile(overlay.getList(), sheet, *name, engine::findAround(near, sheet, cell), { toGui(*spots[0]), toGui(*spots[1]), toGui(*spots[2]), toGui(*spots[3]) }, IM_COL32(255, 255, 255, 170));
                }
            }
            CORE_ASSERT(near.getCount() >= (changes.empty() ? 0u : 1u));
            CORE_ASSERT(sheet.isRead());
        }
    }

    void drawTile(ImDrawList& list, const engine::TileSheet& sheet, const TileName& name, unsigned int around, const std::array<ImVec2, 4>& corners, ImU32 tint)
    {
        if (!sheet.isLoaded() || !sheet.has(name))
        {
            return;
        }
        const engine::Rectangle part = sheet.findPart(name, around);
        const Vector2 whole = sheet.getPictureSize();
        std::array<ImVec2, 4> places = { ImVec2{ 0.0f, 0.0f }, ImVec2{ 1.0f, 0.0f }, ImVec2{ 1.0f, 1.0f }, ImVec2{ 0.0f, 1.0f } };
        CORE_ASSERT(whole.x > 0.0f && whole.y > 0.0f);
        for (ImVec2& place : places)
        {
            place.x = name.isFlippedX ? 1.0f - place.x : place.x;
            place.y = name.isFlippedY ? 1.0f - place.y : place.y;
            name.isTurned ? std::swap(place.x, place.y) : void();
            place = { (part.x + place.x * part.width) / whole.x, (part.y + place.y * part.height) / whole.y };
        }
        const engine::Texture& texture = sheet.getTexture(sheet.findFrame(ImGui::GetTime()));
        CORE_ASSERT(texture.isLoaded());
        list.AddImageQuad((ImTextureID)texture.getHandle().id, corners[0], corners[1], corners[2], corners[3], places[0], places[1], places[2], places[3], tint);
    }

    void drawTileShape(ImDrawList& list, const engine::TileShape& shape, ImVec2 low, ImVec2 high, float width)
    {
        constexpr ImU32 LINE = IM_COL32(110, 235, 140, 255);
        constexpr ImU32 INSIDE = IM_COL32(110, 235, 140, 60);
        const float tall = high.y - low.y;
        CORE_ASSERT(tall > 0.0f);
        CORE_ASSERT(width > 0.0f);
        const ImVec2 left = { low.x, high.y - shape.left * tall };
        const ImVec2 right = { high.x, high.y - shape.right * tall };
        shape.isSolid ? list.AddQuadFilled(left, right, high, { low.x, high.y }, INSIDE) : void();
        shape.isSolid ? list.AddQuad(left, right, high, { low.x, high.y }, LINE, width) : void();
        shape.isPlatform ? list.AddLine({ low.x, low.y + width * 0.5f }, { high.x, low.y + width * 0.5f }, LINE, width * 1.5f) : void();
    }

    void drawTileMarks(Overlay& overlay, const objects::Tiles& layer, const engine::TileSheet* pSheet, const TilePainter& painter, TileCell pointed)
    {
        using Tool = TilePainter::Tool;
        const std::optional<engine::TileArea> box = painter.getBox();
        const Tool tool = painter.getTool();
        const ImU32 color = tool == Tool::ERASER ? ERASED : tool == Tool::TAKE ? TAKEN : PAINTED;
        drawGrid(overlay, layer, pointed);
        CORE_ASSERT(!box.has_value() || painter.isPainting());
        if (painter.isPainting())
        {
            box.has_value() ? drawEdge(overlay, layer, *box, color) : void();
            return;
        }
        const TileChanges changes = painter.preview(pointed);
        engine::TileArea area = { pointed, pointed };
        for (const std::pair<const TileCell, std::string>& change : changes)
        {
            area.lowest = { std::min(area.lowest.x, change.first.x), std::min(area.lowest.y, change.first.y) };
            area.highest = { std::max(area.highest.x, change.first.x), std::max(area.highest.y, change.first.y) };
        }
        if (pSheet != nullptr && pSheet->isRead())
        {
            drawGhost(overlay, layer, *pSheet, changes);
        }
        drawEdge(overlay, layer, area, color);
        CORE_ASSERT(area.has(pointed));
    }
}
