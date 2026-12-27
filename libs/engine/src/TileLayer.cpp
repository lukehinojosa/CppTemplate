#include "engine/TileLayer.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iterator>
#include <map>
#include <optional>
#include <utility>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float PLATFORM = 0.25f; // How thick one is, in tiles

        // Where in a tile's own picture a spot of it is once it has been turned and flipped, from 0 to 1 across and down
        Vector2 findSource(const TileName& name, Vector2 at)
        {
            const Vector2 flipped = { name.isFlippedX ? 1.0f - at.x : at.x, name.isFlippedY ? 1.0f - at.y : at.y };
            CORE_ASSERT(at.x >= 0.0f && at.x <= 1.0f);
            CORE_ASSERT(at.y >= 0.0f && at.y <= 1.0f);
            return name.isTurned ? Vector2{ flipped.y, flipped.x } : flipped;
        }

        // The ground in one row that's the same from one side to the other
        struct Run
        {
            int from = 0;
            int to = 0; // The first that isn't in it
            float height = 0.0f;
            bool isPlatform = false;
        };

        struct Block
        {
            Run run;
            int low = 0; // Rows
            int high = 0;
        };

        using Shapes = std::map<TileCell, TileShape>;

        Shapes findShapes(const PaintedTiles& tiles, const TileSheet& sheet, bool isFromAbove)
        {
            Shapes shapes;
            tiles.forAll([&shapes, &sheet, isFromAbove](TileCell cell, const std::string& tile)
            {
                const std::optional<TileName> name = TileName::read(tile);
                const TileShape shape = name.has_value() ? sheet.getShape(*name) : TileShape();
                if (shape.isSolid || shape.isPlatform)
                {
                    shapes[{ cell.y, cell.x }] = isFromAbove ? TileShape{ .isSolid = true } : shape; // Row by row
                }
            });
            CORE_ASSERT(shapes.size() <= tiles.getCount());
            return shapes;
        }

        [[nodiscard]] bool isLevel(const TileShape& shape)
        {
            return shape.isPlatform || shape.left == shape.right;
        }

        void addSlopes(const Shapes& shapes, std::vector<TileGround>& ground)
        {
            for (const std::pair<const TileCell, TileShape>& each : shapes)
            {
                const TileShape& shape = each.second;
                if (!isLevel(shape))
                {
                    const Vector2 lowest = { (float)each.first.y, (float)each.first.x };
                    ground.push_back({ lowest, lowest + Vector2{ 1.0f, std::max(shape.left, shape.right) }, shape.left, shape.right });
                }
            }
            CORE_ASSERT(ground.size() <= shapes.size());
        }

        std::vector<std::pair<int, Run>> findRuns(const Shapes& shapes)
        {
            std::vector<std::pair<int, Run>> runs;
            for (const std::pair<const TileCell, TileShape>& each : shapes)
            {
                if (!isLevel(each.second))
                {
                    continue;
                }
                const int row = each.first.x;
                const int column = each.first.y;
                const float height = each.second.isPlatform ? 1.0f : each.second.left;
                const bool goesOn = !runs.empty() && runs.back().first == row && runs.back().second.to == column && runs.back().second.height == height && runs.back().second.isPlatform == each.second.isPlatform;
                if (goesOn)
                {
                    runs.back().second.to++;
                    continue;
                }
                runs.push_back({ row, { column, column + 1, height, each.second.isPlatform } });
            }
            CORE_ASSERT(runs.size() <= shapes.size());
            return runs;
        }

        // Whether a slope that's this way from a wall has nothing between them
        [[nodiscard]] bool isTouching(const TileShape& shape, TileCell way)
        {
            CORE_ASSERT(way.x != 0 || way.y != 0);
            CORE_ASSERT(std::abs(way.x) <= 1 && std::abs(way.y) <= 1);
            if (!shape.isSlope() || (way.x == 0 && way.y < 0))
            {
                return false;
            }
            return way.y > 0 || (way.x < 0 ? shape.right : shape.left) == 1.0f;
        }
    }

    unsigned int findAround(const PaintedTiles& tiles, const TileSheet& sheet, TileCell cell)
    {
        constexpr std::array<std::pair<unsigned int, TileCell>, 8> SIDES = { { { TileSheet::UP, { 0, 1 } }, { TileSheet::RIGHT, { 1, 0 } }, { TileSheet::DOWN, { 0, -1 } }, { TileSheet::LEFT, { -1, 0 } }, { TileSheet::UP_LEFT, { -1, 1 } }, { TileSheet::UP_RIGHT, { 1, 1 } }, { TileSheet::DOWN_RIGHT, { 1, -1 } }, { TileSheet::DOWN_LEFT, { -1, -1 } } } };
        const std::string& tile = tiles.get(cell);
        unsigned int around = 0;
        if (tile.empty() || tile.front() < 'a') // As the names of what joins are in small letters
        {
            return around;
        }
        const std::optional<TileName> own = TileName::read(tile);
        const bool isWall = own.has_value() && sheet.has(*own) && sheet.getShape(*own).isBlock();
        for (const std::pair<unsigned int, TileCell>& side : SIDES)
        {
            const std::string& other = tiles.get({ cell.x + side.second.x, cell.y + side.second.y });
            const std::optional<TileName> name = isWall && !other.empty() && other != tile ? TileName::read(other) : std::nullopt;
            const bool isSlope = name.has_value() && sheet.has(*name) && isTouching(sheet.getShape(*name), side.second);
            around |= other == tile || isSlope ? side.first : 0u;
        }
        CORE_ASSERT(around < 256);
        return around;
    }

    MeshData makeTileMesh(const PaintedTiles& tiles, const TileSheet& sheet, TileArea area)
    {
        constexpr std::array<Vector2, 4> CORNERS = { { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } } };
        constexpr std::array<int, 6> ORDER = { 0, 1, 2, 0, 2, 3 };
        constexpr std::size_t MOST = 65536 / 4;
        MeshData data;
        const Vector2 size = sheet.getTileSize();
        const Vector2 picture = sheet.getPictureSize();
        CORE_ASSERT((std::size_t)area.getWidth() * (std::size_t)area.getHeight() <= MOST);
        for (int y = area.lowest.y; y <= area.highest.y; y++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                const std::string& tile = tiles.get({ x, y });
                const std::optional<TileName> name = !tile.empty() ? TileName::read(tile) : std::nullopt;
                if (!name.has_value() || !sheet.has(*name) || data.positions.size() + 4 > MOST * 4)
                {
                    continue;
                }
                const Rectangle part = sheet.findPart(*name, findAround(tiles, sheet, { x, y }));
                const std::size_t first = data.positions.size();
                for (const Vector2& corner : CORNERS)
                {
                    const Vector2 source = findSource(*name, { corner.x, 1.0f - corner.y });
                    data.positions.push_back({ ((float)x + corner.x) * size.x, ((float)y + corner.y) * size.y, 0.0f });
                    data.normals.push_back({ 0.0f, 0.0f, 1.0f });
                    data.texturePlaces.push_back({ (part.x + source.x * part.width) / picture.x, (part.y + source.y * part.height) / picture.y });
                }
                std::transform(ORDER.begin(), ORDER.end(), std::back_inserter(data.indices), [first](int corner) { return (unsigned short)(first + (std::size_t)corner); });
            }
        }
        CORE_ASSERT(data.indices.size() * 4 == data.positions.size() * 6);
        return data;
    }

    Image makeTilePicture(const PaintedTiles& tiles, const TileSheet& sheet, TileArea area)
    {
        const int wide = sheet.getChoices().width;
        const int high = sheet.getChoices().height;
        if (!sheet.isRead())
        {
            return {};
        }
        Image picture(area.getWidth() * wide, area.getHeight() * high, BLANK);
        for (int y = 0; y < picture.getHeight(); y++)
        {
            for (int x = 0; x < picture.getWidth(); x += wide)
            {
                const TileCell cell = { area.lowest.x + x / wide, area.highest.y - y / high };
                const std::string& tile = tiles.get(cell);
                const std::optional<TileName> name = !tile.empty() ? TileName::read(tile) : std::nullopt;
                if (!name.has_value() || !sheet.has(*name) || y % high != 0)
                {
                    continue;
                }
                const Image source = sheet.getImage(*name, findAround(tiles, sheet, cell));
                for (int i = 0; i < wide * high; i++)
                {
                    const int row = i / wide;
                    const Vector2 at = findSource(*name, { ((float)(i % wide) + 0.5f) / (float)wide, ((float)row + 0.5f) / (float)high });
                    picture.setPixel(x + i % wide, y + row, source.getPixel((int)(at.x * (float)wide), (int)(at.y * (float)high)));
                }
            }
        }
        CORE_ASSERT(!picture.isEmpty());
        return picture;
    }

    std::vector<TileGround> findTileGround(const PaintedTiles& tiles, const TileSheet& sheet, bool isFromAbove)
    {
        const Shapes shapes = findShapes(tiles, sheet, isFromAbove);
        std::vector<TileGround> ground;
        addSlopes(shapes, ground);
        // Each row as far across as it goes, on top of the one below when that's just as wide
        std::vector<Block> blocks;
        std::map<std::pair<int, int>, std::size_t> open; // By where they end and start, those that reach the row before
        for (const std::pair<int, Run>& each : findRuns(shapes))
        {
            const Run& run = each.second;
            const bool isWhole = !run.isPlatform && run.height == 1.0f;
            const auto below = open.find({ run.from, run.to });
            const bool goesOn = isWhole && below != open.end() && blocks[below->second].high == each.first;
            if (goesOn)
            {
                blocks[below->second].high++;
                continue;
            }
            if (isWhole)
            {
                open[{ run.from, run.to }] = blocks.size();
            }
            blocks.push_back({ run, each.first, each.first + 1 });
        }
        for (const Block& block : blocks)
        {
            const float top = (float)(block.high - 1) + block.run.height;
            const float bottom = block.run.isPlatform ? top - PLATFORM : (float)block.low;
            ground.push_back({ { (float)block.run.from, bottom }, { (float)block.run.to, top }, top - bottom, top - bottom, block.run.isPlatform });
        }
        CORE_ASSERT(blocks.size() <= shapes.size());
        CORE_ASSERT(ground.size() <= shapes.size());
        return ground;
    }
}
