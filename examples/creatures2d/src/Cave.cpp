#include "Cave.h"

#include <algorithm>
#include <array>
#include <string_view>

#include <core/Assert.h>
#include <engine/Draw2D.h>

namespace
{
    constexpr int WIDTH = 110;
    constexpr int HEIGHT = 40;
    // '#' rock, '-' a platform, '/' a slope up to the right and the other a slope down, '|' a pole and '=' a bar
    constexpr std::string_view LETTERS = ".#-/\\|=";
    constexpr std::array<const char*, HEIGHT> ROWS = {
        "##############################################################################################################",
        "##############################################################################################################",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##..........................................................................................................##",
        "##............................................................................|.#####################.......##",
        "##............................................................................|.#####################.......##",
        "##..................#####################################-----................|.#####################.......##",
        "##..................#####################################.....................|.#####.......................##",
        "#################................|............................................|.#####.......................##",
        "#################................|............................................|.#####.......................##",
        "#################................|...........................##############...|.#####.......................##",
        "####.............................|...........................##############...|.#####.......................##",
        "####.............................|...........................##############...|.#####.......-------.........##",
        "####.............................|...........................##############...|.#####.......................##",
        "####.............................|...........................##############...|.#####.......................##",
        "####.............................|...........................##############...|.#####................=====..##",
        "####.............................|...........................##############...|.#####.......................##",
        "####.............................|...........................##############...|.#####...-------.............##",
        "####..............................###########....########....##############...|.#####.......................##",
        "####............................#############....########....##############...|.#####.......................##",
        "####..........................###########################....##############...|.#####.......................##",
        "####........................#############################.....................|.#####.......................##",
        "####............./####\\...###############################.....................|.#####.......................##",
        "##############################################################################################################",
        "##############################################################################################################",
        "##############################################################################################################"
    };

    constexpr engine::Color ROCK = { 74, 66, 84, 255 };
    constexpr engine::Color ROCK_TOP = { 112, 122, 92, 255 };
    constexpr engine::Color ROCK_EDGE = { 52, 46, 62, 255 };
    constexpr engine::Color WOOD = { 150, 106, 66, 255 };
    constexpr engine::Color POLE = { 186, 160, 112, 255 };

    engine::TileSet makeShapes()
    {
        CORE_ASSERT(LETTERS.size() == 7);
        engine::TileSet set;
        set.count = (int)LETTERS.size() - 1;
        set.columns = set.count;
        set.infos.resize((std::size_t)set.count);
        set.infos[0].shape.isSolid = true;
        set.infos[1].shape.isPlatform = true;
        set.infos[2].shape = { true, false, 0.0f, 1.0f };
        set.infos[3].shape = { true, false, 1.0f, 0.0f };
        set.infos[4].shape.pole = engine::Pole::UP;
        set.infos[5].shape.pole = engine::Pole::ACROSS;
        CORE_ASSERT(set.count == 6);
        return set;
    }
}

Cave::Cave() : mMap(WIDTH, HEIGHT, TILE, TILE)
{
    (void)mMap.addTileSet(makeShapes(), engine::Image()); // Shapes only, as the cave draws itself
    const int layer = mMap.addLayer("rock");
    for (int y = 0; y < HEIGHT; y++)
    {
        const std::string_view row = ROWS[(std::size_t)y];
        CORE_ASSERT(row.size() == (std::size_t)WIDTH);
        for (int x = 0; x < WIDTH; x++)
        {
            const std::size_t letter = LETTERS.find(row[(std::size_t)x]);
            mMap.setTile(layer, x, y, { (std::uint32_t)(letter == std::string_view::npos ? 0 : letter) });
        }
    }
    CORE_ASSERT(mMap.getShape(0, 0).isBlock());
}

engine::Vector2 Cave::findGround(engine::Vector2 above) const
{
    CORE_ASSERT(std::isfinite(above.x) && std::isfinite(above.y));
    const ai::GridPoint start = mMap.getCell(above);
    for (int y = std::max(start.y, 0); y < HEIGHT; y++)
    {
        const engine::TileShape shape = mMap.getShape(start.x, y);
        if (shape.isSolid || shape.isPlatform)
        {
            return { above.x, (float)(y * TILE) };
        }
    }
    CORE_ASSERT(start.x >= 0 && start.x < WIDTH);
    return { above.x, (float)((HEIGHT - 1) * TILE) };
}

void Cave::draw(engine::Rectangle seen) const
{
    CORE_ASSERT(seen.width >= 0.0f && seen.height >= 0.0f);
    const int left = std::max((int)(seen.x / (float)TILE) - 1, 0);
    const int top = std::max((int)(seen.y / (float)TILE) - 1, 0);
    const int right = std::min((int)((seen.x + seen.width) / (float)TILE) + 1, WIDTH - 1);
    const int bottom = std::min((int)((seen.y + seen.height) / (float)TILE) + 1, HEIGHT - 1);
    CORE_ASSERT(seen.width > 0.0f && seen.height > 0.0f);
    for (int y = top; y <= bottom; y++)
    {
        for (int x = left; x <= right; x++)
        {
            drawCell(x, y);
        }
    }
}

void Cave::drawCell(int x, int y) const
{
    CORE_ASSERT(x >= 0 && y >= 0 && x < mMap.getWidth() && y < mMap.getHeight());
    const engine::TileShape shape = mMap.getShape(x, y);
    const engine::Rectangle cell = mMap.getCellArea(x, y);
    const float size = (float)TILE;
    if (shape.isBlock())
    {
        engine::drawRectangle(cell, (x * 7 + y * 3) % 5 == 0 ? ROCK_EDGE : ROCK);
        if (!mMap.getShape(x, y - 1).isSolid)
        {
            engine::drawRectangle({ cell.x, cell.y, size, 3.0f }, ROCK_TOP);
        }
    }
    else if (shape.isSlope())
    {
        const engine::Vector2 low = { cell.x, cell.y + size - shape.left * size };
        const engine::Vector2 high = { cell.x + size, cell.y + size - shape.right * size };
        engine::drawTriangle(low, high, { cell.x + size, cell.y + size }, ROCK);
        engine::drawTriangle(low, { cell.x + size, cell.y + size }, { cell.x, cell.y + size }, ROCK);
        engine::drawLine(low, high, 3.0f, ROCK_TOP);
    }
    else if (shape.isPlatform)
    {
        engine::drawRectangle({ cell.x, cell.y, size, 4.0f }, WOOD);
    }
    else if (shape.pole == engine::Pole::UP)
    {
        engine::drawRectangle({ cell.x + size / 2.0f - 1.5f, cell.y, 3.0f, size }, POLE);
    }
    else if (shape.pole == engine::Pole::ACROSS)
    {
        engine::drawRectangle({ cell.x, cell.y + size / 2.0f - 1.5f, size, 3.0f }, POLE);
    }
    CORE_ASSERT(size > 0.0f);
}
