#include "StarterTiles.h"

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <utility>

#include <core/Assert.h>

namespace editor
{
    using engine::Color;
    using engine::TilePlace;
    using engine::TileShape;

    namespace
    {
        constexpr int SIDE = 16; // Of a tile, in pixels
        constexpr int COLUMNS = 8;
        constexpr int ROWS = 7;

        constexpr Color LINE = { 58, 42, 50, 255 };
        constexpr Color SOIL = { 134, 90, 64, 255 };
        constexpr Color SOIL_DARK = { 114, 74, 56, 255 };
        constexpr Color SOIL_LIGHT = { 152, 106, 74, 255 };
        constexpr Color GRASS = { 106, 178, 78, 255 };
        constexpr Color GRASS_DARK = { 72, 138, 66, 255 };
        constexpr Color GRASS_LIGHT = { 152, 210, 98, 255 };
        constexpr Color BRICK = { 170, 88, 72, 255 };
        constexpr Color BRICK_DARK = { 134, 66, 60, 255 };
        constexpr Color MORTAR = { 96, 58, 58, 255 };
        constexpr Color WOOD = { 176, 126, 78, 255 };
        constexpr Color WOOD_DARK = { 128, 86, 56, 255 };
        constexpr Color WATER = { 74, 140, 214, 210 };
        constexpr Color WATER_LIGHT = { 176, 218, 246, 235 };
        constexpr Color STONE = { 138, 142, 152, 255 };
        constexpr Color STONE_DARK = { 104, 108, 120, 255 };
        constexpr Color SAND = { 214, 184, 126, 255 };
        constexpr Color SAND_DARK = { 192, 160, 104, 255 };

        // The same each time, but with no pattern to be seen
        int scatter(int x, int y)
        {
            CORE_ASSERT(x >= 0);
            CORE_ASSERT(y >= 0);
            unsigned int mixed = (unsigned int)(x % SIDE) * 374761393u + (unsigned int)(y % SIDE) * 668265263u; // The same in every tile, so that they fit
            mixed = (mixed ^ (mixed >> 13)) * 1274126177u;
            return (int)((mixed ^ (mixed >> 16)) % 100u);
        }

        // How far a pixel is from what's outside, each way. A large number is for none on that side.
        struct Edges
        {
            int up = 99;
            int down = 99;
            int left = 99;
            int right = 99;

            int getNearest() const { return std::min({ up, down, left, right }); }
        };

        using Paint = std::function<Color(int x, int y, const Edges& edges)>;

        Color paintSoil(int x, int y)
        {
            const int chance = scatter(x, y);
            CORE_ASSERT(chance >= 0 && chance < 100);
            return chance < 9 ? SOIL_DARK : chance < 15 ? SOIL_LIGHT : SOIL;
        }

        Color paintGround(int x, int y, const Edges& edges)
        {
            const int turf = 4 + (scatter(x, 3) < 45 ? 1 : 0);
            CORE_ASSERT(turf > 0);
            if (edges.up < turf)
            {
                return edges.up == 0 ? GRASS_LIGHT : edges.up == turf - 1 ? GRASS_DARK : GRASS;
            }
            return std::min({ edges.left, edges.right, edges.down }) == 0 ? LINE : paintSoil(x, y);
        }

        Color paintBrick(int x, int y, const Edges& edges)
        {
            constexpr int HIGH = 4;
            const int row = y / HIGH;
            const int along = (x + (row % 2) * HIGH) % (HIGH * 2);
            CORE_ASSERT(along >= 0);
            const bool isJoint = y % HIGH == HIGH - 1 || along == HIGH * 2 - 1;
            return edges.getNearest() == 0 ? LINE : isJoint ? MORTAR : (row * 5 + (x + (row % 2) * HIGH) / (HIGH * 2) * 3) % 4 == 0 ? BRICK_DARK : BRICK;
        }

        Color paintWater(int x, int y, const Edges& edges)
        {
            const bool isWave = scatter(x / 4, y) < 7 && x % 4 != 0;
            CORE_ASSERT(edges.up >= 0);
            return edges.up < 2 ? WATER_LIGHT : isWave ? Color{ 98, 162, 228, 215 } : WATER;
        }

        Color paintPond(int x, int y, const Edges& edges)
        {
            const int nearest = edges.getNearest();
            CORE_ASSERT(nearest >= 0);
            return nearest == 0 ? SAND_DARK : nearest == 1 ? SAND : nearest == 2 ? WATER_LIGHT : scatter(x / 4, y) < 7 ? Color{ 98, 162, 228, 255 } : Color{ 74, 140, 214, 255 };
        }

        Color paintPath(int x, int y, const Edges& edges)
        {
            const int chance = scatter(x, y);
            CORE_ASSERT(chance >= 0);
            return edges.getNearest() == 0 ? SAND_DARK : chance < 8 ? SAND_DARK : SAND;
        }

        Color paintWall(int x, int y, const Edges& edges)
        {
            const bool isJoint = y % 8 == 7 || (x + (y / 8) * 8) % 16 == 15;
            CORE_ASSERT(edges.down >= 0);
            return edges.getNearest() == 0 ? LINE : edges.up == 1 ? Color{ 176, 180, 188, 255 } : isJoint || edges.down < 4 ? STONE_DARK : STONE;
        }

        // Its corners, edges and middle, as many tiles across and down as it says
        void paintBlock(engine::Image& picture, TilePlace first, int wide, int high, const Paint& paint)
        {
            CORE_ASSERT(first.column + wide <= COLUMNS && first.row + high <= ROWS);
            CORE_ASSERT(paint != nullptr);
            for (int y = 0; y < high * SIDE; y++)
            {
                for (int x = 0; x < wide * SIDE; x++)
                {
                    const Edges edges = { high > 1 ? y : 99, high > 1 ? high * SIDE - 1 - y : 99, wide > 1 ? x : 99, wide > 1 ? wide * SIDE - 1 - x : 99 };
                    picture.setPixel(first.column * SIDE + x, first.row * SIDE + y, paint(x, y, edges));
                }
            }
        }

        // The four tiles round a hole that only takes away their corners
        void paintCorners(engine::Image& picture, TilePlace first, const Paint& paint)
        {
            CORE_ASSERT(first.column + 2 <= COLUMNS && first.row + 2 <= ROWS);
            CORE_ASSERT(paint != nullptr);
            for (int i = 0; i < SIDE * SIDE * 4; i++)
            {
                const int x = i % (SIDE * 2);
                const int y = i / (SIDE * 2);
                const int across = x < SIDE ? SIDE - 1 - x : x - SIDE;
                const int along = y < SIDE ? SIDE - 1 - y : y - SIDE;
                const int away = std::max(across, along);
                const Edges edges = { y >= SIDE ? away : 99, y < SIDE ? away : 99, 99, 99 };
                picture.setPixel(first.column * SIDE + x, first.row * SIDE + y, paint(x, y, edges));
            }
        }

        void paintTile(engine::Image& picture, TilePlace place, const std::function<Color(int x, int y)>& paint)
        {
            CORE_ASSERT(place.column < COLUMNS);
            CORE_ASSERT(place.row < ROWS);
            for (int i = 0; i < SIDE * SIDE; i++)
            {
                picture.setPixel(place.column * SIDE + i % SIDE, place.row * SIDE + i / SIDE, paint(i % SIDE, i / SIDE));
            }
        }

        // Ground that goes up from one height to the other, in sixteenths
        void paintSlope(engine::Image& picture, TilePlace place, int left, int right)
        {
            CORE_ASSERT(left >= 0 && left <= SIDE);
            CORE_ASSERT(right >= 0 && right <= SIDE);
            paintTile(picture, place, [left, right](int x, int y)
            {
                const int height = (left * (SIDE * 2 - 1 - x * 2) + right * (x * 2 + 1)) / (SIDE * 2);
                const int down = y - (SIDE - height);
                return down < 0 ? engine::BLANK : paintGround(x, y, { .up = down });
            });
        }

        // Things that only look nice, and a crate and a stone to climb on
        void paintThings(engine::Image& picture, int row)
        {
            const auto isIn = [](int x, int y, int middle, int bottom, int across, int up) { return (x * 2 + 1 - middle * 2) * (x * 2 + 1 - middle * 2) * up * up + (bottom - y) * (bottom - y) * 4 * across * across <= across * across * up * up * 4 && y <= bottom; };
            paintTile(picture, { 0, row }, [](int x, int y) { return y >= 15 - scatter(x, 5) / 14 && x % 2 == 0 ? (x % 4 == 0 ? GRASS : GRASS_DARK) : engine::BLANK; });
            paintTile(picture, { 1, row }, [](int x, int y)
            {
                const int away = std::abs(x - 7) + std::abs(y - 6);
                return away <= 1 ? Color{ 250, 214, 90, 255 } : away <= 3 ? Color{ 232, 98, 122, 255 } : x == 7 && y > 6 ? GRASS_DARK : engine::BLANK;
            });
            paintTile(picture, { 2, row }, [isIn](int x, int y) { return !isIn(x, y, 8, 15, 8, 11) ? engine::BLANK : isIn(x, y, 8, 15, 7, 10) ? (scatter(x, y) < 22 ? GRASS_LIGHT : GRASS) : GRASS_DARK; });
            paintTile(picture, { 3, row }, [](int x, int y)
            {
                const int edge = std::min({ x, y, SIDE - 1 - x, SIDE - 1 - y });
                return edge == 0 ? LINE : edge < 3 || x == y || x == SIDE - 1 - y ? WOOD : WOOD_DARK;
            });
            paintTile(picture, { 4, row }, [](int x, int y)
            {
                const int edge = std::min({ x, y, SIDE - 1 - x, SIDE - 1 - y });
                const bool isCorner = std::min(x, SIDE - 1 - x) + std::min(y, SIDE - 1 - y) < 2;
                return isCorner ? engine::BLANK : edge == 0 ? LINE : y < 3 ? Color{ 176, 180, 188, 255 } : scatter(x, y) < 14 ? STONE_DARK : STONE;
            });
            CORE_ASSERT(row < ROWS);
            CORE_ASSERT(picture.getHeight() == ROWS * SIDE);
        }

        void makeFromSide(StarterTiles& made)
        {
            engine::Image& picture = made.picture;
            engine::TileChoices& tiles = made.choices.tiles;
            paintBlock(picture, { 0, 0 }, 3, 3, paintGround);
            paintCorners(picture, { 3, 0 }, paintGround);
            paintSlope(picture, { 3, 2 }, 0, 16);
            paintSlope(picture, { 4, 2 }, 16, 0);
            paintSlope(picture, { 5, 1 }, 0, 8);
            paintSlope(picture, { 6, 1 }, 8, 16);
            paintSlope(picture, { 5, 2 }, 16, 8);
            paintSlope(picture, { 6, 2 }, 8, 0);
            const auto plank = [](int x, int y, const Edges& edges) { return y > 4 ? (edges.left < 3 || edges.right < 3) && y < 9 ? WOOD_DARK : engine::BLANK : y == 0 || y == 4 || std::min(edges.left, edges.right) == 0 ? LINE : x % 8 == 7 ? WOOD_DARK : WOOD; };
            paintBlock(picture, { 5, 0 }, 3, 1, plank);
            paintBlock(picture, { 0, 3 }, 3, 3, paintBrick);
            paintBlock(picture, { 3, 3 }, 1, 3, paintWater);
            const auto post = [](int x, int y, const Edges& /*edges*/) { return x % 8 < 3 && y > 3 ? (x % 8 == 1 ? WOOD : WOOD_DARK) : y == 7 || y == 8 || y == 12 ? WOOD : engine::BLANK; };
            paintBlock(picture, { 4, 3 }, 3, 1, post);
            tiles.joins = { { .name = "ground", .first = { 0, 0 }, .corners = TilePlace{ 3, 0 } }, { .name = "brick", .first = { 0, 3 } }, { .name = "planks", .first = { 5, 0 }, .high = 1 }, { .name = "water", .first = { 3, 3 }, .wide = 1 }, { .name = "fence", .first = { 4, 3 }, .high = 1 } };
            const TileShape wall = { .isSolid = true };
            const auto slope = [](float left, float right) { return TileShape{ .isSolid = true, .left = left, .right = right }; };
            tiles.shapes = { { "ground", wall }, { "brick", wall }, { "planks", { .isPlatform = true } }, { "water", {} }, { "fence", {} }, { "D3", slope(0.0f, 1.0f) }, { "E3", slope(1.0f, 0.0f) }, { "F2", slope(0.0f, 0.5f) }, { "G2", slope(0.5f, 1.0f) }, { "F3", slope(1.0f, 0.5f) }, { "G3", slope(0.5f, 0.0f) } };
            CORE_ASSERT(tiles.findJoin("ground") != nullptr);
            CORE_ASSERT(tiles.findJoin("planks") != nullptr);
        }

        void makeFromAbove(StarterTiles& made)
        {
            engine::Image& picture = made.picture;
            engine::TileChoices& tiles = made.choices.tiles;
            paintBlock(picture, { 0, 0 }, 3, 3, paintPath);
            paintBlock(picture, { 3, 0 }, 3, 3, paintWall);
            paintBlock(picture, { 0, 3 }, 3, 3, paintPond);
            paintTile(picture, { 6, 0 }, [](int x, int y) { return scatter(x, y) < 9 ? GRASS_DARK : GRASS; });
            paintTile(picture, { 7, 0 }, [](int x, int y) { return scatter(y, x) < 12 ? GRASS_LIGHT : scatter(x, y) < 9 ? GRASS_DARK : GRASS; });
            paintTile(picture, { 6, 1 }, [](int x, int y) { return y % 8 == 7 || (x + (y / 8) * 4) % 8 == 7 ? WOOD_DARK : WOOD; });
            tiles.joins = { { .name = "path", .first = { 0, 0 } }, { .name = "stones", .first = { 3, 0 } }, { .name = "water", .first = { 0, 3 } } };
            const TileShape solid = { .isSolid = true };
            tiles.shapes = { { "path", {} }, { "stones", solid }, { "water", solid }, { "G1", {} }, { "H1", {} }, { "G2", {} } };
            CORE_ASSERT(tiles.findJoin("stones") != nullptr);
            CORE_ASSERT(tiles.findJoin("path") != nullptr);
        }
    }

    StarterTiles makeStarterTiles(bool isFromAbove)
    {
        StarterTiles made = { .picture = engine::Image(COLUMNS * SIDE, ROWS * SIDE, engine::BLANK), .choices = { .kinds = { "environment" }, .view = isFromAbove ? "top-down" : "side", .isSmooth = false, .pixelsPerMetre = (float)SIDE } };
        made.choices.tiles.width = SIDE;
        made.choices.tiles.height = SIDE;
        isFromAbove ? makeFromAbove(made) : makeFromSide(made);
        paintThings(made.picture, ROWS - 1);
        for (const char* pName : { "A7", "B7", "C7" })
        {
            made.choices.tiles.shapes[pName] = {};
        }
        for (const char* pName : { "D7", "E7" })
        {
            made.choices.tiles.shapes[pName] = { .isSolid = true };
        }
        CORE_ASSERT(made.choices.tiles.isAny());
        CORE_ASSERT(made.picture.getWidth() == COLUMNS * SIDE);
        return made;
    }
}
