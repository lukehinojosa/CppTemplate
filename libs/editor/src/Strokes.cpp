#include "editor/Strokes.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include <core/Assert.h>

namespace editor
{
    bool Mask::isEmpty() const
    {
        return std::find(isIn.begin(), isIn.end(), true) == isIn.end();
    }

    void Mask::add(int x, int y)
    {
        CORE_ASSERT(width > 0 && height > 0);
        if (x < 0 || y < 0 || x >= width || y >= height)
        {
            return;
        }
        isIn.resize((std::size_t)width * (std::size_t)height);
        isIn[(std::size_t)y * (std::size_t)width + (std::size_t)x] = true;
    }

    Mask::Edges Mask::findEdges() const
    {
        Edges edges = { { width, height }, { -1, -1 } };
        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                if (has(x, y))
                {
                    edges.low = { std::min(edges.low.x, x), std::min(edges.low.y, y) };
                    edges.high = { std::max(edges.high.x, x), std::max(edges.high.y, y) };
                }
            }
        }
        CORE_ASSERT(edges.high.x < width);
        CORE_ASSERT(edges.high.y < height);
        return edges;
    }

    Mask Mask::move(int x, int y) const
    {
        Mask moved = { .width = width, .height = height };
        CORE_ASSERT(width > 0 && height > 0);
        for (int row = 0; row < height; row++)
        {
            for (int column = 0; column < width; column++)
            {
                has(column, row) ? moved.add(column + x, row + y) : void();
            }
        }
        CORE_ASSERT(moved.width == width);
        return moved;
    }

    std::vector<Dot> drawLine(Dot from, Dot to)
    {
        std::vector<Dot> dots;
        const int across = std::abs(to.x - from.x);
        const int down = std::abs(to.y - from.y);
        const int steps = std::max(across, down);
        dots.reserve((std::size_t)steps + 1);
        for (int i = 0; i <= steps; i++)
        {
            // Rounded the same way from either end, so that a line there and back is one line
            const float share = steps > 0 ? (float)i / (float)steps : 0.0f;
            const float x = (float)from.x + (float)(to.x - from.x) * share;
            const float y = (float)from.y + (float)(to.y - from.y) * share;
            dots.push_back({ (int)std::floor(x + 0.5f), (int)std::floor(y + 0.5f) });
        }
        CORE_ASSERT(dots.front() == from);
        CORE_ASSERT(dots.back() == to);
        return dots;
    }

    std::vector<Dot> drawBox(Dot from, Dot to, bool isFilled)
    {
        const Dot low = { std::min(from.x, to.x), std::min(from.y, to.y) };
        const Dot high = { std::max(from.x, to.x), std::max(from.y, to.y) };
        std::vector<Dot> dots;
        for (int y = low.y; y <= high.y; y++)
        {
            for (int x = low.x; x <= high.x; x++)
            {
                if (isFilled || x == low.x || x == high.x || y == low.y || y == high.y)
                {
                    dots.push_back({ x, y });
                }
            }
        }
        CORE_ASSERT(!dots.empty());
        CORE_ASSERT(low.x <= high.x && low.y <= high.y);
        return dots;
    }

    std::vector<Dot> drawOval(Dot from, Dot to, bool isFilled)
    {
        const Dot low = { std::min(from.x, to.x), std::min(from.y, to.y) };
        const Dot high = { std::max(from.x, to.x), std::max(from.y, to.y) };
        const double wide = (double)(high.x - low.x + 1) * 0.5;
        const double tall = (double)(high.y - low.y + 1) * 0.5;
        const auto isInside = [low, high, wide, tall](int x, int y)
        {
            const double across = ((double)(x - low.x) + 0.5 - wide) / wide;
            const double down = ((double)(y - low.y) + 0.5 - tall) / tall;
            return x >= low.x && x <= high.x && y >= low.y && y <= high.y && across * across + down * down <= 1.0;
        };
        std::vector<Dot> dots;
        for (int y = low.y; y <= high.y; y++)
        {
            for (int x = low.x; x <= high.x; x++)
            {
                const bool isEdge = !isInside(x - 1, y) || !isInside(x + 1, y) || !isInside(x, y - 1) || !isInside(x, y + 1);
                if (isInside(x, y) && (isFilled || isEdge))
                {
                    dots.push_back({ x, y });
                }
            }
        }
        CORE_ASSERT(wide > 0.0 && tall > 0.0);
        CORE_ASSERT(!dots.empty());
        return dots;
    }

    Dot makeEven(Dot from, Dot to)
    {
        const int size = std::max(std::abs(to.x - from.x), std::abs(to.y - from.y));
        return { to.x < from.x ? from.x - size : from.x + size, to.y < from.y ? from.y - size : from.y + size };
    }

    Dot makeStraight(Dot from, Dot to)
    {
        const int across = std::abs(to.x - from.x);
        const int down = std::abs(to.y - from.y);
        const bool isLevel = down * 2 < across;
        const bool isUpright = across * 2 < down;
        CORE_ASSERT(!isLevel || !isUpright);
        return isLevel ? Dot{ to.x, from.y } : isUpright ? Dot{ from.x, to.y } : makeEven(from, to);
    }

    std::vector<Dot> followPath(const std::vector<Dot>& path, bool hasCleanCorners)
    {
        std::vector<Dot> dots;
        for (std::size_t i = 0; i < path.size(); i++)
        {
            const std::vector<Dot> part = i == 0 ? std::vector<Dot>{ path[0] } : drawLine(path[i - 1], path[i]);
            const std::size_t first = i == 0 ? 0 : 1; // As the last part ended where this one starts
            dots.insert(dots.end(), part.begin() + (std::ptrdiff_t)first, part.end());
        }
        CORE_ASSERT(dots.size() >= path.size() || path.size() > 1);
        if (!hasCleanCorners)
        {
            return dots;
        }
        std::vector<Dot> clean;
        for (std::size_t i = 0; i < dots.size(); i++)
        {
            const bool isBetween = !clean.empty() && i + 1 < dots.size();
            const Dot& here = dots[i];
            const auto isBeside = [&here](const Dot& other) { return std::abs(other.x - here.x) + std::abs(other.y - here.y) == 1; };
            const bool isBend = isBetween && isBeside(clean.back()) && isBeside(dots[i + 1]) && clean.back().x != dots[i + 1].x && clean.back().y != dots[i + 1].y;
            isBend ? void() : clean.push_back(here);
        }
        CORE_ASSERT(clean.size() <= dots.size());
        return clean;
    }

    bool isQuarter(Turn how)
    {
        return how == Turn::RIGHT || how == Turn::LEFT;
    }

    Dot findTurned(Dot to, int width, int height, Turn how)
    {
        CORE_ASSERT(width > 0 && height > 0);
        switch (how)
        {
        case Turn::FLIP_ACROSS:
            return { width - 1 - to.x, to.y };
        case Turn::FLIP_DOWN:
            return { to.x, height - 1 - to.y };
        case Turn::RIGHT:
            return { to.y, height - 1 - to.x };
        case Turn::LEFT:
            return { width - 1 - to.y, to.x };
        }
        CORE_ASSERT(width > 0);
        return to;
    }

    Mask findAlike(int width, int height, Dot start, bool isJoined, const std::function<bool(Dot)>& isAlike)
    {
        Mask found = { .width = width, .height = height };
        CORE_ASSERT(width > 0 && height > 0);
        if (start.x < 0 || start.y < 0 || start.x >= width || start.y >= height)
        {
            return found;
        }
        found.isIn.resize((std::size_t)width * (std::size_t)height);
        if (!isJoined)
        {
            for (int i = 0; i < width * height; i++)
            {
                found.isIn[(std::size_t)i] = isAlike({ i % width, i / width });
            }
            return found;
        }
        std::vector<Dot> next = { start };
        found.add(start.x, start.y);
        // Bounded: each pixel is added once at most
        while (!next.empty())
        {
            const Dot at = next.back();
            next.pop_back();
            for (const Dot& beside : { Dot{ at.x - 1, at.y }, Dot{ at.x + 1, at.y }, Dot{ at.x, at.y - 1 }, Dot{ at.x, at.y + 1 } })
            {
                const bool isInside = beside.x >= 0 && beside.y >= 0 && beside.x < width && beside.y < height;
                if (isInside && !found.has(beside.x, beside.y) && isAlike(beside))
                {
                    found.add(beside.x, beside.y);
                    next.push_back(beside);
                }
            }
        }
        CORE_ASSERT(found.has(start.x, start.y));
        return found;
    }
}
