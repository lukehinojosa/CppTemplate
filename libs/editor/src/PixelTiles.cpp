#include <algorithm>
#include <array>
#include <cmath>
#include <string_view>

#include <imgui.h>

#include <core/Assert.h>
#include <engine/TileLayer.h>

#include "PixelWindow.h"
#include "TileMarks.h"
#include "editor/Editor.h"

// What the Pixel Editor has for drawings that are cut into tiles
namespace editor
{
    using engine::TileCell;
    using engine::TilePlace;

    namespace
    {
        // Whether some tiles from one on have another among them
        [[nodiscard]] bool hasTile(TilePlace first, int wide, int high, TilePlace place)
        {
            CORE_ASSERT(wide > 0 && high > 0);
            return place.column >= first.column && place.row >= first.row && place.column < first.column + wide && place.row < first.row + high;
        }

        // Something with every corner and edge that a join can have
        engine::PaintedTiles makeSample(const engine::TileJoin& join)
        {
            constexpr std::array<std::string_view, 4> SHAPE = { "..###.", "#####.", "######", ".##..." };
            engine::PaintedTiles sample;
            for (int i = 0; i < 24; i++)
            {
                const TileCell cell = { i % 6, 3 - i / 6 };
                const bool isIn = SHAPE[(std::size_t)(i / 6)][(std::size_t)(i % 6)] == '#';
                const bool isThere = join.wide == 1 ? cell.x == 2 : join.high == 1 ? cell.y == 1 && cell.x > 0 && cell.x < 5 : isIn;
                isThere ? sample.set(cell, join.name) : void();
            }
            CORE_ASSERT(!sample.isEmpty());
            return sample;
        }
    }

    std::optional<PixelWindow::TileGrid> PixelWindow::findTiles(const Drawings::Drawing& drawing) const
    {
        const Artwork::Picture& picture = drawing.artwork.getPicture();
        const Artwork::Picture::Layer& layer = drawing.artwork.getChosenLayer();
        const engine::TileChoices choices = getEditor().getImporter().getChoices(drawing.path).tiles;
        TileGrid grid;
        CORE_ASSERT(picture.width > 0 && picture.height > 0);
        if (layer.sort == Artwork::Picture::Layer::Sort::TILES && picture.tileSets.contains(layer.tiles))
        {
            const Artwork::Picture::TileSet& set = picture.tileSets.at(layer.tiles);
            const Artwork::Picture::Cel* pCel = picture.findCel((std::size_t)drawing.artwork.getFrame(), drawing.artwork.getLayer());
            grid = { .first = pCel != nullptr ? Dot{ pCel->x, pCel->y } : Dot{}, .width = set.width, .height = set.height };
            grid.first = { grid.first.x % set.width, grid.first.y % set.height };
        }
        else if (choices.isAny())
        {
            grid = { .first = { choices.margin, choices.margin }, .width = choices.width, .height = choices.height, .spacing = choices.spacing };
        }
        else
        {
            return std::nullopt;
        }
        grid.columns = (picture.width - grid.first.x + grid.spacing) / (grid.width + grid.spacing);
        grid.rows = (picture.height - grid.first.y + grid.spacing) / (grid.height + grid.spacing);
        CORE_ASSERT(grid.width > 0 && grid.height > 0);
        return grid.columns > 0 && grid.rows > 0 ? std::optional(grid) : std::nullopt;
    }

    std::optional<TilePlace> PixelWindow::findTile(const TileGrid& grid, Dot dot)
    {
        const Dot in = { dot.x - grid.first.x, dot.y - grid.first.y };
        CORE_ASSERT(grid.width > 0 && grid.height > 0);
        const TilePlace place = { in.x / (grid.width + grid.spacing), in.y / (grid.height + grid.spacing) };
        const bool isInside = in.x >= 0 && in.y >= 0 && place.column < grid.columns && place.row < grid.rows;
        const bool isOn = in.x % (grid.width + grid.spacing) < grid.width && in.y % (grid.height + grid.spacing) < grid.height;
        return isInside && isOn ? std::optional(place) : std::nullopt;
    }

    void PixelWindow::drawTileLines(const TileGrid& grid, const Spread& spread) const
    {
        constexpr float LEAST = 6.0f; // Closer together than this they'd hide the drawing
        constexpr ImU32 LINE = IM_COL32(255, 255, 255, 62);
        constexpr ImU32 POINTED = IM_COL32(120, 190, 255, 230);
        const Dot step = { grid.width + grid.spacing, grid.height + grid.spacing };
        ImDrawList& list = *ImGui::GetWindowDrawList();
        CORE_ASSERT(step.x > 0 && step.y > 0);
        if (!mHasGrid || (float)std::min(step.x, step.y) * spread.zoom < LEAST)
        {
            return;
        }
        const auto findCorner = [&grid, &spread, step](int column, int row, bool isEnd)
        {
            return spread.show({ grid.first.x + column * step.x + (isEnd ? grid.width : 0), grid.first.y + row * step.y + (isEnd ? grid.height : 0) });
        };
        const ImVec2 low = findCorner(0, 0, false);
        const ImVec2 high = findCorner(grid.columns - 1, grid.rows - 1, true);
        for (int i = 0; i < grid.columns; i++)
        {
            i > 0 ? list.AddLine({ findCorner(i, 0, false).x, low.y }, { findCorner(i, 0, false).x, high.y }, LINE) : void();
            grid.spacing > 0 ? list.AddLine({ findCorner(i, 0, true).x, low.y }, { findCorner(i, 0, true).x, high.y }, LINE) : void();
        }
        for (int i = 0; i < grid.rows; i++)
        {
            i > 0 ? list.AddLine({ low.x, findCorner(0, i, false).y }, { high.x, findCorner(0, i, false).y }, LINE) : void();
            grid.spacing > 0 ? list.AddLine({ low.x, findCorner(0, i, true).y }, { high.x, findCorner(0, i, true).y }, LINE) : void();
        }
        const std::optional<TilePlace> place = mPointed.has_value() ? findTile(grid, *mPointed) : std::nullopt;
        if (place.has_value())
        {
            list.AddRect(findCorner(place->column, place->row, false), findCorner(place->column, place->row, true), POINTED);
        }
        CORE_ASSERT(low.x < high.x && low.y < high.y);
    }

    void PixelWindow::updateTiles(const Drawings::Drawing& drawing, Sight& sight, bool isOld) const
    {
        const engine::TileChoices& choices = getEditor().getImporter().getChoices(drawing.path).tiles;
        const bool isSame = sight.tiles.isRead() && sight.tiles.getChoices() == choices;
        CORE_ASSERT(!sight.mixed.isEmpty());
        if (!choices.isAny() || (isSame && !isOld))
        {
            return;
        }
        const bool isMade = sight.tiles.read({ sight.mixed }, choices) && sight.tiles.finish();
        CORE_ASSERT(isMade || !sight.tiles.isLoaded());
    }

    void PixelWindow::drawFitting(const Drawings::Drawing& drawing, const Sight& sight)
    {
        constexpr int COLUMNS = 6;
        constexpr int ROWS = 4;
        const std::optional<TileGrid> grid = findTiles(drawing);
        if (!grid.has_value() || !sight.picture.isLoaded())
        {
            return;
        }
        const std::optional<TilePlace> pointed = mPointed.has_value() ? findTile(*grid, *mPointed) : std::nullopt;
        mTile = pointed.value_or(mTile);
        const TilePlace shown = { std::min(mTile.column, grid->columns - 1), std::min(mTile.row, grid->rows - 1) };
        const engine::TileJoin* pJoin = nullptr;
        if (sight.tiles.isRead() && drawing.artwork.getChosenLayer().sort != Artwork::Picture::Layer::Sort::TILES)
        {
            const std::vector<engine::TileJoin>& joins = sight.tiles.getChoices().joins;
            const auto it = std::find_if(joins.begin(), joins.end(), [shown](const engine::TileJoin& join) { return hasTile(join.first, join.wide, join.high, shown) || (join.corners.has_value() && hasTile(*join.corners, 2, 2, shown)); });
            pJoin = it != joins.end() ? &*it : nullptr;
        }
        const engine::PaintedTiles sample = pJoin != nullptr ? makeSample(*pJoin) : engine::PaintedTiles();
        const float wide = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        const float scale = std::max(1.0f, std::floor(wide / (float)(COLUMNS * grid->width)));
        const ImVec2 side = { (float)grid->width * scale, (float)grid->height * scale };
        const ImVec2 corner = ImGui::GetCursorScreenPos();
        const ImVec2 low = { corner.x + std::max(0.0f, std::floor((wide - side.x * (float)COLUMNS) * 0.5f)), corner.y };
        const Artwork::Picture& picture = drawing.artwork.getPicture();
        ImDrawList& list = *ImGui::GetWindowDrawList();
        list.AddRectFilled(corner, { corner.x + wide, corner.y + side.y * (float)ROWS }, IM_COL32(58, 60, 65, 255), 4.0f);
        for (int i = 0; i < COLUMNS * ROWS; i++)
        {
            const int row = i / COLUMNS;
            const TileCell cell = { i % COLUMNS, ROWS - 1 - row };
            const ImVec2 at = { low.x + side.x * (float)cell.x, low.y + side.y * (float)row };
            const ImVec2 end = { at.x + side.x, at.y + side.y };
            if (pJoin != nullptr)
            {
                sample.get(cell).empty() ? void() : drawTile(list, sight.tiles, { .join = pJoin->name }, engine::findAround(sample, sight.tiles, cell), { at, ImVec2{ end.x, at.y }, end, ImVec2{ at.x, end.y } }, IM_COL32_WHITE);
                continue;
            }
            const Dot first = { grid->first.x + shown.column * (grid->width + grid->spacing), grid->first.y + shown.row * (grid->height + grid->spacing) };
            const ImVec2 from = { (float)first.x / (float)picture.width, (float)first.y / (float)picture.height };
            const ImVec2 to = { (float)(first.x + grid->width) / (float)picture.width, (float)(first.y + grid->height) / (float)picture.height };
            list.AddImage((ImTextureID)sight.picture.getHandle().id, at, end, from, to);
        }
        ImGui::Dummy({ wide, side.y * (float)ROWS });
        ImGui::SetItemTooltip("How the tile under the mouse looks beside others like it");
        ImGui::TextDisabled("%s%s", shown.write().c_str(), pJoin != nullptr ? (", part of " + pJoin->name).c_str() : ", side by side");
        CORE_ASSERT(scale >= 1.0f);
        CORE_ASSERT(shown.column >= 0 && shown.row >= 0);
    }
}
